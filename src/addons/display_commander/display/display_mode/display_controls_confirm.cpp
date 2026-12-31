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
#include <string>
#include <utility>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

PendingConfirm g_pending{};

constexpr ULONGLONG kConfirmMs = 30000;

}  // namespace

PendingConfirm& GetPendingConfirm() { return g_pending; }

DisplayPick CurrentPick() { return g_pending.active ? g_pending.pick : ReadPick(); }

void AskToKeep(const displays::Display& display, const DisplayPick& pick, std::string title) {
    g_pending.active = true;
    g_pending.deadline_ms = ConfirmNowMs() + kConfirmMs;
    g_pending.title = std::move(title);
    g_pending.device = display.gdi_name;
    g_pending.pick = pick;
}

void AcceptPendingConfirm() {
    if (!g_pending.active) {
        return;
    }
    SavePick(g_pending.pick);
    if (g_pending.hdr_changed && GetHdrRestore(g_pending.device) == (g_pending.hdr_enabled ? 1u : 2u)) {
        SetHdrRestore(g_pending.device, 0);  // back at the state from before the first change
    }
    g_pending = {};
    LogInfo("[display_controls] display change accepted");
}

void CancelPendingConfirm() {
    if (!g_pending.active) {
        return;
    }
    if (g_pending.mode_changed) {
        win32_direct::ChangeDisplaySettingsExW(g_pending.device.c_str(), &g_pending.revert_mode, nullptr, 0, nullptr);
        displays::RequestRefresh();
        // Spec: Game mode changes. Owned again only when a mode was owned before, else the game's own mode changes go
        // through again.
        SetOwnedMode(g_pending.revert_owned);
        if (g_pending.mode_restore_new) {
            EndModeRestore();
        }
    }
    if (g_pending.hdr_changed) {
        SetWindowsHdr(g_pending.device, g_pending.revert_hdr_enabled);
        SetHdrRestore(g_pending.device, g_pending.revert_hdr_restore);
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
