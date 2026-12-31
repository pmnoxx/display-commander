// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Resolution / refresh rate / Windows HDR settings (spec: display_mode.md). Ported from dc2 display_controls.

// Source Code <Display Commander>
#include "ui/new_ui/settings_wrapper.hpp"

// Libraries <standard C++>
#include <cstdint>

namespace modules::display_controls {

enum class HdrMode : int {
    Default = 0,
    ForceOn = 1,
    ForceOff = 2,
};

inline constexpr const char* kSettingsSection = "DisplayCommander.DisplayMode";

// What the user picked in the three combos.
struct DisplayPick {
    int width = 0;
    int height = 0;
    uint32_t refresh_num = 0;
    uint32_t refresh_den = 0;
    // Resolution / refresh rate is not "Default": the next start of the game sets it again.
    bool resolution_changed = false;
    bool refresh_rate_changed = false;
    HdrMode hdr = HdrMode::Default;
};

struct DisplayControlsSettings {
    ui::new_ui::IntSetting resolution_w{"Resolution.WidthPx", 0, 0, 16384, kSettingsSection};
    ui::new_ui::IntSetting resolution_h{"Resolution.HeightPx", 0, 0, 16384, kSettingsSection};
    ui::new_ui::IntSetting refresh_num{"RefreshRate.Numerator", 0, 0, 1000000, kSettingsSection};
    ui::new_ui::IntSetting refresh_den{"RefreshRate.Denominator", 0, 0, 1000000, kSettingsSection};
    // Hidden. True after the user changes that selector and accepts the 30 s dialog.
    ui::new_ui::BoolSetting resolution_changed{"ResolutionChanged", false, kSettingsSection};
    ui::new_ui::BoolSetting refresh_rate_changed{"RefreshRateChanged", false, kSettingsSection};
    ui::new_ui::ComboSettingEnum<HdrMode> hdr{"HdrMode", static_cast<int>(HdrMode::Default),
                                              {"Default", "Force On", "Force Off"}, kSettingsSection};

    void LoadAll();
};

extern DisplayControlsSettings g_settings;

DisplayPick ReadPick();
void SavePick(const DisplayPick& pick);

}  // namespace modules::display_controls
