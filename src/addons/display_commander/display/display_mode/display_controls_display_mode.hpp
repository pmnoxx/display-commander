// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls active display, resolution / refresh list and display mode apply (spec: Resolution and refresh list,
// Game mode changes).

// Source Code <Display Commander>
#include "dm_host.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

struct ResolutionEntry {
    int width = 0;
    int height = 0;
    bool is_current = false;
    bool is_preferred = false;
    std::string label;
};

struct RefreshEntry {
    // Whole-Hz DEVMODE rate (dmDisplayFrequency): identifies the mode for ChangeDisplaySettingsExW and the saved
    // setting. 59.94 Hz is 59 here, 60.00 Hz is 60.
    uint32_t numerator = 0;
    uint32_t denominator = 1;
    double exact_hz = 0.0;  // DXGI rational rate of the same mode for the label (0 = not found, label uses numerator)
    bool is_current = false;
    std::string label;
};

// One resolution and the refresh rates the display offers at it (sorted highest to lowest).
struct ModeEntry {
    ResolutionEntry res;
    std::vector<RefreshEntry> refreshes;
};

const displays::Display* ResolveActiveDisplay(const displays::Snapshot& snapshot);
// The game window's monitor, null without a window. What Active Display "Default" follows.
const displays::Display* ResolveWindowDisplay(const displays::Snapshot& snapshot);

// Every resolution (highest to lowest) with its refresh rates, from one EnumDisplaySettingsExW pass. Slow (driver
// calls): query worker only, never the render thread (spec: UI draw cost).
std::vector<ModeEntry> BuildModeList(const displays::Display& display);

bool ApplyDisplayMode(const displays::Display& display, int width, int height, uint32_t refresh_num,
                      uint32_t refresh_den);
bool ReadCurrentDevMode(const displays::Display& display, DEVMODEW& out_mode);
// EnumDisplaySettingsExW(ENUM_CURRENT_SETTINGS) in physical pixels. A DPI-unaware game gets the DPI-scaled desktop size
// (e.g. 3072x1728 for 3840x2160 at 125%) while the mode list stays physical, so the current mode would match nothing.
bool ReadCurrentDevModePhysical(const wchar_t* gdi_name, DEVMODEW& out_mode);

// "60 Hz", or up to two decimals when not a whole number ("59.94 Hz", "95.99 Hz", "59.9 Hz").
std::string FormatHz(double hz);

// DisplayConfig adapter / target of the active path whose source is gdi_name. False when none.
bool FindPathForGdiName(const std::wstring& gdi_name, LUID& adapter_id, UINT32& target_id);

// Mode Display Controls owns on one display (spec: Game mode changes). The game's own ChangeDisplaySettings* calls on
// that display are replaced by it (GetGameModeOverride). ApplyDisplayMode sets it; hz 0 = keep the display's current
// refresh.
struct OwnedMode {
    std::wstring device;  // empty: no mode is owned
    DWORD width = 0;
    DWORD height = 0;
    DWORD hz = 0;
    // Spec: Outside mode change. Until the module owns a mode again the combos show the current mode.
    bool overridden_outside = false;

    bool Matches(const DEVMODEW& mode) const {
        return mode.dmPelsWidth == width && mode.dmPelsHeight == height && (hz == 0 || mode.dmDisplayFrequency == hz);
    }
};

void SetOwnedMode(const OwnedMode& mode);
OwnedMode GetOwnedMode();
// Puts the owned mode back on gdi_name when the display no longer shows it (e.g. a Windows HDR toggle makes the driver
// redo the mode set and drops a DSR resolution back to native). True when a re-apply was done and succeeded.
bool ReapplyOwnedModeIfLost(const std::wstring& gdi_name, const char* reason);
// Spec: Outside mode change. When the owned display no longer shows the owned mode and the module did not change it,
// stops owning it and marks the session as overridden. Query worker only (one EnumDisplaySettingsExW call).
void DetectOutsideModeChange();

// The game's ChangeDisplaySettings* call targets the display whose mode the user picked: out_mode is the mode to set
// instead (the current mode with the picked width / height / refresh), out_already_current is true when the display
// already shows it. False: let the game's call through.
bool GetGameModeOverride(LPCWSTR device, DEVMODEW& out_mode, bool& out_already_current);

}  // namespace modules::display_controls
