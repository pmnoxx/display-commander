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

struct OverlayPlot {
    const std::vector<float>& values;  // oldest first
    std::vector<float> second_values;  // optional second line, orange; as many as `values`
    const char* plot_id;
    const char* caption;
    const char* unit;
    float span_s;
    bool show_stats = false;  // for frame times
    bool show_tooltips = false;
};

// OSD graph, the newest value at the right edge. The Y axis has labels and grid lines, starts at 0 and fits the data:
// 1.5 x the average, more for spikes, up to "Graph Max Value Scale" x the average. Draws nothing without data.
void DrawOverlayPlot(display_commander::ui::IImGuiWrapper& imgui, const OverlayPlot& plot);

// The same for frame times in ms, oldest first.
void DrawOverlayFrameTimePlot(display_commander::ui::IImGuiWrapper& imgui, const std::vector<float>& frame_times,
                              const char* plot_id, const char* caption, bool show_stats, bool show_tooltips);

struct FrameRates {
    double game;   // the game's own frames; equals `shown` without frame generation
    double shown;  // 0 without enough data
};
FrameRates MeasureFrameRates(double seconds);

// Of the last 5 seconds, from the same frame times as the graph. Negative: not enough data.
struct Smoothness {
    double stuttering_percent = -1.0;  // time spent in frames of more than 2.5 times the average, as in CapFrameX
    double late_percent = -1.0;        // frames that took over 10 % longer than the FPS limit allows; negative: no limit
};
Smoothness MeasureSmoothness();

}  // namespace ui::new_ui
