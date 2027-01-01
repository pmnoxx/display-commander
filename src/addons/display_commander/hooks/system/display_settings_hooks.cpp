// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_settings_hooks.hpp"
#include "../../display/display_mode/display_controls_display_mode.hpp"
#include "../../globals.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../utils.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/logging.hpp"
#include "../hook_suppression_manager.hpp"
#include "../windows_hooks/api_hooks.hpp"  // GetGameWindow
#include "../windows_hooks/windows_message_hooks.hpp"
#include "../windows_hooks/window_proc_hooks.hpp"  // WindowHasBorder

// Libraries <standard C++>
#include <atomic>
#include <string>

#include <MinHook.h>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

// Libraries <Windows>
#include <wingdi.h>

// Original function pointers
ChangeDisplaySettingsA_pfn ChangeDisplaySettingsA_Original = nullptr;
ChangeDisplaySettingsW_pfn ChangeDisplaySettingsW_Original = nullptr;
ChangeDisplaySettingsExA_pfn ChangeDisplaySettingsExA_Original = nullptr;
ChangeDisplaySettingsExW_pfn ChangeDisplaySettingsExW_Original = nullptr;

// Window management original function pointers
// SetWindowPos_Original moved to api_hooks.cpp to avoid duplicate declaration
ShowWindow_pfn ShowWindow_Original = nullptr;

// Hook installation state
static std::atomic<bool> g_display_settings_hooks_installed{false};

// The user picked a resolution / refresh for this display (spec: display_mode.md, Game mode changes): the game's own
// mode change there is replaced by the picked mode. CDS_TEST passes through. False: call the original.
static bool TryDisplayModeOverride(const char* api, LPCWSTR device, DWORD flags, LONG& out_rc) {
    if ((flags & CDS_TEST) != 0) {
        return false;
    }
    DEVMODEW mode{};
    bool already_current = false;
    if (!modules::display_controls::GetGameModeOverride(device, mode, already_current)) {
        return false;
    }
    out_rc = already_current ? DISP_CHANGE_SUCCESSFUL : ChangeDisplaySettingsExW_Direct(device, &mode, nullptr, 0, nullptr);
    LogInfo("%s replaced by picked mode %lux%lu @ %lu Hz (%s, rc=%ld)", api, mode.dmPelsWidth, mode.dmPelsHeight,
            mode.dmDisplayFrequency, already_current ? "already current" : "applied", out_rc);
    return true;
}

static std::wstring DeviceNameFromA(LPCSTR device) {
    if (device == nullptr || device[0] == '\0') {
        return {};
    }
    wchar_t wide[64] = {};
    MultiByteToWideChar(CP_ACP, 0, device, -1, wide, 63);  // without the end when the name is too long
    return wide;
}

// Hook detour functions
LONG WINAPI ChangeDisplaySettingsA_Detour(DEVMODEA* lpDevMode, DWORD dwFlags) {
    CALL_GUARD(utils::get_now_ns());

    // Check if fullscreen prevention is enabled (window mode != No changes)
    if (ShouldPreventExclusiveFullscreen()) {
        LogInfo("ChangeDisplaySettingsA blocked - fullscreen prevention enabled");
        return DISP_CHANGE_SUCCESSFUL;  // Return success without changing display mode
    }
    if (LONG rc = 0; TryDisplayModeOverride("ChangeDisplaySettingsA", nullptr, dwFlags, rc)) {
        return rc;
    }

    return ChangeDisplaySettingsA_Original(lpDevMode, dwFlags);
}

LONG WINAPI ChangeDisplaySettingsW_Detour(DEVMODEW* lpDevMode, DWORD dwFlags) {
    CALL_GUARD(utils::get_now_ns());

    // Check if fullscreen prevention is enabled (window mode != No changes)
    if (ShouldPreventExclusiveFullscreen()) {
        LogInfo("ChangeDisplaySettingsW blocked - fullscreen prevention enabled");
        return DISP_CHANGE_SUCCESSFUL;  // Return success without changing display mode
    }
    if (LONG rc = 0; TryDisplayModeOverride("ChangeDisplaySettingsW", nullptr, dwFlags, rc)) {
        return rc;
    }

    return ChangeDisplaySettingsW_Original(lpDevMode, dwFlags);
}

LONG WINAPI ChangeDisplaySettingsExA_Detour(LPCSTR lpszDeviceName, DEVMODEA* lpDevMode, HWND hWnd, DWORD dwFlags,
                                            LPVOID lParam) {
    CALL_GUARD(utils::get_now_ns());

    // Check if fullscreen prevention is enabled (window mode != No changes)
    if (ShouldPreventExclusiveFullscreen()) {
        LogInfo("ChangeDisplaySettingsExA blocked - fullscreen prevention enabled");
        return DISP_CHANGE_SUCCESSFUL;  // Return success without changing display mode
    }
    const std::wstring device = DeviceNameFromA(lpszDeviceName);
    if (LONG rc = 0; TryDisplayModeOverride("ChangeDisplaySettingsExA", device.empty() ? nullptr : device.c_str(),
                                            dwFlags, rc)) {
        return rc;
    }

    return ChangeDisplaySettingsExA_Original(lpszDeviceName, lpDevMode, hWnd, dwFlags, lParam);
}

LONG WINAPI ChangeDisplaySettingsExW_Detour(LPCWSTR lpszDeviceName, DEVMODEW* lpDevMode, HWND hWnd, DWORD dwFlags,
                                            LPVOID lParam) {
    CALL_GUARD(utils::get_now_ns());

    // Check if fullscreen prevention is enabled (window mode != No changes)
    if (ShouldPreventExclusiveFullscreen()) {
        LogInfo("ChangeDisplaySettingsExW blocked - fullscreen prevention enabled");
        return DISP_CHANGE_SUCCESSFUL;  // Return success without changing display mode
    }
    if (LONG rc = 0; TryDisplayModeOverride("ChangeDisplaySettingsExW", lpszDeviceName, dwFlags, rc)) {
        return rc;
    }

    return ChangeDisplaySettingsExW_Original(lpszDeviceName, lpDevMode, hWnd, dwFlags, lParam);
}

// SetWindowPos_Detour function moved to api_hooks.cpp to avoid duplicate hook creation

BOOL WINAPI ShowWindow_Detour(HWND hWnd, int nCmdShow) {
    CALL_GUARD(utils::get_now_ns());

    // Check if fullscreen prevention is enabled (window mode != No changes)
    if (ShouldPreventExclusiveFullscreen() && hWnd == display_commanderhooks::GetGameWindow()) {
        // Prevent maximize operations that could lead to fullscreen
        if (nCmdShow == SW_MAXIMIZE || nCmdShow == SW_SHOWMAXIMIZED) {
            LogInfo("ShowWindow blocked maximize attempt - forcing normal window");
            return ShowWindow_Original(hWnd, SW_SHOWNORMAL);
        }
    }

    // Block minimize when Prevent Minimize or Continue Rendering is enabled (game window only).
    // For borderless windows, allow minimize/restore so Win+Down/Win+Up work.
    bool prevent_minimize = settings::g_advancedTabSettings.prevent_minimize.GetValue();
    bool continue_rendering = display_commanderhooks::IsContinueRenderingEnabled();
    if (hWnd == display_commanderhooks::GetGameWindow() && (prevent_minimize || continue_rendering)
        && display_commanderhooks::WindowHasBorder(hWnd) && (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED)) {
        LogInfo("ShowWindow blocked minimize - HWND: 0x%p", hWnd);
        return ShowWindow_Original(hWnd, SW_SHOW);  // Keep window visible
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

// Hook installation function
bool InstallDisplaySettingsHooks() {
    if (g_display_settings_hooks_installed.load()) {
        LogInfo("Display settings hooks already installed");
        return true;
    }

    // Check if display settings hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::DISPLAY_SETTINGS)) {
        LogInfo("Display settings hooks installation suppressed by user setting");
        return false;
    }

    //

    LogInfo("Installing display settings hooks...");

    // Hook ChangeDisplaySettingsA
    if (!CreateAndEnableHook(ChangeDisplaySettingsA, ChangeDisplaySettingsA_Detour,
                             (LPVOID*)&ChangeDisplaySettingsA_Original, "ChangeDisplaySettingsA")) {
        LogError("Failed to create and enable ChangeDisplaySettingsA hook");
        return false;
    }

    // Hook ChangeDisplaySettingsW
    if (!CreateAndEnableHook(ChangeDisplaySettingsW, ChangeDisplaySettingsW_Detour,
                             (LPVOID*)&ChangeDisplaySettingsW_Original, "ChangeDisplaySettingsW")) {
        LogError("Failed to create and enable ChangeDisplaySettingsW hook");
        return false;
    }

    // Hook ChangeDisplaySettingsExA
    if (!CreateAndEnableHook(ChangeDisplaySettingsExA, ChangeDisplaySettingsExA_Detour,
                             (LPVOID*)&ChangeDisplaySettingsExA_Original, "ChangeDisplaySettingsExA")) {
        LogError("Failed to create and enable ChangeDisplaySettingsExA hook");
        return false;
    }

    // Hook ChangeDisplaySettingsExW
    if (!CreateAndEnableHook(ChangeDisplaySettingsExW, ChangeDisplaySettingsExW_Detour,
                             (LPVOID*)&ChangeDisplaySettingsExW_Original, "ChangeDisplaySettingsExW")) {
        LogError("Failed to create and enable ChangeDisplaySettingsExW hook");
        return false;
    }

    // SetWindowPos hook moved to api_hooks.cpp to avoid duplicate hook creation

    if (!CreateAndEnableHook(ShowWindow, ShowWindow_Detour, (LPVOID*)&ShowWindow_Original, "ShowWindow")) {
        LogError("Failed to create and enable ShowWindow hook");
        return false;
    }

    g_display_settings_hooks_installed.store(true);
    LogInfo("Display settings hooks installed successfully");

    // Mark display settings hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::DISPLAY_SETTINGS);

    return true;
}

// Direct function that bypasses hooks - use this when we want to change resolution ourselves
LONG ChangeDisplaySettingsExW_Direct(LPCWSTR lpszDeviceName, DEVMODEW* lpDevMode, HWND hWnd, DWORD dwFlags,
                                     LPVOID lParam) {
    // If hook is installed and we have the original function pointer, use it
    if (ChangeDisplaySettingsExW_Original) {
        return ChangeDisplaySettingsExW_Original(lpszDeviceName, lpDevMode, hWnd, dwFlags, lParam);
    }

    // Otherwise, get the original function from user32.dll directly
    static ChangeDisplaySettingsExW_pfn s_direct_func = nullptr;
    if (!s_direct_func) {
        HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
        if (hUser32) {
            s_direct_func =
                reinterpret_cast<ChangeDisplaySettingsExW_pfn>(GetProcAddress(hUser32, "ChangeDisplaySettingsExW"));
        }
    }

    // If we have the direct function, use it
    if (s_direct_func) {
        return s_direct_func(lpszDeviceName, lpDevMode, hWnd, dwFlags, lParam);
    }

    // Last resort: call the function normally (will be hooked if hooks are installed, but we tried)
    // This shouldn't happen in practice, but provides a fallback
    return ChangeDisplaySettingsExW(lpszDeviceName, lpDevMode, hWnd, dwFlags, lParam);
}

BOOL ShowWindow_Direct(HWND hWnd, int nCmdShow) {
    CALL_GUARD_NO_TS();
    // Throttle per message type: no more than once per 100 ms for minimize or restore
    constexpr LONGLONG throttle_ns = 100 * 1000000;  // 100 ms
    static LONGLONG s_last_minimize_ns = 0;
    static LONGLONG s_last_restore_ns = 0;

    LONGLONG now_ns = utils::get_now_ns();
    if (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED) {
        if (s_last_minimize_ns != 0 && (now_ns - s_last_minimize_ns) < throttle_ns) {
            return TRUE;  // Throttled
        }
    } else if (nCmdShow == SW_RESTORE) {
        if (s_last_restore_ns != 0 && (now_ns - s_last_restore_ns) < throttle_ns) {
            return TRUE;  // Throttled
        }
    }

    BOOL result = FALSE;
    if (ShowWindow_Original) {
        result = ShowWindow_Original(hWnd, nCmdShow);
    } else {
        static ShowWindow_pfn s_direct_func = nullptr;
        if (!s_direct_func) {
            HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
            if (hUser32) {
                s_direct_func = reinterpret_cast<ShowWindow_pfn>(GetProcAddress(hUser32, "ShowWindow"));
            }
        }
        if (s_direct_func) {
            result = s_direct_func(hWnd, nCmdShow);
        } else {
            result = ShowWindow(hWnd, nCmdShow);
        }
    }

    if (result) {
        if (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED) {
            s_last_minimize_ns = now_ns;
        } else if (nCmdShow == SW_RESTORE) {
            s_last_restore_ns = now_ns;
        }
    }
    return result;
}
