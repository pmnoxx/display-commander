// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Source Code <Display Commander>
#include "../imgui_wrapper_base.hpp"

// Libraries <standard C++>
#include <string>

namespace ui::new_ui {

/** Sends answers ("entry.1=text&...") to a Google Form, path = "/forms/d/e/<id>/". Waits for the reply: not on the render thread. */
bool PostToGoogleForm(const char* form_path, const std::string& answers);

/** Bug report and suggestion, both closed at first, sent to a Google Form each when the user presses Send. */
void DrawReportForms(display_commander::ui::IImGuiWrapper& imgui);

}  // namespace ui::new_ui
