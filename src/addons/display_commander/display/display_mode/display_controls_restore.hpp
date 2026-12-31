// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls exit restore (spec: Restore after exit): the mode and the Windows HDR state from before the first
// change to a display, the host_exit publish the daemon restores from, and the in-process restore when the game closes.

// Source Code <Display Commander>
#include "dm_host.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

// One display whose Windows HDR the module changed. Exit sets it back to the state from before the first change.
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

// Exit restores are published before the change they undo: a game that is killed right after it, also while the
// 30-second question is open, leaves the display as it was.

// Called before every mode change. The first one keeps the mode to put back and returns true. The mode of one display
// is changed at a time: another display whose mode was changed before gets its own mode back.
bool BeginModeRestore(const displays::Display& display);
// The change BeginModeRestore was called for did not happen or was taken back: nothing to restore any more.
void EndModeRestore();
// Another running game changed the mode of this display (spec: Several games).
bool IsModeChangedByPeer(const std::wstring& gdi_name);

// What exit sets this display's Windows HDR to (HdrRestoreEntry::restore_to), 0 when it leaves it alone.
uint32_t GetHdrRestore(const std::wstring& gdi_name);
void SetHdrRestore(const std::wstring& gdi_name, uint32_t restore_to);
// Windows HDR of this display from before the first change, by this game or by another one that still runs.
// current_enabled when nobody changed it.
bool OriginalHdr(const std::wstring& gdi_name, bool current_enabled);

void OnHostExit(const host_exit::Context& context);

// Debug: this game's published restore and every other game's (pid) published restore, one per line.
std::string DescribeRestoreState();
// Debug: does to the display what game exit does (restore the published mode / HDR, or leave it to another game);
// the game keeps running and keeps its publish.
void RunExitRestoreNow();

// Game is closing: stop style apply, restore the published display/HDR now (so NGX teardown sees the old mode),
// and clear the daemon publish so it does not restore twice.
void NotifyGameClosing();
bool IsGameClosing();

}  // namespace modules::display_controls
