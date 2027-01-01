#include "window_management.hpp"
#include "../addon.hpp"
#include "../globals.hpp"
#include "../hooks/windows_hooks/api_hooks.hpp"
#include "../settings/advanced_tab_settings.hpp"
#include "../settings/main_tab_settings.hpp"
#include "../ui/ui_display_tab.hpp"
#include "../utils/general_utils.hpp"
#include "../utils/logging.hpp"
#include "../utils/scoped_physical_dpi.hpp"
#include "../display/display_cache.hpp"

#include <sstream>
#include <utility>

// Forward declaration
void ComputeDesiredSize(int display_width, int display_height, int& out_w, int& out_h);

// First function: Calculate and update global window state
bool CalculateWindowState(HWND hwnd, const char* reason) {
    if (hwnd == nullptr) return false;
    ScopedPhysicalDpi physical;  // the display cache is in physical pixels

    // First, determine the target monitor using display cache (no
    // FindTargetMonitor / MONITORINFOEXW)
    if (!display_cache::g_displayCache.IsInitialized()) {
        display_cache::g_displayCache.Initialize();
    }

    // Build a local snapshot to avoid readers observing partial state
    GlobalWindowState local_state;
    local_state.hwnd = hwnd;
    local_state.reason = reason;

    // Get current styles
    local_state.current_style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    local_state.current_ex_style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);

    // Calculate new borderless styles using the shared helper function
    local_state.new_style = local_state.current_style;
    local_state.new_ex_style = local_state.current_ex_style;

    // Apply window style modifications using the shared helper function
    ModifyWindowStyle(GWL_STYLE, local_state.new_style,
                      settings::g_advancedTabSettings.prevent_always_on_top.GetValue());
    ModifyWindowStyle(GWL_EXSTYLE, local_state.new_ex_style,
                      settings::g_advancedTabSettings.prevent_always_on_top.GetValue());

    if (local_state.current_style != local_state.new_style) {
        local_state.style_changed = true;
    }
    if (local_state.current_ex_style != local_state.new_ex_style) {
        local_state.style_changed_ex = true;
    }

    // Get current window state
    RECT wr_current{};
    GetWindowRect(hwnd, &wr_current);

    // Detect window state (maximized, minimized, restored)
    WINDOWPLACEMENT wp = {sizeof(WINDOWPLACEMENT)};
    if (GetWindowPlacement(hwnd, &wp) != FALSE) {
        local_state.show_cmd = wp.showCmd;
    }

    local_state.style_mode = WindowStyleMode::BORDERLESS;

    auto displays = display_cache::g_displayCache.GetDisplays();
    size_t display_count = displays ? displays->size() : 0;

    // The chosen display, else (none chosen, or it is switched off) the one the window is on
    int target_display_index =
        ui::FindMonitorIndexByDeviceId(settings::g_mainTabSettings.selected_extended_display_device_id.GetValue());
    if (target_display_index < 0) {
        const HMONITOR window_monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        for (size_t i = 0; i < display_count; ++i) {
            if ((*displays)[i]->monitor_handle == window_monitor) target_display_index = static_cast<int>(i);
        }
        if (target_display_index < 0) return false;
    }

    // Get current refresh rate from cache
    display_cache::RationalRefreshRate tmp_refresh;
    if (target_display_index < static_cast<int>(display_count) && (*displays)[target_display_index]) {
        const auto* disp = (*displays)[target_display_index].get();
        tmp_refresh = disp->current_refresh_rate;
        local_state.current_monitor_index = target_display_index;
        local_state.current_monitor_refresh_rate = tmp_refresh;

        const int display_width = disp->width;
        const int display_height = disp->height;

        // Get desired dimensions and position from global settings
        // Use manual or aspect ratio mode
        ComputeDesiredSize(display_width, display_height, local_state.desired_width, local_state.desired_height);

        if (local_state.desired_width > display_width) {
            std::ostringstream oss;
            oss << "CalculateWindowState: Desired width " << local_state.desired_width << " exceeds monitor width "
                << display_width << ", clamping";
            LogInfoThrottled(10, oss.str().c_str());
            local_state.desired_width = display_width;
        }

        if (local_state.desired_height > display_height) {
            std::ostringstream oss;
            oss << "CalculateWindowState: Desired height " << local_state.desired_height << " exceeds monitor height "
                << display_height << ", clamping";
            LogInfoThrottled(10, oss.str().c_str());
            local_state.desired_height = display_height;
        }

        // Calculate target dimensions
        RECT client_rect = RectFromWH(local_state.desired_width, local_state.desired_height);
        if (AdjustWindowRectEx(&client_rect, static_cast<DWORD>(local_state.new_style), FALSE,
                               static_cast<DWORD>(local_state.new_ex_style))
            == FALSE) {
            LogWarnThrottled(10, "AdjustWindowRectEx failed for CalculateWindowState.");
            return false;
        }
        local_state.target_w = client_rect.right - client_rect.left;
        local_state.target_h = client_rect.bottom - client_rect.top;

        // Calculate target position - start with monitor top-left
        local_state.target_x = disp->x;
        local_state.target_y = disp->y;

        const RECT mr = {disp->x, disp->y, disp->x + disp->width, disp->y + disp->height};

        // Apply alignment based on setting
        switch (s_window_alignment.load()) {
            default:
            case WindowAlignment::kCenter:  // Default to center
                local_state.target_x = max(mr.left, mr.left + ((mr.right - mr.left - local_state.target_w) / 2));
                local_state.target_y = max(mr.top, mr.top + ((mr.bottom - mr.top - local_state.target_h) / 2));
                break;
            case WindowAlignment::kTopLeft:
                local_state.target_x = mr.left;
                local_state.target_y = mr.top;
                break;
            case WindowAlignment::kTopRight:
                local_state.target_x = max(mr.left, mr.right - local_state.target_w);
                local_state.target_y = mr.top;
                break;
            case WindowAlignment::kBottomLeft:
                local_state.target_x = mr.left;
                local_state.target_y = max(mr.top, mr.bottom - local_state.target_h);
                break;
            case WindowAlignment::kBottomRight:
                local_state.target_x = max(mr.left, mr.right - local_state.target_w);
                local_state.target_y = max(mr.top, mr.bottom - local_state.target_h);
                break;
        }
        local_state.target_w = min(local_state.target_w, mr.right - mr.left);
        local_state.target_h = min(local_state.target_h, mr.bottom - mr.top);

        // Check if any changes are actually needed
        local_state.wr_current = wr_current;
        local_state.needs_resize = (local_state.target_w != (wr_current.right - wr_current.left))
                                   || (local_state.target_h != (wr_current.bottom - wr_current.top));
        local_state.needs_move = (local_state.target_x != wr_current.left) || (local_state.target_y != wr_current.top);

        // Store current monitor dimensions
        local_state.display_width = display_width;
        local_state.display_height = display_height;

        // LogDebug("CalculateWindowState: target_w=%d, target_h=%d", local_state.target_w, local_state.target_h);

        // Publish snapshot under a lightweight lock
        g_window_state.store(std::make_shared<GlobalWindowState>(local_state));
        return true;
    }
    return false;
}

namespace {

// The window as the game had made it, before the first change to it. Monitoring thread only.
struct GameWindow {
    HWND hwnd = nullptr;
    LONG_PTR style = 0;
    LONG_PTR ex_style = 0;
    LONG_PTR changed_style = 0;
    RECT rect = {};
};
GameWindow g_game_window;

}  // namespace

void RestoreGameWindow(HWND hwnd) {
    if (g_game_window.hwnd == nullptr || display_commanderhooks::IsIconic_direct(hwnd)) return;
    const GameWindow was = std::exchange(g_game_window, {});
    // Another style by now: the game itself has changed its window meanwhile, to fullscreen for example.
    if (was.hwnd != hwnd || GetWindowLongPtrW(hwnd, GWL_STYLE) != was.changed_style) return;
    ScopedPhysicalDpi physical;
    SetWindowLongPtrW(hwnd, GWL_STYLE, was.style);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, was.ex_style);
    SetWindowPos(hwnd, nullptr, was.rect.left, was.rect.top, was.rect.right - was.rect.left,
                 was.rect.bottom - was.rect.top, SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    LogInfo("Window mode \"No changes\": window put back to %ldx%ld at (%ld, %ld)", was.rect.right - was.rect.left,
            was.rect.bottom - was.rect.top, was.rect.left, was.rect.top);
}

// Second function: Apply the calculated window changes
void ApplyWindowChange(HWND hwnd, const char* reason, bool force_apply) {
    if (hwnd == nullptr) {
        LogWarnThrottled(10, "ApplyWindowChange: Null window handle provided");
        return;
    }

    // Validate window handle
    if (IsWindow(hwnd) == FALSE) {
        LogWarnThrottled(10, "ApplyWindowChange: Invalid window handle 0x%p", hwnd);
        return;
    }
    // A part of the game's window: its place counts from there, and the game decides about it.
    if ((GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD) != 0) {
        LogInfoThrottled(1, "ApplyWindowChange: 0x%p is a part of another window, left alone", hwnd);
        return;
    }
    ScopedPhysicalDpi physical;

    // Do not apply position/size when window is minimized (use direct API so Continue Rendering spoof doesn't hide it).
    if (display_commanderhooks::IsIconic_direct(hwnd)) {
        LogDebugThrottled(10, "ApplyWindowChange: Skipping - window is minimized");
        return;
    }

    // Log suppression hint once (only if setting is not already enabled)
    static bool suppression_hint_logged = false;
    if (!suppression_hint_logged && !settings::g_advancedTabSettings.suppress_window_changes.GetValue()) {
        LogInfo(
            "To suppress ApplyWindowChange, set SuppressWindowChanges=1 in [DisplayCommander.Safemode] section of "
            "DisplayCommander.ini");
        suppression_hint_logged = true;
    }

    // First calculate the desired window state
    if (!CalculateWindowState(hwnd, reason)) return;

    // Copy the calculated state into a local snapshot for consistent use
    auto window_state = g_window_state.load();
    if (window_state && window_state->hwnd == hwnd) {
        auto s = *window_state;

        if (s.show_cmd == SW_SHOWMAXIMIZED) {
            ShowWindow(hwnd, SW_RESTORE);
            return;
        }

        if (s.style_changed || g_game_window.hwnd != hwnd) {
            // The game may set its style again later; its place is only right before the first change.
            const RECT rect = g_game_window.hwnd == hwnd ? g_game_window.rect : s.wr_current;
            g_game_window = {hwnd, s.current_style, s.current_ex_style, s.new_style, rect};
        }

        if (s.style_changed) {
            LogDebug("ApplyWindowChange: Setting new style %d -> %d", s.current_style, s.new_style);
            // print error
            SetLastError(ERROR_SUCCESS);  // 0 is also the result when the old style was 0
            auto result = SetWindowLongPtrW(hwnd, GWL_STYLE, s.new_style);
            if (result == 0 && GetLastError() != ERROR_SUCCESS) {
                LogError("ApplyWindowChange: SetWindowLongPtrW failed with error %lu (0x%lx)", GetLastError(),
                         GetLastError());
            }
        }
        if (s.style_changed_ex) {
            LogDebug("ApplyWindowChange: Setting new ex style %d -> %d", s.current_ex_style, s.new_ex_style);
            SetLastError(ERROR_SUCCESS);
            auto result = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, s.new_ex_style);
            if (result == 0 && GetLastError() != ERROR_SUCCESS) {
                LogError("ApplyWindowChange: SetWindowLongPtrW failed with error %lu (0x%lx)", GetLastError(),
                         GetLastError());
            }
        }

        if ((s.style_changed || s.style_changed_ex) && !s.needs_resize && !s.needs_move) {
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_FRAMECHANGED);
        } else if (s.needs_resize || s.needs_move) {
            if (s.target_w <= 16 || s.target_h <= 16) {
                std::ostringstream oss;
                oss << "ApplyWindowChange: Invalid target size " << s.target_w << "x" << s.target_h << ", skipping";
                LogWarn(oss.str().c_str());
                return;
            }

            // A game in its own fullscreen mode (Unity) puts its size straight back. After 10 tries in a row that did
            // not hold, try once a second instead of on every monitoring tick. Only the monitoring thread gets here.
            static GlobalWindowState last_try;
            static HWND last_hwnd = nullptr;
            static LONGLONG last_try_ns = 0;
            static int failed_tries = 0;
            const LONGLONG since_last_ns = utils::get_real_time_ns() - last_try_ns;
            if (hwnd != last_hwnd || s.target_x != last_try.target_x || s.target_y != last_try.target_y
                || s.target_w != last_try.target_w || s.target_h != last_try.target_h
                || since_last_ns > 2 * utils::SEC_TO_NS) {
                failed_tries = 0;
            }
            if (failed_tries >= 10 && !s.style_changed && !s.style_changed_ex && since_last_ns < utils::SEC_TO_NS) {
                return;
            }
            if (++failed_tries == 10) {
                LogInfo("ApplyWindowChange: the game keeps its own window size, trying once a second from now on. "
                        "Switch the game to windowed mode to use this size");
            }
            last_try = s;
            last_hwnd = hwnd;
            last_try_ns = utils::get_real_time_ns();

            UINT flags = SWP_NOZORDER | SWP_NOOWNERZORDER;

            // Apply all changes in a single SetWindowPos call
            if (!s.needs_resize) flags |= SWP_NOSIZE;
            if (!s.needs_move) flags |= SWP_NOMOVE;
            if (s.style_changed || s.style_changed_ex) flags |= SWP_FRAMECHANGED;

            if (failed_tries <= 10) {
                LogInfo("ApplyWindowChange: %ldx%ld at (%ld, %ld) -> %dx%d at (%d, %d)",
                        s.wr_current.right - s.wr_current.left, s.wr_current.bottom - s.wr_current.top,
                        s.wr_current.left, s.wr_current.top, s.target_w, s.target_h, s.target_x, s.target_y);
            }

            if (s.target_x < -32768 || s.target_x > 32767 || s.target_y < -32768 || s.target_y > 32767) {
                LogWarn("ApplyWindowChange: Invalid coordinates (%d, %d), skipping SetWindowPos", s.target_x,
                        s.target_y);
                return;
            }

            LogDebug("ApplyWindowChange: Calling SetWindowPos with x=%d, y=%d, w=%d, h=%d, flags=0x%x", s.target_x,
                     s.target_y, s.target_w, s.target_h, flags);

            BOOL result = SetWindowPos(hwnd, nullptr, s.target_x, s.target_y, s.target_w, s.target_h, flags);
            if (result == FALSE) {
                DWORD error = GetLastError();
                LogError("ApplyWindowChange: SetWindowPos failed with error %lu (0x%lx)", error, error);
            } else {
                LogDebug("ApplyWindowChange: SetWindowPos succeeded");
                // Fixed-size windows (SDL2) get their old size back through WM_GETMINMAXINFO: set it without asking.
                RECT rect{};
                if (s.needs_resize && GetWindowRect(hwnd, &rect) != FALSE
                    && (rect.right - rect.left != s.target_w || rect.bottom - rect.top != s.target_h)) {
                    SetWindowPos(hwnd, nullptr, s.target_x, s.target_y, s.target_w, s.target_h,
                                 flags | SWP_NOSENDCHANGING);
                }
            }
        }
    }
}
