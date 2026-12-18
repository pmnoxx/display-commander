// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

#include "ui/imgui_wrapper_base.hpp"

namespace modules::display_controls {

// Resolution / Refresh rate / HDR (Windows) combos and the inline 30 s confirm, under Target Display.
void DrawDisplayModeControls(display_commander::ui::IImGuiWrapper& imgui);

}  // namespace modules::display_controls
