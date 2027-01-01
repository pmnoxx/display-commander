// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls query worker (spec: display_module.md UI draw cost). Owns every slow display / HDR / registry
// call: it builds the snapshot the Display section draws from, and runs the applies the UI queues. The render thread
// only reads GetDisplayState() and calls QueueCommand / RequestDisplayStateRefresh, which never block.

// Source Code <Display Commander>
#include "display_controls_display_mode.hpp"
#include "display_controls_settings.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

struct ConfirmView {
    bool active = false;
    ULONGLONG deadline_ms = 0;  // ConfirmNowMs() clock (display_controls_confirm.hpp)
    std::string title;
    DisplayPick pick;  // unaccepted: what the combos show meanwhile
};

// Immutable once published.
struct DisplayStateSnapshot {
    std::string display_id;           // extended_id of the display this was built for ("" = none)
    uint64_t displays_generation = 0;  // displays::Snapshot generation it was built from
    std::vector<ModeEntry> modes;      // resolutions highest to lowest, each with its refresh rates
    bool hdr_known = false;
    bool hdr_supported = false;
    bool hdr_enabled = false;
    ConfirmView confirm;
};

enum class CommandKind {
    ApplyResolution,  // width/height; sets resolution_changed
    ApplyRefresh,     // width/height shown + chosen refresh; sets refresh_rate_changed
    ApplyHdr,
    ResetResolution,  // "Default": clears resolution_changed; the current mode is kept
    ResetRefresh,     // "Default": clears refresh_rate_changed; the current mode is kept
    Accept,
    Cancel,
};

struct Command {
    CommandKind kind = CommandKind::Accept;
    int width = 0;
    int height = 0;
    uint32_t refresh_num = 0;
    uint32_t refresh_den = 0;
    HdrMode hdr = HdrMode::Default;
    std::string display_id;  // the display whose choices the user saw
};

void StartQueryWorker();
void StopQueryWorker();  // bounded wait; a worker stuck in a driver call exits on its own later

// Latest snapshot, or nullptr before the first build. Cheap (shared lock + shared_ptr copy).
std::shared_ptr<const DisplayStateSnapshot> GetDisplayState();

// Called by the Display section every frame. Marks the UI as open (the worker refreshes every 2 s while it is) and
// wakes the worker only when the snapshot is missing or was built for another display / displays generation.
void RequestDisplayStateRefresh();
// Wakes the worker for a new displays snapshot (kDisplaysChanged), so an outside mode change is seen with the UI closed.
void NotifyDisplaysChanged();

// Queues an apply for the worker and wakes it. Returns at once.
void QueueCommand(const Command& command);
void QueueCommand(CommandKind kind);

// Serializes everything that applies or reverts display mode / HDR and touches the pending confirm: the query worker
// holds it while it runs commands; game close and disable take it with BoundedApplyLock.
SRWLOCK& GetApplyLock();

// Takes GetApplyLock() exclusively, waiting at most timeout_ms. Used by game close and disable, which must not hang
// when the worker is inside a driver call that waits on the game's window thread.
class BoundedApplyLock {
public:
    explicit BoundedApplyLock(DWORD timeout_ms);
    ~BoundedApplyLock();
    BoundedApplyLock(const BoundedApplyLock&) = delete;
    BoundedApplyLock& operator=(const BoundedApplyLock&) = delete;
    bool acquired() const { return acquired_; }

private:
    bool acquired_ = false;
};

}  // namespace modules::display_controls
