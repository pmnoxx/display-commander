#pragma once

namespace display_commander {
namespace ui {
struct IImGuiWrapper;
}  // namespace ui
}  // namespace display_commander

namespace ui::new_ui {

// Draw hotkeys tab (accepts ImGui wrapper for ReShade or independent UI)
void DrawHotkeysTab(display_commander::ui::IImGuiWrapper& imgui);

// Call in every frame in which the user types into a text field: letters and numpad keys are no hotkeys then
void NoteHotkeysTextInput();

// Run the hotkeys that were just pressed (continuous monitoring loop, same thread as keyboard_tracker::Update)
void ProcessHotkeys();

}  // namespace ui::new_ui
