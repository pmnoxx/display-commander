#pragma once

// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
// Headers <Display Commander>
#include "globals.hpp"
#include "settings/advanced_tab_settings.hpp"
#include "settings/experimental_tab_settings.hpp"
#include "settings/main_tab_settings.hpp"
#include "swapchain_events.hpp"
#include "ui/new_ui/main_new_tab.hpp"
#include "ui/ui_colors.hpp"
#include "utils/detour_call_tracker.hpp"
#include "utils/logging.hpp"
#include "utils/perf_measurement.hpp"

// Libraries <ReShade / ImGui>
#include <imgui.h>

// Libraries <C++>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

// Libraries <Windows>
#include <Windows.h>

namespace ui::new_ui {

// OSD graph of `frame_times` (ms, newest first; reversed in place), the newest frame at the right edge. The Y axis has ms
// labels and grid lines, starts at 0 and fits the data: 1.5 x the average, more for spikes, up to "Graph Max Value
// Scale" x the average. Draws nothing without data.
void DrawOverlayFrameTimePlot(display_commander::ui::IImGuiWrapper& imgui, std::vector<float>& frame_times,
                              const char* plot_id, const char* caption, bool show_stats, bool show_tooltips);

}  // namespace ui::new_ui
