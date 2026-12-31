// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_startup_apply.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_restore.hpp"
#include "display_controls_settings.hpp"
#include "dm_host.hpp"
#include "settings/main_tab_settings.hpp"
#include "utils/logging.hpp"

// Libraries <standard C++>
#include <atomic>
#include <cmath>
#include <cstdint>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

std::atomic<bool> g_startup_mode_handled{false};
std::atomic<bool> g_startup_hdr_handled{false};

// The saved mode and HDR are for the chosen display: while it is switched off, no other one gets them.
bool IsChosenDisplayMissing(const displays::Snapshot& snapshot) {
    const std::string target = settings::g_mainTabSettings.target_extended_display_device_id.GetValue();
    return target.starts_with(R"(\\)") && displays::FindById(snapshot, target) == nullptr;
}

}  // namespace

bool IsSavedStartupApplyPending() {
    if (IsGameClosing()) {
        return false;
    }
    return !g_startup_mode_handled.load(std::memory_order_acquire)
           || !g_startup_hdr_handled.load(std::memory_order_acquire);
}

void TryApplySavedModeOnStartup() {
    if (g_startup_mode_handled.load(std::memory_order_acquire) || IsGameClosing()) {
        return;
    }
    const DisplayPick pick = ReadPick();
    if (!pick.resolution_changed && !pick.refresh_rate_changed) {
        g_startup_mode_handled.store(true, std::memory_order_release);
        return;
    }
    const auto snapshot = displays::Get();
    if (IsChosenDisplayMissing(*snapshot)) return;
    const displays::Display* active = ResolveActiveDisplay(*snapshot);
    if (active == nullptr || active->gdi_name.empty()) {
        return;
    }
    DEVMODEW before{};
    if (!ReadCurrentDevMode(*active, before)) {
        return;
    }
    bool expected = false;
    if (!g_startup_mode_handled.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }
    const int width = pick.resolution_changed ? pick.width : static_cast<int>(before.dmPelsWidth);
    const int height = pick.resolution_changed ? pick.height : static_cast<int>(before.dmPelsHeight);
    if (width <= 0 || height <= 0) {
        return;
    }
    const bool with_refresh = pick.refresh_rate_changed && pick.refresh_num > 0 && pick.refresh_den > 0;
    const DWORD hz =
        with_refresh
            ? static_cast<DWORD>(std::lround(static_cast<double>(pick.refresh_num) / static_cast<double>(pick.refresh_den)))
            : 0;
    const OwnedMode saved{active->gdi_name, static_cast<DWORD>(width), static_cast<DWORD>(height), hz};
    if (saved.Matches(before)) {
        SetOwnedMode(saved);  // already showing it: still own it, so the game's own mode changes keep it
        if (IsModeChangedByPeer(active->gdi_name)) {
            BeginModeRestore(*active);  // that game may end first: the last one puts the original mode back
        }
        return;
    }
    const bool restore_new = BeginModeRestore(*active);
    // A display without the refresh rate at this resolution still gets the resolution.
    if (!ApplyDisplayMode(*active, width, height, with_refresh ? pick.refresh_num : 0, pick.refresh_den)
        && !(with_refresh && pick.resolution_changed && ApplyDisplayMode(*active, width, height, 0, 0))) {
        LogWarn("[display_controls] saved mode apply on startup failed");
        if (restore_new) {
            EndModeRestore();
        }
        return;
    }
    LogInfo("[display_controls] applied saved mode on startup %dx%d", width, height);
}

void TryApplySavedHdrOnStartup() {
    if (g_startup_hdr_handled.load(std::memory_order_acquire) || IsGameClosing()) {
        return;
    }
    const HdrMode mode = g_settings.hdr.GetEnumValue();
    if (mode != HdrMode::ForceOn && mode != HdrMode::ForceOff) {
        g_startup_hdr_handled.store(true, std::memory_order_release);
        return;
    }
    const auto snapshot = displays::Get();
    if (IsChosenDisplayMissing(*snapshot)) return;
    const displays::Display* active = ResolveActiveDisplay(*snapshot);
    if (active == nullptr || active->gdi_name.empty()) {
        return;
    }
    bool supported = false;
    bool enabled = false;
    if (!QueryWindowsHdr(active->gdi_name, supported, enabled)) {
        return;  // retry on the next 250 ms tick
    }
    bool expected = false;
    if (!g_startup_hdr_handled.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }
    if (!supported) {
        LogInfo("[display_controls] saved HDR not applied: %ls does not support Windows HDR", active->gdi_name.c_str());
        return;
    }
    const bool target = mode == HdrMode::ForceOn;
    if (const bool original = OriginalHdr(active->gdi_name, enabled); original != target) {
        SetHdrRestore(active->gdi_name, original ? 1 : 2);  // also when another running game switched it already
    }
    if (enabled == target) {
        LogInfo("[display_controls] saved HDR %s: already %s, nothing to apply", target ? "Force On" : "Force Off",
                enabled ? "on" : "off");
        return;
    }
    if (!SetWindowsHdr(active->gdi_name, target)) {
        LogWarn("[display_controls] saved HDR apply on startup failed");
        SetHdrRestore(active->gdi_name, 0);
        return;
    }
    LogInfo("[display_controls] applied saved HDR %s on startup", target ? "on" : "off");
}

}  // namespace modules::display_controls
