/*
 * Copyright (C) 2024 Display Commander
 * Window procedure hooks implementation:
 * - Hook into window message queue via SetWindowLongPtr(GWLP_WNDPROC) on the target HWND.
 * - Trampoline (WindowProc_Detour): call ProcessWindowMessage; if not suppressed, call
 *   original WNDPROC (from map). Original is stored before swapping to avoid early-message race.
 * - Game window is stored in atomic (SetGameWindow/GetGameWindow).
 */

#include "window_proc_hooks.hpp"
#include <atomic>
#include <array>
#include <cstdio>
#include <thread>
#include <unordered_map>
#include <vector>
#include "../../exit_handler.hpp"
#include "../../globals.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_registry.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"
#include "api_hooks.hpp"  // For GetGameWindow

#include "../../latency/reflex_provider.hpp"
#include "../../../../../external/Streamline/source/plugins/sl.pcl/pclstats.h"

namespace display_commanderhooks {

// Global variables for hook state
static std::atomic<bool> g_sent_activate{false};

// HWND -> original WNDPROC. Store original *before* swapping to detour (avoids race with DefWindowProc).
static std::unordered_map<HWND, WNDPROC> g_original_wndproc;
static std::atomic<bool> g_wndproc_lock_initialized{false};

// Message rate detection: log when messages/sec exceed static thresholds (logarithmic steps).
static constexpr uint64_t kMessageRateWindowNs = 1'000'000'000;  // 1 second
static constexpr uint32_t kMessageRateThresholds[] = {128,   256,   512,    1024,   2048,   4096,    8192,    16384,
                                                      32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304};
static constexpr size_t kMessageRateThresholdCount = sizeof(kMessageRateThresholds) / sizeof(kMessageRateThresholds[0]);
static constexpr uint32_t kMessageRatePrintNextCountInitial =
    128;  // upon reaching limit, print this many; doubled each time reached
static constexpr uint32_t kMessageRatePrintNextCountMax = 65536u;
static std::atomic<uint64_t> g_message_rate_period_start_ns{0};
static std::atomic<uint32_t> g_message_rate_count{0};
static std::atomic<uint32_t> g_message_rate_last_logged_threshold{0};
static std::atomic<uint32_t> g_message_rate_print_remaining{0};
static std::atomic<uint32_t> g_message_rate_next_print_count{kMessageRatePrintNextCountInitial};

static constexpr size_t kWindowMessageHistoryCapacity = 50;
static constexpr UINT kIgnoredWindowMessageA = 0x14FE;
static constexpr UINT kIgnoredWindowMessageB = 0xC2A1;
static constexpr UINT kIgnoredWindowMessageC = 0x0060;  // WM_SETREDRAW
static constexpr UINT kIgnoredWindowMessageD = 0x0113;  // WM_TIMER
static std::array<WindowMessageRecord, kWindowMessageHistoryCapacity> g_window_message_history = {};
static size_t g_window_message_history_next_index = 0;
static size_t g_window_message_history_count = 0;
static SRWLOCK g_window_message_history_lock = SRWLOCK_INIT;
static std::atomic<bool> g_filter_ignored_message_a{false};
static std::atomic<bool> g_filter_ignored_message_b{false};
static std::atomic<bool> g_filter_ignored_message_c{false};
static std::atomic<bool> g_filter_ignored_message_d{false};

static bool ShouldIgnoreWindowMessageForDebugHistory(UINT message_id) {
    if (message_id == kIgnoredWindowMessageA) {
        return g_filter_ignored_message_a.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageB) {
        return g_filter_ignored_message_b.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageC) {
        return g_filter_ignored_message_c.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageD) {
        return g_filter_ignored_message_d.load(std::memory_order_acquire);
    }
    return false;
}

static void RecordWindowMessage(UINT message_id) {
    if (ShouldIgnoreWindowMessageForDebugHistory(message_id)) {
        return;
    }
    utils::SRWLockExclusive guard(g_window_message_history_lock);
    g_window_message_history[g_window_message_history_next_index].message_id = message_id;
    g_window_message_history_next_index = (g_window_message_history_next_index + 1) % kWindowMessageHistoryCapacity;
    if (g_window_message_history_count < kWindowMessageHistoryCapacity) {
        ++g_window_message_history_count;
    }
}

// Trampoline (SK-style): 1) ProcessWindowMessage; 2) if not skipped, call original WNDPROC.
static LRESULT CALLBACK WindowProc_Detour(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // CheckMessageRateAndLogIfHigh(hwnd, uMsg, wParam, lParam);
    g_last_window_message_processed_ns.store(utils::get_real_time_ns(), std::memory_order_release);
    if (ProcessWindowMessage(hwnd, uMsg, wParam, lParam)) {
        // Message suppressed (skipped). For WM_NCACTIVATE, 0 means "refuse the activation change": Windows then
        // cancels activating the other window. Continue Rendering only hides deactivation from the game, so report
        // TRUE (allow). Returning 0 broke left clicks on Arknights' web news overlay, an owned popup that must be
        // activated to take clicks (the mouse wheel kept working because it needs no activation).
        return uMsg == WM_NCACTIVATE ? TRUE : 0;
    }
    WNDPROC orig = nullptr;
    {
        utils::SRWLockShared guard(utils::g_wndproc_map_lock);
        auto it = g_original_wndproc.find(hwnd);
        if (it != g_original_wndproc.end()) {
            orig = it->second;
        }
    }
    if (orig == nullptr) {
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
    LRESULT ret = IsWindowUnicode(hwnd) ? CallWindowProcW(orig, hwnd, uMsg, wParam, lParam)
                                        : CallWindowProcA(orig, hwnd, uMsg, wParam, lParam);
    // The last message a window gets. WM_DESTROY is too early: Like a Dragon: Gaiden quits on WM_NCDESTROY.
    if (uMsg == WM_NCDESTROY) {
        utils::SRWLockExclusive guard(utils::g_wndproc_map_lock);
        g_original_wndproc.erase(hwnd);
    }
    return ret;
}

// True if window has caption or thick frame (standard bordered window). Borderless windows return false.
bool WindowHasBorder(HWND hwnd) {
    if (hwnd == nullptr || !IsWindow(hwnd)) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    return (style & (WS_CAPTION | WS_THICKFRAME)) != 0;
}

// Helper function to check if HWND belongs to current process
static bool IsWindowFromCurrentProcess(HWND hwnd) {
    if (hwnd == nullptr) {
        return false;
    }
    DWORD window_process_id = 0;
    DWORD window_thread_id = GetWindowThreadProcessId(hwnd, &window_process_id);
    if (window_thread_id == 0) {
        return false;
    }
    return window_process_id == GetCurrentProcessId();
}

// Count top-level windows belonging to current process, excluding exclude_hwnd and the standalone UI window.
// Used to avoid calling OnHandleExit when one of several game windows closes.
struct CountOtherWindowsData {
    DWORD pid;
    HWND exclude;
    int count;
};
static BOOL CALLBACK EnumCountOtherProcessWindows(HWND hwnd, LPARAM lParam) {
    CountOtherWindowsData* d = reinterpret_cast<CountOtherWindowsData*>(lParam);
    if (hwnd == d->exclude) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == d->pid && IsWindow(hwnd)) {
        d->count++;
    }
    return TRUE;
}
static int CountOtherProcessWindows(HWND exclude_hwnd) {
    CountOtherWindowsData data = {GetCurrentProcessId(), exclude_hwnd, 0};
    EnumWindows(EnumCountOtherProcessWindows, reinterpret_cast<LPARAM>(&data));
    return data.count;
}

// Process window message - returns true if message should be suppressed
// This function contains the logic previously in WindowProc_Detour
bool ProcessWindowMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    RecordWindowMessage(uMsg);

    // Check if continue rendering is enabled
    // Set ping signal when ping message is received, inject marker on next SIMULATION_START
    if (PCLSTATS_IS_PING_MSG_ID(uMsg)) {
        g_pclstats_ping_signal.store(true, std::memory_order_release);

        // We assume frame id is equal to frame before simulation_end
        ReflexProvider::EmitPclStatsMarker(static_cast<uint32_t>(PC_LATENCY_PING), g_pclstats_frame_id.load());
    }

    bool continue_rendering_enabled = IsContinueRenderingEnabled();

    // Send fake activation messages once when continue rendering is enabled
    HWND game_window = GetGameWindow();
    if (continue_rendering_enabled && game_window == hwnd && !g_sent_activate.load()) {
        SendFakeActivationMessages(hwnd);
        g_sent_activate.store(true);
    }

    // Handle specific window messages here
    switch (uMsg) {
        case WM_ACTIVATE: {
            // Handle window activation
            if (continue_rendering_enabled) {
                // Suppress focus loss messages when continue rendering is enabled
                if (LOWORD(wParam) == WA_INACTIVE) {
                    LogInfo("Suppressed window deactivation message due to continue rendering - HWND: 0x%p", hwnd);
                    return true;  // Suppress the message
                }
            }
            break;
        }

        case WM_SETFOCUS:
            // Handle focus changes - always allow focus gained
            break;

        case WM_DISPLAYCHANGE: g_displays_changed.store(true); break;

        case WM_KILLFOCUS:
            // Handle focus loss - suppress if continue rendering is enabled
            if (continue_rendering_enabled) {
                LogInfo("Suppressed WM_KILLFOCUS message due to continue rendering - HWND: 0x%p", hwnd);
                SendFakeActivationMessages(hwnd);
                return true;  // Suppress the message
            }
            LogInfo("Window focus lost message received - HWND: 0x%p", hwnd);
            break;

        case WM_ACTIVATEAPP:
            // Handle application activation/deactivation
            if (continue_rendering_enabled) {
                if (wParam == FALSE) {  // Application is being deactivated
                    LogInfo("WM_ACTIVATEAPP: Suppressing application deactivation - HWND: 0x%p", hwnd);
                    // Send fake activation to keep the game thinking it's active
                    SendFakeActivationMessages(hwnd);
                    return true;  // Suppress the message
                } else {
                    // Application is being activated - ensure proper state
                    LogInfo("WM_ACTIVATEAPP: Application activated - ensuring continued rendering - HWND: 0x%p", hwnd);
                    // Send fake focus message to maintain active state
                    DetourWindowMessageNonBlocking(hwnd, WM_SETFOCUS, 0, 0);
                }
            }
            break;

        case WM_NCACTIVATE:
            // Handle non-client area activation
            if (continue_rendering_enabled) {
                if (wParam != FALSE) {
                    // Non-client area is being activated - ensure window stays active
                    LogInfoThrottled(10, "WM_NCACTIVATE: Window activated - ensuring continued rendering - HWND: 0x%p",
                                     hwnd);
                    // Send fake focus message to maintain active state
                    DetourWindowMessageNonBlocking(hwnd, WM_SETFOCUS, 0, 0);
                    return true;  // Suppress the message
                } else {
                    // Non-client area is being deactivated - suppress and fake activation
                    LogInfo("WM_NCACTIVATE: Suppressing deactivation - HWND: 0x%p", hwnd);
                    return true;  // Suppress the message
                }
            }
            break;

        case WM_WINDOWPOSCHANGING: {
            // Handle window position changes
            // Note: In message hooks, we can't modify the WINDOWPOS structure directly
            // We can only suppress the message, which prevents the window position change
            bool prevent_minimize_enabled = settings::g_advancedTabSettings.prevent_minimize.GetValue();
            if (continue_rendering_enabled || prevent_minimize_enabled) {
                WINDOWPOS* pWp = reinterpret_cast<WINDOWPOS*>(lParam);
                if (pWp != nullptr && (pWp->flags & SWP_SHOWWINDOW)) {
                    // Check if window is being minimized
                    if (IsIconic_direct(hwnd)) {
                        // Suppress the message to prevent minimization
                        LogInfo("WM_WINDOWPOSCHANGING: Suppressing minimize - HWND: 0x%p", hwnd);
                        return true;  // Suppress the message
                    }
                }
            }
            break;
        }

        case WM_WINDOWPOSCHANGED:
            // Handle window position changes
            if (continue_rendering_enabled) {
                WINDOWPOS* pWp = (WINDOWPOS*)lParam;
                // Check if window is being minimized or hidden (guard pWp to avoid crash on null lParam)
                if (pWp != nullptr && (pWp->flags & SWP_HIDEWINDOW)) {
                    LogInfo("WM_WINDOWPOSCHANGED: Suppressing window hide - HWND: 0x%p", hwnd);
                    return true;  // Suppress the message
                }
            }
            break;

        case WM_SHOWWINDOW:
            // Handle window visibility changes
            if (continue_rendering_enabled && wParam == FALSE) {
                // Suppress window hide messages when continue rendering is enabled
                return true;  // Suppress the message
            }
            break;

        case WM_MOUSEACTIVATE:
            // Handle mouse activation
            if (continue_rendering_enabled) {
                LogInfo("WM_MOUSEACTIVATE: Activating and eating message - HWND: 0x%p", hwnd);
                // Note: We can't return MA_ACTIVATEANDEAT from message hooks, so we suppress the message
                // The game will handle activation through other means
                return true;  // Suppress the message
            }
            break;

        case WM_SYSCOMMAND: {
            // Handle system commands
            bool prevent_minimize_enabled = settings::g_advancedTabSettings.prevent_minimize.GetValue();
            if (continue_rendering_enabled || prevent_minimize_enabled) {
                // Prevent minimization when continue rendering or prevent minimize is enabled
                if (wParam == SC_MINIMIZE) {
                    LogInfo("WM_SYSCOMMAND: Suppressing minimize command - HWND: 0x%p", hwnd);
                    return true;  // Suppress the message
                }
            }
            break;
        }

        case WM_SIZE:
            // When continue rendering is on, prevent the game from seeing WM_SIZE SIZE_MINIMIZED so it doesn't know
            // it's minimized. Allow SIZE_RESTORED through so the game can react when the user restores the window.
            if (continue_rendering_enabled && game_window == hwnd && wParam == SIZE_MINIMIZED) {
                LogInfo("WM_SIZE: Suppressing SIZE_MINIMIZED message due to continue rendering - HWND: 0x%p", hwnd);
                return true;  // Suppress the message
            }
            if (wParam == SIZE_MINIMIZED) {
                LogInfo("WM_SIZE SIZE_MINIMIZED received by game (not suppressed) - HWND: 0x%p", hwnd);
            } else if (wParam == SIZE_RESTORED) {
                LogInfo("WM_SIZE SIZE_RESTORED received by game (not suppressed) - HWND: 0x%p", hwnd);
            }
            break;

        case WM_QUIT:
            // Only trigger exit when no other game windows exist (e.g. multi-window games closing one window)
            if (CountOtherProcessWindows(hwnd) == 0) {
                LogInfo("WM_QUIT: Window quit message received - HWND: 0x%p (last window)", hwnd);
                exit_handler::OnHandleExit(exit_handler::ExitSource::WINDOW_QUIT, "WM_QUIT message received");
            } else {
                LogInfo("WM_QUIT: Window quit message received - HWND: 0x%p (other windows still open, not exiting)",
                        hwnd);
            }
            break;

        case WM_CLOSE:
            if (CountOtherProcessWindows(hwnd) == 0) {
                LogInfo("WM_CLOSE: Window close message received - HWND: 0x%p (last window)", hwnd);
                exit_handler::OnHandleExit(exit_handler::ExitSource::WINDOW_CLOSE, "WM_CLOSE message received");
            } else {
                LogInfo("WM_CLOSE: Window close - HWND: 0x%p (other windows still open, not exiting)", hwnd);
            }
            break;

        case WM_DESTROY:
            if (CountOtherProcessWindows(hwnd) == 0) {
                LogInfo("WM_DESTROY: Window destroy message received - HWND: 0x%p (last window)", hwnd);
                exit_handler::OnHandleExit(exit_handler::ExitSource::WINDOW_DESTROY, "WM_DESTROY message received");
            } else {
                LogInfo("WM_DESTROY: Window destroy - HWND: 0x%p (other windows still open, not exiting)", hwnd);
            }
            break;

        default: break;
    }

    return false;  // Don't suppress the message
}

std::vector<WindowMessageRecord> GetRecentWindowMessagesSnapshot() {
    std::vector<WindowMessageRecord> snapshot;
    utils::SRWLockShared guard(g_window_message_history_lock);
    snapshot.reserve(g_window_message_history_count);
    for (size_t i = 0; i < g_window_message_history_count; ++i) {
        const size_t index = (g_window_message_history_next_index + kWindowMessageHistoryCapacity - 1 - i)
                             % kWindowMessageHistoryCapacity;
        snapshot.push_back(g_window_message_history[index]);
    }
    return snapshot;
}

void ClearRecentWindowMessages() {
    utils::SRWLockExclusive guard(g_window_message_history_lock);
    g_window_message_history_count = 0;
    g_window_message_history_next_index = 0;
}

bool GetDebugHistoryFilterEnabledForMessage(UINT message_id) {
    if (message_id == kIgnoredWindowMessageA) {
        return g_filter_ignored_message_a.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageB) {
        return g_filter_ignored_message_b.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageC) {
        return g_filter_ignored_message_c.load(std::memory_order_acquire);
    }
    if (message_id == kIgnoredWindowMessageD) {
        return g_filter_ignored_message_d.load(std::memory_order_acquire);
    }
    return false;
}

void SetDebugHistoryFilterEnabledForMessage(UINT message_id, bool enabled) {
    if (message_id == kIgnoredWindowMessageA) {
        g_filter_ignored_message_a.store(enabled, std::memory_order_release);
        return;
    }
    if (message_id == kIgnoredWindowMessageB) {
        g_filter_ignored_message_b.store(enabled, std::memory_order_release);
        return;
    }
    if (message_id == kIgnoredWindowMessageC) {
        g_filter_ignored_message_c.store(enabled, std::memory_order_release);
        return;
    }
    if (message_id == kIgnoredWindowMessageD) {
        g_filter_ignored_message_d.store(enabled, std::memory_order_release);
        return;
    }
}

const char* GetWindowMessageName(UINT message_id) {
    switch (message_id) {
        case WM_NULL: return "WM_NULL";
        case WM_ACTIVATE: return "WM_ACTIVATE";
        case WM_ACTIVATEAPP: return "WM_ACTIVATEAPP";
        case WM_CHAR: return "WM_CHAR";
        case WM_CLOSE: return "WM_CLOSE";
        case WM_DEADCHAR: return "WM_DEADCHAR";
        case WM_DESTROY: return "WM_DESTROY";
        case WM_DISPLAYCHANGE: return "WM_DISPLAYCHANGE";
        case WM_INPUT: return "WM_INPUT";
        case WM_KEYDOWN: return "WM_KEYDOWN";
        case WM_KEYUP: return "WM_KEYUP";
        case WM_KILLFOCUS: return "WM_KILLFOCUS";
        case WM_LBUTTONDOWN: return "WM_LBUTTONDOWN";
        case WM_LBUTTONUP: return "WM_LBUTTONUP";
        case WM_MBUTTONDOWN: return "WM_MBUTTONDOWN";
        case WM_MBUTTONUP: return "WM_MBUTTONUP";
        case WM_MOUSEACTIVATE: return "WM_MOUSEACTIVATE";
        case WM_MOUSEHWHEEL: return "WM_MOUSEHWHEEL";
        case WM_MOUSEMOVE: return "WM_MOUSEMOVE";
        case WM_MOUSEWHEEL: return "WM_MOUSEWHEEL";
        case WM_NCACTIVATE: return "WM_NCACTIVATE";
        case WM_QUIT: return "WM_QUIT";
        case WM_RBUTTONDOWN: return "WM_RBUTTONDOWN";
        case WM_RBUTTONUP: return "WM_RBUTTONUP";
        case WM_SETCURSOR: return "WM_SETCURSOR";
        case WM_SETFOCUS: return "WM_SETFOCUS";
        case WM_SHOWWINDOW: return "WM_SHOWWINDOW";
        case WM_SIZE: return "WM_SIZE";
        case WM_SYSCOMMAND: return "WM_SYSCOMMAND";
        case WM_SYSCHAR: return "WM_SYSCHAR";
        case WM_SYSDEADCHAR: return "WM_SYSDEADCHAR";
        case WM_SYSKEYDOWN: return "WM_SYSKEYDOWN";
        case WM_SYSKEYUP: return "WM_SYSKEYUP";
        case WM_WINDOWPOSCHANGED: return "WM_WINDOWPOSCHANGED";
        case WM_WINDOWPOSCHANGING: return "WM_WINDOWPOSCHANGING";
        case WM_XBUTTONDOWN: return "WM_XBUTTONDOWN";
        case WM_XBUTTONUP: return "WM_XBUTTONUP";
        default: {
            static thread_local char message_name[128];

            if (message_id >= WM_APP) {
                snprintf(message_name, sizeof(message_name), "WM_APP+%u", message_id - WM_APP);
                return message_name;
            }
            if (message_id >= WM_USER) {
                snprintf(message_name, sizeof(message_name), "WM_USER+%u", message_id - WM_USER);
                return message_name;
            }
            if (message_id >= 0xC000 && message_id <= 0xFFFF) {
                wchar_t atom_name_w[96] = {};
                const UINT atom_name_len = GlobalGetAtomNameW(static_cast<ATOM>(message_id), atom_name_w,
                                                              static_cast<int>(sizeof(atom_name_w) / sizeof(wchar_t)));
                if (atom_name_len > 0) {
                    char atom_name_utf8[96] = {};
                    int converted = WideCharToMultiByte(CP_UTF8, 0, atom_name_w, -1, atom_name_utf8,
                                                        static_cast<int>(sizeof(atom_name_utf8)), nullptr, nullptr);
                    if (converted > 0) {
                        snprintf(message_name, sizeof(message_name), "REGISTERED:%s", atom_name_utf8);
                        return message_name;
                    }
                }
            }

            snprintf(message_name, sizeof(message_name), "WM_0x%04X", message_id);
            return message_name;
        }
    }
}

// Install WNDPROC hook on target_hwnd. Sets game window (atomic).
bool InstallWindowProcHooks(HWND target_hwnd) {
    static bool installed_hooks = false;
    if (installed_hooks) {
        return true;
    }
    if (target_hwnd == nullptr || !IsWindow(target_hwnd)) {
        return false;
    }
    if (!IsWindowFromCurrentProcess(target_hwnd)) {
        return false;
    }

    g_wndproc_lock_initialized.store(true);

    WNDPROC current = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(target_hwnd, GWLP_WNDPROC));
    if (current == WindowProc_Detour) {
        SetGameWindow(target_hwnd);  // game_window (atomic) = this HWND
        g_sent_activate.store(false);
        return true;  // Already hooked this window
    }

    // Store original *before* swapping to detour (per memory: avoid early-message race)
    {
        utils::SRWLockExclusive guard(utils::g_wndproc_map_lock);
        g_original_wndproc[target_hwnd] = current;
    }
    SetWindowLongPtrW(target_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(WindowProc_Detour));

    SetGameWindow(target_hwnd);  // game_window (atomic), like SK game_window.hWnd
    g_sent_activate.store(false);
    LogInfo("Window procedure hook installed for HWND: 0x%p", target_hwnd);
    installed_hooks = true;
    return true;
    // Window proc hooks are now handled via message retrieval hooks
    // Just reset the activation flag
}

void UninstallWindowProcHooks() {
    g_sent_activate.store(false);
    if (!g_wndproc_lock_initialized.load()) {
        return;
    }
    utils::SRWLockExclusive guard(utils::g_wndproc_map_lock);
    for (const auto& kv : g_original_wndproc) {
        HWND hwnd = kv.first;
        WNDPROC orig = kv.second;
        if (IsWindow(hwnd)) {
            SetWindowLongPtrW(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(orig));
        }
    }
    g_original_wndproc.clear();
}

bool IsContinueRenderingEnabled() {
    // A lost D3D9 device cannot render: a game told it is still active recreates it in the background and crashes
    // (Fallout's ddraw wrapper), so it gets to see the focus loss.
    return settings::g_advancedTabSettings.continue_rendering.GetValue() && !g_d3d9_exclusive_fullscreen.load();
}

// Fake activation functions
void SendFakeActivationMessages(HWND hwnd) {
    if (hwnd == nullptr || !IsWindow(hwnd)) {
        return;
    }
    static uint64_t last_called_ns = 0;
    const uint64_t now = utils::get_real_time_ns();
    if (last_called_ns != 0 && (now - last_called_ns) < 100 * utils::NS_TO_MS) {
        return;
    }
    last_called_ns = now;

    // Send fake activation messages to keep the game thinking it's active
    std::thread([hwnd]() {
        if (IsWindow(hwnd)) {
            SendMessage(hwnd, WM_ACTIVATE, WA_ACTIVE, 0);
            SendMessage(hwnd, WM_SETFOCUS, 0, 0);
            SendMessage(hwnd, WM_ACTIVATEAPP, TRUE, 0);
            SendMessage(hwnd, WM_NCACTIVATE, TRUE, 0);
        }
    }).detach();

    LogInfo("Sent fake activation messages to window - HWND: 0x%p", hwnd);
}

// Last time we dispatched a non-blocking detour (ns). Used to skip calls within 100ms.
static std::atomic<uint64_t> g_last_detour_dispatch_ns{0};

static constexpr uint64_t kDetourThrottleMs = 100;
static constexpr uint64_t kDetourThrottleNs = kDetourThrottleMs * 1000 * 1000;

void DetourWindowMessageNonBlocking(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (hwnd == nullptr || !IsWindow(hwnd)) {
        return;
    }

    static uint64_t last_called_ns = 0;
    const uint64_t now = utils::get_real_time_ns();
    if (last_called_ns != 0 && (now - last_called_ns) < 100 * utils::NS_TO_MS) {
        return;
    }
    last_called_ns = now;

    std::thread([hwnd, uMsg, wParam, lParam]() {
        if (IsWindow(hwnd)) {
            SendMessage(hwnd, uMsg, wParam, lParam);
        }
    }).detach();
}

}  // namespace display_commanderhooks
