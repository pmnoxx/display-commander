// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls 30-second confirm (spec: 30 second confirm). A resolution / refresh / HDR change from the UI stays
// pending until accepted; cancel or timeout reverts it. Every function here runs under GetApplyLock() (query worker,
// or game close / disable with BoundedApplyLock).

// Source Code <Display Commander>
#include "display_controls_settings.hpp"
#include "dm_host.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

struct PendingConfirm {
    bool active = false;
    ULONGLONG deadline_ms = 0;
    int revert_w = 0;
    int revert_h = 0;
    uint32_t revert_refresh_num = 0;
    uint32_t revert_refresh_den = 0;
    HdrMode revert_hdr = HdrMode::Default;  // hdr setting from before the first unaccepted HDR change
    bool revert_mode_was_applied = false;
    bool revert_hdr_was_applied = false;
    std::wstring device;
    DEVMODEW revert_mode{};
    std::wstring hdr_device;
    bool revert_hdr_enabled = false;
    bool had_hdr_snapshot = false;
    std::string title;
    // Settings and hidden flags from before this unaccepted change. Cancel writes them back.
    bool settings_snapshot_valid = false;
    int snapshot_w = 0;
    int snapshot_h = 0;
    uint32_t snapshot_refresh_num = 0;
    uint32_t snapshot_refresh_den = 0;
    bool snapshot_resolution_changed = false;
    bool snapshot_refresh_rate_changed = false;
};

PendingConfirm& GetPendingConfirm();
// First unaccepted change in a dialog keeps this snapshot. Later changes in the same dialog do not replace it.
void RememberConfirmSettingsSnapshot();
void BeginConfirmForModeChange(const displays::Display& display, const DEVMODEW& before_mode, int applied_w,
                               int applied_h, uint32_t applied_num, uint32_t applied_den);
void BeginConfirmForHdrChange(const displays::Display& display, bool before_enabled, HdrMode before_setting,
                              bool applied_enabled);
void AcceptPendingConfirm();
void CancelPendingConfirm();
// Cancels the pending change once its deadline has passed.
void TickConfirmDeadline();
// True while the 30-second dialog holds an unaccepted HDR change on this display.
bool IsHdrChangePending(const std::wstring& gdi_name);

// Real-time milliseconds for the confirm deadline. Not GetTickCount64 / QueryPerformanceCounter: Time Slowdown hooks
// them, which would stretch the countdown. utils::get_now_ns() reads the unhooked QPC.
ULONGLONG ConfirmNowMs();

}  // namespace modules::display_controls
