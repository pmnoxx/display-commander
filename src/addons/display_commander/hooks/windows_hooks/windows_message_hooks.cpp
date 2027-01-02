#include "windows_message_hooks.hpp"
#include <MinHook.h>
#include <algorithm>
#include <array>
#include <sstream>
#include <utility>
#include "../../globals.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/experimental_tab_settings.hpp"  // For g_experimentalTabSettings
#include "../../settings/main_tab_settings.hpp"
#include "../../utils.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/logging.hpp"
#include "../hook_suppression_manager.hpp"
#include "api_hooks.hpp"          // For GetGameWindow and other functions
#include "window_proc_hooks.hpp"  // For ProcessWindowMessage

namespace display_commanderhooks {

// Helper functions for specific input types
bool ShouldBlockKeyboardInput(bool assume_foreground) {
    // Check if Ctrl+I toggle is active
    if (s_input_blocking_toggle.load()) {
        return true;
    }

    const bool is_background = g_app_in_background.load(std::memory_order_acquire) && !assume_foreground;
    const InputBlockingMode mode =
        static_cast<InputBlockingMode>(settings::g_mainTabSettings.keyboard_input_blocking.GetValue());

    switch (mode) {
        case InputBlockingMode::kDisabled:            return false;
        case InputBlockingMode::kEnabled:             return true;
        case InputBlockingMode::kEnabledInBackground: return is_background;
        default:                                      return false;
    }
}

bool ShouldBlockMouseInput(bool assume_foreground) {
    // Check if Ctrl+I toggle is active
    if (s_input_blocking_toggle.load()) {
        return true;
    }

    const bool is_background = g_app_in_background.load(std::memory_order_acquire) && !assume_foreground;
    const InputBlockingMode mode =
        static_cast<InputBlockingMode>(settings::g_mainTabSettings.mouse_input_blocking.GetValue());

    switch (mode) {
        case InputBlockingMode::kDisabled:                  return false;
        case InputBlockingMode::kEnabled:                   return true;
        case InputBlockingMode::kEnabledInBackground:       return is_background;
        case InputBlockingMode::kEnabledWhenXInputDetected: {
            // Check if XInput was detected recently (within last 180 frames, ~3 seconds at 60 FPS)
            uint64_t current_frame_id = g_global_frame_id.load();
            uint64_t last_xinput_frame_id = g_last_xinput_detected_frame_id.load();

            // If XInput was never detected, return false
            if (last_xinput_frame_id == 0) {
                return false;
            }

            // Check if XInput was detected within the last 180 frames
            constexpr uint64_t kXInputDetectionWindowFrames = 180;
            uint64_t frame_difference =
                current_frame_id > last_xinput_frame_id ? current_frame_id - last_xinput_frame_id : 0;

            return frame_difference < kXInputDetectionWindowFrames && !is_background;
        }
        default: return false;
    }
}

bool ShouldBlockGamepadInput() {
    // When Continue Rendering is on, never block gamepad so it keeps working in background.
    if (settings::g_advancedTabSettings.continue_rendering.GetValue()) {
        return false;
    }

    const bool is_background = g_app_in_background.load(std::memory_order_acquire);
    const InputBlockingMode mode =
        static_cast<InputBlockingMode>(settings::g_mainTabSettings.gamepad_input_blocking.GetValue());

    switch (mode) {
        case InputBlockingMode::kDisabled:            return false;
        case InputBlockingMode::kEnabled:             return true;
        case InputBlockingMode::kEnabledInBackground: return is_background;
        default:                                      return false;
    }
}

// Original function pointers
GetMessageA_pfn GetMessageA_Original = nullptr;
GetMessageW_pfn GetMessageW_Original = nullptr;
PeekMessageA_pfn PeekMessageA_Original = nullptr;
PeekMessageW_pfn PeekMessageW_Original = nullptr;
PostMessageA_pfn PostMessageA_Original = nullptr;
PostMessageW_pfn PostMessageW_Original = nullptr;
GetKeyboardState_pfn GetKeyboardState_Original = nullptr;
ClipCursor_pfn ClipCursor_Original = nullptr;
GetCursorPos_pfn GetCursorPos_Original = nullptr;
SetCursorPos_pfn SetCursorPos_Original = nullptr;
GetKeyState_pfn GetKeyState_Original = nullptr;
GetAsyncKeyState_pfn GetAsyncKeyState_Original = nullptr;
SetWindowsHookExA_pfn SetWindowsHookExA_Original = nullptr;
SetWindowsHookExW_pfn SetWindowsHookExW_Original = nullptr;
UnhookWindowsHookEx_pfn UnhookWindowsHookEx_Original = nullptr;
GetRawInputBuffer_pfn GetRawInputBuffer_Original = nullptr;
TranslateMessage_pfn TranslateMessage_Original = nullptr;
DispatchMessageA_pfn DispatchMessageA_Original = nullptr;
DispatchMessageW_pfn DispatchMessageW_Original = nullptr;
GetRawInputData_pfn GetRawInputData_Original = nullptr;
DefRawInputProc_pfn DefRawInputProc_Original = nullptr;
VkKeyScan_pfn VkKeyScan_Original = nullptr;
VkKeyScanEx_pfn VkKeyScanEx_Original = nullptr;
ToAscii_pfn ToAscii_Original = nullptr;
ToAsciiEx_pfn ToAsciiEx_Original = nullptr;
ToUnicode_pfn ToUnicode_Original = nullptr;
ToUnicodeEx_pfn ToUnicodeEx_Original = nullptr;
GetKeyNameTextA_pfn GetKeyNameTextA_Original = nullptr;
GetKeyNameTextW_pfn GetKeyNameTextW_Original = nullptr;
SendInput_pfn SendInput_Original = nullptr;
keybd_event_pfn keybd_event_Original = nullptr;
mouse_event_pfn mouse_event_Original = nullptr;
SetCapture_pfn SetCapture_Original = nullptr;
ReleaseCapture_pfn ReleaseCapture_Original = nullptr;
MapVirtualKey_pfn MapVirtualKey_Original = nullptr;
MapVirtualKeyEx_pfn MapVirtualKeyEx_Original = nullptr;
DisplayConfigGetDeviceInfo_pfn DisplayConfigGetDeviceInfo_Original = nullptr;
IsDebuggerPresent_pfn IsDebuggerPresent_Original = nullptr;

// Hook state
static std::atomic<bool> g_message_hooks_installed{false};

// Cursor position tracking (similar to Reshade)
POINT s_last_cursor_position = {};
static RECT s_last_clip_cursor = {};
// Client area of the game window when the game asked for s_last_clip_cursor. Empty: that area is not inside the window.
static RECT s_clip_client = {};
// The clip this instance has in force right now: set when we apply one (ClipCursorToGameWindow, RestoreClipCursor)
// or pass the game's call through; cleared when we release it. Empty = we own no clip.
static RECT s_applied_clip_cursor = {};
// Set while ReShade blocks input (overlay, DC window, block_input_next_frame). ReShade then clears the clip and, once it
// stops blocking, restores the game's last rectangle with its own trampoline, past ClipCursor_Detour. Until we release it, a
// clip equal to the game's last rectangle is ours.
static bool s_reshade_restores_game_clip = false;
static SRWLOCK s_clip_lock = SRWLOCK_INIT;

static bool SameRect(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}
static bool NonEmptyRect(const RECT& r) { return r.right > r.left && r.bottom > r.top; }

static RECT ClientAreaAround(const RECT* clip) {
    WINDOWINFO info{sizeof(info)};
    const HWND hwnd = g_last_swapchain_hwnd.load();
    if (RECT both{}; clip != nullptr && hwnd != nullptr && GetWindowInfo(hwnd, &info) && NonEmptyRect(info.rcClient)
        && IntersectRect(&both, clip, &info.rcWindow) && SameRect(both, *clip)) {
        return info.rcClient;
    }
    return RECT{};
}

// The whole virtual screen: what GetClipCursor reports when there is no clip.
static RECT VirtualScreenRect() {
    RECT screen{GetSystemMetrics(SM_XVIRTUALSCREEN), GetSystemMetrics(SM_YVIRTUALSCREEN), 0, 0};
    screen.right = screen.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    screen.bottom = screen.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    return screen;
}

// Record the clip this instance just put in force. Windows clamps the rectangle to the virtual screen, so store the
// clamped rectangle; otherwise ReleaseOwnedClipCursor would never match it. Not read back with GetClipCursor: right
// after ClipCursor it can still report the old clip (seen: full screen). Caller holds s_clip_lock exclusively.
static void RecordAppliedClipLocked(BOOL applied, const RECT* requested) {
    const RECT screen = VirtualScreenRect();
    RECT clamped{};
    if (applied && requested != nullptr && IntersectRect(&clamped, requested, &screen) != FALSE) {
        s_applied_clip_cursor = clamped;
    } else {
        s_applied_clip_cursor = RECT{};
    }
}

// Hook statistics array
std::array<HookCallStats, HOOK_COUNT> g_hook_stats;
std::array<std::atomic<bool>, 256> g_injected_keys_down{};

// Hook information array (hook_index in each entry must equal its array position)
constexpr std::array<HookInfo, HOOK_COUNT> g_hook_info = {{
    // user32.dll hooks
    {"GetMessageA", DllGroup::USER32, HOOK_GetMessageA},
    {"GetMessageW", DllGroup::USER32, HOOK_GetMessageW},
    {"PeekMessageA", DllGroup::USER32, HOOK_PeekMessageA},
    {"PeekMessageW", DllGroup::USER32, HOOK_PeekMessageW},
    {"PostMessageA", DllGroup::USER32, HOOK_PostMessageA},
    {"PostMessageW", DllGroup::USER32, HOOK_PostMessageW},
    {"GetKeyboardState", DllGroup::USER32, HOOK_GetKeyboardState},
    {"ClipCursor", DllGroup::USER32, HOOK_ClipCursor},
    {"GetCursorPos", DllGroup::USER32, HOOK_GetCursorPos},
    {"SetCursorPos", DllGroup::USER32, HOOK_SetCursorPos},
    {"GetKeyState", DllGroup::USER32, HOOK_GetKeyState},
    {"GetAsyncKeyState", DllGroup::USER32, HOOK_GetAsyncKeyState},
    {"SetWindowsHookExA", DllGroup::USER32, HOOK_SetWindowsHookExA},
    {"SetWindowsHookExW", DllGroup::USER32, HOOK_SetWindowsHookExW},
    {"UnhookWindowsHookEx", DllGroup::USER32, HOOK_UnhookWindowsHookEx},
    {"GetRawInputBuffer", DllGroup::USER32, HOOK_GetRawInputBuffer},
    {"TranslateMessage", DllGroup::USER32, HOOK_TranslateMessage},
    {"DispatchMessageA", DllGroup::USER32, HOOK_DispatchMessageA},
    {"DispatchMessageW", DllGroup::USER32, HOOK_DispatchMessageW},
    {"GetRawInputData", DllGroup::USER32, HOOK_GetRawInputData},
    {"DefRawInputProc", DllGroup::USER32, HOOK_DefRawInputProc},
    {"VkKeyScan", DllGroup::USER32, HOOK_VkKeyScan},
    {"VkKeyScanEx", DllGroup::USER32, HOOK_VkKeyScanEx},
    {"ToAscii", DllGroup::USER32, HOOK_ToAscii},
    {"ToAsciiEx", DllGroup::USER32, HOOK_ToAsciiEx},
    {"ToUnicode", DllGroup::USER32, HOOK_ToUnicode},
    {"ToUnicodeEx", DllGroup::USER32, HOOK_ToUnicodeEx},
    {"GetKeyNameTextA", DllGroup::USER32, HOOK_GetKeyNameTextA},
    {"GetKeyNameTextW", DllGroup::USER32, HOOK_GetKeyNameTextW},
    {"SendInput", DllGroup::USER32, HOOK_SendInput},
    {"keybd_event", DllGroup::USER32, HOOK_keybd_event},
    {"mouse_event", DllGroup::USER32, HOOK_mouse_event},
    {"SetCapture", DllGroup::USER32, HOOK_SetCapture},
    {"ReleaseCapture", DllGroup::USER32, HOOK_ReleaseCapture},
    {"MapVirtualKey", DllGroup::USER32, HOOK_MapVirtualKey},
    {"MapVirtualKeyEx", DllGroup::USER32, HOOK_MapVirtualKeyEx},
    {"DisplayConfigGetDeviceInfo", DllGroup::USER32, HOOK_DisplayConfigGetDeviceInfo},

    // xinput1_4.dll hooks
    {"XInputGetState", DllGroup::XINPUT1_4, HOOK_XInputGetState},
    {"XInputGetStateEx", DllGroup::XINPUT1_4, HOOK_XInputGetStateEx},
    {"XInputSetState", DllGroup::XINPUT1_4, HOOK_XInputSetState},
    {"XInputGetCapabilities", DllGroup::XINPUT1_4, HOOK_XInputGetCapabilities},

    // kernel32.dll hooks
    {"Sleep", DllGroup::KERNEL32, HOOK_Sleep},
    {"SleepEx", DllGroup::KERNEL32, HOOK_SleepEx},
    {"WaitForSingleObject", DllGroup::KERNEL32, HOOK_WaitForSingleObject},
    {"WaitForMultipleObjects", DllGroup::KERNEL32, HOOK_WaitForMultipleObjects},
    {"IsDebuggerPresent", DllGroup::KERNEL32, HOOK_IsDebuggerPresent},
    {"SetThreadExecutionState", DllGroup::KERNEL32, HOOK_SetThreadExecutionState},

    // dinput8.dll / dinput.dll hooks
    {"DirectInput8Create", DllGroup::DINPUT8, HOOK_DInput8CreateDevice},
    {"DirectInputCreate", DllGroup::DINPUT, HOOK_DInputCreateDevice},

    // OpenGL/WGL hooks
    {"wglSwapBuffers", DllGroup::OPENGL, HOOK_wglSwapBuffers},
    {"wglMakeCurrent", DllGroup::OPENGL, HOOK_wglMakeCurrent},
    {"wglCreateContext", DllGroup::OPENGL, HOOK_wglCreateContext},
    {"wglDeleteContext", DllGroup::OPENGL, HOOK_wglDeleteContext},
    {"wglChoosePixelFormat", DllGroup::OPENGL, HOOK_wglChoosePixelFormat},
    {"wglSetPixelFormat", DllGroup::OPENGL, HOOK_wglSetPixelFormat},
    {"wglGetPixelFormat", DllGroup::OPENGL, HOOK_wglGetPixelFormat},
    {"wglDescribePixelFormat", DllGroup::OPENGL, HOOK_wglDescribePixelFormat},
    {"wglCreateContextAttribsARB", DllGroup::OPENGL, HOOK_wglCreateContextAttribsARB},
    {"wglChoosePixelFormatARB", DllGroup::OPENGL, HOOK_wglChoosePixelFormatARB},
    {"wglGetPixelFormatAttribivARB", DllGroup::OPENGL, HOOK_wglGetPixelFormatAttribivARB},
    {"wglGetPixelFormatAttribfvARB", DllGroup::OPENGL, HOOK_wglGetPixelFormatAttribfvARB},
    {"wglGetProcAddress", DllGroup::OPENGL, HOOK_wglGetProcAddress},
    {"wglSwapIntervalEXT", DllGroup::OPENGL, HOOK_wglSwapIntervalEXT},
    {"wglGetSwapIntervalEXT", DllGroup::OPENGL, HOOK_wglGetSwapIntervalEXT},

    // Display Settings hooks
    {"ChangeDisplaySettingsA", DllGroup::DISPLAY_SETTINGS, HOOK_ChangeDisplaySettingsA},
    {"ChangeDisplaySettingsW", DllGroup::DISPLAY_SETTINGS, HOOK_ChangeDisplaySettingsW},
    {"ChangeDisplaySettingsExA", DllGroup::DISPLAY_SETTINGS, HOOK_ChangeDisplaySettingsExA},
    {"ChangeDisplaySettingsExW", DllGroup::DISPLAY_SETTINGS, HOOK_ChangeDisplaySettingsExW},
    {"SetWindowPos", DllGroup::DISPLAY_SETTINGS, HOOK_SetWindowPos},
    {"ShowWindow", DllGroup::DISPLAY_SETTINGS, HOOK_ShowWindow},
    {"SetWindowLongA", DllGroup::DISPLAY_SETTINGS, HOOK_SetWindowLongA},
    {"SetWindowLongW", DllGroup::DISPLAY_SETTINGS, HOOK_SetWindowLongW},
    {"SetWindowLongPtrA", DllGroup::DISPLAY_SETTINGS, HOOK_SetWindowLongPtrA},
    {"SetWindowLongPtrW", DllGroup::DISPLAY_SETTINGS, HOOK_SetWindowLongPtrW},
}};

namespace {
// Compile-time check: g_hook_info[i].hook_index must equal i for all i
constexpr bool HookInfoOrderValid() {
    for (int i = 0; i < HOOK_COUNT; ++i) {
        if (static_cast<int>(g_hook_info[i].hook_index) != i) return false;
    }
    return true;
}
static_assert(HookInfoOrderValid(), "g_hook_info order must match HookIndex enum");
}  // namespace

// Check if we should suppress a message (for input blocking)
bool ShouldSuppressMessage(HWND hWnd, UINT uMsg) {
    // Get the game window from API hooks
    HWND gameWindow = GetGameWindow();
    if (gameWindow == nullptr) {
        return false;
    }

    // Check if the message is for the game window or its children
    if (hWnd == nullptr || hWnd == gameWindow || IsChild(gameWindow, hWnd)) {
        // Check if it's an input message that should be blocked
        // Only block DOWN events, allow UP events to clear stuck keys/buttons
        switch (uMsg) {
            // Keyboard DOWN messages only
            case WM_KEYDOWN:
            case WM_SYSKEYDOWN:
            case WM_CHAR:
            case WM_SYSCHAR:
            case WM_DEADCHAR:
            case WM_SYSDEADCHAR:
                // Test setting: Block keyboard messages
                if (settings::g_experimentalTabSettings.test_block_keyboard_messages.GetValue()) {
                    return true;
                }
                // Note: Exclusive key group check is done in GetMessage/PeekMessage where we have access to wParam
                return ShouldBlockKeyboardInput(true);
            // Mouse DOWN messages only
            case WM_LBUTTONDOWN:
            case WM_RBUTTONDOWN:
            case WM_MBUTTONDOWN:
            case WM_XBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_RBUTTONDBLCLK:
            case WM_MBUTTONDBLCLK:
            case WM_XBUTTONDBLCLK:
            case WM_MOUSEMOVE:
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
            // Cursor messages
            case WM_SETCURSOR:
                // Test setting: Block mouse messages
                if (settings::g_experimentalTabSettings.test_block_mouse_messages.GetValue()) {
                    return true;
                }
                return ShouldBlockMouseInput(true);
            // Allow UP events to pass through to clear stuck keys/buttons
            case WM_KEYUP:
            case WM_SYSKEYUP:
            case WM_LBUTTONUP:
            case WM_RBUTTONUP:
            case WM_MBUTTONUP:
            case WM_XBUTTONUP:
            default:           return false;
        }
    }

    return false;
}

// Debug: when true, all GetMessage/PeekMessage are treated as suppressed (game receives no messages). Not saved to
// config.
static std::atomic<bool> s_debug_suppress_all_getmessage{false};

bool GetDebugSuppressAllGetMessage() { return s_debug_suppress_all_getmessage.load(std::memory_order_relaxed); }

void SetDebugSuppressAllGetMessage(bool enable) {
    s_debug_suppress_all_getmessage.store(enable, std::memory_order_relaxed);
}

// Suppress Microsoft extension warnings for MinHook function pointer conversions
#pragma warning(push)
#pragma warning(disable : 4191)  // 'type cast': unsafe conversion from 'function_pointer' to 'data_pointer'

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

// Mouse position translation: window resolution -> render resolution (e.g. 3840x2160 -> 1920x1080)
static bool IsMouseMessageWithClientCoords(UINT msg) {
    return (msg == WM_MOUSEMOVE || msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MBUTTONDOWN
            || msg == WM_XBUTTONDOWN || msg == WM_LBUTTONUP || msg == WM_RBUTTONUP || msg == WM_MBUTTONUP
            || msg == WM_XBUTTONUP);
}

// Returns true if translation is active and scale factors are written; window/client sizes must be valid.
static bool GetMouseTranslateScale(HWND game_hwnd, int* out_scale_num_x, int* out_scale_denom_x, int* out_scale_num_y,
                                   int* out_scale_denom_y) {
    if (game_hwnd == nullptr || !IsWindow(game_hwnd)
        || !settings::g_experimentalTabSettings.translate_mouse_position.GetValue()) {
        return false;
    }
    RECT client_rect = {};
    if (!GetClientRect(game_hwnd, &client_rect)) {
        return false;
    }
    const int window_w = client_rect.right - client_rect.left;
    const int window_h = client_rect.bottom - client_rect.top;
    const int override_w = settings::g_experimentalTabSettings.translate_mouse_position_override_width.GetValue();
    const int override_h = settings::g_experimentalTabSettings.translate_mouse_position_override_height.GetValue();
    const int render_w = (override_w > 0 && override_h > 0) ? override_w : g_last_backbuffer_width.load();
    const int render_h = (override_w > 0 && override_h > 0) ? override_h : g_last_backbuffer_height.load();
    if (window_w <= 0 || window_h <= 0 || render_w <= 0 || render_h <= 0) {
        return false;
    }
    if (window_w == render_w && window_h == render_h) {
        return false;
    }
    *out_scale_num_x = window_w;
    *out_scale_denom_x = render_w;
    *out_scale_num_y = window_h;
    *out_scale_denom_y = render_h;
    return true;
}

// Scale window client (x,y) to render space. Returns scaled lParam (LOWORD=x, HIWORD=y).
static LPARAM TranslateMouseLParam(HWND game_hwnd, LPARAM lParam) {
    int num_x, denom_x, num_y, denom_y;
    if (!GetMouseTranslateScale(game_hwnd, &num_x, &denom_x, &num_y, &denom_y)) {
        return lParam;
    }
    const int wx = static_cast<int>(static_cast<SHORT>(LOWORD(lParam)));
    const int wy = static_cast<int>(static_cast<SHORT>(HIWORD(lParam)));
    const int rx = (wx * denom_x) / num_x;
    const int ry = (wy * denom_y) / num_y;
    return MAKELPARAM(static_cast<UINT>(rx & 0xFFFFu), static_cast<UINT>(ry & 0xFFFFu));
}

// If translate-mouse-position is on and cursor is over game window, spoof lpPoint to render-space screen coords.
void ApplyTranslateMousePositionToCursorPos(LPPOINT lpPoint) {
    if (lpPoint == nullptr || !settings::g_experimentalTabSettings.translate_mouse_position.GetValue()) {
        return;
    }

    const auto game_hwnd = g_last_swapchain_hwnd.load();
    RECT client_rect = {};
    if (!GetClientRect(game_hwnd, &client_rect)) {
        return;
    }

    POINT client_topleft = {0, 0};
    if (!ClientToScreen(game_hwnd, &client_topleft)) {
        return;
    }

    const long window_w = client_rect.right - client_rect.left;
    const long window_h = client_rect.bottom - client_rect.top;
    const int override_w = settings::g_experimentalTabSettings.translate_mouse_position_override_width.GetValue();
    const int override_h = settings::g_experimentalTabSettings.translate_mouse_position_override_height.GetValue();
    const long render_w = (override_w > 0 && override_h > 0) ? override_w : g_game_render_width.load();
    const long render_h = (override_w > 0 && override_h > 0) ? override_h : g_game_render_height.load();

    lpPoint->x = (lpPoint->x - client_topleft.x) * render_w / (std::max)(1L, window_w);
    lpPoint->y = (lpPoint->y - client_topleft.y) * render_h / (std::max)(1L, window_h);

    lpPoint->x = (std::max)(0L, (std::min)(lpPoint->x, render_w - 1));
    lpPoint->y = (std::max)(0L, (std::min)(lpPoint->y, render_h - 1));
}

// If spoof-game-resolution-in-size-messages is on, replace WM_SIZE/WM_DISPLAYCHANGE lParam with
// game render size so the game sees a stable resolution (e.g. when moving between monitors).
void ApplySpoofGameResolutionInSizeMessages(LPMSG lpMsg) {
    if (lpMsg == nullptr || !settings::g_experimentalTabSettings.spoof_game_resolution_in_size_messages.GetValue()) {
        return;
    }
    if (lpMsg->message != WM_SIZE && lpMsg->message != WM_DISPLAYCHANGE) {
        return;
    }
    if (lpMsg->hwnd != g_last_swapchain_hwnd.load()) {
        return;
    }
    const int override_w = settings::g_experimentalTabSettings.spoof_game_resolution_override_width.GetValue();
    const int override_h = settings::g_experimentalTabSettings.spoof_game_resolution_override_height.GetValue();
    const int w = (override_w > 0 && override_h > 0) ? override_w : g_game_render_width.load();
    const int h = (override_w > 0 && override_h > 0) ? override_h : g_game_render_height.load();
    if (w > 0 && h > 0) {
        lpMsg->lParam = MAKELPARAM(static_cast<UINT>(w), static_cast<UINT>(h));
    }
}

// When Continue Rendering is on, games must not see RIM_INPUTSINK (background) or they
// treat the app as in background. Rewrite WM_INPUT wParam from RIM_INPUTSINK to RIM_INPUT
// (raw input background hack in GetMessage/PeekMessage).
static void RewriteWmInputBackgroundToForeground(LPMSG lpMsg) {
    if (lpMsg == nullptr) {
        return;
    }
    if (lpMsg->message != WM_INPUT) {
        return;
    }
    // RIM_INPUTSINK (1) = input while app in background; RIM_INPUT (0) = foreground (winuser.h)
    if (lpMsg->wParam != RIM_INPUTSINK) {
        return;
    }
    if (!settings::g_advancedTabSettings.continue_rendering.GetValue()) {
        return;
    }
    lpMsg->wParam = RIM_INPUT;
}

// Raw mouse and keyboard input. ReShade blocks it only while the game really is in front (with Continue Rendering a game
// believes that it always is), and only mouse and keyboard together.
// shortcut: not for GetRawInputBuffer; hook it when a game that reads raw input that way needs only one of them blocked.
static bool IsBlockedRawInput(const MSG* msg) {
    if (msg->message != WM_INPUT) return false;
    const bool block_mouse = ShouldBlockMouseInput();
    const bool block_keyboard = ShouldBlockKeyboardInput();
    if (!block_mouse && !block_keyboard) return false;
    RAWINPUT raw{};
    UINT size = sizeof(raw);  // fails for other devices that send more
    if (GetRawInputData(reinterpret_cast<HRAWINPUT>(msg->lParam), RID_INPUT, &raw, &size, sizeof(raw.header)) == UINT(-1)) {
        return false;
    }
    // Releases get through: a key or button held during the switch to the other program would stay down in the game.
    constexpr USHORT kButtonUp = RI_MOUSE_LEFT_BUTTON_UP | RI_MOUSE_RIGHT_BUTTON_UP | RI_MOUSE_MIDDLE_BUTTON_UP
                                 | RI_MOUSE_BUTTON_4_UP | RI_MOUSE_BUTTON_5_UP;
    if (raw.header.dwType == RIM_TYPEMOUSE) return block_mouse && (raw.data.mouse.usButtonFlags & kButtonUp) == 0;
    if (raw.header.dwType == RIM_TYPEKEYBOARD) return block_keyboard && (raw.data.keyboard.Flags & RI_KEY_BREAK) == 0;
    return false;
}

// True when the app must not see this message (DC handled it, exclusive key group, input blocking).
static bool IsMessageSuppressed(HWND filter_hwnd, const MSG* msg) {
    if (IsWindowFromCurrentProcess(msg->hwnd)
        && ProcessWindowMessage(msg->hwnd, msg->message, msg->wParam, msg->lParam)) {
        return true;
    }
    if ((msg->message == WM_KEYDOWN || msg->message == WM_SYSKEYDOWN)
        && exclusive_key_groups::ShouldSuppressKey(static_cast<int>(msg->wParam))) {
        exclusive_key_groups::MarkKeyDown(static_cast<int>(msg->wParam));
        return true;
    }
    // A game that draws into a child window may ask for the messages of the parent.
    if (filter_hwnd != nullptr
        && GetAncestor(filter_hwnd, GA_ROOT) == GetAncestor(display_commanderhooks::GetGameWindow(), GA_ROOT)) {
        filter_hwnd = nullptr;
    }
    return ShouldSuppressMessage(filter_hwnd, msg->message) || IsBlockedRawInput(msg)
           || GetDebugSuppressAllGetMessage();
}

// Hooked GetMessageA function
// Loop until we get a message we do not suppress, so the app never sees suppressed messages.
BOOL WINAPI GetMessageA_Detour(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax) {
    CALL_GUARD_NO_TS();
    g_hook_stats[HOOK_GetMessageA].increment_total();

    for (;;) {
        BOOL result = GetMessageA_Original ? GetMessageA_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax)
                                           : GetMessageA(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
        if (result <= 0 || lpMsg == nullptr) {
            return result;
        }
        ApplySpoofGameResolutionInSizeMessages(lpMsg);

        if (IsMessageSuppressed(hWnd, lpMsg)) continue;

        // Deliver this message
        RewriteWmInputBackgroundToForeground(lpMsg);
        if (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN) {
            exclusive_key_groups::MarkKeyDown(static_cast<int>(lpMsg->wParam));
        } else if (lpMsg->message == WM_KEYUP || lpMsg->message == WM_SYSKEYUP) {
            exclusive_key_groups::MarkKeyUp(static_cast<int>(lpMsg->wParam));
        }
        g_hook_stats[HOOK_GetMessageA].increment_unsuppressed();
        if (IsMouseMessageWithClientCoords(lpMsg->message)) {
            HWND game_hwnd = g_last_swapchain_hwnd.load();
            if (lpMsg->hwnd == game_hwnd) {
                lpMsg->lParam = TranslateMouseLParam(game_hwnd, lpMsg->lParam);
            }
        }
        return result;
    }
}

// Hooked GetMessageW function
// Loop until we get a message we do not suppress, so the app never sees suppressed messages.
BOOL WINAPI GetMessageW_Detour(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax) {
    CALL_GUARD_NO_TS();
    g_hook_stats[HOOK_GetMessageW].increment_total();

    for (;;) {
        BOOL result = GetMessageW_Original ? GetMessageW_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax)
                                           : GetMessageW(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
        if (result <= 0 || lpMsg == nullptr) {
            return result;
        }
        ApplySpoofGameResolutionInSizeMessages(lpMsg);

        if (IsMessageSuppressed(hWnd, lpMsg)) continue;

        // Deliver this message
        RewriteWmInputBackgroundToForeground(lpMsg);
        if (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN) {
            exclusive_key_groups::MarkKeyDown(static_cast<int>(lpMsg->wParam));
        } else if (lpMsg->message == WM_KEYUP || lpMsg->message == WM_SYSKEYUP) {
            exclusive_key_groups::MarkKeyUp(static_cast<int>(lpMsg->wParam));
        }
        g_hook_stats[HOOK_GetMessageW].increment_unsuppressed();
        if (IsMouseMessageWithClientCoords(lpMsg->message)) {
            HWND game_hwnd = g_last_swapchain_hwnd.load();
            if (lpMsg->hwnd == game_hwnd) {
                lpMsg->lParam = TranslateMouseLParam(game_hwnd, lpMsg->lParam);
            }
        }
        return result;
    }
}

// Hooked PeekMessageA function
// Loop until we get a message we do not suppress (or no message), so the app never sees suppressed messages.
BOOL WINAPI PeekMessageA_Detour(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg) {
    CALL_GUARD_NO_TS();
    g_hook_stats[HOOK_PeekMessageA].increment_total();

    for (;;) {
        BOOL result = PeekMessageA_Original
                          ? PeekMessageA_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg)
                          : PeekMessageA(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg);
        if (!result || lpMsg == nullptr) {
            return result;
        }
        ApplySpoofGameResolutionInSizeMessages(lpMsg);

        if (IsMessageSuppressed(hWnd, lpMsg)) {
            // With PM_NOREMOVE the message stays at the head of the queue: drop it, or the next peek spins on it.
            if ((wRemoveMsg & PM_REMOVE) == 0) {
                MSG dropped;
                if (PeekMessageA_Original) {
                    PeekMessageA_Original(&dropped, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg | PM_REMOVE);
                } else {
                    PeekMessageA(&dropped, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg | PM_REMOVE);
                }
            }
            continue;
        }

        // Deliver this message
        RewriteWmInputBackgroundToForeground(lpMsg);
        if (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN) {
            exclusive_key_groups::MarkKeyDown(static_cast<int>(lpMsg->wParam));
        } else if (lpMsg->message == WM_KEYUP || lpMsg->message == WM_SYSKEYUP) {
            exclusive_key_groups::MarkKeyUp(static_cast<int>(lpMsg->wParam));
        }
        g_hook_stats[HOOK_PeekMessageA].increment_unsuppressed();
        if (IsMouseMessageWithClientCoords(lpMsg->message)) {
            HWND game_hwnd = g_last_swapchain_hwnd.load();
            if (lpMsg->hwnd == game_hwnd) {
                lpMsg->lParam = TranslateMouseLParam(game_hwnd, lpMsg->lParam);
            }
        }
        return result;
    }
}

// Hooked PeekMessageW function
// Loop until we get a message we do not suppress (or no message), so the app never sees suppressed messages.
BOOL WINAPI PeekMessageW_Detour(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg) {
    CALL_GUARD_NO_TS();
    g_hook_stats[HOOK_PeekMessageW].increment_total();

    for (;;) {
        BOOL result = PeekMessageW_Original
                          ? PeekMessageW_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg)
                          : PeekMessageW(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg);
        if (!result || lpMsg == nullptr) {
            return result;
        }
        ApplySpoofGameResolutionInSizeMessages(lpMsg);

        if (IsMessageSuppressed(hWnd, lpMsg)) {
            // With PM_NOREMOVE the message stays at the head of the queue: drop it, or the next peek spins on it.
            if ((wRemoveMsg & PM_REMOVE) == 0) {
                MSG dropped;
                if (PeekMessageW_Original) {
                    PeekMessageW_Original(&dropped, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg | PM_REMOVE);
                } else {
                    PeekMessageW(&dropped, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg | PM_REMOVE);
                }
            }
            continue;
        }

        // Deliver this message
        RewriteWmInputBackgroundToForeground(lpMsg);
        if (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN) {
            exclusive_key_groups::MarkKeyDown(static_cast<int>(lpMsg->wParam));
        } else if (lpMsg->message == WM_KEYUP || lpMsg->message == WM_SYSKEYUP) {
            exclusive_key_groups::MarkKeyUp(static_cast<int>(lpMsg->wParam));
        }
        g_hook_stats[HOOK_PeekMessageW].increment_unsuppressed();
        if (IsMouseMessageWithClientCoords(lpMsg->message)) {
            HWND game_hwnd = g_last_swapchain_hwnd.load();
            if (lpMsg->hwnd == game_hwnd) {
                lpMsg->lParam = TranslateMouseLParam(game_hwnd, lpMsg->lParam);
            }
        }
        return result;
    }
}

// Hooked PostMessageA function
BOOL WINAPI PostMessageA_Detour(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_PostMessageA].increment_total();

    if (ShouldBlockMouseInput() && Msg == WM_MOUSEMOVE) {
        return TRUE;
    }

    // Check if we should suppress this message (input blocking)
    if (ShouldSuppressMessage(hWnd, Msg)) {
        // Log suppressed input for debugging
        static std::atomic<int> suppress_counter{0};
        int count = suppress_counter.fetch_add(1);

        // Only log every 100th suppressed message to avoid spam
        if (count % 100 == 0) {
            LogInfo("Suppressed PostMessageA: HWND=0x%p, Msg=0x%04X, WParam=0x%08X, LParam=0x%08X", hWnd, Msg, wParam,
                    lParam);
        }

        // Track suppressed message in history

        // Return TRUE to indicate the message was "processed" (blocked)
        return TRUE;
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_PostMessageA].increment_unsuppressed();

    // Track unsuppressed message in history

    // Translate mouse position from window resolution to render resolution when posting to game window
    LPARAM effective_lParam = lParam;
    if (IsMouseMessageWithClientCoords(Msg)) {
        HWND game_hwnd = g_last_swapchain_hwnd.load();
        if (hWnd == game_hwnd) {
            effective_lParam = TranslateMouseLParam(game_hwnd, lParam);
        }
    }

    // Call original function
    return PostMessageA_Original ? PostMessageA_Original(hWnd, Msg, wParam, effective_lParam)
                                 : PostMessageA(hWnd, Msg, wParam, effective_lParam);
}

// Hooked PostMessageW function
BOOL WINAPI PostMessageW_Detour(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_PostMessageW].increment_total();
    if (ShouldBlockMouseInput() && Msg == WM_MOUSEMOVE) {
        return TRUE;
    }

    // Check if we should suppress this message (input blocking)
    if (ShouldSuppressMessage(hWnd, Msg)) {
        // Log suppressed input for debugging
        static std::atomic<int> suppress_counter{0};
        int count = suppress_counter.fetch_add(1);

        // Only log every 100th suppressed message to avoid spam
        if (count % 100 == 0) {
            LogInfo("Suppressed PostMessageW: HWND=0x%p, Msg=0x%04X, WParam=0x%08X, LParam=0x%08X", hWnd, Msg, wParam,
                    lParam);
        }

        // Track suppressed message in history

        // Return TRUE to indicate the message was "processed" (blocked)
        return TRUE;
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_PostMessageW].increment_unsuppressed();

    // Track unsuppressed message in history

    // Translate mouse position from window resolution to render resolution when posting to game window
    LPARAM effective_lParam = lParam;
    if (IsMouseMessageWithClientCoords(Msg)) {
        HWND game_hwnd = g_last_swapchain_hwnd.load();
        if (hWnd == game_hwnd) {
            effective_lParam = TranslateMouseLParam(game_hwnd, lParam);
        }
    }

    // Call original function
    return PostMessageW_Original ? PostMessageW_Original(hWnd, Msg, wParam, effective_lParam)
                                 : PostMessageW(hWnd, Msg, wParam, effective_lParam);
}

// Hooked GetKeyboardState function
BOOL WINAPI GetKeyboardState_Detour(PBYTE lpKeyState) {
    CALL_GUARD_NO_TS();
    if (lpKeyState == nullptr) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    // Track total calls
    g_hook_stats[HOOK_GetKeyboardState].increment_total();

    // Call original function first
    BOOL result = GetKeyboardState_Original ? GetKeyboardState_Original(lpKeyState) : GetKeyboardState(lpKeyState);

    // Test setting: Block GetKeyboardState
    if (result && lpKeyState != nullptr
        && settings::g_experimentalTabSettings.test_block_keyboard_getkeyboardstate.GetValue()) {
        // Clear all key states to simulate no keys being pressed
        memset(lpKeyState, 0, 256);  // 256 bytes for all virtual keys
        return result;
    }

    const bool block_keyboard = result && ShouldBlockKeyboardInput();
    const bool block_mouse = result && ShouldBlockMouseInput();
    if (block_keyboard || block_mouse) {
        for (int vk = 0; vk < 256; ++vk) {
            const bool mouse_button = vk >= VK_LBUTTON && vk <= VK_XBUTTON2 && vk != VK_CANCEL;
            if (mouse_button ? block_mouse : block_keyboard) lpKeyState[vk] = 0;
        }

        // Log occasionally for debugging
        static std::atomic<int> clear_counter{0};
        int count = clear_counter.fetch_add(1);
        if (count % 1000 == 0) {
            LogInfo("Cleared keyboard state for input blocking");
        }
    } else {
        g_hook_stats[HOOK_GetKeyboardState].increment_unsuppressed();
    }
    if (result) {
        for (int vk = 0; vk < 256; ++vk)
            if (g_injected_keys_down[vk].load(std::memory_order_relaxed)) lpKeyState[vk] |= 0x80;
    }
    // Exclusive key groups: Clear keys that should be suppressed
    if (result && lpKeyState != nullptr) {
        for (int vKey = 0; vKey < 256; ++vKey) {
            if ((lpKeyState[vKey] & 0x80) != 0) {
                // Key is down, mark it in exclusive groups
                exclusive_key_groups::MarkKeyDown(vKey);
            } else {
                exclusive_key_groups::MarkKeyUp(vKey);
            }
        }

        for (int vKey = 0; vKey < 256; ++vKey) {
            if (exclusive_key_groups::ShouldSuppressKey(vKey)) {
                lpKeyState[vKey] = 0;  // Clear suppressed key state
            }
        }
    }

    return result;
}

// Function to call ClipCursor directly without going through the hook
BOOL ClipCursor_Direct(const RECT* lpRect) {
    CALL_GUARD_NO_TS();
    // Call the original Windows API directly, bypassing our hook
    return ClipCursor_Original ? ClipCursor_Original(lpRect) : ClipCursor(lpRect);
}

// Function to call GetAsyncKeyState directly without going through the hook
SHORT GetAsyncKeyState_Direct(int vKey) {
    if (g_reshade_module.load() == nullptr && !g_no_reshade_mode.load()) {  // ReShade has just been unloaded
        return 0;
    }
    CALL_GUARD_NO_TS();
    return GetAsyncKeyState_Original ? GetAsyncKeyState_Original(vKey) : GetAsyncKeyState(vKey);
}

// Function to restore cursor clipping when input blocking is disabled
void RestoreClipCursor() {
    CALL_GUARD_NO_TS();
    AcquireSRWLockShared(&s_clip_lock);
    const RECT rect = s_last_clip_cursor;
    ReleaseSRWLockShared(&s_clip_lock);
    // Only restore if we have a valid clipping rectangle stored
    if (NonEmptyRect(rect)) {
        // Restore the previous clipping rectangle using direct call
        AcquireSRWLockExclusive(&s_clip_lock);
        RecordAppliedClipLocked(ClipCursor_Direct(&rect), &rect);
        ReleaseSRWLockExclusive(&s_clip_lock);
    }
}

static std::atomic<bool> s_reshade_overlay_open{false};
// Set while the DC window is drawn in this frame's draw_gui; consumed by reshade_present.
static std::atomic<bool> s_dc_window_drawn{false};

void SetReShadeOverlayOpen(bool open) { s_reshade_overlay_open.store(open, std::memory_order_relaxed); }

bool IsReShadeOverlayOpen() { return s_reshade_overlay_open.load(std::memory_order_relaxed); }

void NoteDcWindowDrawn() { s_dc_window_drawn.store(true, std::memory_order_relaxed); }

void NoteReShadeInputBlockRequested() {
    AcquireSRWLockExclusive(&s_clip_lock);
    s_reshade_restores_game_clip = true;
    ReleaseSRWLockExclusive(&s_clip_lock);
}

bool ReShadeControlsCursor() {
    return s_reshade_overlay_open.load(std::memory_order_relaxed)
           || s_dc_window_drawn.load(std::memory_order_relaxed)
           || settings::g_mainTabSettings.show_display_commander_ui.GetValue();
}

bool ConsumeReShadeBlockedThisFrame() {
    // Not the show_display_commander_ui setting: the hotkey flips it on another thread at any point in the frame, so
    // it can read "closed" in a frame where the window was still drawn and ReShade still blocked. What counts is
    // whether ReShade blocked in this frame's draw_gui.
    const bool drawn = s_dc_window_drawn.exchange(false, std::memory_order_relaxed);
    return s_reshade_overlay_open.load(std::memory_order_relaxed) || drawn;
}

// Real foreground window, not g_app_in_background: that one lags a monitoring tick and the debug pipe can fake it, and
// the cursor belongs to whatever program the user is really in. Only "host focus foreground+cursor" (3) fakes it here.
static bool GameOwnsRealForeground() {
    if (g_debug_focus_spoof.load(std::memory_order_relaxed) == 3) return true;
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow_Direct(), &pid);
    return pid == GetCurrentProcessId();
}

void ApplyCursorLock(bool app_in_background) {
    app_in_background = app_in_background || !GameOwnsRealForeground();
    if (settings::g_mainTabSettings.clip_cursor_enabled.GetValue()) {
        if (app_in_background) {
            ReleaseOwnedClipCursor();
            // Set cursor to default arrow when moving to background
            SetCursor_Direct(LoadCursor(nullptr, IDC_ARROW));
        } else {
            ClipCursorToGameWindow();
        }
    } else if (settings::g_mainTabSettings.unclip_cursor_enabled.GetValue()) {
        ReleaseOwnedClipCursor();
    } else if (app_in_background) {
        ReleaseOwnedClipCursor();
    } else {
        // Game default: drop a window clip we may have applied, then re-apply what the game itself asked for.
        ReleaseOwnedClipCursor();
        RestoreClipCursor();
    }
}

// The clip is system-wide: with several games running, another instance may own it. Release only if the current
// clip is ours (applied by us, the game's last rectangle, or the game window rectangle).
void ReleaseOwnedClipCursor() {
    CALL_GUARD_NO_TS();
    RECT current{};
    if (!GetClipCursor(&current)) {
        return;
    }
    // No clip: the rectangle is the whole virtual screen.
    const RECT screen = VirtualScreenRect();
    AcquireSRWLockExclusive(&s_clip_lock);
    if (SameRect(current, screen)) {
        s_applied_clip_cursor = RECT{};
        ReleaseSRWLockExclusive(&s_clip_lock);
        return;
    }
    // Ours only if we have a clip in force and it is still the system clip. Rectangles that merely match (the game
    // window, the game's last request) are not enough: another instance may have clipped to the same coordinates.
    // Exception: the game's last rectangle after ReShade blocked input for us (ReShade restored it, not the detour).
    RECT game_clip{};
    const bool restored_by_reshade = s_reshade_restores_game_clip
                                     && IntersectRect(&game_clip, &s_last_clip_cursor, &screen) != FALSE
                                     && SameRect(current, game_clip);
    if (!restored_by_reshade && (!NonEmptyRect(s_applied_clip_cursor) || !SameRect(current, s_applied_clip_cursor))) {
        const RECT ours = s_applied_clip_cursor;
        ReleaseSRWLockExclusive(&s_clip_lock);
        LogInfo("ReleaseOwnedClipCursor: clip (%ld,%ld)-(%ld,%ld) not ours (ours (%ld,%ld)-(%ld,%ld)), not released",
                current.left, current.top, current.right, current.bottom, ours.left, ours.top, ours.right,
                ours.bottom);
        return;
    }
    LogInfo("ReleaseOwnedClipCursor: released our clip (%ld,%ld)-(%ld,%ld)", current.left, current.top, current.right,
            current.bottom);
    ClipCursor_Direct(nullptr);
    // We no longer own a clip. s_last_clip_cursor (the game's request) is kept so focus regain can restore it.
    s_applied_clip_cursor = RECT{};
    s_reshade_restores_game_clip = false;
    ReleaseSRWLockExclusive(&s_clip_lock);
}

bool MoveGameClipWithWindow(HWND hwnd) {
    RECT clip, from;
    {
        utils::SRWLockShared lock(s_clip_lock);
        clip = s_last_clip_cursor;
        from = s_clip_client;
    }
    WINDOWINFO info{sizeof(info)};
    if (!NonEmptyRect(clip) || !NonEmptyRect(from) || IsIconic(hwnd) || !GetWindowInfo(hwnd, &info)
        || SameRect(info.rcClient, from) || !NonEmptyRect(info.rcClient)) {
        return false;
    }
    const RECT& to = info.rcClient;
    const auto x = [&](LONG v) { return to.left + MulDiv(v - from.left, to.right - to.left, from.right - from.left); };
    const auto y = [&](LONG v) { return to.top + MulDiv(v - from.top, to.bottom - to.top, from.bottom - from.top); };
    RECT moved{x(clip.left), y(clip.top), x(clip.right), y(clip.bottom)};
    moved.right = (std::max)(moved.right, moved.left + 1);
    moved.bottom = (std::max)(moved.bottom, moved.top + 1);
    ReleaseOwnedClipCursor();  // knows our lock by the old area
    {
        utils::SRWLockExclusive lock(s_clip_lock);
        if (!SameRect(s_last_clip_cursor, clip)) return false;  // the game has just asked for another one
        s_last_clip_cursor = moved;
        s_clip_client = to;
    }
    LogInfo("%s: the game's mouse lock moved with its window: (%ld,%ld)-(%ld,%ld) to (%ld,%ld)-(%ld,%ld)", "Cursor lock", clip.left,
            clip.top, clip.right, clip.bottom, moved.left, moved.top, moved.right, moved.bottom);
    return true;
}

// Lock to window: no clip is in force any more, another program freed the cursor. A clip of somebody else stays.
bool IsWindowClipLost(const RECT& client) {
    const RECT screen = VirtualScreenRect();
    RECT now{}, wanted{};
    return GetClipCursor(&now) && SameRect(now, screen) && IntersectRect(&wanted, &client, &screen)
           && !SameRect(wanted, screen);
}

// Function to clip cursor to game window rectangle
void ClipCursorToGameWindow() {
    CALL_GUARD_NO_TS();
    HWND hwnd = g_last_swapchain_hwnd.load();
    if (hwnd != nullptr && IsWindow(hwnd)) {
        // Client area in screen coordinates: the title bar and borders are not part of the game.
        WINDOWINFO info{sizeof(info)};
        if (GetWindowInfo(hwnd, &info)) {
            RECT window_rect = info.rcClient;
            AcquireSRWLockExclusive(&s_clip_lock);
            // A smaller area of the game counts, a larger one does not let the cursor out.
            if (RECT both{}; NonEmptyRect(s_last_clip_cursor) && IntersectRect(&both, &window_rect, &s_last_clip_cursor)) {
                window_rect = both;
            }
            RecordAppliedClipLocked(ClipCursor_Direct(&window_rect), &window_rect);
            ReleaseSRWLockExclusive(&s_clip_lock);
            LogInfo("ClipCursorToGameWindow: Clipped cursor to game client rect (%ld,%ld) to (%ld,%ld)",
                    window_rect.left, window_rect.top, window_rect.right, window_rect.bottom);
        }
    }
}

// Hooked ClipCursor function
BOOL WINAPI ClipCursor_Detour(const RECT* lpRect) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ClipCursor].increment_total();

    // Remember what the game asked for (even when we swallow it below) so Game default / focus regain can re-apply
    // it. While ReShade blocks the mouse (overlay or DC window open, or we asked it to via block_input_next_frame) it
    // calls ClipCursor(nullptr) itself and rewrites the game's rectangle to nullptr; depending on hook order those calls
    // reach this detour. A nullptr then is not the game's request, so it must not wipe the remembered rectangle.
    if (lpRect != nullptr || !(ReShadeControlsCursor() || ShouldBlockMouseInput())) {
        const RECT client = ClientAreaAround(lpRect);
        AcquireSRWLockExclusive(&s_clip_lock);
        s_last_clip_cursor = (lpRect != nullptr) ? *lpRect : RECT{};
        s_clip_client = client;
        ReleaseSRWLockExclusive(&s_clip_lock);
    }

    // Test setting: Block ClipCursor
    if (settings::g_experimentalTabSettings.test_block_mouse_clipcursor.GetValue()) {
        return TRUE;  // Block cursor clipping
    }

    // supress clip cursor if enabled
    if (settings::g_mainTabSettings.clip_cursor_enabled.GetValue()) {
        return TRUE;
    }
    if (ShouldBlockMouseInput() || settings::g_mainTabSettings.unclip_cursor_enabled.GetValue()) {
        // Only release a clip that is ours; another game instance may own the system-wide clip.
        ReleaseOwnedClipCursor();
        return TRUE;
    }
    // With Continue Rendering the game believes it still has focus and keeps clipping (Styx). The rectangle is remembered
    // above and applied on focus regain (ApplyCursorLock). When it frees the cursor, only its own clip goes: Windows has
    // one for all programs.
    if (!GameOwnsRealForeground()) {
        ReleaseOwnedClipCursor();
        return TRUE;
    }
    g_hook_stats[HOOK_ClipCursor].increment_unsuppressed();
    // Call original function
    AcquireSRWLockExclusive(&s_clip_lock);
    const BOOL result = ClipCursor_Original != nullptr ? ClipCursor_Original(lpRect) : ClipCursor(lpRect);
    RecordAppliedClipLocked(result, lpRect);
    ReleaseSRWLockExclusive(&s_clip_lock);
    return result;
}

// Hooked GetCursorPos function
BOOL WINAPI GetCursorPos_Detour(LPPOINT lpPoint) {
    CALL_GUARD_NO_TS();
    if (lpPoint == nullptr) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    // Track total calls
    g_hook_stats[HOOK_GetCursorPos].increment_total();

    // Test setting: Block GetCursorPos
    if (settings::g_experimentalTabSettings.test_block_mouse_getcursorpos.GetValue() && lpPoint != nullptr) {
        *lpPoint = s_last_cursor_position;
        ApplyTranslateMousePositionToCursorPos(lpPoint);  // Spoof for translate-mouse-position feature
        return TRUE;
    }

    // If mouse input blocking is enabled, return last known cursor position
    if (ShouldBlockMouseInput() && lpPoint != nullptr) {
        *lpPoint = s_last_cursor_position;
        ApplyTranslateMousePositionToCursorPos(lpPoint);  // Spoof for translate-mouse-position feature
        return TRUE;
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_GetCursorPos].increment_unsuppressed();

    // Call original function
    BOOL result = GetCursorPos_Original ? GetCursorPos_Original(lpPoint) : GetCursorPos(lpPoint);

    // Update last known cursor position
    if (result && lpPoint != nullptr) {
        s_last_cursor_position = *lpPoint;
        // Spoof GetCursorPos for translate-mouse-position: return render-space coords when cursor over game window
        ApplyTranslateMousePositionToCursorPos(lpPoint);
    }

    return result;
}

// Hooked SetCursorPos function
BOOL WINAPI SetCursorPos_Detour(int X, int Y) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_SetCursorPos].increment_total();

    // Update last known cursor position
    s_last_cursor_position.x = X;
    s_last_cursor_position.y = Y;

    // Test setting: Block SetCursorPos
    if (settings::g_experimentalTabSettings.test_block_mouse_setcursorpos.GetValue()) {
        return TRUE;  // Block the cursor position change
    }

    // Blocked input, or a background game that believes it has focus (Continue Rendering): leave the cursor alone
    if (ShouldBlockMouseInput() || !GameOwnsRealForeground()) {
        return TRUE;  // Block the cursor position change
    } else {
        g_hook_stats[HOOK_SetCursorPos].increment_unsuppressed();
    }

    // Call original function
    return SetCursorPos_Original ? SetCursorPos_Original(X, Y) : SetCursorPos(X, Y);
}

// Hooked GetKeyState function
SHORT WINAPI GetKeyState_Detour(int vKey) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetKeyState].increment_total();
    if (vKey >= 0 && vKey < 256 && g_injected_keys_down[vKey].load(std::memory_order_relaxed))
        return static_cast<SHORT>(0x8000);

    // Exclusive key groups: Check if key should be suppressed
    if (exclusive_key_groups::ShouldSuppressKey(vKey)) {
        return 0;  // Suppress key due to exclusive group
    }

    // Test settings: Block GetKeyState for keyboard or mouse
    if (settings::g_experimentalTabSettings.test_block_keyboard_getkeystate.GetValue()
        && (vKey >= 0x08 && vKey <= 0xFF)) {
        return 0;  // Block keyboard input
    }
    if (settings::g_experimentalTabSettings.test_block_mouse_getkeystate.GetValue()
        && (vKey >= VK_LBUTTON && vKey <= VK_XBUTTON2)) {
        return 0;  // Block mouse input
    }

    // If input blocking is enabled, return 0 for all keys
    if (ShouldBlockKeyboardInput() && (vKey >= 0x08 && vKey <= 0xFF)) {
        return 0;  // Block input
    }
    if (ShouldBlockMouseInput() && (vKey >= VK_LBUTTON && vKey <= VK_XBUTTON2)) {
        return 0;  // Block input
    }

    // Track unsuppressed calls
    g_hook_stats[HOOK_GetKeyState].increment_unsuppressed();

    // Call original function
    SHORT result = GetKeyState_Original ? GetKeyState_Original(vKey) : GetKeyState(vKey);

    // If key is down, mark it in exclusive groups
    if ((result & 0x8000) != 0) {
        exclusive_key_groups::MarkKeyDown(vKey);
    } else {
        exclusive_key_groups::MarkKeyUp(vKey);
    }

    return result;
}

// Hooked GetAsyncKeyState function
SHORT WINAPI GetAsyncKeyState_Detour(int vKey) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetAsyncKeyState].increment_total();
    if (vKey >= 0 && vKey < 256 && g_injected_keys_down[vKey].load(std::memory_order_relaxed))
        return static_cast<SHORT>(0x8000);

    // Exclusive key groups: Check if key should be suppressed
    if (exclusive_key_groups::ShouldSuppressKey(vKey)) {
        return 0;  // Suppress key due to exclusive group
    }

    // Test settings: Block GetAsyncKeyState for keyboard or mouse
    if (settings::g_experimentalTabSettings.test_block_keyboard_getasynckeystate.GetValue()
        && (vKey >= 0x08 && vKey <= 0xFF)) {
        return 0;  // Block keyboard input
    }
    if (settings::g_experimentalTabSettings.test_block_mouse_getkeystate.GetValue()
        && (vKey >= VK_LBUTTON && vKey <= VK_XBUTTON2)) {
        return 0;  // Block mouse input
    }

    // If input blocking is enabled, return 0 for all keys
    if (ShouldBlockKeyboardInput() && (vKey < VK_LBUTTON || vKey > VK_XBUTTON2)) {
        return 0;  // Block input
    }
    if (ShouldBlockMouseInput() && (vKey >= VK_LBUTTON && vKey <= VK_XBUTTON2)) {
        return 0;  // Block input
    }

    // Track unsuppressed calls
    g_hook_stats[HOOK_GetAsyncKeyState].increment_unsuppressed();

    // Call original function
    SHORT result = GetAsyncKeyState_Direct(vKey);

    // If key is down, mark it in exclusive groups
    if ((result & 0x8000) != 0) {
        exclusive_key_groups::MarkKeyDown(vKey);
    } else {
        exclusive_key_groups::MarkKeyUp(vKey);
    }

    return result;
}

// Hooked SetWindowsHookExA function
HHOOK WINAPI SetWindowsHookExA_Detour(int idHook, HOOKPROC lpfn, HINSTANCE hmod, DWORD dwThreadId) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_SetWindowsHookExA].increment_total();

    // Call original function first
    HHOOK result = SetWindowsHookExA_Original ? SetWindowsHookExA_Original(idHook, lpfn, hmod, dwThreadId)
                                              : SetWindowsHookExA(idHook, lpfn, hmod, dwThreadId);

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_SetWindowsHookExA].increment_unsuppressed();

    // Log hook installation for debugging
    if (result != nullptr) {
        LogInfo("SetWindowsHookExA installed: idHook=%d, hmod=0x%p, dwThreadId=%lu", idHook, hmod, dwThreadId);
    }

    return result;
}

// Hooked SetWindowsHookExW function
HHOOK WINAPI SetWindowsHookExW_Detour(int idHook, HOOKPROC lpfn, HINSTANCE hmod, DWORD dwThreadId) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_SetWindowsHookExW].increment_total();

    // Call original function first
    HHOOK result = SetWindowsHookExW_Original ? SetWindowsHookExW_Original(idHook, lpfn, hmod, dwThreadId)
                                              : SetWindowsHookExW(idHook, lpfn, hmod, dwThreadId);

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_SetWindowsHookExW].increment_unsuppressed();

    // Log hook installation for debugging
    if (result != nullptr) {
        LogInfo("SetWindowsHookExW installed: idHook=%d, hmod=0x%p, dwThreadId=%lu", idHook, hmod, dwThreadId);
    }

    return result;
}

// Hooked UnhookWindowsHookEx function
BOOL WINAPI UnhookWindowsHookEx_Detour(HHOOK hhk) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_UnhookWindowsHookEx].increment_total();

    // Log hook removal for debugging
    LogInfo("UnhookWindowsHookEx called: hhk=0x%p", hhk);

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_UnhookWindowsHookEx].increment_unsuppressed();

    // Call original function
    return UnhookWindowsHookEx_Original ? UnhookWindowsHookEx_Original(hhk) : UnhookWindowsHookEx(hhk);
}

// Only released buttons are left, so that none gets stuck. The same report can have movement and pressed buttons too.
static void NeutralizeRawMouse(RAWMOUSE& mouse) {
    const USHORT released = mouse.usButtonFlags
                            & (RI_MOUSE_LEFT_BUTTON_UP | RI_MOUSE_RIGHT_BUTTON_UP | RI_MOUSE_MIDDLE_BUTTON_UP
                               | RI_MOUSE_BUTTON_4_UP | RI_MOUSE_BUTTON_5_UP);
    mouse = {};
    mouse.usButtonFlags = released;
}

// Hooked GetRawInputBuffer function
UINT WINAPI GetRawInputBuffer_Detour(PRAWINPUT pData, PUINT pcbSize, UINT cbSizeHeader) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetRawInputBuffer].increment_total();

    // Call original function first
    UINT result = GetRawInputBuffer_Original ? GetRawInputBuffer_Original(pData, pcbSize, cbSizeHeader)
                                             : GetRawInputBuffer(pData, pcbSize, cbSizeHeader);

    // If input blocking is enabled and we got data, replace it
    if (result > 0 && result != static_cast<UINT>(-1) && pData != nullptr && pcbSize != nullptr) {
        // Replace blocked input data with harmless data
        PRAWINPUT current = pData;
        UINT processed_count = 0;

        for (UINT i = 0; i < result; ++i) {
            // CRITICAL: Save the original size BEFORE any modifications
            // This size is needed to correctly advance to the next RAWINPUT block
            const UINT original_size = current->header.dwSize;

            // When Continue Rendering is on, rewrite RIM_INPUTSINK -> RIM_INPUT so gamepad raw input is not seen as
            // background
            if (settings::g_advancedTabSettings.continue_rendering.GetValue()
                && current->header.wParam == RIM_INPUTSINK) {
                current->header.wParam = RIM_INPUT;
            }

            // Validate that we have a valid size (safety check)
            if (original_size < sizeof(RAWINPUTHEADER) || original_size > 1024) {
                // Invalid size, skip this block to avoid crash
                LogError("GetRawInputBuffer: Invalid dwSize %u, skipping block", original_size);
                break;
            }

            // Check if this input should be replaced
            bool should_replace = false;

            // Test settings: Block raw input for keyboard or mouse
            bool test_block_keyboard = settings::g_experimentalTabSettings.test_block_keyboard_rawinput.GetValue();
            bool test_block_mouse = settings::g_experimentalTabSettings.test_block_mouse_rawinput.GetValue();

            // Exclusive key groups: Check if keyboard key should be suppressed
            if (current->header.dwType == RIM_TYPEKEYBOARD
                && !(current->data.keyboard.Flags & RI_KEY_BREAK)) {  // Key DOWN event
                int vKey = current->data.keyboard.VKey;
                if (exclusive_key_groups::ShouldSuppressKey(vKey)) {
                    should_replace = true;  // Suppress key due to exclusive group
                } else {
                    // Mark key as down in exclusive groups
                    exclusive_key_groups::MarkKeyDown(vKey);
                }
            } else if (current->header.dwType == RIM_TYPEKEYBOARD
                       && (current->data.keyboard.Flags & RI_KEY_BREAK)) {  // Key UP event
                int vKey = current->data.keyboard.VKey;
                exclusive_key_groups::MarkKeyUp(vKey);
            }

            if (current->header.dwType == RIM_TYPEKEYBOARD && (test_block_keyboard || ShouldBlockKeyboardInput())) {
                should_replace = true;  // Replace all keyboard input
            } else if (current->header.dwType == RIM_TYPEMOUSE && (test_block_mouse || ShouldBlockMouseInput())) {
                should_replace = true;  // Replace all mouse input
            }

            // If should be replaced, replace with harmless data
            if (should_replace) {
                if (current->header.dwType == RIM_TYPEKEYBOARD) {
                    // Only block key DOWN events, allow UP events to clear stuck keys
                    if (current->data.keyboard.Flags & RI_KEY_BREAK) {
                        // This is a key UP event, don't block it
                        should_replace = false;
                    } else {
                        // This is a key DOWN event, block it by replacing with neutral data
                        current->header.dwType = RIM_TYPEKEYBOARD;
                        // Preserve original size - don't modify it
                        current->data.keyboard.MakeCode = 0;  // No scan code
                        current->data.keyboard.Flags = 0;     // Neutral flags - no key event
                        current->data.keyboard.Reserved = 0;
                        current->data.keyboard.VKey = 0;     // No virtual key
                        current->data.keyboard.Message = 0;  // No message
                        current->data.keyboard.ExtraInformation = 0;
                    }
                } else if (current->header.dwType == RIM_TYPEMOUSE) {
                    NeutralizeRawMouse(current->data.mouse);
                }
            }

            // Move to next input using the ORIGINAL size (before any modifications)
            // Align to 8-byte boundary (required for RAWINPUT structures)
            UINT aligned_size = (original_size + 7) & ~7;
            current = (PRAWINPUT)((PBYTE)current + aligned_size);
            processed_count++;
        }

        // Track unsuppressed calls (data was processed/replaced)
        g_hook_stats[HOOK_GetRawInputBuffer].increment_unsuppressed();

        // Log occasionally for debugging
        static std::atomic<int> replace_counter{0};
        int count = replace_counter.fetch_add(1);
        if (count % 1000 == 0) {
            LogInfo("Replaced raw input buffer: %u events processed", processed_count);
        }
    }

    return result;
}

// Hooked TranslateMessage function
BOOL WINAPI TranslateMessage_Detour(const MSG* lpMsg) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_TranslateMessage].increment_total();

    // Exclusive key groups: Check if keyboard message should be suppressed
    if (lpMsg != nullptr && (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN)
        && exclusive_key_groups::ShouldSuppressKey(static_cast<int>(lpMsg->wParam))) {
        // Don't translate suppressed messages
        return FALSE;
    }

    // If input blocking is enabled, don't translate messages that should be blocked
    if (lpMsg != nullptr) {
        // Check if this message should be suppressed
        if (ShouldSuppressMessage(lpMsg->hwnd, lpMsg->message)) {
            // Don't translate blocked messages
            return FALSE;
        }
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_TranslateMessage].increment_unsuppressed();

    // Call original function
    return TranslateMessage_Original ? TranslateMessage_Original(lpMsg) : TranslateMessage(lpMsg);
}

// Hooked DispatchMessageA function
LRESULT WINAPI DispatchMessageA_Detour(const MSG* lpMsg) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_DispatchMessageA].increment_total();

    // Exclusive key groups: Check if keyboard message should be suppressed
    if (lpMsg != nullptr && (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN)
        && exclusive_key_groups::ShouldSuppressKey(static_cast<int>(lpMsg->wParam))) {
        // Track suppressed message in history
        // Return 0 to indicate the message was "processed" (suppressed)
        return 0;
    }

    // If input blocking is enabled, don't dispatch messages that should be blocked
    if (lpMsg != nullptr) {
        // Check if this message should be suppressed
        if (ShouldSuppressMessage(lpMsg->hwnd, lpMsg->message)) {
            // Track suppressed message in history
            // Return 0 to indicate the message was "processed" (blocked)
            return 0;
        } else {
            // Track unsuppressed message in history
        }
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_DispatchMessageA].increment_unsuppressed();

    // Call original function
    return DispatchMessageA_Original ? DispatchMessageA_Original(lpMsg) : DispatchMessageA(lpMsg);
}

// Hooked DispatchMessageW function
LRESULT WINAPI DispatchMessageW_Detour(const MSG* lpMsg) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_DispatchMessageW].increment_total();

    // Exclusive key groups: Check if keyboard message should be suppressed
    if (lpMsg != nullptr && (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN)
        && exclusive_key_groups::ShouldSuppressKey(static_cast<int>(lpMsg->wParam))) {
        // Track suppressed message in history
        // Return 0 to indicate the message was "processed" (suppressed)
        return 0;
    }

    // If input blocking is enabled, don't dispatch messages that should be blocked
    if (lpMsg != nullptr) {
        // Check if this message should be suppressed
        if (ShouldSuppressMessage(lpMsg->hwnd, lpMsg->message)) {
            // Track suppressed message in history
            // Return 0 to indicate the message was "processed" (blocked)
            return 0;
        } else {
            // Track unsuppressed message in history
        }
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_DispatchMessageW].increment_unsuppressed();

    // Call original function
    return DispatchMessageW_Original ? DispatchMessageW_Original(lpMsg) : DispatchMessageW(lpMsg);
}

// Hooked GetRawInputData function
UINT WINAPI GetRawInputData_Detour(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize,
                                   UINT cbSizeHeader) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetRawInputData].increment_total();

    // Call original function first
    UINT result = GetRawInputData_Original
                      ? GetRawInputData_Original(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader)
                      : GetRawInputData(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader);

    // If we got data, rewrite RIM_INPUTSINK -> RIM_INPUT when Continue Rendering is on,
    // so the game does not see "background" in the RAWINPUT buffer (it reads header.wParam).
    if (result != UINT(-1) && pData != nullptr && pcbSize != nullptr && *pcbSize >= sizeof(RAWINPUTHEADER)) {
        if (uiCommand == RID_INPUT) {
            RAWINPUT* rawInput = static_cast<RAWINPUT*>(pData);
            if (rawInput->header.wParam == RIM_INPUTSINK
                && settings::g_advancedTabSettings.continue_rendering.GetValue()) {
                rawInput->header.wParam = RIM_INPUT;
            }
        }
    }

    // If input blocking is enabled and we got data, filter it
    if (result != UINT(-1) && pData != nullptr && pcbSize != nullptr) {
        // For raw input data, we need to check if it's keyboard or mouse input
        if (uiCommand == RID_INPUT) {
            RAWINPUT* rawInput = static_cast<RAWINPUT*>(pData);

            // Exclusive key groups: Check if keyboard key should be suppressed
            if (rawInput->header.dwType == RIM_TYPEKEYBOARD
                && !(rawInput->data.keyboard.Flags & RI_KEY_BREAK)) {  // Key DOWN event
                int vKey = rawInput->data.keyboard.VKey;
                if (exclusive_key_groups::ShouldSuppressKey(vKey)) {
                    // Suppress key due to exclusive group - replace with neutral data
                    rawInput->data.keyboard.MakeCode = 0;
                    rawInput->data.keyboard.Flags = 0;
                    rawInput->data.keyboard.Reserved = 0;
                    rawInput->data.keyboard.VKey = 0;
                    rawInput->data.keyboard.Message = 0;
                    rawInput->data.keyboard.ExtraInformation = 0;
                } else {
                    // Mark key as down in exclusive groups
                    exclusive_key_groups::MarkKeyDown(vKey);
                }
            } else if (rawInput->header.dwType == RIM_TYPEKEYBOARD
                       && (rawInput->data.keyboard.Flags & RI_KEY_BREAK)) {  // Key UP event
                int vKey = rawInput->data.keyboard.VKey;
                exclusive_key_groups::MarkKeyUp(vKey);
            }

            // Test settings: Block raw input for keyboard or mouse
            bool test_block_keyboard = settings::g_experimentalTabSettings.test_block_keyboard_rawinput.GetValue();
            bool test_block_mouse = settings::g_experimentalTabSettings.test_block_mouse_rawinput.GetValue();

            // Only block DOWN events, allow UP events to clear stuck keys/buttons
            if (rawInput->header.dwType == RIM_TYPEKEYBOARD && (test_block_keyboard || ShouldBlockKeyboardInput())) {
                // Only block key DOWN events, allow UP events to clear stuck keys
                if (rawInput->data.keyboard.Flags & RI_KEY_BREAK) {
                    // This is a key UP event, don't block it - let it pass through
                } else {
                    // This is a key DOWN event, block it by replacing with neutral data
                    rawInput->header.dwType = RIM_TYPEKEYBOARD;
                    //  rawInput->header.dwSize = sizeof(RAWINPUT);
                    rawInput->data.keyboard.MakeCode = 0;  // No scan code
                    rawInput->data.keyboard.Flags = 0;     // Neutral flags - no key event
                    rawInput->data.keyboard.Reserved = 0;
                    rawInput->data.keyboard.VKey = 0;     // No virtual key
                    rawInput->data.keyboard.Message = 0;  // No message
                    rawInput->data.keyboard.ExtraInformation = 0;
                }
            } else if (rawInput->header.dwType == RIM_TYPEMOUSE && (test_block_mouse || ShouldBlockMouseInput())) {
                NeutralizeRawMouse(rawInput->data.mouse);
            } else {
                g_hook_stats[HOOK_GetRawInputData].increment_unsuppressed();
            }

            // Track unsuppressed calls (data was processed/replaced)
        }
    }
    return result;
}

// Hooked DefRawInputProc function
LRESULT WINAPI DefRawInputProc_Detour(PRAWINPUT paRawInput, INT nInput, UINT cbSizeHeader) {
    CALL_GUARD_NO_TS();
    g_hook_stats[HOOK_DefRawInputProc].increment_total();

    // Check if we should block raw input processing
    bool should_block = false;

    if (paRawInput != nullptr && nInput > 0) {
        for (INT i = 0; i < nInput; ++i) {
            PRAWINPUT current = &paRawInput[i];

            if (current->header.dwType == RIM_TYPEKEYBOARD && ShouldBlockKeyboardInput()) {
                should_block = true;
                break;
            } else if (current->header.dwType == RIM_TYPEMOUSE && ShouldBlockMouseInput()) {
                should_block = true;
                break;
            }
        }
    }

    if (should_block) {
        // Return 0 to indicate the message was processed (blocked)
        return 0;
    }

    // Call original function
    LRESULT result = DefRawInputProc_Original ? DefRawInputProc_Original(paRawInput, nInput, cbSizeHeader)
                                              : ::DefRawInputProc(&paRawInput, nInput, cbSizeHeader);

    g_hook_stats[HOOK_DefRawInputProc].increment_unsuppressed();
    return result;
}

// Hooked VkKeyScan function
SHORT WINAPI VkKeyScan_Detour(CHAR ch) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_VkKeyScan].increment_total();

    // If keyboard input blocking is enabled, return -1 to indicate no virtual key found
    if (ShouldBlockKeyboardInput()) {
        return -1;  // No virtual key found
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_VkKeyScan].increment_unsuppressed();

    // Call original function
    return VkKeyScan_Original ? VkKeyScan_Original(ch) : VkKeyScan(ch);
}

// Hooked VkKeyScanEx function
SHORT WINAPI VkKeyScanEx_Detour(CHAR ch, HKL dwhkl) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_VkKeyScanEx].increment_total();

    // If keyboard input blocking is enabled, return -1 to indicate no virtual key found
    if (ShouldBlockKeyboardInput()) {
        return -1;  // No virtual key found
    } else {
        g_hook_stats[HOOK_VkKeyScanEx].increment_unsuppressed();
    }

    // Call original function
    return VkKeyScanEx_Original ? VkKeyScanEx_Original(ch, dwhkl) : VkKeyScanEx(ch, dwhkl);
}

// Hooked ToAscii function
int WINAPI ToAscii_Detour(UINT uVirtKey, UINT uScanCode, const BYTE* lpKeyState, LPWORD lpChar, UINT uFlags) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ToAscii].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no character generated
    if (ShouldBlockKeyboardInput()) {
        return 0;  // No character generated
    }

    // Track unsuppressed calls (when we call the original function)
    g_hook_stats[HOOK_ToAscii].increment_unsuppressed();

    // Call original function
    return ToAscii_Original ? ToAscii_Original(uVirtKey, uScanCode, lpKeyState, lpChar, uFlags)
                            : ToAscii(uVirtKey, uScanCode, lpKeyState, lpChar, uFlags);
}

// Hooked ToAsciiEx function
int WINAPI ToAsciiEx_Detour(UINT uVirtKey, UINT uScanCode, const BYTE* lpKeyState, LPWORD lpChar, UINT uFlags,
                            HKL dwhkl) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ToAsciiEx].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no character generated
    if (ShouldBlockKeyboardInput()) {
        return 0;  // No character generated
    } else {
        g_hook_stats[HOOK_ToAsciiEx].increment_unsuppressed();
    }

    // Call original function
    return ToAsciiEx_Original ? ToAsciiEx_Original(uVirtKey, uScanCode, lpKeyState, lpChar, uFlags, dwhkl)
                              : ToAsciiEx(uVirtKey, uScanCode, lpKeyState, lpChar, uFlags, dwhkl);
}

// Hooked ToUnicode function
int WINAPI ToUnicode_Detour(UINT wVirtKey, UINT wScanCode, const BYTE* lpKeyState, LPWSTR pwszBuff, int cchBuff,
                            UINT wFlags) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ToUnicode].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no character generated
    if (ShouldBlockKeyboardInput()) {
        return 0;  // No character generated
    } else {
        g_hook_stats[HOOK_ToUnicode].increment_unsuppressed();
    }

    // Call original function
    return ToUnicode_Original ? ToUnicode_Original(wVirtKey, wScanCode, lpKeyState, pwszBuff, cchBuff, wFlags)
                              : ToUnicode(wVirtKey, wScanCode, lpKeyState, pwszBuff, cchBuff, wFlags);
}

// Hooked ToUnicodeEx function
int WINAPI ToUnicodeEx_Detour(UINT wVirtKey, UINT wScanCode, const BYTE* lpKeyState, LPWSTR pwszBuff, int cchBuff,
                              UINT wFlags, HKL dwhkl) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ToUnicodeEx].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no character generated
    if (ShouldBlockKeyboardInput()) {
        return 0;  // No character generated
    } else {
        g_hook_stats[HOOK_ToUnicodeEx].increment_unsuppressed();
    }

    // Call original function
    return ToUnicodeEx_Original
               ? ToUnicodeEx_Original(wVirtKey, wScanCode, lpKeyState, pwszBuff, cchBuff, wFlags, dwhkl)
               : ToUnicodeEx(wVirtKey, wScanCode, lpKeyState, pwszBuff, cchBuff, wFlags, dwhkl);
}

// Hooked GetKeyNameTextA function
int WINAPI GetKeyNameTextA_Detour(LONG lParam, LPSTR lpString, int cchSize) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetKeyNameTextA].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no key name
    if (ShouldBlockKeyboardInput()) {
        HWND gameWindow = GetGameWindow();
        if (gameWindow != nullptr) {
            if (lpString != nullptr && cchSize > 0) {
                lpString[0] = '\0';  // Empty string
            }
            return 0;  // No key name
        }
    } else {
        g_hook_stats[HOOK_GetKeyNameTextA].increment_unsuppressed();
    }

    // Call original function
    return GetKeyNameTextA_Original ? GetKeyNameTextA_Original(lParam, lpString, cchSize)
                                    : GetKeyNameTextA(lParam, lpString, cchSize);
}

// Hooked GetKeyNameTextW function
int WINAPI GetKeyNameTextW_Detour(LONG lParam, LPWSTR lpString, int cchSize) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_GetKeyNameTextW].increment_total();

    // If keyboard input blocking is enabled, return 0 to indicate no key name
    if (ShouldBlockKeyboardInput()) {
        if (lpString != nullptr && cchSize > 0) {
            lpString[0] = L'\0';  // Empty string
        }
        return 0;  // No key name
    } else {
        g_hook_stats[HOOK_GetKeyNameTextW].increment_unsuppressed();
    }

    // Call original function
    return GetKeyNameTextW_Original ? GetKeyNameTextW_Original(lParam, lpString, cchSize)
                                    : GetKeyNameTextW(lParam, lpString, cchSize);
}

// Hooked SendInput function
UINT WINAPI SendInput_Detour(UINT nInputs, LPINPUT pInputs, int cbSize) {
    CALL_GUARD_NO_TS();
    if (nInputs > 0 && pInputs == nullptr) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    // Track total calls
    g_hook_stats[HOOK_SendInput].increment_total();

    // Test setting: Block SendInput for keyboard
    bool test_block = settings::g_experimentalTabSettings.test_block_keyboard_sendinput.GetValue();

    // If keyboard input blocking is enabled, selectively block DOWN events
    if ((test_block || ShouldBlockKeyboardInput()) && pInputs != nullptr) {
        UINT allowed_inputs = 0;

        // Filter inputs - only allow UP events to pass through
        for (UINT i = 0; i < nInputs; ++i) {
            bool should_block = false;

            if (pInputs[i].type == INPUT_KEYBOARD) {
                int vKey = pInputs[i].ki.wVk;
                // Exclusive key groups: Check if key should be suppressed
                if (!(pInputs[i].ki.dwFlags & KEYEVENTF_KEYUP) && exclusive_key_groups::ShouldSuppressKey(vKey)) {
                    should_block = true;  // Suppress key due to exclusive group
                } else if (!(pInputs[i].ki.dwFlags & KEYEVENTF_KEYUP)) {
                    // Key DOWN event - mark in exclusive groups
                    exclusive_key_groups::MarkKeyDown(vKey);
                } else {
                    // Key UP event - mark in exclusive groups
                    exclusive_key_groups::MarkKeyUp(vKey);
                }

                // Block key DOWN events, allow UP events (for input blocking)
                if (!(pInputs[i].ki.dwFlags & KEYEVENTF_KEYUP) && (test_block || ShouldBlockKeyboardInput())) {
                    should_block = true;  // This is a key DOWN event
                }
            } else if (pInputs[i].type == INPUT_MOUSE) {
                // Block mouse DOWN events, allow UP events
                if (pInputs[i].mi.dwFlags
                    & (MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_RIGHTDOWN | MOUSEEVENTF_MIDDLEDOWN | MOUSEEVENTF_XDOWN
                       | MOUSEEVENTF_MOVE | MOUSEEVENTF_WHEEL | MOUSEEVENTF_HWHEEL | MOUSEEVENTF_ABSOLUTE)) {
                    should_block = true;  // This is a mouse DOWN event
                }
            }

            if (!should_block) {
                // This is an UP event or non-input type, allow it through
                if (allowed_inputs != i) {
                    pInputs[allowed_inputs] = pInputs[i];  // Move to front of array
                }
                allowed_inputs++;
            }
        }

        if (allowed_inputs == 0) {
            // All inputs were blocked
            static std::atomic<int> block_counter{0};
            int count = block_counter.fetch_add(1);
            if (count % 100 == 0) {
                LogInfo("Blocked all SendInput: nInputs=%u", nInputs);
            }
            return 0;
        } else if (allowed_inputs < nInputs) {
            // Some inputs were blocked, some allowed
            static std::atomic<int> filter_counter{0};
            int count = filter_counter.fetch_add(1);
            if (count % 100 == 0) {
                LogInfo("Filtered SendInput: %u/%u inputs allowed", allowed_inputs, nInputs);
            }
            nInputs = allowed_inputs;  // Update count to only process allowed inputs
        }
    } else {
        g_hook_stats[HOOK_SendInput].increment_unsuppressed();
    }

    // Call original function with potentially filtered inputs
    return SendInput_Original ? SendInput_Original(nInputs, pInputs, cbSize) : SendInput(nInputs, pInputs, cbSize);
}

// Hooked keybd_event function
void WINAPI keybd_event_Detour(BYTE bVk, BYTE bScan, DWORD dwFlags, ULONG_PTR dwExtraInfo) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_keybd_event].increment_total();

    // Exclusive key groups: Check if key should be suppressed
    if (!(dwFlags & KEYEVENTF_KEYUP) && exclusive_key_groups::ShouldSuppressKey(bVk)) {
        // Suppress key DOWN event due to exclusive group
        return;  // Block keyboard DOWN event generation
    }

    // Test setting: Block keybd_event
    bool test_block = settings::g_experimentalTabSettings.test_block_keyboard_keybdevent.GetValue();

    // If keyboard input blocking is enabled, selectively block DOWN events
    if (test_block || ShouldBlockKeyboardInput()) {
        // Only block key DOWN events, allow UP events to clear stuck keys
        if (!(dwFlags & KEYEVENTF_KEYUP)) {
            // This is a key DOWN event, block it
            static std::atomic<int> block_counter{0};
            int count = block_counter.fetch_add(1);
            if (count % 100 == 0) {
                LogInfo("Blocked keybd_event DOWN: bVk=0x%02X, dwFlags=0x%08X", bVk, dwFlags);
            }
            return;  // Block keyboard DOWN event generation
        }
        // This is a key UP event, allow it through to clear stuck keys
    } else {
        g_hook_stats[HOOK_keybd_event].increment_unsuppressed();
    }

    // Update exclusive key groups state
    if (!(dwFlags & KEYEVENTF_KEYUP)) {
        exclusive_key_groups::MarkKeyDown(bVk);
    } else {
        exclusive_key_groups::MarkKeyUp(bVk);
    }

    // Call original function
    if (keybd_event_Original) {
        keybd_event_Original(bVk, bScan, dwFlags, dwExtraInfo);
    } else {
        keybd_event(bVk, bScan, dwFlags, dwExtraInfo);
    }
}

// Hooked mouse_event function
void WINAPI mouse_event_Detour(DWORD dwFlags, DWORD dx, DWORD dy, DWORD dwData, ULONG_PTR dwExtraInfo) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_mouse_event].increment_total();

    // Test setting: Block mouse_event
    bool test_block = settings::g_experimentalTabSettings.test_block_mouse_mouseevent.GetValue();

    // If mouse input blocking is enabled, selectively block DOWN events
    if (test_block || ShouldBlockMouseInput()) {
        // Only block mouse DOWN events, allow UP events to clear stuck buttons
        if (dwFlags
            & (MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_RIGHTDOWN | MOUSEEVENTF_MIDDLEDOWN | MOUSEEVENTF_XDOWN
               | MOUSEEVENTF_MOVE)) {
            // This is a mouse DOWN event, block it
            static std::atomic<int> block_counter{0};
            int count = block_counter.fetch_add(1);
            if (count % 100 == 0) {
                LogInfo("Blocked mouse_event DOWN: dwFlags=0x%08X, dx=%u, dy=%u", dwFlags, dx, dy);
            }
            return;  // Block mouse DOWN event generation
        }
        // This is a mouse UP event or movement, allow it through to clear stuck buttons
    } else {
        g_hook_stats[HOOK_mouse_event].increment_unsuppressed();
    }

    // Call original function
    if (mouse_event_Original) {
        mouse_event_Original(dwFlags, dx, dy, dwData, dwExtraInfo);
    } else {
        mouse_event(dwFlags, dx, dy, dwData, dwExtraInfo);
    }
}

// Hooked SetCapture function
HWND WINAPI SetCapture_Detour(HWND hWnd) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_SetCapture].increment_total();

    // Test setting: Block SetCapture
    if (settings::g_experimentalTabSettings.test_block_mouse_capture.GetValue() && hWnd != nullptr) {
        // Block capture by returning NULL
        return nullptr;
    }

    // Log the capture attempt (throttled to avoid log spam)
    LogDebugThrottled(5, "SetCapture_Detour: hWnd=0x%p", hWnd);

    // Call original function
    HWND result = SetCapture_Original ? SetCapture_Original(hWnd) : SetCapture(hWnd);

    // Track unsuppressed calls
    g_hook_stats[HOOK_SetCapture].increment_unsuppressed();

    return result;
}

// Hooked ReleaseCapture function
BOOL WINAPI ReleaseCapture_Detour() {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_ReleaseCapture].increment_total();

    // Log the release attempt (throttled to avoid log spam)
    LogDebugThrottled(5, "ReleaseCapture_Detour: called");

    // Call original function
    BOOL result = ReleaseCapture_Original ? ReleaseCapture_Original() : ReleaseCapture();

    // Track unsuppressed calls
    g_hook_stats[HOOK_ReleaseCapture].increment_unsuppressed();

    return result;
}

// Hooked MapVirtualKey function
UINT WINAPI MapVirtualKey_Detour(UINT uCode, UINT uMapType) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_MapVirtualKey].increment_total();

    // If keyboard input blocking is enabled, return 0 for virtual key mapping
    if (ShouldBlockKeyboardInput()) {
        return 0;  // Block virtual key mapping
    } else {
        g_hook_stats[HOOK_MapVirtualKey].increment_unsuppressed();
    }

    // Call original function
    return MapVirtualKey_Original ? MapVirtualKey_Original(uCode, uMapType) : MapVirtualKey(uCode, uMapType);
}

// Hooked MapVirtualKeyEx function
UINT WINAPI MapVirtualKeyEx_Detour(UINT uCode, UINT uMapType, HKL dwhkl) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_MapVirtualKeyEx].increment_total();

    // If keyboard input blocking is enabled, return 0 for virtual key mapping
    if (ShouldBlockKeyboardInput()) {
        return 0;  // Block virtual key mapping
    } else {
        g_hook_stats[HOOK_MapVirtualKeyEx].increment_unsuppressed();
    }

    // Call original function
    return MapVirtualKeyEx_Original ? MapVirtualKeyEx_Original(uCode, uMapType, dwhkl)
                                    : MapVirtualKeyEx(uCode, uMapType, dwhkl);
}

// Hooked DisplayConfigGetDeviceInfo function
LONG WINAPI DisplayConfigGetDeviceInfo_Detour(DISPLAYCONFIG_DEVICE_INFO_HEADER* requestPacket) {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_DisplayConfigGetDeviceInfo].increment_total();

    // Call original function
    LONG result = DisplayConfigGetDeviceInfo_Original ? DisplayConfigGetDeviceInfo_Original(requestPacket)
                                                      : DisplayConfigGetDeviceInfo(requestPacket);

    g_hook_stats[HOOK_DisplayConfigGetDeviceInfo].increment_unsuppressed();

    return result;
}

BOOL WINAPI IsDebuggerPresent_Detour() {
    CALL_GUARD_NO_TS();
    // Track total calls
    g_hook_stats[HOOK_IsDebuggerPresent].increment_total();

    // Call original function to get actual debugger status
    BOOL result = IsDebuggerPresent_Original ? IsDebuggerPresent_Original() : IsDebuggerPresent();

    // Log debugger detection attempts for monitoring
    if (result) {
        LogInfo("IsDebuggerPresent: Debugger detected by game");
    }

    // All calls are passed through (not suppressed)
    g_hook_stats[HOOK_IsDebuggerPresent].increment_unsuppressed();

    return result;
}

// Install Windows message hooks
bool InstallWindowsMessageHooks() {
    if (g_message_hooks_installed.load()) {
        LogInfo("Windows message hooks already installed");
        return true;
    }

    // Check if Windows message hooks should be suppressed
    // WindowApiHooks=1 always switched these off too: settings that made a game work keep working.
    auto& switches = display_commanderhooks::HookSuppressionManager::GetInstance();
    const bool with_window_api = switches.ShouldSuppressHook(display_commanderhooks::HookType::WINDOW_API);
    if (switches.ShouldSuppressHook(display_commanderhooks::HookType::WINDOWS_MESSAGE) || with_window_api) {
        LogInfo("Windows message hooks installation suppressed by user setting");
        return false;
    }

    // Initialize MinHook (only if not already initialized)
    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::WINDOWS_MESSAGE);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("Failed to initialize MinHook for Windows message hooks - Status: %d", init_status);
        return false;
    }

    if (init_status == MH_ERROR_ALREADY_INITIALIZED) {
        LogInfo("MinHook already initialized, proceeding with Windows message hooks");
    } else {
        LogInfo("MinHook initialized successfully for Windows message hooks");
    }

    // Hook GetMessageA
    if (!CreateAndEnableHook(GetMessageA, GetMessageA_Detour, (LPVOID*)&GetMessageA_Original, "GetMessageA")) {
        LogError("Failed to create and enable GetMessageA hook");
    }

    // Hook GetMessageW
    if (!CreateAndEnableHook(GetMessageW, GetMessageW_Detour, (LPVOID*)&GetMessageW_Original, "GetMessageW")) {
        LogError("Failed to create and enable GetMessageW hook");
    }

    // Hook PeekMessageA
    if (!CreateAndEnableHook(PeekMessageA, PeekMessageA_Detour, (LPVOID*)&PeekMessageA_Original, "PeekMessageA")) {
        LogError("Failed to create and enable PeekMessageA hook");
    }

    // Hook PeekMessageW
    if (!CreateAndEnableHook(PeekMessageW, PeekMessageW_Detour, (LPVOID*)&PeekMessageW_Original, "PeekMessageW")) {
        LogError("Failed to create and enable PeekMessageW hook");
    }

    // Hook PostMessageA
    if (!CreateAndEnableHook(PostMessageA, PostMessageA_Detour, (LPVOID*)&PostMessageA_Original, "PostMessageA")) {
        LogError("Failed to create and enable PostMessageA hook");
    }

    // Hook PostMessageW
    if (!CreateAndEnableHook(PostMessageW, PostMessageW_Detour, (LPVOID*)&PostMessageW_Original, "PostMessageW")) {
        LogError("Failed to create and enable PostMessageW hook");
    }

    // Hook GetKeyboardState
    if (!CreateAndEnableHook(GetKeyboardState, GetKeyboardState_Detour, (LPVOID*)&GetKeyboardState_Original,
                             "GetKeyboardState")) {
        LogError("Failed to create and enable GetKeyboardState hook");
    }

    // Hook ClipCursor
    if (!CreateAndEnableHook(ClipCursor, ClipCursor_Detour, (LPVOID*)&ClipCursor_Original, "ClipCursor")) {
        LogError("Failed to create and enable ClipCursor hook");
    }

    // Hook GetCursorPos
    if (!CreateAndEnableHook(GetCursorPos, GetCursorPos_Detour, (LPVOID*)&GetCursorPos_Original, "GetCursorPos")) {
        LogError("Failed to create and enable GetCursorPos hook");
    }

    // Hook SetCursorPos
    if (!CreateAndEnableHook(SetCursorPos, SetCursorPos_Detour, (LPVOID*)&SetCursorPos_Original, "SetCursorPos")) {
        LogError("Failed to create and enable SetCursorPos hook");
    }

    // Hook GetKeyState
    if (!CreateAndEnableHook(GetKeyState, GetKeyState_Detour, (LPVOID*)&GetKeyState_Original, "GetKeyState")) {
        LogError("Failed to create and enable GetKeyState hook");
    }

    // Hook GetAsyncKeyState
    if (!CreateAndEnableHook(GetAsyncKeyState, GetAsyncKeyState_Detour, (LPVOID*)&GetAsyncKeyState_Original,
                             "GetAsyncKeyState")) {
        LogError("Failed to create and enable GetAsyncKeyState hook");
    }
/*
    // Hook SetWindowsHookExA
    if (!CreateAndEnableHook(SetWindowsHookExA, SetWindowsHookExA_Detour, (LPVOID*)&SetWindowsHookExA_Original,
                             "SetWindowsHookExA")) {
        LogError("Failed to create and enable SetWindowsHookExA hook");
    }

    // Hook SetWindowsHookExW
    if (!CreateAndEnableHook(SetWindowsHookExW, SetWindowsHookExW_Detour, (LPVOID*)&SetWindowsHookExW_Original,
                             "SetWindowsHookExW")) {
        LogError("Failed to create and enable SetWindowsHookExW hook");
    }

    // Hook UnhookWindowsHookEx
    if (!CreateAndEnableHook(UnhookWindowsHookEx, UnhookWindowsHookEx_Detour, (LPVOID*)&UnhookWindowsHookEx_Original,
                             "UnhookWindowsHookEx")) {
        LogError("Failed to create and enable UnhookWindowsHookEx hook");
    }

    // Hook GetRawInputBuffer
    if (!CreateAndEnableHook(GetRawInputBuffer, GetRawInputBuffer_Detour, (LPVOID*)&GetRawInputBuffer_Original,
                             "GetRawInputBuffer")) {
        LogError("Failed to create and enable GetRawInputBuffer hook");
    }

    // Hook TranslateMessage
    if (!CreateAndEnableHook(TranslateMessage, TranslateMessage_Detour, (LPVOID*)&TranslateMessage_Original,
                             "TranslateMessage")) {
        LogError("Failed to create and enable TranslateMessage hook");
    }

    // Hook DispatchMessageA
    if (!CreateAndEnableHook(DispatchMessageA, DispatchMessageA_Detour, (LPVOID*)&DispatchMessageA_Original,
                             "DispatchMessageA")) {
        LogError("Failed to create and enable DispatchMessageA hook");
    }

    // Hook DispatchMessageW
    if (!CreateAndEnableHook(DispatchMessageW, DispatchMessageW_Detour, (LPVOID*)&DispatchMessageW_Original,
                             "DispatchMessageW")) {
        LogError("Failed to create and enable DispatchMessageW hook");
    }

    // Hook GetRawInputData
    if (!CreateAndEnableHook(GetRawInputData, GetRawInputData_Detour, (LPVOID*)&GetRawInputData_Original,
                             "GetRawInputData")) {
        LogError("Failed to create and enable GetRawInputData hook");
    }

    // Hook DefRawInputProc
    if (!CreateAndEnableHook(DefRawInputProc, DefRawInputProc_Detour, (LPVOID*)&DefRawInputProc_Original,
                             "DefRawInputProc")) {
        LogError("Failed to create and enable DefRawInputProc hook");
    }

    // Hook VkKeyScan
    if (!CreateAndEnableHook(VkKeyScan, VkKeyScan_Detour, (LPVOID*)&VkKeyScan_Original, "VkKeyScan")) {
        LogError("Failed to create and enable VkKeyScan hook");
    }

    // Hook VkKeyScanEx
    if (!CreateAndEnableHook(VkKeyScanEx, VkKeyScanEx_Detour, (LPVOID*)&VkKeyScanEx_Original, "VkKeyScanEx")) {
        LogError("Failed to create and enable VkKeyScanEx hook");
    }

    // Hook ToAscii
    if (!CreateAndEnableHook(ToAscii, ToAscii_Detour, (LPVOID*)&ToAscii_Original, "ToAscii")) {
        LogError("Failed to create and enable ToAscii hook");
    }

    // Hook ToAsciiEx
    if (!CreateAndEnableHook(ToAsciiEx, ToAsciiEx_Detour, (LPVOID*)&ToAsciiEx_Original, "ToAsciiEx")) {
        LogError("Failed to create and enable ToAsciiEx hook");
    }

    // Hook ToUnicode
    if (!CreateAndEnableHook(ToUnicode, ToUnicode_Detour, (LPVOID*)&ToUnicode_Original, "ToUnicode")) {
        LogError("Failed to create and enable ToUnicode hook");
    }

    // Hook ToUnicodeEx
    if (!CreateAndEnableHook(ToUnicodeEx, ToUnicodeEx_Detour, (LPVOID*)&ToUnicodeEx_Original, "ToUnicodeEx")) {
        LogError("Failed to create and enable ToUnicodeEx hook");
    }

    // Hook GetKeyNameTextA
    if (!CreateAndEnableHook(GetKeyNameTextA, GetKeyNameTextA_Detour, (LPVOID*)&GetKeyNameTextA_Original,
                             "GetKeyNameTextA")) {
        LogError("Failed to create and enable GetKeyNameTextA hook");
    }

    // Hook GetKeyNameTextW
    if (!CreateAndEnableHook(GetKeyNameTextW, GetKeyNameTextW_Detour, (LPVOID*)&GetKeyNameTextW_Original,
                             "GetKeyNameTextW")) {
        LogError("Failed to create and enable GetKeyNameTextW hook");
    }

    // Hook SendInput
    if (!CreateAndEnableHook(SendInput, SendInput_Detour, (LPVOID*)&SendInput_Original, "SendInput")) {
        LogError("Failed to create and enable SendInput hook");
    }

    // Hook keybd_event
    if (!CreateAndEnableHook(keybd_event, keybd_event_Detour, (LPVOID*)&keybd_event_Original, "keybd_event")) {
        LogError("Failed to create and enable keybd_event hook");
    }

    // Hook mouse_event
    if (!CreateAndEnableHook(mouse_event, mouse_event_Detour, (LPVOID*)&mouse_event_Original, "mouse_event")) {
        LogError("Failed to create and enable mouse_event hook");
    }

    // Hook SetCapture
    if (!CreateAndEnableHook(SetCapture, SetCapture_Detour, (LPVOID*)&SetCapture_Original, "SetCapture")) {
        LogError("Failed to create and enable SetCapture hook");
    }

    // Hook ReleaseCapture
    if (!CreateAndEnableHook(ReleaseCapture, ReleaseCapture_Detour, (LPVOID*)&ReleaseCapture_Original,
                             "ReleaseCapture")) {
        LogError("Failed to create and enable ReleaseCapture hook");
    }

    // Hook MapVirtualKey
    if (!CreateAndEnableHook(MapVirtualKey, MapVirtualKey_Detour, (LPVOID*)&MapVirtualKey_Original, "MapVirtualKey")) {
        LogError("Failed to create and enable MapVirtualKey hook");
    }

    // Hook MapVirtualKeyEx
    if (!CreateAndEnableHook(MapVirtualKeyEx, MapVirtualKeyEx_Detour, (LPVOID*)&MapVirtualKeyEx_Original,
                             "MapVirtualKeyEx")) {
        LogError("Failed to create and enable MapVirtualKeyEx hook");
    }

    // Hook DisplayConfigGetDeviceInfo
    if (!CreateAndEnableHook(DisplayConfigGetDeviceInfo, DisplayConfigGetDeviceInfo_Detour,
                             (LPVOID*)&DisplayConfigGetDeviceInfo_Original, "DisplayConfigGetDeviceInfo")) {
        LogError("Failed to create and enable DisplayConfigGetDeviceInfo hook");
    }

    // Hook IsDebuggerPresent
    if (!CreateAndEnableHook(IsDebuggerPresent, IsDebuggerPresent_Detour, (LPVOID*)&IsDebuggerPresent_Original,
                             "IsDebuggerPresent")) {
        LogError("Failed to create and enable IsDebuggerPresent hook");
    }

    */

    g_message_hooks_installed.store(true);
    LogInfo("Windows message hooks installed successfully");

    // Mark Windows message hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::WINDOWS_MESSAGE);

    return true;
}

// Uninstall Windows message hooks
void UninstallWindowsMessageHooks() {
    if (!g_message_hooks_installed.load()) {
        LogInfo("Windows message hooks not installed");
        return;
    }

    // Disable all hooks
    MH_DisableHook(MH_ALL_HOOKS);

    // Remove hooks
    MH_RemoveHook(GetMessageA);
    MH_RemoveHook(GetMessageW);
    MH_RemoveHook(PeekMessageA);
    MH_RemoveHook(PeekMessageW);
    MH_RemoveHook(PostMessageA);
    MH_RemoveHook(PostMessageW);
    MH_RemoveHook(GetKeyboardState);
    MH_RemoveHook(ClipCursor);
    MH_RemoveHook(GetCursorPos);
    MH_RemoveHook(SetCursorPos);
    MH_RemoveHook(GetKeyState);
    MH_RemoveHook(GetAsyncKeyState);
    MH_RemoveHook(SetWindowsHookExA);
    MH_RemoveHook(SetWindowsHookExW);
    MH_RemoveHook(UnhookWindowsHookEx);
    MH_RemoveHook(GetRawInputBuffer);
    MH_RemoveHook(TranslateMessage);
    MH_RemoveHook(DispatchMessageA);
    MH_RemoveHook(DispatchMessageW);
    MH_RemoveHook(GetRawInputData);
    MH_RemoveHook(DefRawInputProc);
    MH_RemoveHook(VkKeyScan);
    MH_RemoveHook(VkKeyScanEx);
    MH_RemoveHook(ToAscii);
    MH_RemoveHook(ToAsciiEx);
    MH_RemoveHook(ToUnicode);
    MH_RemoveHook(ToUnicodeEx);
    MH_RemoveHook(GetKeyNameTextA);
    MH_RemoveHook(GetKeyNameTextW);
    MH_RemoveHook(SendInput);
    MH_RemoveHook(keybd_event);
    MH_RemoveHook(mouse_event);
    MH_RemoveHook(MapVirtualKey);
    MH_RemoveHook(MapVirtualKeyEx);
    MH_RemoveHook(IsDebuggerPresent);

    // Clean up
    GetMessageA_Original = nullptr;
    GetMessageW_Original = nullptr;
    PeekMessageA_Original = nullptr;
    PeekMessageW_Original = nullptr;
    PostMessageA_Original = nullptr;
    PostMessageW_Original = nullptr;
    GetKeyboardState_Original = nullptr;
    ClipCursor_Original = nullptr;
    GetCursorPos_Original = nullptr;
    SetCursorPos_Original = nullptr;
    GetKeyState_Original = nullptr;
    GetAsyncKeyState_Original = nullptr;
    SetWindowsHookExA_Original = nullptr;
    SetWindowsHookExW_Original = nullptr;
    UnhookWindowsHookEx_Original = nullptr;
    GetRawInputBuffer_Original = nullptr;
    TranslateMessage_Original = nullptr;
    DispatchMessageA_Original = nullptr;
    DispatchMessageW_Original = nullptr;
    GetRawInputData_Original = nullptr;
    DefRawInputProc_Original = nullptr;
    VkKeyScan_Original = nullptr;
    VkKeyScanEx_Original = nullptr;
    ToAscii_Original = nullptr;
    ToAsciiEx_Original = nullptr;
    ToUnicode_Original = nullptr;
    ToUnicodeEx_Original = nullptr;
    GetKeyNameTextA_Original = nullptr;
    GetKeyNameTextW_Original = nullptr;
    SendInput_Original = nullptr;
    keybd_event_Original = nullptr;
    mouse_event_Original = nullptr;
    SetCapture_Original = nullptr;
    ReleaseCapture_Original = nullptr;
    MapVirtualKey_Original = nullptr;
    MapVirtualKeyEx_Original = nullptr;
    DisplayConfigGetDeviceInfo_Original = nullptr;
    IsDebuggerPresent_Original = nullptr;

    g_message_hooks_installed.store(false);
    LogInfo("Windows message hooks uninstalled successfully");
}

// Hook statistics access functions
const HookCallStats& GetHookStats(int hook_index) {
    if (hook_index >= 0 && hook_index < HOOK_COUNT) {
        return g_hook_stats[hook_index];
    }
    static HookCallStats empty_stats;
    return empty_stats;
}

int GetHookCount() { return HOOK_COUNT; }

const char* GetHookName(int hook_index) {
    if (hook_index >= 0 && hook_index < HOOK_COUNT) {
        return g_hook_info[hook_index].name;
    }
    return "Unknown";
}

// DLL group helper functions
const char* GetDllGroupName(DllGroup group) {
    switch (group) {
        case DllGroup::USER32:           return "user32.dll";
        case DllGroup::XINPUT1_4:        return "xinput1_4.dll";
        case DllGroup::KERNEL32:         return "kernel32.dll";
        case DllGroup::DINPUT8:          return "dinput8.dll";
        case DllGroup::DINPUT:           return "dinput.dll";
        case DllGroup::OPENGL:           return "opengl32.dll";
        case DllGroup::DISPLAY_SETTINGS: return "user32.dll (display_settings)";
        default:                         return "Unknown";
    }
}

DllGroup GetHookDllGroup(int hook_index) {
    if (hook_index >= 0 && hook_index < HOOK_COUNT) {
        return g_hook_info[hook_index].dll_group;
    }
    return DllGroup::COUNT;
}

// Keyboard state tracking implementation
namespace keyboard_tracker {

// Keyboard state arrays (256 keys)
std::array<std::atomic<bool>, 256> s_key_down{};
std::array<std::atomic<bool>, 256> s_key_pressed{};
std::array<bool, 256> s_prev_key_state{};
// only get key state if it was ever checked
std::array<bool, 256> was_ever_checked{};

void Initialize() {
    // Initialize all states to false
    for (int i = 0; i < 256; ++i) {
        s_key_down[i].store(false);
        s_key_pressed[i].store(false);
        s_prev_key_state[i] = false;
    }

    // Initialize exclusive key groups
    exclusive_key_groups::Initialize();

    // Initialize cache (will be updated once per second in continuous monitoring)
    exclusive_key_groups::UpdateCachedActiveKeys();
}

void Update() {
    if (g_last_swapchain_hwnd.load() == nullptr) {
        return;
    }
    // ReShade's keys are read while the list of runtimes is locked: a runtime in it cannot be destroyed meanwhile.
    std::array<bool, 256> reshade_down{};
    if (g_global_frame_id.load() > 500) {
        std::pair selected{GetSelectedReShadeRuntime(), &reshade_down};
        EnumerateReShadeRuntimes(
            [](size_t, reshade::api::effect_runtime* runtime, void* data) {
                const auto& [wanted, down] = *static_cast<decltype(selected)*>(data);
                if (runtime != wanted) return false;
                for (int key = 0; key < 256; ++key) {
                    if (was_ever_checked[key]) (*down)[key] = runtime->is_key_down(key);
                }
                return true;
            },
            &selected);
    }
    // Update keyboard state using GetAsyncKeyState
    for (int vKey = 0; vKey < 256; ++vKey) {
        if (!was_ever_checked[vKey]) {
            continue;
        }
        // Use the original GetAsyncKeyState to get real keyboard state
        SHORT state = GetAsyncKeyState_Direct(vKey);
        if (g_injected_keys_down[vKey].load(std::memory_order_relaxed)) state |= static_cast<SHORT>(0x8000);
        if (reshade_down[vKey]) state |= static_cast<SHORT>(0x8000);

        // Check if key is currently down (high-order bit)
        bool is_down = (state & 0x8000) != 0;

        // Update current state
        s_key_down[vKey].store(is_down);

        // Check if this is a new press (was up, now down)
        bool was_down = s_prev_key_state[vKey];
        if (is_down && !was_down) {
            s_key_pressed[vKey].store(true);
        }

        // Store current state for next frame
        s_prev_key_state[vKey] = is_down;
    }
}

void ResetFrame() {
    // Reset all pressed states for next frame
    for (int i = 0; i < 256; ++i) {
        s_key_pressed[i].store(false);
    }
}

bool IsKeyDown(int vKey) {
    if (vKey < 0 || vKey >= 256) return false;
    was_ever_checked[vKey] = true;
    return s_key_down[vKey].load();
}

bool IsKeyPressed(int vKey) {
    if (vKey < 0 || vKey >= 256) return false;
    was_ever_checked[vKey] = true;
    return s_key_pressed[vKey].load();
}

}  // namespace keyboard_tracker

// Exclusive key groups management
namespace exclusive_key_groups {

// Track which keys are currently down in exclusive groups
// Key: vKey code, Value: which other key in the group is currently down (0 = none)
static std::array<std::atomic<int>, 256> s_exclusive_group_active_key{};

// Track when each key was last pressed (nanoseconds timestamp)
static std::array<std::atomic<LONGLONG>, 256> s_key_press_timestamp{};

// Track which keys are actually pressed (not simulated)
static std::array<std::atomic<bool>, 256> s_key_actually_pressed{};

// Track which keys need to be simulated as pressed down on next frame
// When active key changes, we need to simulate the new active key being pressed
static std::array<std::atomic<bool>, 256> s_key_needs_simulate_press{};

// Cached set of keys that belong to active exclusive groups (updated once per second)
// This avoids calling GetActiveGroups() repeatedly in hot paths
static std::array<std::atomic<bool>, 256> s_key_in_active_group{};
// Map from key to its group index (for quick lookup)
static std::array<std::atomic<int>, 256> s_key_to_group_index{};
// Cached groups (updated once per second) - atomic shared_ptr for thread-safe access
static std::atomic<std::shared_ptr<std::vector<std::vector<int>>>> s_cached_active_groups{};

void Initialize() {
    for (int i = 0; i < 256; ++i) {
        s_exclusive_group_active_key[i].store(0);
        s_key_press_timestamp[i].store(0);
        s_key_actually_pressed[i].store(false);
        s_key_needs_simulate_press[i].store(false);
        s_key_in_active_group[i].store(false);
        s_key_to_group_index[i].store(-1);
    }
    s_cached_active_groups.store(std::make_shared<std::vector<std::vector<int>>>());
}

// Get active exclusive groups from settings
static std::vector<std::vector<int>> GetActiveGroups() {
    return {};
}

// Update cached list of keys belonging to active groups
void UpdateCachedActiveKeys() {
    for (int i = 0; i < 256; ++i) {
        s_key_in_active_group[i].store(false);
        s_key_to_group_index[i].store(-1);
    }
    s_cached_active_groups.store(std::make_shared<std::vector<std::vector<int>>>());
}

// Find which group a key belongs to (using cached data)
static int FindKeyGroupCached(int vKey) {
    return -1;
}

bool ShouldSuppressKey(int /*vKey*/) { return false; }

void MarkKeyDown(int /*vKey*/) {}

void MarkKeyUp(int /*vKey*/) {}

void Update() {}

}  // namespace exclusive_key_groups

}  // namespace display_commanderhooks

// Restore warning settings
