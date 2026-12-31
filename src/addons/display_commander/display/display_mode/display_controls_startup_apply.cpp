// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_startup_apply.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_hdr.hpp"
#include "display_controls_restore.hpp"
#include "display_controls_settings.hpp"
#include "dm_host.hpp"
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

}  // namespace

void ResetSavedModeStartupApply() {
    g_startup_mode_handled.store(false, std::memory_order_release);
    g_startup_hdr_handled.store(false, std::memory_order_release);
}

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
    const bool user_changed = g_settings.resolution_changed.GetValue()
                              || g_settings.refresh_rate_changed.GetValue();
    if (!user_changed) {
        g_startup_mode_handled.store(true, std::memory_order_release);
        return;
    }
    const int width = g_settings.resolution_w.GetValue();
    const int height = g_settings.resolution_h.GetValue();
    if (width <= 0 || height <= 0) {
        g_startup_mode_handled.store(true, std::memory_order_release);
        return;
    }
    const auto snapshot = displays::Get();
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
    const int refresh_num_setting = g_settings.refresh_num.GetValue();
    const int refresh_den_setting = g_settings.refresh_den.GetValue();
    const uint32_t refresh_num = refresh_num_setting > 0 ? static_cast<uint32_t>(refresh_num_setting) : 0;
    const uint32_t refresh_den = refresh_den_setting > 0 ? static_cast<uint32_t>(refresh_den_setting) : 0;
    const bool size_diff =
        static_cast<int>(before.dmPelsWidth) != width || static_cast<int>(before.dmPelsHeight) != height;
    bool refresh_diff = false;
    if (refresh_num > 0 && refresh_den > 0) {
        const DWORD hz =
            static_cast<DWORD>(std::lround(static_cast<double>(refresh_num) / static_cast<double>(refresh_den)));
        refresh_diff = before.dmDisplayFrequency != hz;
    }
    if (!size_diff && !refresh_diff) {
        // Already showing the saved mode: still own it, so the game's own mode changes keep it.
        SetOwnedMode(active->gdi_name, before.dmPelsWidth, before.dmPelsHeight,
                     refresh_num > 0 && refresh_den > 0 ? before.dmDisplayFrequency : 0);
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
    if (target == start_enabled || enabled == target) {
        LogInfo("[display_controls] saved HDR %s: start state already %s, nothing to apply",
                target ? "Force On" : "Force Off", start_enabled ? "on" : "off");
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
