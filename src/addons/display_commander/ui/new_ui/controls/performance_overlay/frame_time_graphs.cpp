// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
// Headers <Display Commander>
#include "performance_overlay_internal.hpp"
#include "latency/frame_ready.hpp"
#include "utils.hpp"

// Libraries <C++>
#include <cstdio>
#include <map>

namespace ui::new_ui {

// Up to `max_count` frame times in ms, oldest first, and the FPS limit that each frame had.
static void CollectFrameTimes(uint32_t max_count, std::vector<float>& out, std::vector<float>* limits = nullptr) {
    out.clear();
    if (limits != nullptr) limits->clear();
    const auto collect = [&](const auto& ring) {
        const uint32_t head = ring.GetHead();
        for (uint32_t i = (std::min)(ring.GetCountFromHead(head), max_count); i-- > 0;) {
            const ::PerfSample sample = ring.GetSampleWithHead(i, head);
            out.push_back(1000.0f * sample.dt);
            if (limits != nullptr) limits->push_back(sample.limit_fps);
        }
    };
    if (display_commander::frame_ready::Request()) {
        collect(display_commander::frame_ready::g_ring);
    } else {
        collect(::g_perf_ring);
    }
}

void DrawFrameTimeGraph(display_commander::ui::IImGuiWrapper& imgui) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    static std::vector<float> frame_times;
    CollectFrameTimes(300, frame_times);
    if (frame_times.empty()) {
        imgui.TextColored(ui::colors::TEXT_DIMMED, "No frame time data available yet...");
        return;
    }

    float min_frame_time = *std::ranges::min_element(frame_times);
    float max_frame_time = *std::ranges::max_element(frame_times);
    float avg_frame_time = 0.0f;
    for (float ft : frame_times) {
        avg_frame_time += ft;
    }
    avg_frame_time /= static_cast<float>(frame_times.size());

    float avg_fps = (avg_frame_time > 0.0f) ? (1000.0f / avg_frame_time) : 0.0f;

    imgui.Text("Min: %.2f ms | Max: %.2f ms | Avg: %.2f ms | FPS(avg): %.1f", min_frame_time, max_frame_time,
               avg_frame_time, avg_fps);

    char overlay_text[64];
    snprintf(overlay_text, sizeof(overlay_text), "Frame time: %.1f ms", frame_times.back());

    ImVec2 graph_size = ImVec2(-1.0f, 200.0f);
    float scale_min = 0.0f;
    float scale_max = avg_frame_time * 4.f;

    imgui.PlotLines("##FrameTimeMs", frame_times.data(), static_cast<int>(frame_times.size()), 0,
                    overlay_text, scale_min, scale_max, graph_size);

    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Time between frames being ready to display, in milliseconds. Generated frames are included.\n"
            "Lower values = higher FPS, smoother gameplay.\n"
            "Spikes indicate frame drops or stuttering.");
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

void DrawOverlayFrameTimePlot(display_commander::ui::IImGuiWrapper& imgui, const std::vector<float>& frame_times,
                              const char* plot_id, const char* caption, bool show_stats, bool show_tooltips) {
    float total_ms = 0.0f;
    for (const float ft : frame_times) {
        total_ms += ft;
    }
    DrawOverlayPlot(imgui, {.values = frame_times,
                            .plot_id = plot_id,
                            .caption = caption,
                            .unit = "ms",
                            .span_s = total_ms / 1000.0f,
                            .show_stats = show_stats,
                            .show_tooltips = show_tooltips});
}

void DrawOverlayPlot(display_commander::ui::IImGuiWrapper& imgui, const OverlayPlot& plot) {
    const std::vector<float>& frame_times = plot.values;
    const char* const plot_id = plot.plot_id;
    const char* const caption = plot.caption;
    const char* const unit = plot.unit;
    const float span_s = plot.span_s;
    if (frame_times.empty()) {
        return;
    }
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
        if (label_mode == OverlayLabelMode::kShort) {
            imgui.Text("%s, last %.1f s", unit, span_s);
        } else if (plot.show_stats) {  // average and maximum are in the line below the graph
            imgui.Text("%s (%s), last %.1f s", caption, unit, span_s);
        } else {
            char text[128];
            std::snprintf(text, sizeof(text), "%s (%s), last %.1f s: avg %.1f, max %.1f", caption, unit, span_s,
                          avg_frame_time, max_frame_time);
            if (imgui.CalcTextSize(text).x > graph_size.x) {  // large font: do not make the OSD wider than the graph
                std::snprintf(text, sizeof(text), "%s (%s): avg %.1f, max %.1f", caption, unit, avg_frame_time,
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
    const float empty = 0.2f * line_height;  // above and below the digits
    for (int i = first_label; i <= steps; ++i) {
        const std::string text = label(i);
        const float y = (std::clamp)(grid_y(i) - 0.5f * line_height, origin.y - empty,
                                     (std::max)(origin.y, origin.y + graph_size.y - line_height) + empty);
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
        const size_t points = plot.second_values.size();
        const auto point = [&](size_t i) {  // same place as PlotLines puts it
            const float x = static_cast<float>(i) / static_cast<float>(points - 1);
            const float y = (std::clamp)(plot.second_values[i] / scale_max, 0.0f, 1.0f);
            return ImVec2(plot_x + padding.x + x * (plot_width - 2.0f * padding.x), inner_top + inner_height * (1.0f - y));
        };
        for (size_t i = 1; i < points; ++i) {
            draw_list->AddLine(point(i - 1), point(i), imgui.ColorConvertFloat4ToU32(ui::colors::TEXT_WARNING));
        }
    }

    if (plot.show_stats) {
        float variance = 0.0f;
        for (const float ft : frame_times) {
            const float diff = ft - avg_frame_time;
            variance += diff * diff;
        }
        variance /= static_cast<float>(frame_times.size());
        imgui.Text("Avg: %.2f ms | Dev: %.2f ms | Min: %.2f ms | Max: %.2f ms", avg_frame_time, std::sqrt(variance),
                   min_frame_time, max_frame_time);
    }
    if (hovered && plot.show_tooltips) {
        imgui.SetTooltipEx("%s graph (last %.1f s)\nAvg: %.2f %s | Max: %.2f %s", caption, span_s, avg_frame_time, unit,
                           max_frame_time, unit);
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

    static std::vector<float> frame_times;
    CollectFrameTimes(256, frame_times);
    DrawOverlayFrameTimePlot(imgui, frame_times, "##FrameTime", "Frame time",
                             settings::g_mainTabSettings.show_frame_time_stats.GetValue(), show_tooltips);
}

FrameRates MeasureFrameRates(double seconds) {
    const auto average = [seconds](const auto& ring) {
        const uint32_t head = ring.GetHead();
        const uint32_t count = ring.GetCountFromHead(head);
        double total = 0.0;
        uint32_t frames = 0;
        while (frames < count && total < seconds) {
            total += ring.GetSampleWithHead(frames++, head).dt;
        }
        return total >= seconds ? static_cast<double>(frames) / total : 0.0;
    };
    const double shown = average(::g_perf_ring);
    double game = average(::g_native_frame_time_ring);
    if (shown <= 1.25 * game && utils::get_now_ns() - ::g_dlssg_last_generate_ns.load() < utils::SEC_TO_NS) {
        // Vulkan games whose Reflex markers we do not see: every frame shown was counted as the game's own.
        game = shown / static_cast<double>((std::max)(GetDLSSGSummaryLite().fg_mode, 1));
    }
    // Below 2x is not frame generation but frames the game did not mark; 1.25 leaves room for uneven windows.
    return {.game = shown > 1.25 * game && game > 0.0 ? game : shown, .shown = shown};
}

Smoothness MeasureSmoothness() {
    constexpr float kWindowMs = 5000.0f;
    static std::vector<float> frame_times;
    static std::vector<float> limits;
    static LONGLONG next_ns = 0;
    static Smoothness result;
    const LONGLONG now_ns = utils::get_now_ns();
    if (now_ns < next_ns) {
        return result;
    }
    next_ns = now_ns + utils::SEC_TO_NS / 4;
    CollectFrameTimes(4096, frame_times, &limits);
    float total_ms = 0.0f;
    size_t count = 0;
    while (count < frame_times.size() && total_ms < kWindowMs) {
        total_ms += frame_times[frame_times.size() - ++count];
    }
    result = {};
    if (total_ms <= 1000.0f) {
        return result;
    }
    const float long_ms = 2.5f * total_ms / static_cast<float>(count);
    float stuttering_ms = 0.0f;
    size_t late = 0;
    for (size_t i = frame_times.size() - count; i < frame_times.size(); ++i) {
        stuttering_ms += frame_times[i] > long_ms ? frame_times[i] : 0.0f;
        // shortcut: an FPS limit for the frames before frame generation finds no late frames, needs the limiter's own target
        late += limits[i] > 0.0f && frame_times[i] > 1100.0f / limits[i] ? 1 : 0;
    }
    result.stuttering_percent = 100.0 * stuttering_ms / total_ms;
    if (GetTargetFps() > 0.0f) {
        result.late_percent = 100.0 * static_cast<double>(late) / static_cast<double>(count);
    }
    return result;
}

void DrawFpsGraphOverlay(display_commander::ui::IImGuiWrapper& imgui, bool show_tooltips) {
    CALL_GUARD_NO_TS();
    constexpr double kPointSeconds = 0.25;
    constexpr size_t kPoints = 60;
    static std::vector<float> shown;
    static std::vector<float> game;
    static LONGLONG next_point_ns = 0;
    const LONGLONG now_ns = utils::get_now_ns();
    if (now_ns >= next_point_ns) {
        const LONGLONG interval_ns = static_cast<LONGLONG>(kPointSeconds * utils::SEC_TO_NS);
        if (now_ns - next_point_ns > utils::SEC_TO_NS) {  // was turned off
            shown.clear();
            game.clear();
        }
        next_point_ns = now_ns + interval_ns;
        const FrameRates rates = MeasureFrameRates(kPointSeconds);
        if (rates.shown > 0.0) {
            if (shown.size() >= kPoints) {
                shown.erase(shown.begin());
                game.erase(game.begin());
            }
            shown.push_back(static_cast<float>(rates.shown));
            game.push_back(static_cast<float>(rates.game));
        }
    }
    if (shown.size() < 2) {
        return;
    }
    const bool generated = shown != game;
    DrawOverlayPlot(imgui, {.values = shown,
                            .second_values = generated ? game : std::vector<float>{},
                            .plot_id = "##Fps",
                            .caption = "Frame rate",
                            .unit = "fps",
                            .span_s = static_cast<float>(kPointSeconds * static_cast<double>(shown.size())),
                            .show_tooltips = show_tooltips});
    if (generated && settings::g_mainTabSettings.overlay_label_mode.GetEnumValue() != OverlayLabelMode::kNone) {
        imgui.TextColored(ui::colors::TEXT_WARNING, "Before frame generation");
    }
}

}  // namespace ui::new_ui
