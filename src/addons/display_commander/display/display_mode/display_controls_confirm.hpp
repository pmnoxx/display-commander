// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls 30-second confirm (spec: 30 second confirm). A resolution / refresh / HDR change from the UI stays
// pending until accepted; cancel or timeout reverts it. Every function here runs under GetApplyLock() (query worker,
// or game close / disable with BoundedApplyLock).

// Source Code <Display Commander>
#include "display_controls_display_mode.hpp"
#include "display_controls_settings.hpp"
#include "dm_host.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

// Unaccepted changes on one display. Cancel puts back what was there before the first of them.
struct PendingConfirm {
    bool active = false;
    ULONGLONG deadline_ms = 0;
    std::string title;
    std::wstring device;
    DisplayPick pick;  // saved with Accept only: a game that ends before never applies it at its next start

    bool mode_changed = false;
    DEVMODEW revert_mode{};
    OwnedMode revert_owned;
    bool mode_restore_new = false;  // BeginModeRestore() for this change was the first one

    bool hdr_changed = false;
    bool hdr_enabled = false;  // what the question is about
    bool revert_hdr_enabled = false;
    uint32_t revert_hdr_restore = 0;  // GetHdrRestore()
};

PendingConfirm& GetPendingConfirm();
// The pick the combos show: the unaccepted one, else the saved one.
DisplayPick CurrentPick();
// Asks to keep the changes made so far (GetPendingConfirm() has them) and starts the 30 seconds again.
void AskToKeep(const displays::Display& display, const DisplayPick& pick, std::string title);
void AcceptPendingConfirm();
void CancelPendingConfirm();
// Cancels the pending change once its deadline has passed.
void TickConfirmDeadline();

// Real-time milliseconds for the confirm deadline. Not GetTickCount64 / QueryPerformanceCounter: Time Slowdown hooks
// them, which would stretch the countdown. utils::get_now_ns() reads the unhooked QPC.
ULONGLONG ConfirmNowMs();

}  // namespace modules::display_controls
