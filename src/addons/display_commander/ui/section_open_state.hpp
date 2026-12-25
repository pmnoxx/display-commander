#pragma once

// Libraries <standard C++>
#include <cstdint>

// Which collapsing headers and tree nodes the user opened or closed, by ImGui id, kept across restarts
// ([DisplayCommander] Window.OpenSections). Used by ImGuiWrapperReshade.
namespace display_commander::ui {

/** False when the user left the section at its default. */
bool GetSavedSectionOpen(uint32_t id, bool& open);
void SaveSectionOpen(uint32_t id, bool open, bool default_open);

}  // namespace display_commander::ui
