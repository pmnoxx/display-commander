#pragma once

namespace reshade::api {
class effect_runtime;
}

// screenshot_path_switched_off: the user has just switched off the .\Screenshots folder, so ReShade gets its default back.
void OverrideReShadeSettings(reshade::api::effect_runtime* runtime = nullptr, bool screenshot_path_switched_off = false);
