// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Source Code <Display Commander>
#include "../module_registry.hpp"

namespace modules::audio {

void OnEnabled();
void DrawTab(display_commander::ui::IImGuiWrapper& imgui, reshade::api::effect_runtime* runtime);
void DrawOverlay(display_commander::ui::IImGuiWrapper& imgui);
void DrawOverlayVUBars(display_commander::ui::IImGuiWrapper& imgui, bool show_tooltips);
void DrawMainTabInline(display_commander::ui::IImGuiWrapper& imgui, reshade::api::effect_runtime* runtime);
void FillHotkeys(std::vector<ModuleHotkeySpec>* hotkeys_out);
void FillActions(std::vector<ModuleActionSpec>* actions_out);

}  // namespace modules::audio
