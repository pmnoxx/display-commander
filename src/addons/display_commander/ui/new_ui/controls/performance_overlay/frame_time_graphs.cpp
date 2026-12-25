// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
// Headers <Display Commander>
#include "performance_overlay_internal.hpp"
#include "utils.hpp"

// Libraries <C++>
#include <cstdio>
#include <map>

namespace ui::new_ui {

void DrawFrameTimeGraph(display_commander::ui::IImGuiWrapper& imgui) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    const uint32_t head = ::g_perf_ring.GetHead();
    const uint32_t count = ::g_perf_ring.GetCountFromHead(head);

    if (count == 0) {
        imgui.TextColored(ui::colors::TEXT_DIMMED, "No frame time data available yet...");
        return;
    }

    static std::vector<float> frame_times;
    frame_times.clear();
    const uint32_t samples_to_collect = min(count, 300u);
    frame_times.reserve(samples_to_collect);

    for (uint32_t i = 0; i < samples_to_collect; ++i) {
        const ::PerfSample sample = ::g_perf_ring.GetSampleWithHead(i, head);
        if (sample.dt > 0.0f) {
            frame_times.push_back(sample.dt);
        }
    }

    if (frame_times.empty()) {
        imgui.TextColored(ui::colors::TEXT_DIMMED, "No valid frame time data available...");
        return;
    }

    float min_frame_time = *std::ranges::min_element(frame_times);
    float max_frame_time = *std::ranges::max_element(frame_times);
    float avg_frame_time = 0.0f;
    for (float ft : frame_times) {
        avg_frame_time += ft;
    }
    avg_frame_time /= static_cast<float>(frame_times.size());

    float avg_fps = (avg_frame_time > 0.0f) ? (1.0f / avg_frame_time) : 0.0f;

    imgui.Text("Min: %.2f ms | Max: %.2f ms | Avg: %.2f ms | FPS(avg): %.1f", min_frame_time, max_frame_time,
               avg_frame_time, avg_fps);

    std::string overlay_text = "Frame Time: " + std::to_string(frame_times.back()).substr(0, 4) + " ms";

    ImVec2 graph_size = ImVec2(-1.0f, 200.0f);
    float scale_min = 0.0f;
    float scale_max = avg_frame_time * 4.f;

    imgui.PlotLines("Frame Time (ms)", frame_times.data(), static_cast<int>(frame_times.size()), 0,
                    overlay_text.c_str(), scale_min, scale_max, graph_size);

    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Frame time graph showing recent frame times in milliseconds.\n"
            "Lower values = higher FPS, smoother gameplay.\n"
            "Spikes indicate frame drops or stuttering.");
    }

    imgui.Spacing();
    imgui.Text("Frame Time Mode:");
    imgui.SameLine();

    int current_mode = static_cast<int>(settings::g_mainTabSettings.frame_time_mode.GetValue());
    const char* mode_items[] = {"Present-to-Present", "Frame Begin-to-Frame Begin", "Display Timing (GPU Completion)"};

    if (imgui.Combo("##frame_time_mode", &current_mode, mode_items, 3)) {
        settings::g_mainTabSettings.frame_time_mode.SetValue(current_mode);
        LogInfo("Frame time mode changed to: %s", mode_items[current_mode]);
    }

    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Select which timing events to record for the frame time graph:\n"
            "- Present-to-Present: Records time between Present calls\n"
            "- Frame Begin-to-Frame Begin: Records time between frame begin events\n"
            "- Display Timing: Records when frames are actually displayed (based on GPU completion)\n"
            "  Note: Display Timing requires GPU measurement to be enabled");
    }
}

namespace {

// Smallest 1 / 2 / 5 x 10^n step that covers `top` in at most `max_steps` steps.
constexpr float NiceStep(float top, int max_steps) {
    constexpr float kFactors[] = {1.0f, 2.0f, 5.0f};
    for (float decade = 0.1f; decade < 1e6f; decade *= 10.0f) {
        for (const float factor : kFactors) {
            if (top <= factor * decade * (static_cast<float>(max_steps) + 0.001f)) return factor * decade;
        }
    }
    return top;
}
static_assert(NiceStep(19.8f, 5) == 5.0f);
static_assert(NiceStep(20.0f, 4) == 5.0f);
static_assert(NiceStep(53.0f, 5) == 20.0f);

// Top of the Y axis for the data's `wanted` top, a multiple of the grid step. Keeps the previous top of the same graph
// while the data still fits and fills 60% of it, so the scale does not flicker.
float AxisTop(const char* plot_id, float wanted, int max_steps) {
    static std::map<std::string, float> tops;
    float& top = tops[plot_id];
    if (wanted > top || wanted < 0.6f * top) {
        top = wanted;
    }
    const float step = NiceStep(top, max_steps);  // a kept top too: the graph size can change the step
    top = std::ceil(top / step - 0.001f) * step;
    return top;
}

}  // namespace

void DrawOverlayFrameTimePlot(display_commander::ui::IImGuiWrapper& imgui, std::vector<float>& frame_times,
                              const char* plot_id, const char* caption, bool show_stats, bool show_tooltips) {
    if (frame_times.empty()) {
        return;
    }
    std::ranges::reverse(frame_times);  // oldest first: time runs left to right
    const float graph_scale = settings::g_mainTabSettings.overlay_graph_scale.GetValue();
    const float graph_max_scale = settings::g_mainTabSettings.overlay_graph_max_scale.GetValue();
    const float chart_alpha = settings::g_mainTabSettings.overlay_chart_alpha.GetValue();
    const OverlayLabelMode label_mode = settings::g_mainTabSettings.overlay_label_mode.GetEnumValue();

    const float min_frame_time = *std::ranges::min_element(frame_times);
    const float max_frame_time = *std::ranges::max_element(frame_times);
    float avg_frame_time = 0.0f;
    for (const float ft : frame_times) {
        avg_frame_time += ft;
    }
    avg_frame_time /= static_cast<float>(frame_times.size());

    const ImVec2 graph_size = ImVec2(300.0f * graph_scale, 60.0f * graph_scale);
    const float line_height = imgui.GetTextLineHeight();
    const int max_steps = (std::clamp)(static_cast<int>(graph_size.y / (1.1f * line_height)), 1, 5);
    const float wanted_top =
        (std::min)((std::max)(1.5f * avg_frame_time, max_frame_time), avg_frame_time * graph_max_scale);
    if (!(wanted_top > 0.0f)) {
        return;
    }
    const float scale_max = AxisTop(plot_id, wanted_top, max_steps);
    const float step = NiceStep(scale_max, max_steps);
    const int steps = static_cast<int>(std::lround(scale_max / step));

    if (label_mode != OverlayLabelMode::kNone) {
        const float span_s = avg_frame_time * static_cast<float>(frame_times.size()) / 1000.0f;
        if (label_mode == OverlayLabelMode::kShort) {
            imgui.Text("ms, last %.1f s", span_s);
        } else if (show_stats) {  // average and maximum are in the line below the graph
            imgui.Text("%s (ms), last %.1f s", caption, span_s);
        } else {
            char text[128];
            std::snprintf(text, sizeof(text), "%s (ms), last %.1f s: avg %.1f, max %.1f", caption, span_s,
                          avg_frame_time, max_frame_time);
            if (imgui.CalcTextSize(text).x > graph_size.x) {  // large font: do not make the OSD wider than the graph
                std::snprintf(text, sizeof(text), "%s (ms): avg %.1f, max %.1f", caption, avg_frame_time,
                              max_frame_time);
            }
            imgui.TextUnformatted(text);
        }
    }

    // Axis labels left of the plot, within graph_size. Drawn before the plot, so the plot stays the hovered item.
    const ImVec2 origin = imgui.GetCursorScreenPos();
    const ImVec2 padding = imgui.GetStyle().FramePadding;
    const float inner_top = origin.y + padding.y;
    const float inner_height = graph_size.y - 2.0f * padding.y;
    const auto grid_y = [&](int i) {
        return inner_top + inner_height * (1.0f - static_cast<float>(i) / static_cast<float>(steps));
    };
    const auto label = [&](int i) {
        char text[16];
        std::snprintf(text, sizeof(text), "%g", std::round(static_cast<float>(i) * step * 10.0f) / 10.0f);
        return std::string(text);
    };
    float label_width = 0.0f;
    for (int i = 0; i <= steps; ++i) {
        label_width = (std::max)(label_width, imgui.CalcTextSize(label(i).c_str()).x);
    }
    const int first_label = graph_size.y >= 2.0f * line_height ? 0 : steps;  // a small graph only fits the top one
    for (int i = first_label; i <= steps; ++i) {
        const std::string text = label(i);
        const float y = (std::clamp)(grid_y(i) - 0.5f * line_height, origin.y,
                                     (std::max)(origin.y, origin.y + graph_size.y - line_height));
        imgui.SetCursorScreenPos(ImVec2(origin.x + label_width - imgui.CalcTextSize(text.c_str()).x, y));
        imgui.TextUnformatted(text.c_str());
    }
    const float plot_x = origin.x + label_width + 6.0f;
    const float plot_width = (std::max)(graph_size.x - (plot_x - origin.x), 1.0f);
    imgui.SetCursorScreenPos(ImVec2(plot_x, origin.y));

    ImVec4 bg_color = imgui.GetStyle().Colors[ImGuiCol_FrameBg];
    bg_color.w *= chart_alpha;
    imgui.PushStyleColor(ImGuiCol_FrameBg, bg_color);
    imgui.PlotLines(plot_id, frame_times.data(), static_cast<int>(frame_times.size()), 0, nullptr, 0.0f,
                    scale_max, ImVec2(plot_width, graph_size.y));
    imgui.PopStyleColor();
    const bool hovered = imgui.IsItemHovered();
    if (auto* draw_list = imgui.GetWindowDrawList()) {
        ImVec4 grid_color = imgui.GetStyle().Colors[ImGuiCol_Text];
        grid_color.w *= 0.2f;
        const ImU32 color = imgui.ColorConvertFloat4ToU32(grid_color);
        for (int i = 0; i <= steps; ++i) {
            draw_list->AddLine(ImVec2(plot_x, grid_y(i)), ImVec2(plot_x + plot_width, grid_y(i)), color);
        }
    }

    if (show_stats) {
        float variance = 0.0f;
        for (const float ft : frame_times) {
            const float diff = ft - avg_frame_time;
            variance += diff * diff;
        }
        variance /= static_cast<float>(frame_times.size());
        imgui.Text("Avg: %.2f ms | Dev: %.2f ms | Min: %.2f ms | Max: %.2f ms", avg_frame_time, std::sqrt(variance),
                   min_frame_time, max_frame_time);
    }
    if (hovered && show_tooltips) {
        imgui.SetTooltipEx("%s graph (last 256 frames)\nAvg: %.2f ms | Max: %.2f ms", caption, avg_frame_time,
                           max_frame_time);
    }
}

void DrawFrameTimeGraphOverlay(display_commander::ui::IImGuiWrapper& imgui, bool show_tooltips) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    if (perf_measurement::IsSuppressionEnabled()
        && perf_measurement::IsMetricSuppressed(perf_measurement::Metric::Overlay)) {
        return;
    }

    perf_measurement::ScopedTimer perf_timer(perf_measurement::Metric::Overlay);

    const uint32_t head = ::g_perf_ring.GetHead();
    const uint32_t count = ::g_perf_ring.GetCountFromHead(head);

    if (count == 0) {
        return;
    }
    const uint32_t samples_to_display = min(count, 256u);

    static std::vector<float> frame_times;
    frame_times.clear();
    frame_times.reserve(samples_to_display);

    for (uint32_t i = 0; i < samples_to_display; ++i) {
        const ::PerfSample sample = ::g_perf_ring.GetSampleWithHead(i, head);
        frame_times.push_back(1000.0 * sample.dt);
    }

    DrawOverlayFrameTimePlot(imgui, frame_times, "##FrameTime", "Frame time",
                             settings::g_mainTabSettings.show_frame_time_stats.GetValue(), show_tooltips);
}

}  // namespace ui::new_ui
