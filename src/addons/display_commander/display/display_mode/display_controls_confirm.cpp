// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_confirm.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_restore.hpp"
#include "display_controls_settings.hpp"
#include "dm_host.hpp"
#include "utils/logging.hpp"
#include "utils/timing.hpp"

// Libraries <standard C++>
#include <cstdio>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

PendingConfirm g_pending{};

constexpr ULONGLONG kConfirmMs = 30000;

}  // namespace

PendingConfirm& GetPendingConfirm() { return g_pending; }

void RememberConfirmSettingsSnapshot() {
    if (g_pending.settings_snapshot_valid) {
        return;
    }
    g_pending.snapshot_w = g_settings.resolution_w.GetValue();
    g_pending.snapshot_h = g_settings.resolution_h.GetValue();
    const int refresh_num = g_settings.refresh_num.GetValue();
    const int refresh_den = g_settings.refresh_den.GetValue();
    g_pending.snapshot_refresh_num = refresh_num > 0 ? static_cast<uint32_t>(refresh_num) : 0;
    g_pending.snapshot_refresh_den = refresh_den > 0 ? static_cast<uint32_t>(refresh_den) : 0;
    g_pending.snapshot_resolution_changed = g_settings.resolution_changed.GetValue();
    g_pending.snapshot_refresh_rate_changed = g_settings.refresh_rate_changed.GetValue();
    g_pending.settings_snapshot_valid = true;
}

bool IsHdrChangePending(const std::wstring& gdi_name) {
    return g_pending.active && g_pending.had_hdr_snapshot && g_pending.hdr_device == gdi_name;
}

void BeginConfirmForModeChange(const displays::Display& display, const DEVMODEW& before_mode, int applied_w,
                               int applied_h, uint32_t applied_num, uint32_t applied_den) {
    if (g_pending.active && g_pending.revert_mode_was_applied) {
        // Restart timer; keep original revert target from the first unaccepted change.
    } else {
        g_pending.device = display.gdi_name;
        g_pending.revert_mode = before_mode;
        g_pending.revert_mode.dmSize = sizeof(g_pending.revert_mode);
        g_pending.revert_mode_was_applied = true;
        g_pending.revert_w = static_cast<int>(before_mode.dmPelsWidth);
        g_pending.revert_h = static_cast<int>(before_mode.dmPelsHeight);
        g_pending.revert_refresh_num = before_mode.dmDisplayFrequency;
        g_pending.revert_refresh_den = 1;
    }
    g_pending.active = true;
    g_pending.deadline_ms = ConfirmNowMs() + kConfirmMs;
    char title[160];
    std::snprintf(title, sizeof(title), "Keep %dx%d", applied_w, applied_h);
    if (applied_num > 0 && applied_den > 0) {
        const std::string hz = FormatHz(static_cast<double>(applied_num) / static_cast<double>(applied_den));
        std::snprintf(title, sizeof(title), "Keep %dx%d @ %s?", applied_w, applied_h, hz.c_str());
    } else {
        std::snprintf(title, sizeof(title), "Keep %dx%d?", applied_w, applied_h);
    }
    g_pending.title = title;
}

void BeginConfirmForHdrChange(const displays::Display& display, bool before_enabled, HdrMode before_setting,
                              bool applied_enabled) {
    if (!g_pending.active || !g_pending.had_hdr_snapshot) {
        // First unaccepted HDR change keeps the revert target; later ones in the same dialog only restart the timer.
        g_pending.hdr_device = display.gdi_name;
        g_pending.revert_hdr_enabled = before_enabled;
        g_pending.had_hdr_snapshot = true;
        g_pending.revert_hdr_was_applied = true;
        g_pending.revert_hdr = before_setting;
    }
    g_pending.active = true;
    g_pending.deadline_ms = ConfirmNowMs() + kConfirmMs;
    g_pending.title = applied_enabled ? "Keep HDR On?" : "Keep HDR Off?";
}

void AcceptPendingConfirm() {
    if (!g_pending.active) {
        return;
    }
    const auto snapshot = displays::Get();
    const displays::Display* display = ResolveActiveDisplay(*snapshot);
    if (display != nullptr) {
        OnConfirmAccepted(*display, g_pending);
    }
    g_pending = {};
    LogInfo("[display_controls] display change accepted");
}

void CancelPendingConfirm() {
    if (!g_pending.active) {
        return;
    }
    if (g_pending.revert_mode_was_applied && !g_pending.device.empty()) {
        DEVMODEW mode = g_pending.revert_mode;
        mode.dmSize = sizeof(mode);
        win32_direct::ChangeDisplaySettingsExW(g_pending.device.c_str(), &mode, nullptr, 0, nullptr);
        displays::RequestRefresh();
    }
    if (g_pending.settings_snapshot_valid) {
        g_settings.resolution_w.SetValue(g_pending.snapshot_w);
        g_settings.resolution_h.SetValue(g_pending.snapshot_h);
        g_settings.refresh_num.SetValue(static_cast<int>(g_pending.snapshot_refresh_num));
        g_settings.refresh_den.SetValue(static_cast<int>(g_pending.snapshot_refresh_den));
        g_settings.resolution_changed.SetValue(g_pending.snapshot_resolution_changed);
        g_settings.refresh_rate_changed.SetValue(g_pending.snapshot_refresh_rate_changed);
    }
    if (g_pending.revert_mode_was_applied && !g_pending.device.empty()) {
        // Spec: Game mode changes. Back to the mode from before this change: still owned only when the user had picked
        // one before (saved), otherwise the game's own mode changes go through again.
        const bool user_changed = g_settings.resolution_changed.GetValue()
                                  || g_settings.refresh_rate_changed.GetValue();
        if (user_changed) {
            SetOwnedMode(g_pending.device, g_pending.revert_mode.dmPelsWidth, g_pending.revert_mode.dmPelsHeight,
                         g_pending.revert_mode.dmDisplayFrequency);
        } else {
            ClearOwnedMode();
        }
    }
    if (g_pending.revert_hdr_was_applied && !g_pending.hdr_device.empty()) {
        // Applied marks change only on accept, so the mark from before this change is still in place.
        SetWindowsHdr(g_pending.hdr_device, g_pending.revert_hdr_enabled);
        g_settings.hdr.SetValue(g_pending.revert_hdr);
    }
    g_pending = {};
    LogInfo("[display_controls] display change cancelled / timed out");
}

ULONGLONG ConfirmNowMs() { return static_cast<ULONGLONG>(utils::get_now_ns() / utils::NS_TO_MS); }

void TickConfirmDeadline() {
    if (!g_pending.active) {
        return;
    }
    if (ConfirmNowMs() >= g_pending.deadline_ms) {
        CancelPendingConfirm();
    }
}

}  // namespace modules::display_controls
