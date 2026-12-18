// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_restore.hpp"
#include "display_controls_confirm.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_query_worker.hpp"
#include "dm_host.hpp"
#include "utils/logging.hpp"
#include "utils/srwlock_wrapper.hpp"

// Libraries <standard C++>
#include <atomic>
#include <cstdio>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

SRWLOCK g_restore_lock = SRWLOCK_INIT;
DisplayControlsRestoreState g_restore{};
bool g_baseline_mode_captured = false;
DEVMODEW g_baseline_mode{};
wchar_t g_baseline_device[32]{};

// Per-display HDR start state and applied mark. Guarded by g_restore_lock. Kept for the whole game session.
struct HdrDisplayState {
    std::wstring device;
    bool start_enabled = false;
    bool applied = false;
};
std::vector<HdrDisplayState> g_hdr_states;

std::atomic<bool> g_game_closing{false};

constexpr DWORD kGameClosingApplyLockWaitMs = 2000;

bool ModesEqual(const DEVMODEW& a, const DEVMODEW& b) {
    return a.dmPelsWidth == b.dmPelsWidth && a.dmPelsHeight == b.dmPelsHeight
           && a.dmDisplayFrequency == b.dmDisplayFrequency && a.dmBitsPerPel == b.dmBitsPerPel;
}

void CopyDeviceName(wchar_t (&dest)[32], const std::wstring& gdi_name) {
    wcsncpy_s(dest, gdi_name.c_str(), _TRUNCATE);
}

// Another running game with this module published a mode restore for `device` (it changed that display's mode).
struct PeerModeQuery {
    const wchar_t* device = nullptr;
    uint32_t pid = 0;
    DEVMODEW original{};  // that game's restore target: the mode from before the first game changed it
};

bool FindPeerHoldingMode(const wchar_t* device, PeerModeQuery& query) {
    query.device = device;
    host_exit::ForEachPeer(
        "display_controls",
        [](uint32_t pid, const void* data, size_t size, void* user) {
            auto& q = *static_cast<PeerModeQuery*>(user);
            if (q.pid != 0 || size != sizeof(DisplayControlsRestoreState)) {
                return;
            }
            const auto& peer = *static_cast<const DisplayControlsRestoreState*>(data);
            if (peer.valid == 1 && peer.mode_valid == 1 && _wcsicmp(peer.device, q.device) == 0) {
                q.pid = pid;
                q.original = peer.mode;
            }
        },
        &query);
    return query.pid != 0;
}

// Spec: Several games. A game that changed the display first knows the mode from before any change; use it.
DEVMODEW OriginalMode(const std::wstring& device, const DEVMODEW& before_own_change) {
    PeerModeQuery peer;
    if (!FindPeerHoldingMode(device.c_str(), peer)) {
        return before_own_change;
    }
    LogInfo("[display_controls] pid %u already changed %ls: exit restores its original %lux%lu @ %lu Hz", peer.pid,
            device.c_str(), peer.original.dmPelsWidth, peer.original.dmPelsHeight, peer.original.dmDisplayFrequency);
    return peer.original;
}

HdrDisplayState* FindHdrStateLocked(const std::wstring& gdi_name) {
    for (HdrDisplayState& state : g_hdr_states) {
        if (state.device == gdi_name) {
            return &state;
        }
    }
    return nullptr;
}

// Rewrites g_restore.hdr from the applied marks and recomputes g_restore.valid. Caller holds g_restore_lock.
void RebuildHdrRestoreLocked() {
    for (HdrRestoreEntry& entry : g_restore.hdr) {
        entry = {};
    }
    size_t count = 0;
    for (const HdrDisplayState& state : g_hdr_states) {
        if (!state.applied) {
            continue;
        }
        if (count >= kMaxHdrRestores) {
            LogWarn("[display_controls] too many HDR restores; %ls not restored on exit", state.device.c_str());
            continue;
        }
        HdrRestoreEntry& entry = g_restore.hdr[count++];
        CopyDeviceName(entry.device, state.device);
        entry.restore_to = state.start_enabled ? 1u : 2u;
    }
    g_restore.valid = (g_restore.mode_valid == 1 || count > 0) ? 1u : 0u;
}

void UpdatePublishedRestoreAfterAccept(const displays::Display& display, const PendingConfirm& pending,
                                       bool mode_changed) {
    // The module made the pending HDR change, so the display is applied when it now differs from its start state.
    const bool hdr_pending = pending.had_hdr_snapshot && !pending.hdr_device.empty();
    bool hdr_supported = false;
    bool hdr_enabled = false;
    const bool hdr_known = hdr_pending && QueryWindowsHdr(pending.hdr_device, hdr_supported, hdr_enabled)
                           && hdr_supported;

    utils::SRWLockExclusive lock(g_restore_lock);
    if (mode_changed && g_baseline_mode_captured) {
        CopyDeviceName(g_restore.device, g_baseline_device);
        g_restore.mode = g_baseline_mode;
        g_restore.mode.dmSize = sizeof(g_restore.mode);
        g_restore.mode_valid = 1;
    }
    if (hdr_known) {
        if (HdrDisplayState* state = FindHdrStateLocked(pending.hdr_device)) {
            state->applied = hdr_enabled != state->start_enabled;
        }
    }
    RebuildHdrRestoreLocked();
    if (g_restore.mode_valid == 1 && g_restore.device[0] == L'\0') {
        CopyDeviceName(g_restore.device, display.gdi_name);
    }
}

}  // namespace

void CaptureBaselineModeIfNeeded(const displays::Display& display) {
    {
        utils::SRWLockShared lock(g_restore_lock);
        if (g_baseline_mode_captured) {
            return;
        }
    }
    DEVMODEW mode{};
    if (!ReadCurrentDevMode(display, mode)) {
        return;
    }
    mode = OriginalMode(display.gdi_name, mode);
    utils::SRWLockExclusive lock(g_restore_lock);
    if (g_baseline_mode_captured) {
        return;
    }
    g_baseline_mode = mode;
    CopyDeviceName(g_baseline_device, display.gdi_name);
    g_baseline_mode_captured = true;
}

void PublishModeRestoreFromBaseline(const displays::Display& display) {
    utils::SRWLockExclusive lock(g_restore_lock);
    if (!g_baseline_mode_captured) {
        return;
    }
    CopyDeviceName(g_restore.device, g_baseline_device);
    g_restore.mode = g_baseline_mode;
    g_restore.mode.dmSize = sizeof(g_restore.mode);
    g_restore.mode_valid = 1;
    if (g_restore.device[0] == L'\0') {
        CopyDeviceName(g_restore.device, display.gdi_name);
    }
    g_restore.valid = 1;
}

bool CaptureHdrStartState(const std::wstring& gdi_name, bool current_enabled) {
    utils::SRWLockExclusive lock(g_restore_lock);
    if (const HdrDisplayState* state = FindHdrStateLocked(gdi_name)) {
        return state->start_enabled;
    }
    g_hdr_states.push_back({gdi_name, current_enabled, false});
    LogInfo("[display_controls] HDR start state %s on %ls", current_enabled ? "on" : "off", gdi_name.c_str());
    return current_enabled;
}

bool IsHdrApplied(const std::wstring& gdi_name) {
    utils::SRWLockShared lock(g_restore_lock);
    const HdrDisplayState* state = FindHdrStateLocked(gdi_name);
    return state != nullptr && state->applied;
}

void MarkHdrApplied(const std::wstring& gdi_name) {
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        HdrDisplayState* state = FindHdrStateLocked(gdi_name);
        if (state == nullptr) {
            return;
        }
        state->applied = true;
        RebuildHdrRestoreLocked();
    }
    PublishRestoreState();
}

void ClearHdrApplied(const std::wstring& gdi_name) {
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        HdrDisplayState* state = FindHdrStateLocked(gdi_name);
        if (state == nullptr || !state->applied) {
            return;
        }
        state->applied = false;
        RebuildHdrRestoreLocked();
    }
    PublishRestoreState();
}

void PublishRestoreState() {
    DisplayControlsRestoreState state{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        state = g_restore;
    }
    if (state.valid != 1) {
        host_exit::Clear("display_controls");
        return;
    }
    host_exit::Publish("display_controls", state);
}

void ClearRestorePublish() {
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        g_restore = {};
        // Start states stay for the session; disable drops the applied marks with the publish.
        for (HdrDisplayState& state : g_hdr_states) {
            state.applied = false;
        }
        g_baseline_mode_captured = false;
        g_baseline_mode = {};
        g_baseline_device[0] = L'\0';
    }
    host_exit::Clear("display_controls");
}

void OnConfirmAccepted(const displays::Display& display, const PendingConfirm& pending) {
    const bool mode_changed = pending.revert_mode_was_applied;
    if (mode_changed) {
        bool captured = false;
        {
            utils::SRWLockShared lock(g_restore_lock);
            captured = g_baseline_mode_captured;
        }
        const DEVMODEW original = captured ? DEVMODEW{} : OriginalMode(pending.device, pending.revert_mode);
        utils::SRWLockExclusive lock(g_restore_lock);
        if (!g_baseline_mode_captured) {
            g_baseline_mode = original;
            CopyDeviceName(g_baseline_device, pending.device);
            g_baseline_mode_captured = true;
        }
    }
    UpdatePublishedRestoreAfterAccept(display, pending, mode_changed);
    PublishRestoreState();
}

bool IsGameClosing() { return g_game_closing.load(std::memory_order_acquire); }

void NotifyGameClosing() {
    bool expected = false;
    if (!g_game_closing.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }
    LogInfo("[display_controls] game closing: restore display before process teardown");

    DisplayControlsRestoreState saved{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        saved = g_restore;
    }
    // Drop an unaccepted dialog change first (reverts to last accepted), then restore the session baseline.
    // Bounded: the query worker may be inside ChangeDisplaySettingsExW waiting on this (window) thread.
    {
        BoundedApplyLock apply_lock(kGameClosingApplyLockWaitMs);
        if (apply_lock.acquired()) {
            CancelPendingConfirm();
        } else {
            LogWarn("[display_controls] game closing: query worker busy, pending dialog change not reverted here");
        }
    }
    if (saved.valid == 1) {
        host_exit::Context ctx{};
        ctx.data = &saved;
        ctx.size = sizeof(saved);
        ctx.log = [](const char* line) {
            if (line != nullptr) {
                LogInfo("[display_controls] %s", line);
            }
        };
        OnHostExit(ctx);
    }
    ClearRestorePublish();
}

void OnHostExit(const host_exit::Context& context) {
    if (context.size != sizeof(DisplayControlsRestoreState) || context.data == nullptr) {
        return;
    }
    const auto& saved = *static_cast<const DisplayControlsRestoreState*>(context.data);
    if (saved.valid != 1) {
        return;
    }
    auto log_line = [&](const char* line) {
        if (context.log != nullptr) {
            context.log(line);
        }
    };

    PeerModeQuery peer;
    if (saved.mode_valid == 1 && saved.device[0] != L'\0' && FindPeerHoldingMode(saved.device, peer)) {
        // Spec: Several games. The last game that changed this display restores it.
        char line[128];
        std::snprintf(line, sizeof(line), "display mode restore left to pid %u (it still changes this display)",
                      peer.pid);
        log_line(line);
    } else if (saved.mode_valid == 1 && saved.device[0] != L'\0') {
        DEVMODEW current{};
        if (ReadCurrentDevModePhysical(saved.device, current)) {
            if (!ModesEqual(current, saved.mode)) {
                DEVMODEW mode = saved.mode;
                mode.dmSize = sizeof(mode);
                const LONG rc = win32_direct::ChangeDisplaySettingsExW(saved.device, &mode, nullptr, 0, nullptr);
                if (rc == DISP_CHANGE_SUCCESSFUL) {
                    log_line("display mode restored");
                } else {
                    log_line("display mode restore failed");
                }
            }
        }
    }

    for (const HdrRestoreEntry& entry : saved.hdr) {
        if ((entry.restore_to != 1 && entry.restore_to != 2) || entry.device[0] == L'\0') {
            continue;
        }
        LUID adapter_id{};
        UINT32 target_id = 0;
        if (FindPathForGdiName(entry.device, adapter_id, target_id)) {
            const bool enable = entry.restore_to == 1;
            bool supported = false;
            bool enabled = false;
            if (QueryAdvancedColor(adapter_id, target_id, supported, enabled) && supported && enabled != enable) {
                if (SetAdvancedColor(adapter_id, target_id, enable)) {
                    log_line(enable ? "HDR restored on" : "HDR restored off");
                } else {
                    log_line("HDR restore failed");
                }
            }
        }
    }
}

namespace {

void AppendRestoreLine(std::string& out, const char* who, const DisplayControlsRestoreState& state) {
    char line[256];
    std::snprintf(line, sizeof(line), "%s: valid=%u mode_valid=%u device=%ls restore_to=%lux%lu @ %lu Hz hdr=", who,
                  state.valid, state.mode_valid, state.device, state.mode.dmPelsWidth, state.mode.dmPelsHeight,
                  state.mode.dmDisplayFrequency);
    out += line;
    for (const HdrRestoreEntry& entry : state.hdr) {
        if (entry.restore_to == 1 || entry.restore_to == 2) {
            std::snprintf(line, sizeof(line), "%ls:%s ", entry.device, entry.restore_to == 1 ? "on" : "off");
            out += line;
        }
    }
    out += "\n";
}

}  // namespace

std::string DescribeRestoreState() {
    DisplayControlsRestoreState own{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        own = g_restore;
    }
    std::string out;
    AppendRestoreLine(out, "this game", own);
    host_exit::ForEachPeer(
        "display_controls",
        [](uint32_t pid, const void* data, size_t size, void* user) {
            auto& text = *static_cast<std::string*>(user);
            if (size != sizeof(DisplayControlsRestoreState)) {
                text += "pid " + std::to_string(pid) + ": other layout (" + std::to_string(size) + " bytes)\n";
                return;
            }
            AppendRestoreLine(text, ("pid " + std::to_string(pid)).c_str(),
                              *static_cast<const DisplayControlsRestoreState*>(data));
        },
        &out);
    return out;
}

void RunExitRestoreNow() {
    DisplayControlsRestoreState saved{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        saved = g_restore;
    }
    host_exit::Context ctx{};
    ctx.data = &saved;
    ctx.size = sizeof(saved);
    ctx.log = [](const char* line) {
        if (line != nullptr) {
            LogInfo("[display_controls] exit_restore: %s", line);
        }
    };
    OnHostExit(ctx);
}

}  // namespace modules::display_controls
