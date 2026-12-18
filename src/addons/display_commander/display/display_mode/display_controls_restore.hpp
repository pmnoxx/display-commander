// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls exit restore (spec: Restore after exit): the session baseline mode, per-display HDR start state, the
// host_exit publish the daemon restores from, and the in-process restore when the game closes.

// Source Code <Display Commander>
#include "dm_host.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

struct PendingConfirm;

// One display whose Windows HDR the module changed away from its start state. Exit sets it back.
struct HdrRestoreEntry {
    wchar_t device[32]{};
    uint32_t restore_to = 0;  // 0 none, 1 set on, 2 set off
};

inline constexpr size_t kMaxHdrRestores = 4;

// Published to host_exit as raw bytes: the daemon copy restores from it, other games read it. Trivially copyable.
struct DisplayControlsRestoreState {
    wchar_t device[32]{};
    DEVMODEW mode{};
    uint32_t mode_valid = 0;
    HdrRestoreEntry hdr[kMaxHdrRestores]{};
    uint32_t valid = 0;
};
// Games read each other's copy (host_exit::ForEachPeer), 32-bit and 64-bit alike: same layout in both builds.
static_assert(sizeof(DEVMODEW) == 220 && sizeof(DisplayControlsRestoreState) == 564,
              "DisplayControlsRestoreState is shared between 32-bit and 64-bit games");

void CaptureBaselineModeIfNeeded(const displays::Display& display);
// Sets the mode restore from the captured baseline (no-op before the baseline is captured). Does not publish.
void PublishModeRestoreFromBaseline(const displays::Display& display);
void PublishRestoreState();
void ClearRestorePublish();

// HDR start state (spec: When each selector applies). The first read of a display's HDR in this session saves its
// on/off as the start state; later calls return the saved value and ignore current_enabled.
bool CaptureHdrStartState(const std::wstring& gdi_name, bool current_enabled);
// True when an accepted change left this display away from its start state (it has an exit HDR restore).
bool IsHdrApplied(const std::wstring& gdi_name);
// Marks the display applied (exit restores its start state) and publishes.
void MarkHdrApplied(const std::wstring& gdi_name);
// Drops the applied mark and exit HDR restore for this display (HDR is already back at the start state).
void ClearHdrApplied(const std::wstring& gdi_name);

// The user accepted the pending dialog change: keep its revert mode as the baseline (first time) and publish the
// restore for the mode / HDR it changed.
void OnConfirmAccepted(const displays::Display& display, const PendingConfirm& pending);

void OnHostExit(const host_exit::Context& context);

// Debug: this game's published restore and every other game's (pid) published mode restore, one per line.
std::string DescribeRestoreState();
// Debug: does to the display what game exit does (restore the published mode / HDR, or leave it to another game);
// the game keeps running and keeps its publish.
void RunExitRestoreNow();

// Game is closing: stop style apply, restore the published display/HDR now (so NGX teardown sees the old mode),
// and clear the daemon publish so it does not restore twice.
void NotifyGameClosing();
bool IsGameClosing();

}  // namespace modules::display_controls
