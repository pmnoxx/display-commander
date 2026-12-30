// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_settings_internal.hpp"
#include "../../../../dxgi/vram_info.hpp"

namespace ui::new_ui {

namespace {

// Vulkan games need Reflex of their own. Other graphics cards only have it when a mod adds it to the game.
static bool HasReflexPath() {
    return (CanInjectReflex() || g_last_reshade_device_api.load() == reshade::api::device_api::vulkan)
           && (display_commander::dxgi::IsGameOnNvidia() || IsNativeReflexActive());
}

// Width for FPS limit sliders and FPS Limiter Mode combo in Main tab
static constexpr float kFpsLimiterItemWidth = 600.0f;

// Helper function to check if injected Reflex is active
bool DidNativeReflexSleepRecently(uint64_t now_ns) {
    auto last_injected_call = g_nvapi_last_sleep_timestamp_ns.load();
    return last_injected_call > 0 && (now_ns - last_injected_call) < utils::SEC_TO_NS;  // 1s in nanoseconds
}

// Draw native Reflex (NvLL VK) status on the same line: Status OK/FAIL + tooltip (from NvLL_VK_Sleep_Detour /
// NvLL_VK_SetLatencyMarker_Detour). Only draws when AreNvLowLatencyVkHooksInstalled(). Call after Reflex combo;
// uses SameLine so it appears next to the previous widget. Layout matches DrawDxgiNativeReflexStatusOnSameLine.
void DrawNvllNativeReflexStatusOnSameLine(display_commander::ui::IImGuiWrapper& imgui) {
    if (!AreNvLowLatencyVkHooksInstalled()) {
        return;
    }
    if (IsInjectedReflexEnabled()) {
        return;
    }
    uint64_t hook_counts[static_cast<std::size_t>(NvllVkHook::Count)] = {};
    GetNvllVkHookCallCounts(hook_counts, static_cast<std::size_t>(NvllVkHook::Count));
    const uint64_t sleep_count = hook_counts[static_cast<std::size_t>(NvllVkHook::Sleep)];
    const uint64_t marker_count = hook_counts[static_cast<std::size_t>(NvllVkHook::SetLatencyMarker)];

    uint64_t marker_by_type[kNvllVkMarkerTypeCount] = {};
    GetNvLowLatencyVkMarkerCountsByType(marker_by_type, kNvllVkMarkerTypeCount);

    const bool status_ok = (sleep_count > 0 && marker_count > 0);

    imgui.SameLine();
    if (status_ok) {
        imgui.TextColored(ui::colors::ICON_SUCCESS, "Status: OK");
    } else {
        imgui.TextColored(ui::colors::ICON_ERROR, "Status: FAIL");
    }
    if (imgui.IsItemHovered()) {
        std::ostringstream tt;
        tt << "OK - Game implements native Reflex correctly.\n"
           << "FAIL - Game didn't implement native Reflex correctly, needs fixes.\n"
           << "Sleep: " << sleep_count << "\n"
           << "Markers total: " << marker_count << "\n\n"
           << "Count (by marker type):\n";
        for (size_t i = 0; i < kNvllVkMarkerTypeCount; ++i) {
            tt << "  " << GetNvLowLatencyVkMarkerTypeName(static_cast<int>(i)) << ": ";
            if (marker_by_type[i] != 0) {
                tt << marker_by_type[i];
            } else {
                tt << "—";
            }
            tt << "\n";
        }
        imgui.SetTooltipEx("%s", tt.str().c_str());
    }
}

// Number of frames (g_global_frame_id) to consider "recent" for DXGI native Reflex status OK.
constexpr uint64_t kDxgiNativeReflexStatusFrameWindow = 50;

// Draw native Reflex (DXGI/D3D) status on the same line: Sleep count + marker count (from NvAPI_D3D_Sleep_Detour /
// NvAPI_D3D_SetLatencyMarker_Detour). Only draws when device is D3D11/D3D12 and Reflex is available. Call after Reflex
// combo; uses SameLine so it appears next to the previous widget. Shown when NvLL (Vulkan) status is not shown.
// Status OK when all 6 markers and Sleep were seen within the last kDxgiNativeReflexStatusFrameWindow frames.
void DrawDxgiNativeReflexStatusOnSameLine(display_commander::ui::IImGuiWrapper& imgui) {
    if (IsInjectedReflexEnabled()) {
        return;
    }
    const reshade::api::device_api api = g_last_reshade_device_api.load();
    if (api != reshade::api::device_api::d3d11 && api != reshade::api::device_api::d3d12) {
        return;
    }
    if (!IsReflexAvailable()) {
        return;
    }
    const uint32_t sleep_count = g_nvapi_event_counters[NVAPI_EVENT_D3D_SLEEP].load();
    const uint32_t marker_count = g_nvapi_event_counters[NVAPI_EVENT_D3D_SET_LATENCY_MARKER].load();
    const uint64_t current_frame = g_global_frame_id.load(std::memory_order_relaxed);
    const uint64_t cutoff_frame = (current_frame >= kDxgiNativeReflexStatusFrameWindow)
                                      ? (current_frame - kDxgiNativeReflexStatusFrameWindow)
                                      : 0;

    uint64_t last_frame_by_type[static_cast<size_t>(kLatencyMarkerTypeCountFirstSix)] = {};
    int latest_type = -1;
    uint64_t latest_frame = 0;
    bool all_markers_within_window = true;
    for (size_t i = 0; i < static_cast<size_t>(kLatencyMarkerTypeCountFirstSix); ++i) {
        last_frame_by_type[i] = g_nvapi_d3d_last_global_frame_id_by_marker_type[i].load();
        if (last_frame_by_type[i] != 0 && last_frame_by_type[i] >= latest_frame) {
            latest_frame = last_frame_by_type[i];
            latest_type = static_cast<int>(i);
        }
        if (last_frame_by_type[i] == 0 || last_frame_by_type[i] < cutoff_frame) {
            all_markers_within_window = false;
        }
    }
    (void)latest_type;
    (void)latest_frame;
    const uint64_t last_sleep_frame = g_nvapi_d3d_last_sleep_global_frame_id.load();
    const bool sleep_within_window = (last_sleep_frame != 0 && last_sleep_frame >= cutoff_frame);
    const bool status_ok = all_markers_within_window && sleep_within_window;

    imgui.SameLine();
    if (status_ok) {
        imgui.TextColored(ui::colors::ICON_SUCCESS, "Status: OK");
    } else {
        imgui.TextColored(ui::colors::ICON_ERROR, "Status: FAIL");
    }
    if (imgui.IsItemHovered()) {
        std::ostringstream tt;
        tt << "OK - Game implements native Reflex correctly.\n"
           << "FAIL - Game didn't implement native Reflex correctly, needs fixes.\n"
           << "Sleep: " << sleep_count << "\n"
           << "Markers total: " << marker_count << "\n\n"
           << "Last frame (by marker type):\n";
        for (size_t i = 0; i < static_cast<size_t>(kLatencyMarkerTypeCountFirstSix); ++i) {
            tt << "  " << GetNvLowLatencyVkMarkerTypeName(static_cast<int>(i)) << ": ";
            if (last_frame_by_type[i] != 0) {
                tt << "#" << last_frame_by_type[i];
            } else {
                tt << "—";
            }
            tt << "\n";
        }
        imgui.SetTooltipEx("%s", tt.str().c_str());
    }
}

}  // namespace

static void DrawDisplaySettings_FpsLimiterAdvanced(display_commander::ui::IImGuiWrapper& imgui,
                                                  float fps_limiter_checkbox_column_gutter);
static void DrawDisplaySettings_FpsLimiterOnPresentSync(display_commander::ui::IImGuiWrapper& imgui,
                                                        const std::function<void()>& drawPclStatsCheckbox,
                                                        float fps_limiter_checkbox_column_gutter);
static void DrawDisplaySettings_FpsLimiterReflex(display_commander::ui::IImGuiWrapper& imgui,
                                                 const std::function<void()>& drawPclStatsCheckbox);

void DrawQuickFpsLimitChanger(display_commander::ui::IImGuiWrapper& imgui) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    const float selected_epsilon = 0.002f;
    auto window_state = ::g_window_state.load();
    double refresh_hz = window_state ? window_state->current_monitor_refresh_rate.ToHz() : 0.0;
    if (refresh_hz <= 0.0) {
        // The window state is only filled when a swapchain is created.
        const HMONITOR monitor = MonitorFromWindow(display_commanderhooks::GetGameWindow(), MONITOR_DEFAULTTOPRIMARY);
        const auto displays = display_cache::g_displayCache.GetDisplays();  // keeps the entries alive
        for (const auto& display : *displays) {
            if (display->monitor_handle == monitor) refresh_hz = display->current_refresh_rate.ToHz();
        }
    }
    int y = static_cast<int>(std::round(refresh_hz));

    if (y <= 0) {
        // Refresh rate unknown: show fixed presets only (no fallback)
        const float presets[] = {0.0f, 30.0f, 60.0f, 120.0f, 144.0f};
        const char* labels[] = {"No Limit", "30", "60", "120", "144"};
        for (size_t i = 0; i < sizeof(presets) / sizeof(presets[0]); ++i) {
            if (i > 0) imgui.SameLine();
            bool selected =
                (std::fabs(settings::g_mainTabSettings.fps_limit.GetValue() - presets[i]) <= selected_epsilon);
            if (selected) ui::colors::PushSelectedButtonColors(&imgui);
            if (imgui.Button(labels[i])) {
                settings::g_mainTabSettings.fps_limit.SetValue(presets[i]);
            }
            if (selected) ui::colors::PopSelectedButtonColors(&imgui);
        }
        return;
    }

    // Quick-set buttons based on current monitor refresh rate
    {
        bool first = true;
        // Add No Limit button at the beginning
        if (enabled_experimental_features) {
            bool selected = (std::fabs(settings::g_mainTabSettings.fps_limit.GetValue() - 0.0f) <= selected_epsilon);
            if (selected) ui::colors::PushSelectedButtonColors(&imgui);
            if (imgui.Button("No Limit")) {
                settings::g_mainTabSettings.fps_limit.SetValue(0.0f);
            }
            if (selected) ui::colors::PopSelectedButtonColors(&imgui);
            first = false;
        }
        for (int x = 1; x <= 15; ++x) {
            int candidate_rounded = static_cast<int>(std::round(refresh_hz / x));
            float candidate_precise = static_cast<float>(refresh_hz / x);
            constexpr int k_quick_fps_min = 40;
            const bool above_min = (candidate_rounded >= k_quick_fps_min);
            if (above_min) {
                if (!first) imgui.SameLine();
                first = false;
                std::string label = std::to_string(candidate_rounded);
                {
                    bool selected = (std::fabs(settings::g_mainTabSettings.fps_limit.GetValue() - candidate_precise)
                                     <= selected_epsilon);
                    if (selected) ui::colors::PushSelectedButtonColors(&imgui);
                    if (imgui.Button(label.c_str())) {
                        float target_fps = candidate_precise;
                        settings::g_mainTabSettings.fps_limit.SetValue(target_fps);
                    }
                    if (selected) ui::colors::PopSelectedButtonColors(&imgui);
                    // Add tooltip showing the precise calculation
                    if (imgui.IsItemHovered()) {
                        std::ostringstream tooltip_oss;
                        tooltip_oss.setf(std::ios::fixed);
                        tooltip_oss << std::setprecision(3);
                        tooltip_oss << "FPS = " << refresh_hz << " ÷ " << x << " = " << candidate_precise
                                    << " FPS\n\n";
                        tooltip_oss << "Creates a smooth frame rate that divides evenly\n";
                        tooltip_oss << "into the monitor's refresh rate.";
                        imgui.SetTooltipEx("%s", tooltip_oss.str().c_str());
                    }
                }
            }
        }
        // Add Gsync Cap button at the end
        if (!first) {
            imgui.SameLine();
        }

        {
            // Gsync formula: 3600 × refresh / (refresh + 3600). Apply ×0.995 only when Reflex is enabled.
            const double raw_cap = 3600.0 * refresh_hz / (refresh_hz + 3600.0);
            const bool reflex_enabled = ShouldReflexBeEnabled() && ShouldReflexLowLatencyBeEnabled();
            const double gsync_target = reflex_enabled ? (raw_cap * 0.995) : raw_cap;
            float precise_target = static_cast<float>(gsync_target);
            if (precise_target < 1.0f) precise_target = 1.0f;
            bool selected =
                (std::fabs(settings::g_mainTabSettings.fps_limit.GetValue() - precise_target) <= selected_epsilon);

            if (selected) ui::colors::PushSelectedButtonColors(&imgui);
            if (imgui.Button("VRR Cap")) {
                double precise_target_val = gsync_target;  // do not round on apply
                float target_fps = static_cast<float>(precise_target_val < 1.0 ? 1.0 : precise_target_val);
                settings::g_mainTabSettings.fps_limit.SetValue(target_fps);
            }
            if (selected) ui::colors::PopSelectedButtonColors(&imgui);
            // Add tooltip explaining the Gsync formula
            if (imgui.IsItemHovered()) {
                std::ostringstream tooltip_oss;
                tooltip_oss.setf(std::ios::fixed);
                tooltip_oss << std::setprecision(3);
                tooltip_oss << "Gsync Cap: FPS = 3600 × " << refresh_hz << " / (" << refresh_hz << " + 3600)\n";
                tooltip_oss << "= " << raw_cap << " FPS";
                if (reflex_enabled) {
                    tooltip_oss << " × 0.995 = " << gsync_target << " FPS";
                }
                tooltip_oss << "\n\n";
                tooltip_oss << "Creates a ~0.3ms frame time buffer to optimize latency\n";
                tooltip_oss << "and prevent tearing, similar to NVIDIA Reflex Low Latency Mode.";
                if (reflex_enabled) {
                    tooltip_oss << "\n(×0.995 applied because Reflex limiter is enabled.)";
                }
                imgui.SetTooltipEx("%s", tooltip_oss.str().c_str());
            }
        }
    }
}

void DrawDisplaySettings_FpsLimiter(display_commander::ui::IImGuiWrapper& imgui) {
    CALL_GUARD_NO_TS();
    imgui.Spacing();

    const char* mode_items[] = {"DC's fps limiter", "NVIDIA Reflex (DX11/DX12 only, Vulkan requires native reflex)"};

    int current_item = settings::g_mainTabSettings.fps_limiter_mode.GetValue();
    if (current_item < 0 || current_item > 1) {
        current_item = (current_item < 0) ? 0 : 1;
        settings::g_mainTabSettings.fps_limiter_mode.SetValue(current_item);
        s_fps_limiter_mode.store(static_cast<FpsLimiterMode>(current_item));
    }
    int prev_item = current_item;

    bool fps_limit_enabled = settings::g_mainTabSettings.fps_limiter_enabled.GetValue();
 //..   bool fps_limit_enabled =
  //      (enabled && s_fps_limiter_mode.load() != FpsLimiterMode::kLatentSync) || ShouldReflexBeEnabled();
    const auto get_fps_limiter_control_width = [&imgui]() -> float {
        // Keep controls stable for fixed-width clients while avoiding overflow on narrower layouts.
        const float avail = imgui.GetContentRegionAvail().x;
        return (std::min)(kFpsLimiterItemWidth, (std::max)(260.0f, avail));
    };

    const float fps_limiter_checkbox_column_gutter = GetMainTabCheckboxColumnGutter(imgui);
    // (enable checkbox) fps limit slider
    if (imgui.Checkbox("##FPS limiter", &fps_limit_enabled)) {
        settings::g_mainTabSettings.fps_limiter_enabled.SetValue(fps_limit_enabled);
        s_fps_limiter_enabled.store(fps_limit_enabled);
        LogInfo("FPS Limiter: %s", fps_limit_enabled ? "enabled" : "disabled (no limiting)");
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("When checked, the selected mode is active. When unchecked, no FPS limiting.");
    }
    imgui.SameLine();
    if (!fps_limit_enabled) {
        imgui.BeginDisabled();
    }
    float current_value = settings::g_mainTabSettings.fps_limit.GetValue();
    const char* fmt = (current_value > 0.0f) ? "%.3f FPS" : "No Limit";
    imgui.SetNextItemWidth(get_fps_limiter_control_width());
    if (SliderFloatSetting(settings::g_mainTabSettings.fps_limit, "FPS Limit", fmt, imgui)) {
    }
    float cur_limit = settings::g_mainTabSettings.fps_limit.GetValue();
    if (cur_limit > 0.0f && cur_limit < 10.0f) {
        settings::g_mainTabSettings.fps_limit.SetValue(0.0f);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Set FPS limit for the game (0 = no limit). Now uses the new Custom FPS Limiter system.");
    }
    if (!fps_limit_enabled) {
        imgui.EndDisabled();
    }

    if (fps_limit_enabled) {
        DrawQuickFpsLimitChanger(imgui);
    }

    // Pre-FG limit (GetTargetFps applies it): shown while DLSS Frame Generation reports its multiplier, or when turned
    // on (then also before FG starts, e.g. in menus before a save loads).
    const int fg_mode_for_ui = GetDLSSGSummaryLite().fg_mode;
    if (fg_mode_for_ui >= 2 || settings::g_mainTabSettings.fps_limit_pre_fg_enabled.GetValue()) {
        bool pre_fg_enabled = settings::g_mainTabSettings.fps_limit_pre_fg_enabled.GetValue();
        if (imgui.Checkbox("##Pre-FG FPS", &pre_fg_enabled)) {
            settings::g_mainTabSettings.fps_limit_pre_fg_enabled.SetValue(pre_fg_enabled);
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "When enabled, caps the frames the game really renders, before Frame Generation adds frames. Without "
                "Frame Generation it works like the FPS Limit.");
        }
        imgui.SameLine();
        const bool pre_fg_disabled = !fps_limit_enabled || !pre_fg_enabled;
        if (pre_fg_disabled) {
            imgui.BeginDisabled();
        }
        const float current_pre_fg = settings::g_mainTabSettings.fps_limit_pre_fg.GetValue();
        const char* fmt_pre_fg = (current_pre_fg > 0.0f) ? "%.0f FPS" : "No Limit";
        imgui.SetNextItemWidth(get_fps_limiter_control_width());
        SliderFloatSetting(settings::g_mainTabSettings.fps_limit_pre_fg, "Pre-FG FPS Limit", fmt_pre_fg, imgui);
        if (settings::g_mainTabSettings.fps_limit_pre_fg.GetValue() > 0.0f
            && settings::g_mainTabSettings.fps_limit_pre_fg.GetValue() < 10.0f) {
            settings::g_mainTabSettings.fps_limit_pre_fg.SetValue(0.0f);
        }
        if (imgui.IsItemHovered()) {
            if (fg_mode_for_ui >= 2) {
                imgui.SetTooltipEx(
                    "Frame Generation (%dx) is on. Caps the frames the game really renders, before frames are "
                    "generated (0 = no limit).\nShown FPS is up to %dx this value. When the FPS Limit above is also "
                    "set, the lower of the two applies.",
                    fg_mode_for_ui, fg_mode_for_ui);
            } else {
                imgui.SetTooltipEx(
                    "Frame Generation is off, so this works like the FPS Limit (0 = no limit). Once Frame Generation "
                    "turns on, it caps the frames the game really renders.\nWhen the FPS Limit above is also set, the "
                    "lower of the two applies.");
            }
        }
        if (pre_fg_disabled) {
            imgui.EndDisabled();
        }
    }

    // (enable background checkbox) background fps limiter slider
    {
        bool background_fps_enabled = settings::g_mainTabSettings.background_fps_enabled.GetValue();
        if (imgui.Checkbox("##Background FPS", &background_fps_enabled)) {
            settings::g_mainTabSettings.background_fps_enabled.SetValue(background_fps_enabled);
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "When enabled, cap FPS when the game window is in the background. Slider sets the limit (default 60).");
        }
        imgui.SameLine();
        if (fps_limit_enabled && !settings::g_mainTabSettings.background_fps_enabled.GetValue()) {
            imgui.BeginDisabled();
        }
        float current_bg = settings::g_mainTabSettings.fps_limit_background.GetValue();
        const char* fmt_bg = (current_bg > 0.0f) ? "%.0f FPS" : "No Limit";
        imgui.SetNextItemWidth(get_fps_limiter_control_width());
        if (SliderFloatSetting(settings::g_mainTabSettings.fps_limit_background, "Background FPS Limit", fmt_bg,
                               imgui)) {
        }
        if (fps_limit_enabled && !settings::g_mainTabSettings.background_fps_enabled.GetValue()) {
            imgui.EndDisabled();
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "When enabled, caps FPS to the limit above when the game window is not in the foreground. Uses the "
                "Custom FPS Limiter.");
        }
    }

    // (fps limiter mode selection) — align with slider rows (checkbox + SameLine offset above)
    // PushFpsLimiterSliderColumnAlign(imgui, fps_limiter_checkbox_column_gutter);
    // imgui.Indent();
    // Without Reflex the mode combo is only there to leave a saved Reflex mode.
    const bool show_mode_combo = HasReflexPath() || current_item == static_cast<int>(FpsLimiterMode::kReflex);
    if (!fps_limit_enabled) {
        imgui.BeginDisabled();
    }
    if (show_mode_combo) imgui.SetNextItemWidth(get_fps_limiter_control_width());
    if (show_mode_combo && imgui.Combo("FPS Limiter Mode", &current_item, mode_items, 2)) {
        settings::g_mainTabSettings.fps_limiter_mode.SetValue(current_item);
        s_fps_limiter_mode.store(static_cast<FpsLimiterMode>(current_item));
        FpsLimiterMode mode = s_fps_limiter_mode.load();
        if (mode == FpsLimiterMode::kReflex) {
            LogInfo("FPS Limiter: Reflex");
            settings::g_advancedTabSettings.reflex_auto_configure.SetValue(true);
        } else if (mode == FpsLimiterMode::kOnPresentSync) {
            LogInfo("FPS Limiter: OnPresent Frame Synchronizer");
        }

        if (mode == FpsLimiterMode::kReflex && prev_item != static_cast<int>(FpsLimiterMode::kReflex)) {
            settings::g_advancedTabSettings.reflex_auto_configure.SetValue(false);
        }
    }
    if (show_mode_combo && imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Choose limiter mode (when FPS limiter is enabled):\n"
            "Default - Various presets.\n"
            "Reflex - NVIDIA Reflex library.\n"
            "\n"
            " FPS limiter source: %s",
            GetChosenFpsLimiterSiteName());
    }

    if (!fps_limit_enabled) {
        imgui.EndDisabled();
    }

    DrawDisplaySettings_FpsLimiterAdvanced(imgui, fps_limiter_checkbox_column_gutter);
    {
        const DLSSGSummaryLite fg2_lite = GetDLSSGSummaryLite();
        const bool fg2_dlss_g = fg2_lite.fg_mode >= 2;
        const bool fg2_ui_ok = fps_limit_enabled && current_item == static_cast<int>(FpsLimiterMode::kOnPresentSync);
        const auto current_preset = static_cast<FpsLimiterPreset>(settings::g_mainTabSettings.native_reflex_fps_preset.GetValue());
        {
            // imgui.Spacing();

            // kCustom
            if (current_preset == FpsLimiterPreset::kCustom)
            {

                bool fg2_on = settings::g_mainTabSettings.fps_limiter_fg2_enabled.GetValue();
                if (imgui.Checkbox("Experimental setting", &fg2_on)) {
                    settings::g_mainTabSettings.fps_limiter_fg2_enabled.SetValue(fg2_on);
                   // LogInfo("2nd FPS limiter (FG): %s", fg2_on ? "on" : "off");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "DebugTabs-only: secondary pre-only pacer for generated frames on top of main limiter.");
                }
            }
            if (current_preset == FpsLimiterPreset::kCustom || current_preset == FpsLimiterPreset::kLowLatencyNativePacingV2)
            {
                imgui.SetNextItemWidth(220.f);
                if (SliderFloatSetting(settings::g_mainTabSettings.fps_limiter_fg2_target_boost_percent,
                                       "FG target boost", "%.1f %%", imgui)) {
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "Secondary limiter target = main FPS limit x (1 + this%%). 0%% = same cap as main; up to 10%%.");
                }
            }
        }
    }

    // After Reflex / advanced FPS UI so FPS Limiter Mode sits next to Reflex without a debug header in between.
    if (enabled_experimental_features) {
        if (!fps_limit_enabled) {
            imgui.BeginDisabled();
        }
        ui::colors::PushHeader2Colors(&imgui);
        const bool fps_limiter_debug_open =
            imgui.CollapsingHeader("FPS Limiter Debug", display_commander::ui::wrapper_flags::TreeNodeFlags_None);
        ui::colors::PopCollapsingHeaderColors(&imgui);
        if (fps_limiter_debug_open) {
            const uint64_t now_ns = static_cast<uint64_t>(utils::get_now_ns());
            const uint8_t chosen = g_chosen_fps_limiter_site.load(std::memory_order_relaxed);
            size_t active_sites = 0;
            size_t recent_sites = 0;

            for (size_t i = 0; i < kFpsLimiterCallSiteCount; i++) {
                const uint64_t last_ts = g_fps_limiter_last_timestamp_ns[i].load(std::memory_order_relaxed);
                const bool called_recently =
                    (last_ts != 0 && (now_ns - last_ts) <= static_cast<uint64_t>(utils::SEC_TO_NS));
                const bool is_active = (chosen != kFpsLimiterChosenUnset && static_cast<size_t>(chosen) == i);
                if (is_active) {
                    active_sites++;
                }
                if (called_recently) {
                    recent_sites++;
                }
            }

            const float debug_label_width =
                (std::min)(280.0f, (std::max)(180.0f, imgui.GetContentRegionAvail().x * 0.45f));
            imgui.Columns(2, "FpsLimiterDebugSummary", false);
            imgui.SetColumnWidth(0, debug_label_width);

            imgui.Text("Active call sites:");
            imgui.NextColumn();
            imgui.Text("%zu / %zu", active_sites, static_cast<size_t>(kFpsLimiterCallSiteCount));
            imgui.NextColumn();

            imgui.Text("Recent call sites (<=1s):");
            imgui.NextColumn();
            imgui.Text("%zu / %zu", recent_sites, static_cast<size_t>(kFpsLimiterCallSiteCount));
            imgui.NextColumn();
            imgui.Columns(1);

            imgui.Separator();
            imgui.TextUnformatted("Call site activity:");

            imgui.Columns(2, "FpsLimiterDebugRows", false);
            imgui.SetColumnWidth(0, debug_label_width);
            for (size_t i = 0; i < kFpsLimiterCallSiteCount; i++) {
                const char* name = FpsLimiterSiteDisplayName(static_cast<FpsLimiterCallSite>(i));
                const uint64_t last_ts = g_fps_limiter_last_timestamp_ns[i].load(std::memory_order_relaxed);
                const bool called_recently =
                    (last_ts != 0 && (now_ns - last_ts) <= static_cast<uint64_t>(utils::SEC_TO_NS));
                const bool is_active = (chosen != kFpsLimiterChosenUnset && static_cast<size_t>(chosen) == i);

                const char* status = "-";
                ImVec4 status_color = ui::colors::TEXT_DIMMED;
                if (is_active) {
                    status = "Active";
                    status_color = ui::colors::ICON_SUCCESS;
                } else if (called_recently) {
                    status = "OK";
                    status_color = ui::colors::TEXT_SUCCESS;
                }

                imgui.Text("%s", name);
                imgui.NextColumn();
                imgui.TextColored(status_color, "%s", status);
                if (last_ts != 0) {
                    const double age_ms = static_cast<double>(now_ns - last_ts) / static_cast<double>(utils::NS_TO_MS);
                    imgui.SameLine();
                    imgui.TextColored(ui::colors::TEXT_DIMMED, "(%.1f ms ago)", age_ms);
                }
                imgui.NextColumn();
            }
            imgui.Columns(1);
        }
        if (!fps_limit_enabled) {
            imgui.EndDisabled();
        }
    }
}

static void DrawDisplaySettings_FpsLimiterOnPresentSync(display_commander::ui::IImGuiWrapper& imgui,
                                                        const std::function<void()>& drawPclStatsCheckbox,
                                                        float fps_limiter_checkbox_column_gutter) {
    // Reflex combo is always shown in Advanced FPS limiter settings (unified for all modes)
    if (!::IsNativeFramePacingInSync()) {
        if (HasReflexPath()) {
            drawPclStatsCheckbox();
        }

        // Low Latency Ratio Selector (Experimental WIP placeholder)
        auto display_input_ratio = !(::IsNativeFramePacingInSync() && GetEffectiveNativePacingSimStartOnly());

        if (display_input_ratio) {
            //imgui.Spacing();
            if (ComboSettingWrapper(settings::g_mainTabSettings.onpresent_sync_low_latency_ratio,
                                    "Display / Input Ratio", imgui, 600.f)) {
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx(
                    "Controls the balance between display latency and input latency.\n\n"
                    "Available in 12.5%% steps:\n"
                    "100%% Display / 0%% Input: Prioritizes consistent frame timing (better frame timing at cost "
                    "of latency)\n"
                    "87.5%% Display / 12.5%% Input: Slight input latency reduction\n"
                    "75%% Display / 25%% Input: Moderate input latency reduction\n"
                    "62.5%% Display / 37.5%% Input: Balanced with slight input preference\n"
                    "50%% Display / 50%% Input: Balanced approach\n"
                    "37.5%% Display / 62.5%% Input: Balanced with slight display preference\n"
                    "25%% Display / 75%% Input: Prioritizes input responsiveness\n"
                    "12.5%% Display / 87.5%% Input: Strong input preference\n"
                    "0%% Display / 100%% Input: Maximum input responsiveness (lower latency)\n\n"
                    "Note: This is an experimental feature.");
            }

            // Debug Info Button
            imgui.SameLine();
            static bool show_delay_bias_debug = false;
            if (imgui.SmallButton("[Debug]")) {
                show_delay_bias_debug = !show_delay_bias_debug;
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx("Show delay_bias debug information");
            }

            // Debug Info Window
            if (show_delay_bias_debug) {
                imgui.Begin("Delay Bias Debug Info", &show_delay_bias_debug, ImGuiWindowFlags_AlwaysAutoResize);

                // Get current values
                int ratio_index = settings::g_mainTabSettings.onpresent_sync_low_latency_ratio.GetValue();
                float delay_bias = g_onpresent_sync_delay_bias.load();
                LONGLONG frame_time_ns = g_onpresent_sync_frame_time_ns.load();
                LONGLONG last_frame_end_ns = g_onpresent_sync_last_frame_end_ns.load();
                LONGLONG frame_start_ns = g_onpresent_sync_frame_start_ns.load();
                LONGLONG pre_sleep_ns = g_onpresent_sync_pre_sleep_ns.load();
                LONGLONG post_sleep_ns = g_onpresent_sync_post_sleep_ns.load();
                LONGLONG late_ns = late_amount_ns.load();

                // Display ratio index and delay_bias
                imgui.TextColored(ui::colors::TEXT_HIGHLIGHT, "Ratio Settings:");
                imgui.Text("Ratio Index: %d", ratio_index);
                float display_pct = (1.0f - delay_bias) * 100.0f;
                float input_pct = delay_bias * 100.0f;
                imgui.Text("Delay Bias: %.3f (%.1f%% Display / %.1f%% Input)", delay_bias, display_pct, input_pct);

                imgui.Spacing();
                imgui.TextColored(ui::colors::TEXT_HIGHLIGHT, "Frame Timing:");
                if (frame_time_ns > 0) {
                    float frame_time_ms = frame_time_ns / 1'000'000.0f;
                    float target_fps = 1000.0f / frame_time_ms;
                    imgui.Text("Frame Time: %.3f ms (%.1f FPS)", frame_time_ms, target_fps);
                } else {
                    imgui.TextColored(ui::colors::TEXT_WARNING, "Frame Time: Not set (FPS limiter disabled?)");
                }

                imgui.Spacing();
                imgui.TextColored(ui::colors::TEXT_HIGHLIGHT, "Sleep Times:");
                if (pre_sleep_ns > 0) {
                    imgui.Text("Pre-Sleep: %.3f ms", pre_sleep_ns / 1'000'000.0f);
                } else {
                    imgui.Text("Pre-Sleep: 0 ms");
                }
                if (post_sleep_ns > 0) {
                    imgui.Text("Post-Sleep: %.3f ms", post_sleep_ns / 1'000'000.0f);
                } else {
                    imgui.Text("Post-Sleep: 0 ms");
                }
                if (late_ns != 0) {
                    imgui.TextColored(ui::colors::TEXT_WARNING, "Late Amount: %.3f ms", late_ns / 1'000'000.0f);
                } else {
                    imgui.Text("Late Amount: 0 ms");
                }

                imgui.Spacing();
                imgui.TextColored(ui::colors::TEXT_HIGHLIGHT, "Frame Timing (Raw):");
                if (last_frame_end_ns > 0) {
                    LONGLONG now_ns = utils::get_now_ns();
                    LONGLONG time_since_last_frame_ns = now_ns - last_frame_end_ns;
                    imgui.Text("Last Frame End: %lld ns (%.3f ms ago)", last_frame_end_ns,
                               time_since_last_frame_ns / 1'000'000.0f);
                } else {
                    imgui.Text("Last Frame End: Not set (first frame?)");
                }
                if (frame_start_ns > 0) {
                    LONGLONG now_ns = utils::get_now_ns();
                    LONGLONG time_since_start_ns = now_ns - frame_start_ns;
                    imgui.Text("Frame Start: %lld ns (%.3f ms ago)", frame_start_ns, time_since_start_ns / 1'000'000.0f);
                } else {
                    imgui.Text("Frame Start: Not set");
                }

                imgui.End();
            }
        }
    }

    // FPS limiter preset (DC fps limiter mode): only when native Reflex frame pacing is in sync.
    if (::IsNativeFramePacingInSync())
    {
        const int raw = settings::g_mainTabSettings.native_reflex_fps_preset.GetValue();
        if (raw < 0 || raw > static_cast<int>(FpsLimiterPreset::kLowLatencyNativePacingV2)) {
            settings::g_mainTabSettings.native_reflex_fps_preset.SetValue(FpsLimiterPreset::kDCPaceLockQ2);
        }
        const FpsLimiterPreset preset = settings::g_mainTabSettings.native_reflex_fps_preset.GetEnumValue();

        //PushFpsLimiterSliderColumnAlign(imgui, fps_limiter_checkbox_column_gutter, true);
        imgui.SetNextItemWidth(500.f);
        if (ComboSettingEnumWrapper(settings::g_mainTabSettings.native_reflex_fps_preset, "FPS limiter preset", imgui,
                                    600.f)) {
            const FpsLimiterPreset new_preset = settings::g_mainTabSettings.native_reflex_fps_preset.GetEnumValue();
            LogInfo("FPS limiter preset changed to %d", static_cast<int>(new_preset));
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Quick presets for DC's fps limiter. DCPaceLock (q=1–3) is Display Commander’s pacing for frame "
                "generation with lower latency. Custom allows manual configuration. Preset overrides apply when native "
                "Reflex markers are in sync.");
        }

        const bool show_custom_options = ::IsNativeFramePacingInSync() && (preset == FpsLimiterPreset::kCustom);
        if (show_custom_options) {
            auto use_reflex_markers_as_fps_limiter = settings::g_mainTabSettings.use_reflex_markers_as_fps_limiter.GetValue();
            if (use_reflex_markers_as_fps_limiter) imgui.BeginDisabled();
            {
                if (CheckboxSetting(settings::g_mainTabSettings.use_streamline_proxy_fps_limiter,
                                    "Use Streamline proxy for FPS limiter", imgui)) {
                    LogInfo("Use Streamline proxy for FPS limiter %s",
                            settings::g_mainTabSettings.use_streamline_proxy_fps_limiter.GetValue() ? "enabled"
                                                                                                    : "disabled");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "When enabled, FPS limiter runs on the Streamline proxy swap chain (Present/Present1).\n"
                        "Use when the game presents through Streamline's proxy (e.g. DLSS-G).");
                }
            }
            if (use_reflex_markers_as_fps_limiter) imgui.EndDisabled();
            if (CheckboxSetting(settings::g_mainTabSettings.use_reflex_markers_as_fps_limiter,
                                "Use Reflex Latency Markers as fps limiter", imgui)) {
                LogInfo("Use Reflex markers as FPS limiter %s",
                        settings::g_mainTabSettings.use_reflex_markers_as_fps_limiter.GetValue() ? "enabled" : "disabled");
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx(
                    "When enabled with Frame Generation (DLSS-G) active, limits native (real) frame rate.\n"
                    "Experimental; may improve frame pacing with FG.");
            }
            {
                imgui.Indent();
                if (ComboSettingWrapper(settings::g_mainTabSettings.reflex_fps_limiter_max_queued_frames,
                                        "Max queued frames", imgui, 400.f)) {
                    LogInfo("Max queued frames changed");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "Max frames to queue when using Reflex markers as FPS limiter. Game default = no limit; 1–6 = "
                        "limit.");
                }
                if (settings::g_mainTabSettings.reflex_fps_limiter_max_queued_frames.GetValue() > 0) imgui.BeginDisabled();
                if (CheckboxSetting(settings::g_mainTabSettings.native_pacing_sim_start_only, "Native frame pacing", imgui)) {
                    LogInfo("Native pacing sim start only %s",
                            settings::g_mainTabSettings.native_pacing_sim_start_only.GetValue() ? "enabled" : "disabled");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "When enabled, native frame pacing uses SIMULATION_START instead of PRESENT_END.\n"
                        "Paces on the simulation thread rather than the render thread.");
                }
                imgui.Indent();
                if (CheckboxSetting(settings::g_mainTabSettings.delay_present_start_after_sim_enabled,
                                    "Schedule present start N frame times after simulation start", imgui)) {
                    LogInfo("Schedule present start after Sim Start %s",
                            settings::g_mainTabSettings.delay_present_start_after_sim_enabled.GetValue() ? "enabled"
                                                                                                         : "disabled");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "When enabled, PRESENT_START is scheduled for (SIMULATION_START + N frame times).\n"
                        "Improves frame pacing when using native frame pacing. Use the slider to set N (0 = no delay, "
                        "1 = one frame, 0.5 = half frame, etc.).");
                }
                imgui.SameLine();
                imgui.SetNextItemWidth(400.f);
                if (SliderFloatSetting(settings::g_mainTabSettings.delay_present_start_frames, "Delay (frames)", "%.2f",
                                       imgui)) {
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx("Frames to delay PRESENT_START after SIMULATION_START (0–2). 0 = no delay.");
                }
                if (settings::g_mainTabSettings.reflex_fps_limiter_max_queued_frames.GetValue() > 0) imgui.EndDisabled();
                imgui.Unindent();
                imgui.Unindent();
            }
        }
    }

    // Experimental Safe Mode fps limiter (only visible if OnPresentSync mode is selected)
    const FpsLimiterPreset fps_limiter_preset = settings::g_mainTabSettings.native_reflex_fps_preset.GetEnumValue();
    const bool show_safe_mode = !::IsNativeFramePacingInSync() || fps_limiter_preset == FpsLimiterPreset::kCustom;
    if (show_safe_mode
        && CheckboxSetting(settings::g_mainTabSettings.safe_mode_fps_limiter, "Safe Mode fps limiter", imgui)) {
        LogInfo("Safe Mode fps limiter %s",
                settings::g_mainTabSettings.safe_mode_fps_limiter.GetValue() ? "enabled" : "disabled");
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Uses a safer FPS limiting path with reduced risk of stutter or instability.\n"
            "Experimental; may have slightly higher latency than the default limiter.");
    }

    // ReShade runtime list (when multiple runtimes exist): select which runtime to use for DC features
    {
        const size_t runtime_count = GetReShadeRuntimeCount();
        if (runtime_count >= 2) {
            settings::g_mainTabSettings.selected_reshade_runtime_index.SetMax(static_cast<int>(runtime_count) - 1);
            int current_index = settings::g_mainTabSettings.selected_reshade_runtime_index.GetValue();
            if (current_index < 0 || static_cast<size_t>(current_index) >= runtime_count) {
                current_index = 0;
                settings::g_mainTabSettings.selected_reshade_runtime_index.SetValue(0);
            }

            std::vector<std::string> runtime_labels;
            runtime_labels.reserve(runtime_count);
            EnumerateReShadeRuntimes(
                [](size_t index, reshade::api::effect_runtime* rt, void* user_data) {
                    auto* labels = static_cast<std::vector<std::string>*>(user_data);
                    const char* api_str = "?";
                    if (rt && rt->get_device()) {
                        switch (rt->get_device()->get_api()) {
                            case reshade::api::device_api::d3d9:   api_str = "D3D9"; break;
                            case reshade::api::device_api::d3d10:  api_str = "D3D10"; break;
                            case reshade::api::device_api::d3d11:  api_str = "D3D11"; break;
                            case reshade::api::device_api::d3d12:  api_str = "D3D12"; break;
                            case reshade::api::device_api::opengl: api_str = "OpenGL"; break;
                            case reshade::api::device_api::vulkan: api_str = "Vulkan"; break;
                            default:                               break;
                        }
                    }
                    HWND hwnd = rt ? static_cast<HWND>(rt->get_hwnd()) : nullptr;
                    (void)hwnd;
                    char buf[128];
                    if (index == 0) {
                        snprintf(buf, sizeof(buf), "%zu: %s", index + 1, api_str);
                    }
                    labels->emplace_back(buf);
                    return false;  // continue
                },
                &runtime_labels);

            const char* current_label =
                (current_index >= 0 && static_cast<size_t>(current_index) < runtime_labels.size())
                    ? runtime_labels[current_index].c_str()
                    : "Runtime 0 (first)";
            PushFpsLimiterSliderColumnAlign(imgui, fps_limiter_checkbox_column_gutter, true);
            imgui.SetNextItemWidth(600.f);
            if (imgui.BeginCombo("ReShade runtime", current_label)) {
                for (size_t i = 0; i < runtime_labels.size(); ++i) {
                    const bool selected = (static_cast<int>(i) == current_index);
                    if (imgui.Selectable(runtime_labels[i].c_str(), selected)) {
                        settings::g_mainTabSettings.selected_reshade_runtime_index.SetValue(static_cast<int>(i));
                        settings::g_mainTabSettings.selected_reshade_runtime_index.Save();
                    }
                    if (selected) {
                        imgui.SetItemDefaultFocus();
                    }
                }
                imgui.EndCombo();
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx(
                    "When multiple ReShade runtimes (swapchains) exist, select which one Display Commander uses for "
                    "input blocking, Reflex, and other features. 0 = first runtime.");
            }
        }
    }
}

static void DrawDisplaySettings_FpsLimiterReflex(display_commander::ui::IImGuiWrapper& imgui,
                                                 const std::function<void()>& drawPclStatsCheckbox) {
    if (!HasReflexPath()) {
        imgui.TextColored(ui::colors::TEXT_WARNING,
                          ICON_FK_WARNING " No Reflex in this game: switch FPS Limiter Mode to DC's fps limiter");
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Reflex needs an NVIDIA graphics card and Direct3D 11 or 12, or a Vulkan game with Reflex of its own.");
        }
        return;
    } else {
        uint64_t now_ns = utils::get_now_ns();

        if (IsNativeReflexActive()) {
            imgui.TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), ICON_FK_OK " Native Reflex: ACTIVE");
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx("The game has native Reflex support and is actively using it. ");
            }
            double native_ns = static_cast<double>(g_sleep_reflex_native_ns_smooth.load());
            double calls_per_second = native_ns <= 0 ? -1 : 1000000000.0 / native_ns;
            imgui.TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Native Reflex: %.2f times/sec (%.1f ms interval)",
                              calls_per_second, native_ns / 1000000.0);
            if (imgui.IsItemHovered()) {
                double raw_ns = static_cast<double>(g_sleep_reflex_native_ns.load());
                imgui.SetTooltipEx("Smoothed interval using rolling average. Raw: %.1f ms", raw_ns / 1000000.0);
            }
        } else if (g_streamline_loaded.load()) {
            imgui.TextColored(ui::colors::TEXT_WARNING,
                              ICON_FK_WARNING " This game uses Streamline and is not using Reflex: turn on Reflex in the "
                                              "game's settings or switch FPS Limiter Mode to DC's fps limiter");
        } else if (!IsInjectedReflexEnabled()) {
            imgui.TextColored(ui::colors::TEXT_WARNING,
                              ICON_FK_WARNING " This game is not using Reflex, so the FPS limit has no effect: %sswitch FPS "
                                              "Limiter Mode to DC's fps limiter",
                              CanInjectReflex() ? "turn on Inject Reflex or " : "");
            drawPclStatsCheckbox();
        } else {
            imgui.TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), ICON_FK_OK " Injected Reflex: ACTIVE");
            double injected_ns = static_cast<double>(g_sleep_reflex_injected_ns_smooth.load());
            double calls_per_second = injected_ns <= 0 ? -1 : 1000000000.0 / injected_ns;
            imgui.TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Injected Reflex: %.2f times/sec (%.1f ms interval)",
                              calls_per_second, injected_ns / 1000000.0);
            if (imgui.IsItemHovered()) {
                double raw_ns = static_cast<double>(g_sleep_reflex_injected_ns.load());
                imgui.SetTooltipEx("Smoothed interval using rolling average. Raw: %.1f ms", raw_ns / 1000000.0);
            }

            // Warn if both native and injected reflex are running simultaneously
            if (DidNativeReflexSleepRecently(now_ns)) {
                imgui.TextColored(ImVec4(1.0f, 0.6f, 0.0f, 1.0f),
                                  ICON_FK_WARNING
                                  " Warning: Both native and injected Reflex are active - this may cause conflicts!");
            }

            drawPclStatsCheckbox();
        }
    }
    // Advanced reflex options
    imgui.Spacing();
    if (imgui.TreeNodeEx("Advanced", ImGuiTreeNodeFlags_None)) {
        if (CheckboxSetting(settings::g_mainTabSettings.suppress_reflex_sleep, "Suppress Reflex Sleep", imgui)) {
            LogInfo("Suppress Reflex Sleep %s",
                    settings::g_mainTabSettings.suppress_reflex_sleep.GetValue() ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Suppresses both native Reflex sleep calls (from the game) and injected Reflex sleep calls.\n"
                "This prevents Reflex from sleeping the CPU, which may help with certain compatibility issues.");
        }
        imgui.TreePop();
    }
}

static void DrawDisplaySettings_FpsLimiterAdvanced(display_commander::ui::IImGuiWrapper& imgui,
                                                  float fps_limiter_checkbox_column_gutter) {
    (void)imgui;
    CALL_GUARD_NO_TS();

    int current_item = settings::g_mainTabSettings.fps_limiter_mode.GetValue();
    if (current_item < 0 || current_item > 1) {
        current_item = (current_item < 0) ? 0 : 1;
    }
    bool enabled = settings::g_mainTabSettings.fps_limiter_enabled.GetValue();
    bool fps_limit_enabled = enabled || ShouldReflexBeEnabled();
    (void)fps_limit_enabled;

    auto DrawPclStatsCheckbox = [&imgui]() {
        if (!CanInjectReflex()) return;
        if (CheckboxSetting(settings::g_mainTabSettings.inject_reflex, "Inject Reflex", imgui)) {
            LogInfo("Inject Reflex %s", settings::g_mainTabSettings.inject_reflex.GetValue() ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "When the game has no native Reflex, use the addon's Reflex (sleep + latency markers) for low "
                "latency.");
        }
        if (g_streamline_loaded.load() && settings::g_mainTabSettings.inject_reflex.GetValue()) {
            imgui.SameLine();
            imgui.TextColored(ui::colors::TEXT_WARNING, "Off: this game uses Streamline, turn on Reflex in the game");
        }
        if (IsInjectedReflexEnabled()) {
            {
                imgui.SameLine();
                const LONGLONG now_ns = utils::get_now_ns();
                const LONGLONG cutoff_ns = now_ns - static_cast<LONGLONG>(utils::SEC_TO_NS);
                static const char* const kReflexMarkerNames[] = {
                    "Sim Start", "Sim End", "Render Submit Start", "Render Submit End", "Present Start", "Present End"};
                bool all_markers_in_1s = true;
                std::string markers_not_sent;
                for (int i = 0; i < 6; ++i) {
                    if (g_injected_reflex_last_marker_time_ns[i].load(std::memory_order_relaxed) < cutoff_ns) {
                        all_markers_in_1s = false;
                        if (!markers_not_sent.empty()) markers_not_sent += ", ";
                        markers_not_sent += kReflexMarkerNames[i];
                    }
                }
                const LONGLONG last_sleep_ns = g_injected_reflex_last_sleep_time_ns.load(std::memory_order_relaxed);
                const bool sleep_in_1s = (last_sleep_ns >= cutoff_ns);
                const bool status_ok = all_markers_in_1s && sleep_in_1s;
                const LONGLONG sleep_duration_ns = g_reflex_sleep_duration_ns.load(std::memory_order_relaxed);
                const double sleep_ms = static_cast<double>(sleep_duration_ns) / static_cast<double>(utils::NS_TO_MS);
                if (status_ok) {
                    imgui.TextColored(ui::colors::ICON_SUCCESS, "Status: OK");
                } else {
                    imgui.TextColored(ui::colors::ICON_ERROR, "Status: FAIL");
                }
                if (imgui.IsItemHovered()) {
                    if (status_ok) {
                        imgui.SetTooltipEx(
                            "OK: All 6 Reflex markers (Sim Start/End, Render Submit Start/End, Present Start/End) and "
                            "Reflex sleep were observed in the last 1 s.\nReflex sleep time: %.2f ms (rolling average).",
                            sleep_ms);
                    } else {
                        imgui.SetTooltipEx(
                            "FAILED\n"
                            "Reflex sleep in last 1 s: %s\n"
                            "Markers not sent in last 1 s: %s\n"
                            "Reflex sleep time: %.2f ms (rolling average).",
                            sleep_in_1s ? "yes" : "no", markers_not_sent.c_str(), sleep_ms);
                    }
                }
            }
            bool pcl_stats = settings::g_mainTabSettings.pcl_stats_enabled.GetValue();
            if (imgui.Checkbox("PCL stats for injected reflex", &pcl_stats)) {
                settings::g_mainTabSettings.pcl_stats_enabled.SetValue(pcl_stats);
                HWND game_window = display_commanderhooks::GetGameWindow();
                if (game_window != nullptr && pcl_stats) {
                    display_commanderhooks::InstallWindowProcHooks(game_window);
                    ReflexProvider::EnsurePCLStatsInitialized();
                }
            }
        }
    };

    // Reflex combo: always visible; which setting is used depends on FPS Limiter Mode (and applies even when checkbox off)
    if (IsReflexAvailable()) {
        //PushFpsLimiterSliderColumnAlign(imgui, fps_limiter_checkbox_column_gutter, true);
        const FpsLimiterMode mode = static_cast<FpsLimiterMode>(current_item);
        bool combo_changed = false;
        if (mode == FpsLimiterMode::kOnPresentSync) {
            combo_changed =
                ComboSettingEnumWrapper(settings::g_mainTabSettings.onpresent_reflex_mode, "Reflex", imgui, 600.f);
        } else if (mode == FpsLimiterMode::kReflex) {
            combo_changed =
                ComboSettingEnumWrapper(settings::g_mainTabSettings.reflex_limiter_reflex_mode, "Reflex", imgui, 600.f);
        } else {
            combo_changed = ComboSettingEnumWrapper(settings::g_mainTabSettings.reflex_disabled_limiter_mode, "Reflex",
                                                    imgui, 600.f);
        }
        (void)combo_changed;
        if (imgui.IsItemHovered()) {
            const char* context = (mode == FpsLimiterMode::kOnPresentSync) ? "On Present Sync"
                                  : (mode == FpsLimiterMode::kReflex)      ? "Reflex FPS limiter"
                                                                           : "FPS limiter off";
            std::string tooltip =
                std::string("NVIDIA Reflex (used for ") + context + ").\n\n"
                + "Low latency: Enables Reflex Low Latency Mode (default).\n"
                + "Low Latency + boost: Enables both Low Latency and Boost for maximum latency reduction.\n"
                + "Off: Disables both Low Latency and Boost.\n"
                + "Game Defaults: Do not override; use the game's own Reflex settings.";
            auto last_params = ::g_last_reflex_params_set_by_addon.load();
            if (last_params) {
                float fps = (last_params->minimumIntervalUs > 0)
                                ? (1000000.0f / static_cast<float>(last_params->minimumIntervalUs))
                                : 0.0f;
                tooltip += "\n\nLast Reflex settings we set via API:";
                tooltip += "\n  Low Latency: ";
                tooltip += (last_params->bLowLatencyMode != 0) ? "On" : "Off";
                tooltip += ", Boost: ";
                tooltip += (last_params->bLowLatencyBoost != 0) ? "On" : "Off";
                tooltip += ", Use Markers: ";
                tooltip += (last_params->bUseMarkersToOptimize != 0) ? "On" : "Off";
                tooltip += "\n  FPS limit: ";
                if (fps > 0.0f) {
                    std::ostringstream oss;
                    oss << std::fixed << std::setprecision(1) << fps;
                    tooltip += oss.str();
                } else {
                    tooltip += "none";
                }
            }
            imgui.SetTooltipEx("%s", tooltip.c_str());
        }
        DrawNvllNativeReflexStatusOnSameLine(imgui);
        DrawDxgiNativeReflexStatusOnSameLine(imgui);
    }

    if (current_item == static_cast<int>(FpsLimiterMode::kOnPresentSync)) {
        DrawDisplaySettings_FpsLimiterOnPresentSync(imgui, DrawPclStatsCheckbox, fps_limiter_checkbox_column_gutter);
    }

    if (current_item == static_cast<int>(FpsLimiterMode::kReflex)) {
        DrawDisplaySettings_FpsLimiterReflex(imgui, DrawPclStatsCheckbox);
    }
}

}  // namespace ui::new_ui

