// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_query_worker.hpp"
#include "display_controls_confirm.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_restore.hpp"
#include "display_controls_settings.hpp"
#include "display_controls_startup_apply.hpp"
#include "dm_host.hpp"
#include "utils/logging.hpp"
#include "utils/srwlock_wrapper.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <atomic>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

// Spec: UI draw cost. Mode enumeration, preferred mode, HDR state, mode / HDR writes and DPI registry writes all run
// here. Drawing the Display section with them on the render thread every frame took a game from 120 to 20 FPS.

constexpr ULONGLONG kUiOpenWindowMs = 3000;     // UI counts as open this long after its last draw
constexpr ULONGLONG kUiRefreshMs = 2000;        // snapshot rebuild interval while the UI is open
constexpr DWORD kFastTickMs = 250;              // confirm deadline / saved startup apply retry
constexpr ULONGLONG kMismatchWakeMinMs = 100;   // draw wakes the worker for a stale snapshot at most this often
constexpr DWORD kQueryWorkerStopWaitMs = 1000;

struct QueryWorkerHandles {
    HANDLE thread = nullptr;
    HANDLE wake = nullptr;  // auto-reset
    HANDLE stop = nullptr;  // manual-reset
};

SRWLOCK g_worker_lock = SRWLOCK_INIT;  // guards g_worker (start / stop / signal)
QueryWorkerHandles g_worker{};

SRWLOCK g_apply_lock = SRWLOCK_INIT;

SRWLOCK g_state_lock = SRWLOCK_INIT;  // guards g_state (pointer swap only)
std::shared_ptr<const DisplayStateSnapshot> g_state;

SRWLOCK g_command_lock = SRWLOCK_INIT;  // guards g_commands
std::vector<Command> g_commands;

std::atomic<ULONGLONG> g_ui_request_ms{0};
std::atomic<ULONGLONG> g_last_mismatch_wake_ms{0};
std::atomic<bool> g_confirm_active{false};

// Worker-thread only.
ULONGLONG g_last_build_ms = 0;
bool g_dirty = true;
uint64_t g_outside_check_generation = 0;  // displays generation last checked for an outside mode change

void WakeWorker() {
    utils::SRWLockShared lock(g_worker_lock);
    if (g_worker.wake != nullptr) {
        SetEvent(g_worker.wake);
    }
}

void PublishState(std::shared_ptr<const DisplayStateSnapshot> state) {
    utils::SRWLockExclusive lock(g_state_lock);
    g_state = std::move(state);
}

bool IsUiOpen(ULONGLONG now) {
    const ULONGLONG last = g_ui_request_ms.load(std::memory_order_acquire);
    return last != 0 && now - last < kUiOpenWindowMs;
}

ConfirmView ReadConfirmView() {
    const PendingConfirm& pending = GetPendingConfirm();
    return {pending.active, pending.deadline_ms, pending.title, pending.pick};
}

// "59.94 Hz" as in the combo: the pick only has the whole-Hz rate of the mode (59).
std::string RefreshLabel(const DisplayPick& pick) {
    if (const auto state = GetDisplayState()) {
        for (const ModeEntry& mode : state->modes) {
            for (const RefreshEntry& refresh : mode.refreshes) {
                if (mode.res.width == pick.width && mode.res.height == pick.height
                    && refresh.numerator == pick.refresh_num && refresh.denominator == pick.refresh_den) {
                    return refresh.label;
                }
            }
        }
    }
    return FormatHz(static_cast<double>(pick.refresh_num) / pick.refresh_den);
}

bool ApplyModePick(const displays::Display& display, const DisplayPick& pick) {
    const bool restore_new = BeginModeRestore(display);
    const OwnedMode owned_before = GetOwnedMode();
    DEVMODEW before{};
    const bool with_refresh = pick.refresh_rate_changed && pick.refresh_num > 0 && pick.refresh_den > 0;
    if (!ReadCurrentDevMode(display, before)
        || !ApplyDisplayMode(display, pick.width, pick.height, with_refresh ? pick.refresh_num : 0, pick.refresh_den)) {
        if (restore_new) {
            EndModeRestore();
        }
        return false;
    }
    PendingConfirm& pending = GetPendingConfirm();
    if (!pending.mode_changed) {  // later changes keep what the first unaccepted one goes back to
        pending.mode_changed = true;
        pending.revert_mode = before;
        pending.revert_owned = owned_before;
        pending.mode_restore_new = restore_new;
    }
    std::string title = "Keep " + std::to_string(pick.width) + "x" + std::to_string(pick.height);
    if (with_refresh) {
        title += " @ " + RefreshLabel(pick);
    }
    AskToKeep(display, pick, title + "?");
    return true;
}

// Spec: When each selector applies (HDR). Default puts back the HDR state from before Display Commander changed it.
void ApplyHdrPick(const displays::Display& display, HdrMode mode) {
    bool supported = false;
    bool enabled = false;
    if (!QueryWindowsHdr(display.gdi_name, supported, enabled)) {
        LogWarn("[display_controls] HDR query failed");
        return;
    }
    if (!supported && mode != HdrMode::Default) {
        LogWarn("[display_controls] Active display does not support Windows HDR");
        return;
    }
    PendingConfirm& pending = GetPendingConfirm();
    DisplayPick pick = CurrentPick();
    pick.hdr = mode;
    const uint32_t restore_before = GetHdrRestore(display.gdi_name);
    const bool original = OriginalHdr(display.gdi_name, enabled);
    bool target = restore_before != 0 ? original : enabled;
    if (mode != HdrMode::Default) {
        target = mode == HdrMode::ForceOn;
        if (target != original) {
            SetHdrRestore(display.gdi_name, original ? 1 : 2);
        }
    }
    if (enabled == target) {
        LogInfo("[display_controls] HDR already %s, nothing to switch", enabled ? "on" : "off");
        if (pending.active) {
            AskToKeep(display, pick, pending.title);
        } else {
            SavePick(pick);
            if (target == original) {
                SetHdrRestore(display.gdi_name, 0);
            }
        }
        return;
    }
    if (!SetWindowsHdr(display.gdi_name, target)) {
        SetHdrRestore(display.gdi_name, restore_before);
        return;
    }
    if (!pending.hdr_changed) {
        pending.hdr_changed = true;
        pending.revert_hdr_enabled = enabled;
        pending.revert_hdr_restore = restore_before;
    }
    pending.hdr_enabled = target;
    AskToKeep(display, pick, target ? "Keep HDR On?" : "Keep HDR Off?");
}

// Caller holds g_apply_lock.
void RunCommand(const Command& command) {
    switch (command.kind) {
        case CommandKind::Accept:
            AcceptPendingConfirm();
            return;
        case CommandKind::Cancel:
            CancelPendingConfirm();
            return;
        case CommandKind::ResetResolution:
        case CommandKind::ResetRefresh: {
            // An unaccepted pick is reverted first, so Default never keeps a mode the user did not accept.
            CancelPendingConfirm();
            (command.kind == CommandKind::ResetResolution ? g_settings.resolution_changed
                                                          : g_settings.refresh_rate_changed)
                .SetValue(false);
            if (!g_settings.resolution_changed.GetValue()
                && !g_settings.refresh_rate_changed.GetValue()) {
                SetOwnedMode({});  // nothing picked: the game's own mode changes go through again
            }
            return;
        }
        default:
            break;
    }

    const auto snapshot = displays::Get();
    const displays::Display* active = ResolveActiveDisplay(*snapshot);
    if (active == nullptr || active->gdi_name.empty()) {
        LogWarn("[display_controls] no active display; change dropped");
        return;
    }

    if (GetPendingConfirm().active && GetPendingConfirm().device != active->gdi_name) {
        CancelPendingConfirm();  // an unaccepted change on another display
    }
    if (command.kind == CommandKind::ApplyHdr) {
        ApplyHdrPick(*active, command.hdr);
        return;
    }

    uint32_t refresh_num = command.refresh_num;
    uint32_t refresh_den = command.refresh_den;
    if (command.kind == CommandKind::ApplyResolution) {
        // A new resolution keeps the refresh rate the user picked before, if any.
        refresh_num = 0;
        refresh_den = 0;
        if (g_settings.refresh_rate_changed.GetValue() && g_settings.refresh_num.GetValue() > 0
            && g_settings.refresh_den.GetValue() > 0) {
            refresh_num = static_cast<uint32_t>(g_settings.refresh_num.GetValue());
            refresh_den = static_cast<uint32_t>(g_settings.refresh_den.GetValue());
        }
    }
    RememberConfirmSettingsSnapshot();
    if (ApplyResolutionSelection(*active, command.width, command.height, refresh_num, refresh_den)) {
        if (command.kind == CommandKind::ApplyResolution) {
            g_settings.resolution_changed.SetValue(true);
        } else {
            g_settings.refresh_rate_changed.SetValue(true);
        }
    } else {
        DiscardConfirmSnapshotIfIdle();
    }
}

std::shared_ptr<DisplayStateSnapshot> BuildState(const displays::Snapshot& displays_snapshot,
                                                 const displays::Display* active, ConfirmView confirm) {
    auto state = std::make_shared<DisplayStateSnapshot>();
    state->displays_generation = displays_snapshot.generation;
    state->confirm = std::move(confirm);
    if (active == nullptr || active->gdi_name.empty()) {
        return state;
    }
    state->display_id = active->extended_id;
    state->modes = BuildModeList(*active);
    bool supported = false;
    bool enabled = false;
    state->hdr_known = QueryWindowsHdr(active->gdi_name, supported, enabled);
    state->hdr_supported = state->hdr_known && supported;
    state->hdr_enabled = state->hdr_supported && enabled;
    return state;
}

bool SameConfirm(const ConfirmView& a, const ConfirmView& b) {
    return a.active == b.active && a.deadline_ms == b.deadline_ms && a.title == b.title;
}

void RunWorkerPass() {
    std::vector<Command> commands;
    {
        utils::SRWLockExclusive lock(g_command_lock);
        commands.swap(g_commands);
    }

    ConfirmView confirm;
    {
        utils::SRWLockExclusive lock(g_apply_lock);
        if (!IsGameClosing()) {
            TryApplySavedModeOnStartup();
            TryApplySavedHdrOnStartup();
            for (const Command& command : commands) {
                RunCommand(command);
            }
            TickConfirmDeadline();
            // Spec: Outside mode change. Not while the dialog is open; checked once per new displays snapshot.
            const uint64_t generation = displays::Get()->generation;
            if (!GetPendingConfirm().active && generation != g_outside_check_generation) {
                g_outside_check_generation = generation;
                DetectOutsideModeChange();
            }
        }
        confirm = ReadConfirmView();
    }
    g_confirm_active.store(confirm.active, std::memory_order_release);
    if (!commands.empty()) {
        g_dirty = true;
    }

    const ULONGLONG now = ConfirmNowMs();
    const auto current = GetDisplayState();
    const auto displays_snapshot = displays::Get();
    const displays::Display* active = ResolveActiveDisplay(*displays_snapshot);
    const std::string active_id = active != nullptr ? active->extended_id : std::string();
    const bool mismatch = current == nullptr || current->display_id != active_id
                          || current->displays_generation != displays_snapshot->generation;

    if (IsUiOpen(now) && (g_dirty || mismatch || now - g_last_build_ms >= kUiRefreshMs)) {
        PublishState(BuildState(*displays_snapshot, active, std::move(confirm)));
        g_last_build_ms = now;
        g_dirty = false;
        return;
    }
    // UI closed: no queries. Keep the prompt in the published snapshot current (copy, no driver calls).
    if (current != nullptr && !SameConfirm(current->confirm, confirm)) {
        auto copy = std::make_shared<DisplayStateSnapshot>(*current);
        copy->confirm = std::move(confirm);
        PublishState(std::move(copy));
    }
}

DWORD ComputeWaitMs() {
    const ULONGLONG now = ConfirmNowMs();
    DWORD wait = INFINITE;
    if (g_confirm_active.load(std::memory_order_acquire) || IsSavedStartupApplyPending()) {
        wait = kFastTickMs;
    }
    if (IsUiOpen(now)) {
        const ULONGLONG since = now - g_last_build_ms;
        const ULONGLONG until_refresh = since >= kUiRefreshMs ? 0 : kUiRefreshMs - since;
        wait = std::min<DWORD>(wait, static_cast<DWORD>(std::max<ULONGLONG>(until_refresh, 50)));
    }
    return wait;
}

DWORD WINAPI QueryWorkerThread(LPVOID param) {
    // Owned by this thread: StopQueryWorker never closes wake / stop, so a worker stuck in a driver call past the
    // bounded stop wait still has valid handles when it returns.
    auto* handles = static_cast<QueryWorkerHandles*>(param);
    const HANDLE wait_handles[2] = {handles->stop, handles->wake};
    g_last_build_ms = 0;
    g_dirty = true;
    g_outside_check_generation = 0;
    for (;;) {
        const DWORD wait = WaitForMultipleObjects(2, wait_handles, FALSE, ComputeWaitMs());
        if (wait != WAIT_OBJECT_0 + 1 && wait != WAIT_TIMEOUT) {
            break;  // stop, or wait failed
        }
        if (WaitForSingleObject(handles->stop, 0) == WAIT_OBJECT_0) {
            break;
        }
        RunWorkerPass();
    }
    CloseHandle(handles->wake);
    CloseHandle(handles->stop);
    delete handles;
    return 0;
}

}  // namespace

SRWLOCK& GetApplyLock() { return g_apply_lock; }

BoundedApplyLock::BoundedApplyLock(DWORD timeout_ms) {
    for (DWORD waited = 0;; ++waited) {
        if (TryAcquireSRWLockExclusive(&g_apply_lock) != FALSE) {
            acquired_ = true;
            return;
        }
        if (waited >= timeout_ms) {
            return;
        }
        Sleep(1);
    }
}

BoundedApplyLock::~BoundedApplyLock() {
    if (acquired_) {
        ReleaseSRWLockExclusive(&g_apply_lock);
    }
}

void StartQueryWorker() {
    utils::SRWLockExclusive lock(g_worker_lock);
    if (g_worker.thread != nullptr) {
        return;
    }
    auto* handles = new QueryWorkerHandles{};
    handles->wake = CreateEventW(nullptr, FALSE, TRUE, nullptr);  // signalled: first pass runs at once
    handles->stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    QueryWorkerHandles copy = *handles;
    HANDLE thread = nullptr;
    if (handles->wake != nullptr && handles->stop != nullptr) {
        thread = CreateThread(nullptr, 0, &QueryWorkerThread, handles, 0, nullptr);
    }
    if (thread == nullptr) {
        LogError("[display_controls] query worker CreateThread failed, error=%lu", GetLastError());
        if (copy.wake != nullptr) {
            CloseHandle(copy.wake);
        }
        if (copy.stop != nullptr) {
            CloseHandle(copy.stop);
        }
        delete handles;
        return;
    }
    // From here the thread owns *handles. Keep copies for signalling only.
    copy.thread = thread;
    g_worker = copy;
}

void StopQueryWorker() {
    QueryWorkerHandles worker{};
    {
        utils::SRWLockExclusive lock(g_worker_lock);
        worker = g_worker;
        g_worker = {};
    }
    {
        utils::SRWLockExclusive lock(g_command_lock);
        g_commands.clear();
    }
    PublishState(nullptr);
    g_confirm_active.store(false, std::memory_order_release);
    if (worker.thread == nullptr) {
        return;
    }
    SetEvent(worker.stop);
    if (WaitForSingleObject(worker.thread, kQueryWorkerStopWaitMs) != WAIT_OBJECT_0) {
        LogWarn("[display_controls] query worker still busy after %lu ms; it exits on its own",
                kQueryWorkerStopWaitMs);
    }
    CloseHandle(worker.thread);
}

std::shared_ptr<const DisplayStateSnapshot> GetDisplayState() {
    utils::SRWLockShared lock(g_state_lock);
    return g_state;
}

void NotifyDisplaysChanged() { WakeWorker(); }

void RequestDisplayStateRefresh() {
    const ULONGLONG now = ConfirmNowMs();
    const ULONGLONG previous = g_ui_request_ms.exchange(now, std::memory_order_acq_rel);
    const bool just_opened = previous == 0 || now - previous >= kUiOpenWindowMs;

    bool stale = false;
    if (!just_opened) {
        // No display enumeration here (render thread): the worker's 2 s refresh and NotifyDisplaysChanged (Target
        // Display change) catch a snapshot built for another display.
        stale = GetDisplayState() == nullptr;
        if (stale) {
            const ULONGLONG last_wake = g_last_mismatch_wake_ms.load(std::memory_order_acquire);
            if (now - last_wake < kMismatchWakeMinMs) {
                stale = false;
            } else {
                g_last_mismatch_wake_ms.store(now, std::memory_order_release);
            }
        }
    }
    if (just_opened || stale) {
        WakeWorker();
    }
}

void QueueCommand(const Command& command) {
    {
        utils::SRWLockExclusive lock(g_command_lock);
        g_commands.push_back(command);
    }
    WakeWorker();
}

void QueueCommand(CommandKind kind) {
    Command command;
    command.kind = kind;
    QueueCommand(command);
}

}  // namespace modules::display_controls
