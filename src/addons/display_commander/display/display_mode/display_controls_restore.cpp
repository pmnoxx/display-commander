// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_restore.hpp"
#include "display_controls_confirm.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_query_worker.hpp"
#include "dm_host.hpp"
#include "hooks/dxgi/dxgi_present_hooks.hpp"
#include "utils/logging.hpp"
#include "utils/srwlock_wrapper.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <iterator>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

SRWLOCK g_restore_lock = SRWLOCK_INIT;
DisplayControlsRestoreState g_restore{};

std::atomic<bool> g_game_closing{false};

constexpr DWORD kGameClosingApplyLockWaitMs = 2000;

bool ModesEqual(const DEVMODEW& a, const DEVMODEW& b) {
    return a.dmPelsWidth == b.dmPelsWidth && a.dmPelsHeight == b.dmPelsHeight
           && a.dmDisplayFrequency == b.dmDisplayFrequency && a.dmBitsPerPel == b.dmBitsPerPel;
}

void CopyDeviceName(wchar_t (&dest)[32], const std::wstring& gdi_name) {
    wcsncpy_s(dest, gdi_name.c_str(), _TRUNCATE);
}

// Another running game with this module that changed the mode / HDR of `device` (spec: Several games).
struct PeerQuery {
    const wchar_t* device = nullptr;
    uint32_t mode_pid = 0;  // 0: none
    DEVMODEW mode{};        // that game's restore target: the mode from before the first game changed it
    uint32_t hdr_pid = 0;
    uint32_t hdr_restore_to = 0;
};

PeerQuery FindPeers(const wchar_t* device) {
    PeerQuery query{device};
    host_exit::ForEachPeer(
        "display_controls",
        [](uint32_t pid, const void* data, size_t size, void* user) {
            auto& q = *static_cast<PeerQuery*>(user);
            if (size != sizeof(DisplayControlsRestoreState)) {
                return;
            }
            const auto& peer = *static_cast<const DisplayControlsRestoreState*>(data);
            if (peer.valid != 1) {
                return;
            }
            if (q.mode_pid == 0 && peer.mode_valid == 1 && _wcsicmp(peer.device, q.device) == 0) {
                q.mode_pid = pid;
                q.mode = peer.mode;
            }
            for (const HdrRestoreEntry& entry : peer.hdr) {
                if (q.hdr_pid == 0 && entry.restore_to != 0 && _wcsicmp(entry.device, q.device) == 0) {
                    q.hdr_pid = pid;
                    q.hdr_restore_to = entry.restore_to;
                }
            }
        },
        &query);
    return query;
}

// Caller holds g_restore_lock. restore_to 0: a free entry.
HdrRestoreEntry* FindHdrEntryLocked(const wchar_t* gdi_name) {
    for (HdrRestoreEntry& entry : g_restore.hdr) {
        if (entry.restore_to != 0 && _wcsicmp(entry.device, gdi_name) == 0) {
            return &entry;
        }
    }
    return nullptr;
}

void PublishRestoreState() {
    DisplayControlsRestoreState state{};
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        g_restore.valid = g_restore.mode_valid;
        for (const HdrRestoreEntry& entry : g_restore.hdr) {
            g_restore.valid |= entry.restore_to != 0 ? 1u : 0u;
        }
        state = g_restore;
    }
    if (state.valid != 1) {
        host_exit::Clear("display_controls");
        return;
    }
    host_exit::Publish("display_controls", state);
}

// Puts saved.mode back on its display, unless another running game still changes that display: the last one does it.
void RestoreMode(const DisplayControlsRestoreState& saved, void (*log)(const char* line)) {
    if (saved.mode_valid != 1 || saved.device[0] == L'\0') {
        return;
    }
    if (const PeerQuery peer = FindPeers(saved.device); peer.mode_pid != 0) {
        char line[128];
        std::snprintf(line, sizeof(line), "display mode restore left to pid %u (it still changes this display)",
                      peer.mode_pid);
        log(line);
        return;
    }
    DEVMODEW current{};
    if (!ReadCurrentDevModePhysical(saved.device, current) || ModesEqual(current, saved.mode)) {
        return;
    }
    DEVMODEW mode = saved.mode;
    mode.dmSize = sizeof(mode);
    const LONG rc = win32_direct::ChangeDisplaySettingsExW(saved.device, &mode, nullptr, 0, nullptr);
    log(rc == DISP_CHANGE_SUCCESSFUL ? "display mode restored" : "display mode restore failed");
}

void LogLine(const char* line) { LogInfo("[display_controls] %s", line); }

}  // namespace

bool BeginModeRestore(const displays::Display& display) {
    DisplayControlsRestoreState saved{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        saved = g_restore;
    }
    if (saved.mode_valid == 1) {
        if (_wcsicmp(saved.device, display.gdi_name.c_str()) == 0) {
            return false;
        }
        LogInfo("[display_controls] mode change on %ls: %ls gets its own mode back", display.gdi_name.c_str(),
                saved.device);
        SetOwnedMode({});
        RestoreMode(saved, &LogLine);
        EndModeRestore();
        displays::RequestRefresh();
    }
    DEVMODEW mode{};
    if (!ReadCurrentDevMode(display, mode)) {
        return false;
    }
    // In exclusive fullscreen the current mode is the one of the game, not of the desktop.
    if (display_commanderhooks::dxgi::IsExclusiveFullscreen()) {
        DEVMODEW desktop{};
        desktop.dmSize = sizeof(desktop);
        if (EnumDisplaySettingsExW(display.gdi_name.c_str(), ENUM_REGISTRY_SETTINGS, &desktop, 0) != FALSE) mode = desktop;
    }
    if (const PeerQuery peer = FindPeers(display.gdi_name.c_str()); peer.mode_pid != 0) {
        LogInfo("[display_controls] pid %u already changed %ls: exit restores its original %lux%lu @ %lu Hz",
                peer.mode_pid, display.gdi_name.c_str(), peer.mode.dmPelsWidth, peer.mode.dmPelsHeight,
                peer.mode.dmDisplayFrequency);
        mode = peer.mode;
    }
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        CopyDeviceName(g_restore.device, display.gdi_name);
        g_restore.mode = mode;
        g_restore.mode.dmSize = sizeof(g_restore.mode);
        g_restore.mode_valid = 1;
    }
    PublishRestoreState();
    return true;
}

void EndModeRestore() {
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        g_restore.device[0] = L'\0';
        g_restore.mode = {};
        g_restore.mode_valid = 0;
    }
    PublishRestoreState();
}

bool IsModeChangedByPeer(const std::wstring& gdi_name) { return FindPeers(gdi_name.c_str()).mode_pid != 0; }

uint32_t GetHdrRestore(const std::wstring& gdi_name) {
    utils::SRWLockShared lock(g_restore_lock);
    const HdrRestoreEntry* entry = FindHdrEntryLocked(gdi_name.c_str());
    return entry != nullptr ? entry->restore_to : 0;
}

void SetHdrRestore(const std::wstring& gdi_name, uint32_t restore_to) {
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        HdrRestoreEntry* entry = FindHdrEntryLocked(gdi_name.c_str());
        if (entry == nullptr) {
            if (restore_to == 0) {
                return;
            }
            entry = std::ranges::find(g_restore.hdr, 0u, &HdrRestoreEntry::restore_to);
            if (entry == std::end(g_restore.hdr)) {
                LogWarn("[display_controls] too many HDR restores; %ls not restored on exit", gdi_name.c_str());
                return;
            }
            CopyDeviceName(entry->device, gdi_name);
        }
        entry->restore_to = restore_to;
    }
    PublishRestoreState();
}

bool OriginalHdr(const std::wstring& gdi_name, bool current_enabled) {
    uint32_t restore_to = GetHdrRestore(gdi_name);
    if (restore_to == 0) {
        restore_to = FindPeers(gdi_name.c_str()).hdr_restore_to;
    }
    return restore_to == 0 ? current_enabled : restore_to == 1;
}

bool IsGameClosing() { return g_game_closing.load(std::memory_order_acquire); }

void NotifyGameClosing() {
    bool expected = false;
    if (!g_game_closing.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }
    LogInfo("[display_controls] game closing: restore display before process teardown");

    // Bounded: the query worker may be inside ChangeDisplaySettingsExW waiting on this (window) thread.
    BoundedApplyLock apply_lock(kGameClosingApplyLockWaitMs);
    DisplayControlsRestoreState saved{};
    {
        utils::SRWLockShared lock(g_restore_lock);
        saved = g_restore;
    }
    // Drop an unaccepted dialog change first (reverts to last accepted), then restore the original state.
    if (apply_lock.acquired()) {
        CancelPendingConfirm();
    }
    OnHostExit({&saved, sizeof(saved), &LogLine});
    if (!apply_lock.acquired()) {
        // Its change can still come after this restore: the daemon does it again once the game is gone.
        LogWarn("[display_controls] game closing: query worker busy, restore left to the daemon");
        return;
    }
    {
        utils::SRWLockExclusive lock(g_restore_lock);
        g_restore = {};
    }
    PublishRestoreState();
}

void OnHostExit(const host_exit::Context& context) {
    if (context.size != sizeof(DisplayControlsRestoreState) || context.data == nullptr) {
        return;
    }
    const auto& saved = *static_cast<const DisplayControlsRestoreState*>(context.data);
    if (saved.valid != 1) {
        return;
    }
    RestoreMode(saved, context.log);

    for (const HdrRestoreEntry& entry : saved.hdr) {
        if ((entry.restore_to != 1 && entry.restore_to != 2) || entry.device[0] == L'\0') {
            continue;
        }
        if (const PeerQuery peer = FindPeers(entry.device); peer.hdr_pid != 0) {
            char line[128];
            std::snprintf(line, sizeof(line), "HDR restore left to pid %u (it still changes this display)",
                          peer.hdr_pid);
            context.log(line);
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
                    context.log(enable ? "HDR restored on" : "HDR restored off");
                } else {
                    context.log("HDR restore failed");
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
    OnHostExit({&saved, sizeof(saved), [](const char* line) { LogInfo("[display_controls] exit_restore: %s", line); }});
}

}  // namespace modules::display_controls
