#include "api_hooks.hpp"
#include <MinHook.h>
#include <intrin.h>
#include <cwchar>
#include "../../process_exit_hooks.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/timing.hpp"
#include "../system/display_settings_hooks.hpp"
#include "../system/kernel_exit_hooks.hpp"
#include "../../globals.hpp"
#include "../../modules/module_registry.hpp"
#include "../hook_suppression_manager.hpp"
#include "../loadlibrary_hooks.hpp"
#include "../nvidia/pclstats_etw_hooks.hpp"
#include "../opengl/opengl_hooks.hpp"
#include "window_proc_hooks.hpp"
#include "windows_message_hooks.hpp"

namespace display_commanderhooks {

// Original function pointers
GetFocus_pfn GetFocus_Original = nullptr;
GetForegroundWindow_pfn GetForegroundWindow_Original = nullptr;
GetActiveWindow_pfn GetActiveWindow_Original = nullptr;
GetGUIThreadInfo_pfn GetGUIThreadInfo_Original = nullptr;
IsIconic_pfn IsIconic_Original = nullptr;
IsWindowVisible_pfn IsWindowVisible_Original = nullptr;
GetWindowPlacement_pfn GetWindowPlacement_Original = nullptr;
SetThreadExecutionState_pfn SetThreadExecutionState_Original = nullptr;
SetWindowLongPtrW_pfn SetWindowLongPtrW_Original = nullptr;
SetWindowLongA_pfn SetWindowLongA_Original = nullptr;
SetWindowLongW_pfn SetWindowLongW_Original = nullptr;
SetWindowLongPtrA_pfn SetWindowLongPtrA_Original = nullptr;
SetWindowPos_pfn SetWindowPos_Original = nullptr;
MoveWindow_pfn MoveWindow_Original = nullptr;
AdjustWindowRect_pfn AdjustWindowRect_Original = nullptr;
AdjustWindowRectEx_pfn AdjustWindowRectEx_Original = nullptr;
GetClientRect_pfn GetClientRect_Original = nullptr;
CreateWindowExW_pfn CreateWindowExW_Original = nullptr;
SetCursor_pfn SetCursor_Original = nullptr;
ShowCursor_pfn ShowCursor_Original = nullptr;
AddVectoredExceptionHandler_pfn AddVectoredExceptionHandler_Original = nullptr;

// Hook state
static std::atomic<bool> g_api_hooks_installed{false};

// Continue Rendering API debug: last return value and override per API (written in detours, read by UI).
namespace {
enum CRDebugIndex {
    CR_GetFocus = 0,
    CR_GetForegroundWindow,
    CR_GetActiveWindow,
    CR_GetGUIThreadInfo,
    CR_IsIconic,
    CR_IsWindowVisible,
};
struct CRDebugEntry {
    std::atomic<uintptr_t> last_value{0};
    std::atomic<uint64_t> last_call_time_ns{0};
    std::atomic<bool> did_override{false};
};
static CRDebugEntry g_cr_debug[CR_DEBUG_API_COUNT];
static const char* const g_cr_names[CR_DEBUG_API_COUNT] = {
    "GetFocus", "GetForegroundWindow", "GetActiveWindow", "GetGUIThreadInfo", "IsIconic", "IsWindowVisible",
};
static void RecordCRDebug(int idx, uintptr_t value, bool did_override) {
    g_cr_debug[idx].last_value.store(value, std::memory_order_relaxed);
    g_cr_debug[idx].last_call_time_ns.store(utils::get_now_ns(), std::memory_order_relaxed);
    g_cr_debug[idx].did_override.store(did_override, std::memory_order_relaxed);
}
}  // namespace

void GetContinueRenderingApiDebugSnapshots(ContinueRenderingApiDebugSnapshot* out) {
    for (int i = 0; i < CR_DEBUG_API_COUNT && out != nullptr; ++i) {
        out[i].api_name = g_cr_names[i];
        out[i].last_value = g_cr_debug[i].last_value.load(std::memory_order_relaxed);
        out[i].last_call_time_ns = g_cr_debug[i].last_call_time_ns.load(std::memory_order_relaxed);
        out[i].did_override = g_cr_debug[i].did_override.load(std::memory_order_relaxed);
        out[i].value_is_bool = (i == CR_IsIconic || i == CR_IsWindowVisible);
    }
}

HWND GetGameWindow() { return g_last_swapchain_hwnd.load(std::memory_order_acquire); }

bool HWNDBelongsToCurrentProcess(HWND hwnd) {
    DWORD dwPid = 0;
    GetWindowThreadProcessId(hwnd, &dwPid);
    return GetCurrentProcessId() == dwPid;
}

// Hooked GetFocus function
HWND WINAPI GetFocus_Detour() {
    CALL_GUARD(utils::get_now_ns());
    auto hwnd = GetFocus_Original ? GetFocus_Original() : GetFocus();

    if (HWNDBelongsToCurrentProcess(hwnd)) {
        RecordCRDebug(CR_GetFocus, reinterpret_cast<uintptr_t>(hwnd), false);
        return hwnd;
    }

    if (IsContinueRenderingEnabled()) {
        HWND game_hwnd = g_last_swapchain_hwnd.load();
        if (game_hwnd != nullptr) {
            RecordCRDebug(CR_GetFocus, reinterpret_cast<uintptr_t>(game_hwnd), true);
            return game_hwnd;
        }
    }

    RecordCRDebug(CR_GetFocus, reinterpret_cast<uintptr_t>(hwnd), false);
    return hwnd;
}

HWND WINAPI GetForegroundWindow_Direct() {
    CALL_GUARD_NO_TS();
    return GetForegroundWindow_Original ? GetForegroundWindow_Original() : GetForegroundWindow();
}

// Hooked GetForegroundWindow function
HWND WINAPI GetForegroundWindow_Detour() {
    CALL_GUARD(utils::get_now_ns());
    auto hwnd = GetForegroundWindow_Direct();

    if (HWNDBelongsToCurrentProcess(hwnd)) {
        RecordCRDebug(CR_GetForegroundWindow, reinterpret_cast<uintptr_t>(hwnd), false);
        return hwnd;
    }

    if (IsContinueRenderingEnabled()) {
        HWND game_hwnd = g_last_swapchain_hwnd.load();
        if (game_hwnd != nullptr) {
            RecordCRDebug(CR_GetForegroundWindow, reinterpret_cast<uintptr_t>(game_hwnd), true);
            return game_hwnd;
        }
    }

    RecordCRDebug(CR_GetForegroundWindow, reinterpret_cast<uintptr_t>(hwnd), false);
    return hwnd;
}

// Hooked GetActiveWindow function
HWND WINAPI GetActiveWindow_Detour() {
    CALL_GUARD(utils::get_now_ns());
    auto hwnd = GetActiveWindow_Original ? GetActiveWindow_Original() : GetActiveWindow();

    if (HWNDBelongsToCurrentProcess(hwnd)) {
        RecordCRDebug(CR_GetActiveWindow, reinterpret_cast<uintptr_t>(hwnd), false);
        return hwnd;
    }

    if (IsContinueRenderingEnabled()) {
        HWND game_hwnd = g_last_swapchain_hwnd.load();
        if (game_hwnd == nullptr) {
            RecordCRDebug(CR_GetActiveWindow, 0, false);
            return nullptr;
        }
        DWORD dwPid = 0;
        DWORD dwTid = GetWindowThreadProcessId(game_hwnd, &dwPid);

        if (GetCurrentThreadId() == dwTid) {
            RecordCRDebug(CR_GetActiveWindow, reinterpret_cast<uintptr_t>(game_hwnd), true);
            return game_hwnd;
        }
        if (GetCurrentProcessId() == dwPid) {
            RecordCRDebug(CR_GetActiveWindow, reinterpret_cast<uintptr_t>(game_hwnd), true);
            return game_hwnd;
        }
        RecordCRDebug(CR_GetActiveWindow, reinterpret_cast<uintptr_t>(game_hwnd), true);
        return game_hwnd;
    }

    RecordCRDebug(CR_GetActiveWindow, reinterpret_cast<uintptr_t>(hwnd), false);
    return hwnd;
}

// Hooked GetGUIThreadInfo function
BOOL WINAPI GetGUIThreadInfo_Detour(DWORD idThread, PGUITHREADINFO pgui) {
    CALL_GUARD(utils::get_now_ns());
    HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (IsContinueRenderingEnabled() && game_hwnd != nullptr && IsWindow(game_hwnd)) {
        // Call original function first
        BOOL result =
            GetGUIThreadInfo_Original ? GetGUIThreadInfo_Original(idThread, pgui) : GetGUIThreadInfo(idThread, pgui);

        if (result && pgui != nullptr) {
            // Modify the thread info to show game window as active (pgui validated to avoid crash on API misuse)
            DWORD dwPid = 0;
            DWORD dwTid = GetWindowThreadProcessId(game_hwnd, &dwPid);

            if (idThread == dwTid || idThread == 0) {
                // Set the game window as active and focused
                pgui->hwndActive = game_hwnd;
                pgui->hwndFocus = game_hwnd;
                pgui->hwndCapture = nullptr;  // Clear capture to prevent issues
                pgui->hwndCaret = game_hwnd;  // Set caret to game window

                // Set appropriate flags (using standard Windows constants)
                pgui->flags = 0x00000001 | 0x00000002;  // GTI_CARETBLINKING | GTI_CARETSHOWN

                RecordCRDebug(CR_GetGUIThreadInfo, reinterpret_cast<uintptr_t>(game_hwnd), true);
                LogInfo(
                    "GetGUIThreadInfo_Detour: Modified thread info to show game window as active - HWND: 0x%p, "
                    "Thread: %lu",
                    game_hwnd, idThread);
            } else {
                RecordCRDebug(CR_GetGUIThreadInfo, reinterpret_cast<uintptr_t>(pgui->hwndActive), false);
            }
        } else {
            RecordCRDebug(CR_GetGUIThreadInfo, 0, false);
        }

        return result;
    }

    BOOL result =
        GetGUIThreadInfo_Original ? GetGUIThreadInfo_Original(idThread, pgui) : GetGUIThreadInfo(idThread, pgui);
    RecordCRDebug(CR_GetGUIThreadInfo, (pgui && result) ? reinterpret_cast<uintptr_t>(pgui->hwndActive) : 0, false);
    return result;
}

// True minimized state, bypassing our IsIconic detour (used when we need real state, e.g. skip ApplyWindowChange).
bool IsIconic_direct(HWND hwnd) {
    CALL_GUARD_NO_TS();
    return (IsIconic_Original ? IsIconic_Original(hwnd) : IsIconic(hwnd)) != FALSE;
}

// True visibility state, bypassing our IsWindowVisible detour (used when code needs real visibility).
bool IsWindowVisible_direct(HWND hwnd) {
    CALL_GUARD_NO_TS();
    return (IsWindowVisible_Original ? IsWindowVisible_Original(hwnd) : IsWindowVisible(hwnd)) != FALSE;
}

// Hooked IsIconic: when Continue Rendering is on, game window must not appear minimized (games treat minimized as
// background).
BOOL WINAPI IsIconic_Detour(HWND hWnd) {
    if (IsContinueRenderingEnabled() && hWnd == g_last_swapchain_hwnd.load()) {
        RecordCRDebug(CR_IsIconic, 0, true);  // we return FALSE (0)
        return FALSE;                         // Spoof "not minimized"
    }
    BOOL ret = IsIconic_Original ? IsIconic_Original(hWnd) : IsIconic(hWnd);
    RecordCRDebug(CR_IsIconic, ret ? 1u : 0u, false);
    return ret;
}

// Hooked IsWindowVisible: when Continue Rendering is on, game window must appear visible (some games check this for
// foreground).
BOOL WINAPI IsWindowVisible_Detour(HWND hWnd) {
    if (IsContinueRenderingEnabled() && hWnd == g_last_swapchain_hwnd.load()) {
        RecordCRDebug(CR_IsWindowVisible, 1, true);  // we return TRUE (1)
        return TRUE;                                 // Spoof "visible"
    }
    BOOL ret = IsWindowVisible_direct(hWnd);
    RecordCRDebug(CR_IsWindowVisible, ret ? 1u : 0u, false);
    return ret;
}

// Hooked GetWindowPlacement: when Continue Rendering is on, game window must not report SW_SHOWMINIMIZED (games treat
// minimized as background).
BOOL WINAPI GetWindowPlacement_Detour(HWND hWnd, WINDOWPLACEMENT* lpwndpl) {
    CALL_GUARD_NO_TS();
    BOOL result =
        GetWindowPlacement_Original ? GetWindowPlacement_Original(hWnd, lpwndpl) : GetWindowPlacement(hWnd, lpwndpl);
    if (result && lpwndpl != nullptr && IsContinueRenderingEnabled()
        && hWnd == g_last_swapchain_hwnd.load()) {
        if (lpwndpl->showCmd == SW_SHOWMINIMIZED) {
            lpwndpl->showCmd = SW_SHOWNORMAL;  // Spoof "not minimized"
        }
    }
    return result;
}

// Hooked SetThreadExecutionState function
EXECUTION_STATE WINAPI SetThreadExecutionState_Detour(EXECUTION_STATE esFlags) {
    CALL_GUARD(utils::get_now_ns());
    // Check prevent display sleep & screensaver mode setting
    ScreensaverMode screensaver_mode =
        static_cast<ScreensaverMode>(settings::g_mainTabSettings.screensaver_mode.GetValue());

    // If mode is DisableWhenFocused or Disable, ignore all calls
    if (screensaver_mode == ScreensaverMode::kInForeground || screensaver_mode == ScreensaverMode::kAlways) {
        return 0x0;  // Block game's attempt to control execution state
    }

    // Call original function for kDefault mode
    return SetThreadExecutionState_Original ? SetThreadExecutionState_Original(esFlags)
                                            : SetThreadExecutionState(esFlags);
}

// Window modes in which ApplyWindowChange sets the window size (same condition as in check_is_background).
static bool DisplayCommanderSizesWindow() {
    const int mode = settings::g_mainTabSettings.window_mode.GetValue();
    return (mode == static_cast<int>(WindowMode::kFullscreen) || mode == static_cast<int>(WindowMode::kAspectRatio))
           && !settings::g_advancedTabSettings.suppress_window_changes.GetValue();
}

// AdjustWindowRect(Ex) from the game window's thread: report borders for the style the SetWindowLong* hooks enforce,
// not the game's own. Otherwise a game that sizes its viewport as window size minus AdjustWindowRect borders loses the
// stripped caption from its viewport (Styx / UE3 started windowed: 3768x2120 in a 3840x2160 borderless window).
static void ModifyAdjustWindowRectStyle(DWORD& style, DWORD& ex_style) {
    if ((style & WS_CHILD) != 0
        || settings::g_mainTabSettings.window_mode.GetValue() == static_cast<int>(WindowMode::kNoChanges)) {
        return;
    }
    HWND const hwnd = g_last_swapchain_hwnd.load();
    if (hwnd == nullptr || GetWindowThreadProcessId(hwnd, nullptr) != GetCurrentThreadId()) return;
    ModifyWindowStyle(GWL_STYLE, style, false);
    ModifyWindowStyle(GWL_EXSTYLE, ex_style, false);
}

BOOL WINAPI AdjustWindowRect_Detour(LPRECT lpRect, DWORD dwStyle, BOOL bMenu) {
    CALL_GUARD(utils::get_now_ns());
    DWORD ex_style = 0;
    ModifyAdjustWindowRectStyle(dwStyle, ex_style);
    return AdjustWindowRect_Original ? AdjustWindowRect_Original(lpRect, dwStyle, bMenu)
                                     : AdjustWindowRect(lpRect, dwStyle, bMenu);
}

BOOL WINAPI AdjustWindowRectEx_Detour(LPRECT lpRect, DWORD dwStyle, BOOL bMenu, DWORD dwExStyle) {
    CALL_GUARD(utils::get_now_ns());
    ModifyAdjustWindowRectStyle(dwStyle, dwExStyle);
    return AdjustWindowRectEx_Original ? AdjustWindowRectEx_Original(lpRect, dwStyle, bMenu, dwExStyle)
                                       : AdjustWindowRectEx(lpRect, dwStyle, bMenu, dwExStyle);
}

// ReShade draws its overlay and effects on D3D9 only when the presented rectangle equals the window's client area
// (Direct3DSwapChain9::is_presenting_entire_surface). A game that renders its whole picture at another size into the
// window Display Commander enlarged (UE3: at most the desktop work area) lost the overlay. The add-on present event runs
// right before that check, on the same thread: report the presented rectangle to that one call.
static thread_local HWND t_reshade_client_hwnd = nullptr;
static thread_local RECT t_reshade_client_rect{};

void ReportClientRectToReShadeOnce(HWND hwnd, const RECT& rect) {
    t_reshade_client_hwnd = hwnd;
    t_reshade_client_rect = rect;
}

BOOL WINAPI GetClientRect_Detour(HWND hWnd, LPRECT lpRect) {
    if (t_reshade_client_hwnd != nullptr && hWnd == t_reshade_client_hwnd && lpRect != nullptr) {
        HMODULE caller = nullptr;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                static_cast<LPCWSTR>(_ReturnAddress()), &caller)
                != FALSE
            && caller == g_reshade_module.load()) {
            t_reshade_client_hwnd = nullptr;
            *lpRect = t_reshade_client_rect;
            return TRUE;
        }
    }
    return GetClientRect_Original ? GetClientRect_Original(hWnd, lpRect) : GetClientRect(hWnd, lpRect);
}

// Hooked SetWindowLongPtrW function
LONG_PTR WINAPI SetWindowLongPtrW_Detour(HWND hWnd, int nIndex, LONG_PTR dwNewLong) {
    CALL_GUARD(utils::get_now_ns());
    // Only process if prevent_always_on_top is enabled
    if (settings::g_mainTabSettings.window_mode.GetValue() != static_cast<int>(WindowMode::kNoChanges)
        && hWnd == g_last_swapchain_hwnd.load()) {
        ModifyWindowStyle(nIndex, dwNewLong, settings::g_advancedTabSettings.prevent_always_on_top.GetValue());
    }

    return SetWindowLongPtrW_Original ? SetWindowLongPtrW_Original(hWnd, nIndex, dwNewLong)
                                      : SetWindowLongPtrW(hWnd, nIndex, dwNewLong);
}

// Hooked SetWindowLongA function
LONG WINAPI SetWindowLongA_Detour(HWND hWnd, int nIndex, LONG dwNewLong) {
    CALL_GUARD(utils::get_now_ns());

    if (settings::g_mainTabSettings.window_mode.GetValue() != static_cast<int>(WindowMode::kNoChanges)
        && hWnd == g_last_swapchain_hwnd.load()) {
        ModifyWindowStyle(nIndex, dwNewLong, settings::g_advancedTabSettings.prevent_always_on_top.GetValue());
    }

    return SetWindowLongA_Original ? SetWindowLongA_Original(hWnd, nIndex, dwNewLong)
                                   : SetWindowLongA(hWnd, nIndex, dwNewLong);
}

// Hooked SetWindowLongW function
LONG WINAPI SetWindowLongW_Detour(HWND hWnd, int nIndex, LONG dwNewLong) {
    CALL_GUARD(utils::get_now_ns());
    if (settings::g_mainTabSettings.window_mode.GetValue() != static_cast<int>(WindowMode::kNoChanges)
        && hWnd == g_last_swapchain_hwnd.load()) {
        ModifyWindowStyle(nIndex, dwNewLong, settings::g_advancedTabSettings.prevent_always_on_top.GetValue());
    }

    return SetWindowLongW_Original ? SetWindowLongW_Original(hWnd, nIndex, dwNewLong)
                                   : SetWindowLongW(hWnd, nIndex, dwNewLong);
}

// Hooked SetWindowLongPtrA function
LONG_PTR WINAPI SetWindowLongPtrA_Detour(HWND hWnd, int nIndex, LONG_PTR dwNewLong) {
    CALL_GUARD(utils::get_now_ns());

    if (settings::g_mainTabSettings.window_mode.GetValue() != static_cast<int>(WindowMode::kNoChanges)
        && hWnd == g_last_swapchain_hwnd.load()) {
        ModifyWindowStyle(nIndex, dwNewLong, settings::g_advancedTabSettings.prevent_always_on_top.GetValue());
    }

    return SetWindowLongPtrA_Original ? SetWindowLongPtrA_Original(hWnd, nIndex, dwNewLong)
                                      : SetWindowLongPtrA(hWnd, nIndex, dwNewLong);
}

// The window is where ApplyWindowChange put it: a move or resize by the game would only be undone again (flicker).
// ApplyWindowChange's own calls get through, it only calls when the window is not at the target.
static bool IsWindowAtDisplayCommanderTarget(HWND hWnd) {
    if (hWnd != g_last_swapchain_hwnd.load() || !DisplayCommanderSizesWindow()) return false;
    const auto state = g_window_state.load();
    RECT rect{};
    return state != nullptr && GetWindowRect(hWnd, &rect) != FALSE && rect.left == state->target_x
           && rect.top == state->target_y && rect.right - rect.left == state->target_w
           && rect.bottom - rect.top == state->target_h;
}

// Hooked SetWindowPos function
BOOL WINAPI SetWindowPos_Detour(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    CALL_GUARD(utils::get_now_ns());
    // Only process if prevent_always_on_top is enabled
    if (settings::g_mainTabSettings.window_mode.GetValue() != static_cast<int>(WindowMode::kNoChanges)
        && hWnd == g_last_swapchain_hwnd.load() && settings::g_advancedTabSettings.prevent_always_on_top.GetValue()
        && hWndInsertAfter != HWND_NOTOPMOST) {
        hWndInsertAfter = HWND_NOTOPMOST;
    }

    if (IsWindowAtDisplayCommanderTarget(hWnd)) uFlags |= SWP_NOMOVE | SWP_NOSIZE;

    return SetWindowPos_Original ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags)
                                 : SetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

BOOL WINAPI MoveWindow_Detour(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint) {
    CALL_GUARD(utils::get_now_ns());
    if (IsWindowAtDisplayCommanderTarget(hWnd)) return TRUE;
    return MoveWindow_Original ? MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint)
                               : MoveWindow(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

BOOL WINAPI SetWindowPos_Direct(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    CALL_GUARD_NO_TS();
    return SetWindowPos_Original ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags)
                                 : SetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

HWND WINAPI CreateWindowW_Direct(LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth,
                                 int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam) {
    CALL_GUARD_NO_TS();
    return CreateWindowExW_Original ? CreateWindowExW_Original(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth,
                                                               nHeight, hWndParent, hMenu, hInstance, lpParam)
                                    : CreateWindowExW(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
                                                      hWndParent, hMenu, hInstance, lpParam);
}

HWND WINAPI CreateWindowExW_Detour(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X,
                                   int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance,
                                   LPVOID lpParam) {
    return CreateWindowExW_Original ? CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y,
                                                               nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam)
                                    : CreateWindowExW(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth,
                                                      nHeight, hWndParent, hMenu, hInstance, lpParam);
}

HCURSOR WINAPI SetCursor_Direct(HCURSOR hCursor) {
    CALL_GUARD_NO_TS();
    // Call original function
    return SetCursor_Original ? SetCursor_Original(hCursor) : SetCursor(hCursor);
}

// Hooked SetCursor function
HCURSOR WINAPI SetCursor_Detour(HCURSOR hCursor) {
    CALL_GUARD(utils::get_now_ns());
    return SetCursor_Direct(hCursor);
}

int WINAPI ShowCursor_Direct(BOOL bShow) {
    CALL_GUARD_NO_TS();
    // Call original function
    return ShowCursor_Original ? ShowCursor_Original(bShow) : ShowCursor(bShow);
}

// Hooked ShowCursor function
int WINAPI ShowCursor_Detour(BOOL bShow) {
    CALL_GUARD(utils::get_now_ns());

    if (ShouldBlockMouseInput()) {
        bShow = FALSE;
    }

    // Call original function
    int result = ShowCursor_Direct(bShow);
    // Store the cursor count atomically

    LogDebug("ShowCursor_Detour: bShow=%d, result=%d", bShow, result);

    return result;
}

static std::atomic<bool> installed_dc_addvectoredexceptionhandler_hook{false};

// Hooked AddVectoredExceptionHandler function
PVOID WINAPI AddVectoredExceptionHandler_Detour(ULONG First, PVECTORED_EXCEPTION_HANDLER Handler) {
    CALL_GUARD(utils::get_now_ns());
    // Log the call for debugging
    LogDebug("AddVectoredExceptionHandler_Detour: First=%lu, Handler=0x%p", First, Handler);
    if (installed_dc_addvectoredexceptionhandler_hook) {
        // return error
        //    return nullptr;
    }

    // replace with our own handler

    // Call original function
    auto result = AddVectoredExceptionHandler_Original ? AddVectoredExceptionHandler_Original(First, Handler)
                                                       : AddVectoredExceptionHandler(First, Handler);

    // Note: if this causes issues with anti-check disable
    // For example add detection, and then don't call.
    AddVectoredExceptionHandler_Original
        ? AddVectoredExceptionHandler_Original(First, &process_exit_hooks::VectoredExceptionHandler)
        : AddVectoredExceptionHandler(First, &process_exit_hooks::VectoredExceptionHandler);

    return result;
}

PVOID AddVectoredExceptionHandler_Direct(ULONG First, PVECTORED_EXCEPTION_HANDLER Handler) {
    CALL_GUARD_NO_TS();
    installed_dc_addvectoredexceptionhandler_hook.store(true, std::memory_order_release);

    return AddVectoredExceptionHandler_Original ? AddVectoredExceptionHandler_Original(First, Handler)
                                                : AddVectoredExceptionHandler(First, Handler);
}

HRESULT CreateDXGIFactory1_Direct(REFIID riid, void** ppFactory) {
    CALL_GUARD_NO_TS();
    if (ppFactory == nullptr) {
        return E_POINTER;
    }
    HMODULE dxgi_module = GetModuleHandleW(L"dxgi.dll");
    if (dxgi_module == nullptr) {
        WCHAR path[MAX_PATH];
        if (GetSystemDirectoryW(path, MAX_PATH) == 0) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        size_t len = std::wcslen(path);
        if (len + 11 >= MAX_PATH) {
            return E_FAIL;
        }
        wcscat_s(path, MAX_PATH, L"\\dxgi.dll");
        dxgi_module = LoadLibraryW(path);
    }
    if (dxgi_module == nullptr) {
        return E_FAIL;
    }
    using PFN_CreateDXGIFactory1 = HRESULT(WINAPI*)(REFIID, void**);
    auto pfn = reinterpret_cast<PFN_CreateDXGIFactory1>(GetProcAddress(dxgi_module, "CreateDXGIFactory1"));
    if (pfn == nullptr) {
        return E_FAIL;
    }
    return pfn(riid, ppFactory);
}

bool InstallWindowsApiHooks() {
    // Check if Windows API hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::WINDOW_API)) {
        LogInfo("Windows API hooks installation suppressed by user setting");
        return false;
    }

    // MH initialize
    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::WINDOW_API);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("Failed to initialize MinHook for Windows API hooks - Status: %d", init_status);
        return false;
    }

    if (init_status == MH_ERROR_ALREADY_INITIALIZED) {
        LogInfo("MinHook already initialized, proceeding with Windows API hooks");
    } else {
        LogInfo("MinHook initialized successfully for Windows API hooks");
    }

    LogInfo("Installing Windows API hooks...");

    // Hook GetFocus
    if (!CreateAndEnableHook(GetFocus, GetFocus_Detour, reinterpret_cast<LPVOID*>(&GetFocus_Original), "GetFocus")) {
        LogError("Failed to create and enable GetFocus hook");
    }

    // Hook GetForegroundWindow
    if (!CreateAndEnableHook(GetForegroundWindow, GetForegroundWindow_Detour,
                             reinterpret_cast<LPVOID*>(&GetForegroundWindow_Original), "GetForegroundWindow")) {
        LogError("Failed to create and enable GetForegroundWindow hook");
    }

    // Hook GetActiveWindow
    if (!CreateAndEnableHook(GetActiveWindow, GetActiveWindow_Detour,
                             reinterpret_cast<LPVOID*>(&GetActiveWindow_Original), "GetActiveWindow")) {
        LogError("Failed to create and enable GetActiveWindow hook");
    }

    // Hook GetGUIThreadInfo
    if (!CreateAndEnableHook(GetGUIThreadInfo, GetGUIThreadInfo_Detour,
                             reinterpret_cast<LPVOID*>(&GetGUIThreadInfo_Original), "GetGUIThreadInfo")) {
        LogError("Failed to create and enable GetGUIThreadInfo hook");
    }

    // Hook IsIconic / IsWindowVisible so the game does not see "minimized" or "not visible" when Continue Rendering is
    // on
    if (!CreateAndEnableHook(IsIconic, IsIconic_Detour, reinterpret_cast<LPVOID*>(&IsIconic_Original), "IsIconic")) {
        LogError("Failed to create and enable IsIconic hook");
    }
    if (!CreateAndEnableHook(IsWindowVisible, IsWindowVisible_Detour,
                             reinterpret_cast<LPVOID*>(&IsWindowVisible_Original), "IsWindowVisible")) {
        LogError("Failed to create and enable IsWindowVisible hook");
    }
    if (!CreateAndEnableHook(GetWindowPlacement, GetWindowPlacement_Detour,
                             reinterpret_cast<LPVOID*>(&GetWindowPlacement_Original), "GetWindowPlacement")) {
        LogError("Failed to create and enable GetWindowPlacement hook");
    }

    // Hook SetThreadExecutionState
    if (!CreateAndEnableHook(SetThreadExecutionState, SetThreadExecutionState_Detour,
                             reinterpret_cast<LPVOID*>(&SetThreadExecutionState_Original), "SetThreadExecutionState")) {
        LogError("Failed to create and enable SetThreadExecutionState hook");
    }

    // Hook SetWindowLongPtrW
    if (!CreateAndEnableHook(SetWindowLongPtrW, SetWindowLongPtrW_Detour,
                             reinterpret_cast<LPVOID*>(&SetWindowLongPtrW_Original), "SetWindowLongPtrW")) {
        LogError("Failed to create and enable SetWindowLongPtrW hook");
    }

    // Hook SetWindowLongA
    if (!CreateAndEnableHook(SetWindowLongA, SetWindowLongA_Detour, reinterpret_cast<LPVOID*>(&SetWindowLongA_Original),
                             "SetWindowLongA")) {
        LogError("Failed to create and enable SetWindowLongA hook");
    }

#ifdef _WIN64  // 32-bit: SetWindowLongPtrW/A are macros for SetWindowLongW/A, already hooked above
    // Hook SetWindowLongW
    if (!CreateAndEnableHook(SetWindowLongW, SetWindowLongW_Detour, reinterpret_cast<LPVOID*>(&SetWindowLongW_Original),
                             "SetWindowLongW")) {
        LogError("Failed to create and enable SetWindowLongW hook");
    }

    // Hook SetWindowLongPtrA
    if (!CreateAndEnableHook(SetWindowLongPtrA, SetWindowLongPtrA_Detour,
                             reinterpret_cast<LPVOID*>(&SetWindowLongPtrA_Original), "SetWindowLongPtrA")) {
        LogError("Failed to create and enable SetWindowLongPtrA hook");
    }
#endif

    if (!CreateAndEnableHook(AdjustWindowRect, AdjustWindowRect_Detour,
                             reinterpret_cast<LPVOID*>(&AdjustWindowRect_Original), "AdjustWindowRect")) {
        LogError("Failed to create and enable AdjustWindowRect hook");
    }
    if (!CreateAndEnableHook(AdjustWindowRectEx, AdjustWindowRectEx_Detour,
                             reinterpret_cast<LPVOID*>(&AdjustWindowRectEx_Original), "AdjustWindowRectEx")) {
        LogError("Failed to create and enable AdjustWindowRectEx hook");
    }

    if (!CreateAndEnableHook(GetClientRect, GetClientRect_Detour, reinterpret_cast<LPVOID*>(&GetClientRect_Original),
                             "GetClientRect")) {
        LogError("Failed to create and enable GetClientRect hook");
    }

    // Hook SetWindowPos
    if (!CreateAndEnableHook(SetWindowPos, SetWindowPos_Detour, reinterpret_cast<LPVOID*>(&SetWindowPos_Original),
                             "SetWindowPos")) {
        LogError("Failed to create and enable SetWindowPos hook");
    }
    if (!CreateAndEnableHook(MoveWindow, MoveWindow_Detour, reinterpret_cast<LPVOID*>(&MoveWindow_Original),
                             "MoveWindow")) {
        LogError("Failed to create and enable MoveWindow hook");
    }

    // Hook CreateWindowExW (CreateWindowW is a macro that calls CreateWindowExW(0, ...)); bypass via
    // CreateWindowW_Direct
    if (!CreateAndEnableHook(CreateWindowExW, CreateWindowExW_Detour,
                             reinterpret_cast<LPVOID*>(&CreateWindowExW_Original), "CreateWindowExW")) {
        LogError("Failed to create and enable CreateWindowExW hook");
    }

    // Hook AddVectoredExceptionHandler
    if (!CreateAndEnableHook(AddVectoredExceptionHandler, AddVectoredExceptionHandler_Detour,
                             reinterpret_cast<LPVOID*>(&AddVectoredExceptionHandler_Original),
                             "AddVectoredExceptionHandler")) {
        LogError("Failed to create and enable AddVectoredExceptionHandler hook");
    }

    LogInfo("Windows API hooks installed successfully");

    // Mark Windows API hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::WINDOW_API);

    return true;
}

bool InstallApiHooks() {
    CALL_GUARD(utils::get_now_ns());
    AppendDisplayCommanderBootLog("[InstallApiHooks] enter");
    if (g_api_hooks_installed.load()) {
        AppendDisplayCommanderBootLog("[InstallApiHooks] skip (already installed)");
        return true;
    }
    // Initialize MinHook (only if not already initialized)
    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::API);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("Failed to initialize MinHook for API hooks - Status: %d", init_status);
        AppendDisplayCommanderBootLog("[InstallApiHooks] return false (MinHook init failed)");
        return false;
    }
    AppendDisplayCommanderBootLog("[InstallApiHooks] after SafeInitializeMinHook");

    if (init_status == MH_ERROR_ALREADY_INITIALIZED) {
        LogInfo("MinHook already initialized, proceeding with API hooks");
    } else {
        LogInfo("MinHook initialized successfully for API hooks");
    }
    AppendDisplayCommanderBootLog("[InstallApiHooks] after LogInfo");
    if (!InstallProcessExitHooks()) {
        LogWarn("InstallProcessExitHooks failed; ExitProcess/TerminateProcess exit handler detours unavailable");
    }
    AppendDisplayCommanderBootLog("[InstallApiHooks] after InstallProcessExitHooks");
    // Install Windows API hooks
    InstallWindowsApiHooks();
    AppendDisplayCommanderBootLog("[InstallApiHooks] after InstallWindowsApiHooks");
    // todo: move to loadlibrary hooks
    // Install Windows message hooks

    // ### SAME LIBRARY ###
    InstallWindowsMessageHooks();
    AppendDisplayCommanderBootLog("[InstallApiHooks] after InstallWindowsMessageHooks");
    process_exit_hooks::Initialize();

    AppendDisplayCommanderBootLog("[InstallApiHooks] after process_exit_hooks::Initialize");
    // Install LoadLibrary hooks
    InstallLoadLibraryHooks();
    AppendDisplayCommanderBootLog("[InstallApiHooks] after InstallLoadLibraryHooks");
    // DirectInput and OpenGL hooks are installed via OnModuleLoaded when dinput8.dll, dinput.dll, or opengl32.dll is
    // loaded

    // Install display settings hooks
    InstallDisplaySettingsHooks();

    AppendDisplayCommanderBootLog("[InstallApiHooks] after InstallDisplaySettingsHooks");
    // PCLStats ETW hooks are installed via OnModuleLoaded when advapi32.dll is loaded

    g_api_hooks_installed.store(true);
    LogInfo("API hooks installed successfully");

    // Debug: Show current continue rendering state
    bool current_state = settings::g_advancedTabSettings.continue_rendering.GetValue();
    LogInfo("API hooks installed - continue_rendering state: %s", current_state ? "enabled" : "disabled");

    AppendDisplayCommanderBootLog("[InstallApiHooks] complete");
    return true;
}

void UninstallApiHooks() {
    if (!g_api_hooks_installed.load()) {
        LogInfo("API hooks not installed");
        return;
    }

    // Module-owned detours (e.g. Windows.Gaming.Input) before global MinHook teardown
    ::modules::NotifyModulesUninstallApiHooks();

    // Uninstall LoadLibrary hooks
    UninstallLoadLibraryHooks();

    // Uninstall OpenGL hooks
    UninstallOpenGLHooks();

    // Uninstall Windows message hooks
    UninstallWindowsMessageHooks();

    // Uninstall process exit hooks
    process_exit_hooks::Shutdown();

    // NVAPI hooks are uninstalled via LoadLibrary hooks cleanup

    UninstallPCLStatsEtwHooks();

    UninstallProcessExitHooks();

    // Disable all hooks
    MH_DisableHook(MH_ALL_HOOKS);

    // Remove hooks
    MH_RemoveHook(GetFocus);
    MH_RemoveHook(GetForegroundWindow);
    MH_RemoveHook(GetActiveWindow);
    MH_RemoveHook(GetGUIThreadInfo);
    MH_RemoveHook(IsIconic);
    MH_RemoveHook(IsWindowVisible);
    MH_RemoveHook(GetWindowPlacement);
    MH_RemoveHook(SetThreadExecutionState);
    MH_RemoveHook(SetWindowLongPtrW);
    MH_RemoveHook(SetWindowLongA);
    MH_RemoveHook(SetWindowLongW);
    MH_RemoveHook(SetWindowLongPtrA);
    MH_RemoveHook(SetWindowPos);
    MH_RemoveHook(GetClientRect);
    MH_RemoveHook(CreateWindowExW);
    MH_RemoveHook(SetCursor);
    MH_RemoveHook(ShowCursor);
    MH_RemoveHook(AddVectoredExceptionHandler);

    // Clean up
    GetFocus_Original = nullptr;
    GetForegroundWindow_Original = nullptr;
    GetActiveWindow_Original = nullptr;
    GetGUIThreadInfo_Original = nullptr;
    IsIconic_Original = nullptr;
    IsWindowVisible_Original = nullptr;
    GetWindowPlacement_Original = nullptr;
    SetThreadExecutionState_Original = nullptr;
    SetWindowLongPtrW_Original = nullptr;
    SetWindowLongA_Original = nullptr;
    SetWindowLongW_Original = nullptr;
    SetWindowLongPtrA_Original = nullptr;
    SetWindowPos_Original = nullptr;
    MoveWindow_Original = nullptr;
    AdjustWindowRect_Original = nullptr;
    AdjustWindowRectEx_Original = nullptr;
    GetClientRect_Original = nullptr;
    CreateWindowExW_Original = nullptr;
    SetCursor_Original = nullptr;
    ShowCursor_Original = nullptr;
    AddVectoredExceptionHandler_Original = nullptr;

    g_api_hooks_installed.store(false);
    LogInfo("API hooks uninstalled successfully");
}
// Game window (atomic): same as SK's game_window.hWnd. Set when we install the WNDPROC hook and when
// we get the swapchain output window. GetGameWindow() returns this. Single source of truth for the
// hooked/game window.
void SetGameWindow(HWND hwnd) { g_last_swapchain_hwnd.store(hwnd, std::memory_order_release); }

}  // namespace display_commanderhooks
