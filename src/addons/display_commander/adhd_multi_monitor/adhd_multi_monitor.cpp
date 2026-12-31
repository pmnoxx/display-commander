#include "adhd_multi_monitor.hpp"
#include <dwmapi.h>
#include <algorithm>
#include "../globals.hpp"
#include "../utils/detour_call_tracker.hpp"
#include "../utils/logging.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include "../utils/timing.hpp"
#include "../hooks/windows_hooks/api_hooks.hpp"
#include "../hooks/system/display_settings_hooks.hpp"

// Undefine Windows min/max macros to avoid conflicts with std::min/std::max
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

namespace adhd_multi_monitor {

// Global instance
AdhdMultiMonitorManager g_adhdManager;

AdhdMultiMonitorManager::AdhdMultiMonitorManager() : initialized_(false), background_window_created_(false) {}

AdhdMultiMonitorManager::~AdhdMultiMonitorManager() { Shutdown(); }

bool AdhdMultiMonitorManager::Initialize() {
    if (initialized_) return true;

    // Check if we have a valid game window handle
    HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (game_hwnd == nullptr || !IsWindow(game_hwnd)) return false;

    // Register the single background window class
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = BackgroundWindowProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = BACKGROUND_WINDOW_CLASS;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wc)) {
        LogError("Failed to register black curtain background window class");
        return false;
    }

    if (!background_window_created_) {
        CreateBackgroundWindow();
    }

    initialized_ = true;
    return true;
}

void AdhdMultiMonitorManager::Shutdown() {
    if (!initialized_) return;

    DestroyBackgroundWindow();
    UnregisterClassW(BACKGROUND_WINDOW_CLASS, GetModuleHandle(nullptr));

    initialized_ = false;
}

void AdhdMultiMonitorManager::SetEnabled(bool enabled_for_game_display, bool enabled_for_other_displays) {
    if (!initialized_) {
        if (!enabled_for_game_display && !enabled_for_other_displays) return;
        if (!Initialize()) return;
    }
    HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (!game_hwnd) return;

    bool game_in_background = IsAppInBackground();
    static LONGLONG last_changed_ns = 0;
    if (enabled_for_game_display_.load() == enabled_for_game_display
        && enabled_for_other_displays_.load() == enabled_for_other_displays
        && game_in_background == game_in_background_.load()
        // Throttle updates to 250ms to fix race condition
        && utils::get_now_ns() - last_changed_ns < 250 * utils::NS_TO_MS) {
        return;
    }
    last_changed_ns = utils::get_now_ns();

    game_in_background_.store(game_in_background);
    enabled_for_game_display_.store(enabled_for_game_display);
    enabled_for_other_displays_.store(enabled_for_other_displays);
    PositionBackgroundWindow(game_in_background);
}

bool AdhdMultiMonitorManager::HasMultipleMonitors() const { return GetSystemMetrics(SM_CMONITORS) > 1; }

bool AdhdMultiMonitorManager::CreateBackgroundWindow() {
    if (background_window_created_) return true;

    HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (!game_hwnd) return false;

    // Start the message pump thread first. The window is created on that thread so it owns the window
    // and receives its messages (PositionBackgroundWindow writes requests; pump thread applies them).
    pump_stop_event_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!pump_stop_event_) return false;
    message_pump_thread_ = std::thread(&AdhdMultiMonitorManager::MessagePumpThreadFunc, this);

    background_window_created_ = true;
    return true;
}

void AdhdMultiMonitorManager::DestroyBackgroundWindow() {
    if (pump_stop_event_) {
        SetEvent(pump_stop_event_);
        if (message_pump_thread_.joinable()) {
            message_pump_thread_.join();
        }
        CloseHandle(pump_stop_event_);
        pump_stop_event_ = nullptr;
    }
    HWND hwnd = background_hwnd_.load();
    if (hwnd) {
        DestroyWindow(hwnd);
        background_hwnd_.store(nullptr);
    }
    background_window_created_ = false;
}

void AdhdMultiMonitorManager::MessagePumpThreadFunc() {
    const HANDLE stop = pump_stop_event_;
    if (!stop) return;
    CALL_GUARD_NO_TS();
    RECT shaped_rect = {};
    RECT shaped_hole = {};

    while (true) {
        CALL_GUARD_NO_TS();

        // Read position request and apply on this thread so the window is owned here and receives messages.
        bool show = false;
        RECT rect = {};
        RECT hole = {};
        HWND owner = nullptr;
        {
            utils::SRWLockExclusive lock(position_request_lock_);
            show = position_request_show_;
            rect = position_request_rect_;
            hole = position_request_hole_;
            owner = position_request_owner_;
        }

        if (!show) {
            HWND hwnd = background_hwnd_.load();
            if (hwnd) {
                DestroyWindow(hwnd);
                background_hwnd_.store(nullptr);
            }
        } else if (owner && rect.right > rect.left && rect.bottom > rect.top) {
            HWND hwnd = background_hwnd_.load();
            if (!hwnd) {
                HINSTANCE hInstance = GetModuleHandle(nullptr);
                hwnd = CreateWindowExW(
                    WS_EX_TOOLWINDOW | WS_EX_LAYERED, BACKGROUND_WINDOW_CLASS, BACKGROUND_WINDOW_TITLE, WS_POPUP, 0, 0,
                    1, 1, nullptr, nullptr, hInstance, this);
                background_hwnd_.store(hwnd);
                shaped_rect = {};
                if (hwnd) {
                    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
                    SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                                     GetWindowLongPtrW(hwnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT);
                } else {
                    LogError("Failed to create black curtain background window on pump thread");
                }
            }
            hwnd = background_hwnd_.load();
            if (hwnd) {
                int width = rect.right - rect.left;
                int height = rect.bottom - rect.top;
                if (EqualRect(&rect, &shaped_rect) == FALSE || EqualRect(&hole, &shaped_hole) == FALSE) {
                    shaped_rect = rect;
                    shaped_hole = hole;
                    HRGN region = CreateRectRgn(0, 0, width, height);
                    HRGN cut = CreateRectRgn(hole.left - rect.left, hole.top - rect.top, hole.right - rect.left,
                                             hole.bottom - rect.top);
                    CombineRgn(region, region, cut, RGN_DIFF);
                    DeleteObject(cut);
                    SetWindowRgn(hwnd, region, TRUE);  // Windows owns the region from here on
                }
                display_commanderhooks::SetWindowPos_Direct(hwnd, owner, rect.left, rect.top, width,
                                                             height, SWP_NOACTIVATE);
                ShowWindow_Direct(hwnd, SW_SHOW);
            }
        }

        DWORD r = MsgWaitForMultipleObjects(1, &stop, FALSE, 50, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            HWND hwnd = background_hwnd_.load();
            if (hwnd && IsWindow(hwnd)) {
                MSG msg = {};
                while (PeekMessageW(&msg, hwnd, 0, 0, PM_REMOVE)) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
        }
    }
}

void AdhdMultiMonitorManager::PositionBackgroundWindow(bool game_in_background) {
    if (!background_window_created_) return;

    HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (!game_hwnd) return;

    bool other = enabled_for_other_displays_.load();
    bool game_display = enabled_for_game_display_.load();

    // The monitor that contains the game window
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(game_hwnd, MONITOR_DEFAULTTONEAREST), &mi)) return;

    RECT rect_to_cover = {};
    RECT hole = {};
    bool show = !game_in_background;
    if (show && other) {
        // The whole desktop, except the game's monitor unless that is wanted too
        rect_to_cover.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
        rect_to_cover.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
        rect_to_cover.right = rect_to_cover.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
        rect_to_cover.bottom = rect_to_cover.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (!game_display) hole = mi.rcMonitor;
    } else if (show && game_display) {
        // Do not show the background window if the game already covers the full screen (fullscreen game).
        RECT game_rect = {};
        if (GetWindowRect(game_hwnd, &game_rect)) {
            RECT inter = {};
            inter.left = (std::max)(game_rect.left, mi.rcMonitor.left);
            inter.top = (std::max)(game_rect.top, mi.rcMonitor.top);
            inter.right = (std::min)(game_rect.right, mi.rcMonitor.right);
            inter.bottom = (std::min)(game_rect.bottom, mi.rcMonitor.bottom);
            long mon_area = (mi.rcMonitor.right - mi.rcMonitor.left) * (mi.rcMonitor.bottom - mi.rcMonitor.top);
            long inter_area = 0;
            if (inter.right > inter.left && inter.bottom > inter.top) {
                inter_area = (inter.right - inter.left) * (inter.bottom - inter.top);
            }
            // If game window covers 100% of the monitor, treat as fullscreen and don't show overlay
            if (mon_area > 0 && inter_area >= mon_area) {
                show = false;
            }
        }
        if (show) {
            rect_to_cover = mi.rcMonitor;
        }
    } else {
        show = false;
    }

    // Publish request for the message pump thread; it will create/destroy/position the window on its thread.
    {
        utils::SRWLockExclusive lock(position_request_lock_);
        position_request_show_ = show;
        position_request_rect_ = rect_to_cover;
        position_request_hole_ = hole;
        position_request_owner_ = game_hwnd;
    }
}

void AdhdMultiMonitorManager::GetBackgroundWindowDebugInfo(HWND* out_hwnd, RECT* out_rect, bool* out_is_visible) const {
    HWND h = background_hwnd_.load();
    if (out_hwnd) *out_hwnd = h;
    if (!h) {
        if (out_rect) *out_rect = {0, 0, 0, 0};
        if (out_is_visible) *out_is_visible = false;
        return;
    }
    if (out_rect) {
        if (!GetWindowRect(h, out_rect)) *out_rect = {0, 0, 0, 0};
    }
    if (out_is_visible) *out_is_visible = (IsWindowVisible(h) != FALSE);
}

void AdhdMultiMonitorManager::EnumerateMonitors() {
    monitor_rects_.clear();

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMonitor, HDC hdc, LPRECT lprcMonitor, LPARAM lParam) -> BOOL {
            auto* manager = reinterpret_cast<AdhdMultiMonitorManager*>(lParam);
            manager->monitor_rects_.push_back(*lprcMonitor);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(this));
}

LRESULT CALLBACK AdhdMultiMonitorManager::BackgroundWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        } break;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // Fill with black
            RECT rect;
            GetClientRect(hwnd, &rect);
            FillRect(hdc, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));

            EndPaint(hwnd, &ps);
        }
            return 0;

        case WM_ERASEBKGND: return 1;  // We handle background in WM_PAINT

        default: break;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

}  // namespace adhd_multi_monitor
