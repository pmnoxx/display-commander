// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Source Code <Display Commander>
#include "../imgui_wrapper_base.hpp"

namespace ui::new_ui {

/** Collapsible "Feedback" section: which features the user uses, sent when they press Send. Gone after that, and after the end date. */
#ifdef DC_FEEDBACK_END  // not in builds made after the end date
void DrawFeedbackSection(display_commander::ui::IImGuiWrapper& imgui);
#else
inline void DrawFeedbackSection(display_commander::ui::IImGuiWrapper&) {}
#endif

}  // namespace ui::new_ui
