// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "xinput_widget.hpp"

// Source Code <Display Commander>
#include "../../config/display_commander_config.hpp"
#include "../../globals.hpp"
#include "../../hooks/hook_suppression_manager.hpp"
#include "windows_gaming_input_hooks.hpp"
#include "xinput_hooks.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/experimental_tab_settings.hpp"
#include "../../settings/hook_suppression_settings.hpp"
#include "../../ui/imgui_wrapper_base.hpp"
#include "../../ui/ui_colors.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"

// Libraries <ReShade> / <imgui>
#include <reshade_imgui.hpp>

// Libraries <standard C++>
#include <algorithm>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace display_commander::widgets::xinput_widget {

namespace {
constexpr uint64_t VIBRATION_TEST_DURATION_NS = 10ULL * 1000000000ULL;  // 10 seconds
}

// Monotonic time in ms (QPC via utils::get_time_ns; uses QPC original when time-slowdown is active).
static ULONGLONG GetMonotonicTimeMs() {
    const LONGLONG ns = utils::get_time_ns();
    return (ns > 0) ? static_cast<ULONGLONG>(ns / utils::NS_TO_MS) : 0;
}

// Global shared state
std::shared_ptr<XInputSharedState> XInputWidget::g_shared_state = std::make_shared<XInputSharedState>();

namespace {
std::unique_ptr<XInputWidget> g_xinput_widget;
}  // namespace

XInputWidget::XInputWidget() {
    // Initialize shared state if not already done
    if (!g_shared_state) {
        // Initialize controller states
        for (int i = 0; i < XUSER_MAX_COUNT; ++i) {
            ZeroMemory(&g_shared_state->controller_states[i], sizeof(XINPUT_STATE));
            g_shared_state->controller_connected[i] = ControllerState::Uninitialized;
            g_shared_state->last_packet_numbers[i] = 0;
            g_shared_state->last_update_times[i] = 0;
        }
    }
}

void XInputWidget::Initialize() {
    if (is_initialized_) return;

    LogInfo("XInputWidget::Initialize() - Starting XInput widget initialization");

    // Load settings
    LoadSettings();

    is_initialized_ = true;
    LogInfo("XInputWidget::Initialize() - XInput widget initialization complete");
}

void XInputWidget::OnDraw(display_commander::ui::IImGuiWrapper& imgui) {
    if (!is_initialized_) {
        Initialize();
    }

    if (!g_shared_state) {
        imgui.TextColored(::ui::colors::ICON_CRITICAL, "XInput shared state not initialized");
        imgui.Unindent();
        return;
    }

    if (imgui.CollapsingHeader("Settings", 0)) {
        imgui.Indent();
        DrawSettings(imgui);
        imgui.Unindent();
    }
    imgui.Spacing();

    if (imgui.CollapsingHeader("Event Counters", 0)) {
        imgui.Indent();
        DrawEventCounters(imgui);
        imgui.Unindent();
    }
    imgui.Spacing();

    if (imgui.CollapsingHeader("Vibration Test", 0)) {
        imgui.Indent();
        DrawVibrationTest(imgui);
        imgui.Unindent();
    }
    imgui.Spacing();

    DrawControllerSelector(imgui);
    imgui.Spacing();

    DrawControllerState(imgui);
}

void XInputWidget::DrawSettings(display_commander::ui::IImGuiWrapper& imgui) {
    // Enable XInput hooks (using HookSuppressionManager)
    bool suppress_hooks = display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
        display_commanderhooks::HookType::XINPUT);
    bool enable_hooks = !suppress_hooks;
    if (imgui.Checkbox("Enable XInput Hooks", &enable_hooks)) {
        settings::g_hook_suppression_settings.suppress_xinput_hooks.SetValue(!enable_hooks);
        display_commanderhooks::SetControllerModuleOn(enable_hooks);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Enable XInput API hooks for input processing and remapping");
    }

    const bool is_unity_player = (GetModuleHandleA("UnityPlayer.dll") != nullptr);
    const bool wgi_master = settings::g_advancedTabSettings.suppress_wgi_enabled.GetValue();
    const bool per_game_ok =
        (is_unity_player ? settings::g_advancedTabSettings.suppress_wgi_for_unity.GetValue()
                         : settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.GetValue());
    const bool wgi_suppressed = wgi_master && per_game_ok;

    static bool restart_needed_to_apply_settings = false;

    // Warning when WGI isn't suppressed: controller remapping may not work, with button to enable
    if (!wgi_suppressed) {
        imgui.TextColored(::ui::colors::ICON_WARNING,
                          "Windows Gaming Input is not suppressed. Controller remapping for XInput may not work.");
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Games using Windows.Gaming.Input may not call XInput; enable suppression so the game falls "
                "back to XInput and remapping works.");
        }
        imgui.SameLine();
        if (imgui.Button("Enable suppression")) {
            settings::g_advancedTabSettings.suppress_wgi_enabled.SetValue(true);
            settings::g_advancedTabSettings.suppress_wgi_enabled.Save();
            if (is_unity_player) {
                settings::g_advancedTabSettings.suppress_wgi_for_unity.SetValue(true);
                settings::g_advancedTabSettings.suppress_wgi_for_unity.Save();
            } else {
                settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.SetValue(true);
                settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.Save();
            }
            LogInfo("WGI suppression enabled via Controller tab button");
            restart_needed_to_apply_settings = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Enable Windows Gaming Input suppression (restart game to apply).");
        }
    }

    // Windows Gaming Input suppression: master switch (default off)
    bool suppress_wgi_master = settings::g_advancedTabSettings.suppress_wgi_enabled.GetValue();
    if (imgui.Checkbox("Suppress Windows Gaming Input", &suppress_wgi_master)) {
        settings::g_advancedTabSettings.suppress_wgi_enabled.SetValue(suppress_wgi_master);
        settings::g_advancedTabSettings.suppress_wgi_enabled.Save();
        LogInfo("Suppress Windows Gaming Input: %s", suppress_wgi_master ? "enabled" : "disabled");
        restart_needed_to_apply_settings = true;
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "When enabled, block Windows.Gaming.Input so the game can use XInput. Off by default. Enable and choose "
            "Unity or non-Unity below. Restart game to apply.");
    }

    // Per-game-type WGI suppression (only one visible depending on UnityPlayer)
    if (is_unity_player) {
        bool suppress_wgi_unity = settings::g_advancedTabSettings.suppress_wgi_for_unity.GetValue();
        if (imgui.Checkbox("Suppress WGI for Unity games", &suppress_wgi_unity)) {
            settings::g_advancedTabSettings.suppress_wgi_for_unity.SetValue(suppress_wgi_unity);
            settings::g_advancedTabSettings.suppress_wgi_for_unity.Save();
            LogInfo("Suppress WGI for Unity games: %s", suppress_wgi_unity ? "enabled" : "disabled");
            restart_needed_to_apply_settings = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "When enabled, block Windows.Gaming.Input factory requests so this Unity game uses XInput.");
        }
    } else {
        bool suppress_wgi_non_unity = settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.GetValue();
        if (imgui.Checkbox("Suppress WGI for non-Unity games (may cause crashes)", &suppress_wgi_non_unity)) {
            settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.SetValue(suppress_wgi_non_unity);
            settings::g_advancedTabSettings.suppress_wgi_for_non_unity_games.Save();
            LogInfo("Suppress WGI for non-Unity games: %s", suppress_wgi_non_unity ? "enabled" : "disabled");
            restart_needed_to_apply_settings = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("When enabled, block Windows.Gaming.Input factory requests so the game uses XInput.");
        }
    }

    if (restart_needed_to_apply_settings) {
        imgui.TextColored(::ui::colors::TEXT_ERROR, "Restart needed to apply settings");
    }

    imgui.Spacing();

    // Swap A/B buttons
    bool swap_buttons = g_shared_state->swap_a_b_buttons.load();
    if (imgui.Checkbox("Swap A/B Buttons", &swap_buttons)) {
        g_shared_state->swap_a_b_buttons.store(swap_buttons);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Swap the A and B button mappings");
    }

    // Test gamepad suppression (zero XInputGetState output to game)
    bool test_suppression = g_shared_state->test_gamepad_suppression.load();
    if (imgui.Checkbox("Test gamepad suppression", &test_suppression)) {
        g_shared_state->test_gamepad_suppression.store(test_suppression);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "When enabled, zeroes all gamepad output (buttons, sticks, triggers) returned to the game by "
            "XInputGetState/XInputGetStateEx. Use to test that suppression works; the game will see no input.");
    }

    imgui.TextColored(::ui::colors::TEXT_DIMMED, "Stick mapping: input range [min%%, max%%] -> output [min%%, max%%]");
    imgui.SameLine();
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Example: input 30%%-70%% mapped to 10%%-80%%");
    }

    auto DrawStickMappingSliders =
        [this, &imgui](const char* stick_name, bool* same_axes, std::atomic<bool>& same_axes_atomic,
                       std::atomic<float>& min_in_x, std::atomic<float>& max_in_x, std::atomic<float>& min_out_x,
                       std::atomic<float>& max_out_x, std::atomic<float>& min_in_y, std::atomic<float>& max_in_y,
                       std::atomic<float>& min_out_y, std::atomic<float>& max_out_y, bool circular) {
            imgui.PushID(stick_name);
            if (imgui.Checkbox((std::string("Same for both axes (") + stick_name + ")").c_str(), same_axes)) {
                same_axes_atomic.store(*same_axes);
                if (*same_axes) {
                    min_in_y.store(min_in_x.load());
                    max_in_y.store(max_in_x.load());
                    min_out_y.store(min_out_x.load());
                    max_out_y.store(max_out_x.load());
                }
                SaveSettings();
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx("When on: one set of 4 sliders for X and Y. When off: 8 sliders (4 per axis).");
            }

            auto Slider4 = [&imgui, this](const char* label, float* v, float v_min, float v_max, const char* fmt,
                                          std::atomic<float>& store) {
                if (imgui.SliderFloat(label, v, v_min, v_max, fmt)) {
                    store.store(*v / 100.0f);
                    SaveSettings();
                }
            };

            if (*same_axes) {
                float mi = min_in_x.load() * 100.0f;
                float ma = max_in_x.load() * 100.0f;
                float mo = min_out_x.load() * 100.0f;
                float mx = max_out_x.load() * 100.0f;
                Slider4("Min Input %", &mi, 0.0f, 100.0f, "%.0f%%", min_in_x);
                if (imgui.IsItemHovered()) imgui.SetTooltipEx("Input below this is zero (deadzone)");
                Slider4("Max Input %", &ma, 0.0f, 100.0f, "%.0f%%", max_in_x);
                if (imgui.IsItemHovered()) imgui.SetTooltipEx("Input at/above this maps to Max Output");
                Slider4("Min Output (anti-deadzone) %", &mo, 0.0f, 100.0f, "%.0f%%", min_out_x);
                if (imgui.IsItemHovered()) imgui.SetTooltipEx("Output at Min Input threshold");
                Slider4("Max Output %", &mx, 0.0f, 100.0f, "%.0f%%", max_out_x);
                if (imgui.IsItemHovered()) imgui.SetTooltipEx("Output at Max Input");
                min_in_y.store(min_in_x.load());
                max_in_y.store(max_in_x.load());
                min_out_y.store(min_out_x.load());
                max_out_y.store(max_out_x.load());
            } else {
                imgui.Text("X axis:");
                float mix = min_in_x.load() * 100.0f, maxx = max_in_x.load() * 100.0f, mox = min_out_x.load() * 100.0f,
                      mxx = max_out_x.load() * 100.0f;
                Slider4("X Min Input %", &mix, 0.0f, 100.0f, "%.0f%%", min_in_x);
                Slider4("X Max Input %", &maxx, 0.0f, 100.0f, "%.0f%%", max_in_x);
                Slider4("X Min Output %", &mox, 0.0f, 100.0f, "%.0f%%", min_out_x);
                Slider4("X Max Output %", &mxx, 0.0f, 100.0f, "%.0f%%", max_out_x);
                if (circular) {
                    imgui.TextColored(::ui::colors::TEXT_DIMMED,
                                      "Y axis: same as X while \"Circular Processing\" is on");
                    imgui.PopID();
                    return;
                }
                imgui.Text("Y axis:");
                float miy = min_in_y.load() * 100.0f, may = max_in_y.load() * 100.0f, moy = min_out_y.load() * 100.0f,
                      mxy = max_out_y.load() * 100.0f;
                Slider4("Y Min Input %", &miy, 0.0f, 100.0f, "%.0f%%", min_in_y);
                Slider4("Y Max Input %", &may, 0.0f, 100.0f, "%.0f%%", max_in_y);
                Slider4("Y Min Output %", &moy, 0.0f, 100.0f, "%.0f%%", min_out_y);
                Slider4("Y Max Output %", &mxy, 0.0f, 100.0f, "%.0f%%", max_out_y);
            }
            imgui.PopID();
        };

    imgui.Text("Left Stick");
    bool left_same = g_shared_state->left_stick_same_axes.load();
    DrawStickMappingSliders("left", &left_same, g_shared_state->left_stick_same_axes,
                            g_shared_state->left_stick_x_min_input, g_shared_state->left_stick_x_max_input,
                            g_shared_state->left_stick_x_min_output, g_shared_state->left_stick_x_max_output,
                            g_shared_state->left_stick_y_min_input, g_shared_state->left_stick_y_max_input,
                            g_shared_state->left_stick_y_min_output, g_shared_state->left_stick_y_max_output,
                            g_shared_state->left_stick_circular.load());

    imgui.Spacing();
    imgui.Text("Right Stick");
    bool right_same = g_shared_state->right_stick_same_axes.load();
    DrawStickMappingSliders("right", &right_same, g_shared_state->right_stick_same_axes,
                            g_shared_state->right_stick_x_min_input, g_shared_state->right_stick_x_max_input,
                            g_shared_state->right_stick_x_min_output, g_shared_state->right_stick_x_max_output,
                            g_shared_state->right_stick_y_min_input, g_shared_state->right_stick_y_max_input,
                            g_shared_state->right_stick_y_min_output, g_shared_state->right_stick_y_max_output,
                            g_shared_state->right_stick_circular.load());

    imgui.Separator();
    imgui.Text("Stick Processing Mode");
    imgui.Text("Choose how X/Y axes are processed together (circular) or separately (square):");

    // Left stick processing mode toggle
    bool left_circular = g_shared_state->left_stick_circular.load();
    const char* left_mode_text = left_circular ? "Circular (Default)" : "Square";
    if (imgui.Checkbox("Left Stick: Circular Processing", &left_circular)) {
        g_shared_state->left_stick_circular.store(left_circular);
        SaveSettings();
    }
    imgui.SameLine();
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "(%s)", left_mode_text);
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Circular: X/Y axes processed together (radial deadzone preserves direction)\n"
            "Square: X/Y axes processed separately (independent deadzone per axis)\n"
            "Affects deadzone, anti-deadzone, and sensitivity settings");
    }

    // Right stick processing mode toggle
    bool right_circular = g_shared_state->right_stick_circular.load();
    const char* right_mode_text = right_circular ? "Circular (Default)" : "Square";
    if (imgui.Checkbox("Right Stick: Circular Processing", &right_circular)) {
        g_shared_state->right_stick_circular.store(right_circular);
        SaveSettings();
    }
    imgui.SameLine();
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "(%s)", right_mode_text);
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Circular: X/Y axes processed together (radial deadzone preserves direction)\n"
            "Square: X/Y axes processed separately (independent deadzone per axis)\n"
            "Affects deadzone, anti-deadzone, and sensitivity settings");
    }

    imgui.Separator();
    imgui.Text("Stick Center Calibration");
    imgui.Text("Adjust these values to recenter your analog sticks if they drift:");

    // Left stick center X setting
    float left_center_x = g_shared_state->left_stick_center_x.load();
    if (imgui.SliderFloat("Left Stick Center X", &left_center_x, -1.0f, 1.0f, "%.3f")) {
        g_shared_state->left_stick_center_x.store(left_center_x);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("X-axis center offset for left stick (-1.0 to 1.0)");
    }

    // Left stick center Y setting
    float left_center_y = g_shared_state->left_stick_center_y.load();
    if (imgui.SliderFloat("Left Stick Center Y", &left_center_y, -1.0f, 1.0f, "%.3f")) {
        g_shared_state->left_stick_center_y.store(left_center_y);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Y-axis center offset for left stick (-1.0 to 1.0)");
    }

    // Right stick center X setting
    float right_center_x = g_shared_state->right_stick_center_x.load();
    if (imgui.SliderFloat("Right Stick Center X", &right_center_x, -1.0f, 1.0f, "%.3f")) {
        g_shared_state->right_stick_center_x.store(right_center_x);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("X-axis center offset for right stick (-1.0 to 1.0)");
    }

    // Right stick center Y setting
    float right_center_y = g_shared_state->right_stick_center_y.load();
    if (imgui.SliderFloat("Right Stick Center Y", &right_center_y, -1.0f, 1.0f, "%.3f")) {
        g_shared_state->right_stick_center_y.store(right_center_y);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Y-axis center offset for right stick (-1.0 to 1.0)");
    }

    // Reset centers button
    if (imgui.Button("Reset Stick Centers")) {
        g_shared_state->left_stick_center_x.store(0.0f);
        g_shared_state->left_stick_center_y.store(0.0f);
        g_shared_state->right_stick_center_x.store(0.0f);
        g_shared_state->right_stick_center_y.store(0.0f);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Reset all stick center offsets to 0.0");
    }

    imgui.Separator();
    imgui.Text("Vibration Amplification");
    imgui.Text("Amplify controller vibration/rumble intensity:");

    // Vibration amplification setting
    float vibration_amp = g_shared_state->vibration_amplification.load();
    float vibration_amp_percent = vibration_amp * 100.0f;
    if (imgui.SliderFloat("Vibration Amplification", &vibration_amp_percent, 0.0f, 1000.0f, "%.0f%%")) {
        g_shared_state->vibration_amplification.store(vibration_amp_percent / 100.0f);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Amplify controller vibration intensity (100%% = normal, 200%% = double, 500%% = maximum).\n"
            "This affects all vibration commands from the game.");
    }

    // Reset vibration amplification button
    if (imgui.Button("Reset Vibration Amplification")) {
        g_shared_state->vibration_amplification.store(1.0f);
        SaveSettings();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Reset vibration amplification to 100%% (normal)");
    }
}

void XInputWidget::DrawEventCounters(display_commander::ui::IImGuiWrapper& imgui) {
    uint64_t total_events = g_shared_state->total_events.load();
    uint64_t button_events = g_shared_state->button_events.load();
    uint64_t stick_events = g_shared_state->stick_events.load();
    uint64_t trigger_events = g_shared_state->trigger_events.load();

    imgui.Text("Total Events: %llu", total_events);
    imgui.Text("Button Events: %llu", button_events);
    imgui.Text("Stick Events: %llu", stick_events);
    imgui.Text("Trigger Events: %llu", trigger_events);

    imgui.Spacing();
    imgui.Separator();
    imgui.TextColored(::ui::colors::TEXT_DEFAULT, "XInput Call Rate (Smooth)");

    // Display smooth call rate for XInputGetState
    uint64_t getstate_update_ns = g_shared_state->xinput_getstate_update_ns.load();
    if (getstate_update_ns > 0) {
        double getstate_rate_hz = 1000000000.0 / getstate_update_ns;  // Convert ns to Hz
        imgui.Text("XInputGetState Rate: %.1f Hz (%.2f ms)", getstate_rate_hz, getstate_update_ns / 1000000.0);
    } else {
        imgui.TextColored(::ui::colors::TEXT_DIMMED, "XInputGetState Rate: No data");
    }

    // Last XInputGetState(0) call duration (only tracked for dwUserIndex == 0)
    const std::uint64_t getstate0_last_duration_ns =
        display_commanderhooks::GetXInputGetStateUserIndexZeroLastDurationNs();
    if (getstate0_last_duration_ns > 0) {
        imgui.Text("XInputGetState(0) last duration: %.3f ms",
                   static_cast<double>(getstate0_last_duration_ns) / 1000000.0);
    }

    // Display smooth call rate for XInputGetStateEx
    uint64_t getstateex_update_ns = g_shared_state->xinput_getstateex_update_ns.load();
    if (getstateex_update_ns > 0) {
        double getstateex_rate_hz = 1000000000.0 / getstateex_update_ns;  // Convert ns to Hz
        imgui.Text("XInputGetStateEx Rate: %.1f Hz (%.2f ms)", getstateex_rate_hz, getstateex_update_ns / 1000000.0);
    } else {
        imgui.TextColored(::ui::colors::TEXT_DIMMED, "XInputGetStateEx Rate: No data");
    }

    imgui.Spacing();
    imgui.Separator();

    // Reset button
    if (imgui.Button("Reset Counters")) {
        g_shared_state->total_events.store(0);
        g_shared_state->button_events.store(0);
        g_shared_state->stick_events.store(0);
        g_shared_state->trigger_events.store(0);
        g_shared_state->xinput_getstate_update_ns.store(0);
        g_shared_state->xinput_getstateex_update_ns.store(0);
        g_shared_state->last_xinput_call_time_ns.store(0);
    }
}

void XInputWidget::DrawVibrationTest(display_commander::ui::IImGuiWrapper& imgui) {
    imgui.Text("Test controller vibration motors:");
    imgui.Spacing();

    if (const uint64_t start_ns = vibration_test_start_ns_.load(); start_ns != 0) {
        const float elapsed_s = static_cast<float>(utils::get_now_ns() - start_ns) / 1e9f;
        const float remaining_s = (std::max)(static_cast<float>(VIBRATION_TEST_DURATION_NS) / 1e9f - elapsed_s, 0.0f);
        imgui.TextColored(::ui::colors::TEXT_DIMMED, "Stopping in %.1f s (auto-stop)", remaining_s);
        imgui.Spacing();
    }

    // Show current controller selection
    imgui.Text("Testing Controller: %d", selected_controller_);
    imgui.Spacing();

    // Left motor test
    if (imgui.Button("Test Left Motor", ImVec2(120, 30))) {
        TestMotors(65535, 0);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Test the left (low-frequency) vibration motor");
    }

    imgui.SameLine();

    // Right motor test
    if (imgui.Button("Test Right Motor", ImVec2(120, 30))) {
        TestMotors(0, 65535);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Test the right (high-frequency) vibration motor");
    }

    imgui.Spacing();

    // Stop vibration
    if (imgui.Button("Stop Vibration", ImVec2(120, 30))) {
        StopVibration();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Stop the vibration test");
    }

    imgui.SameLine();

    // Test both motors
    if (imgui.Button("Test Both Motors", ImVec2(120, 30))) {
        TestMotors(65535, 65535);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Test both vibration motors simultaneously");
    }

    imgui.Spacing();
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "Note: Vibration auto-stops after 10 s, or use Stop to end early.");
}

void XInputWidget::DrawControllerSelector(display_commander::ui::IImGuiWrapper& imgui) {
    imgui.Text("Controller (0-3):");
    imgui.SameLine();

    // XInput uses 0-based indices 0..3 for the four controller slots
    std::vector<std::string> controller_names;
    for (int i = 0; i < XUSER_MAX_COUNT; ++i) {
        std::string status = GetControllerStatus(i);
        controller_names.push_back("Controller " + std::to_string(i) + " - " + status);
    }

    imgui.PushID("controller_selector");
    if (imgui.BeginCombo("##controller", controller_names[selected_controller_].c_str())) {
        for (int i = 0; i < XUSER_MAX_COUNT; ++i) {
            const bool is_selected = (i == selected_controller_);
            if (imgui.Selectable(controller_names[i].c_str(), is_selected)) {
                selected_controller_ = i;
            }
            if (is_selected) {
                imgui.SetItemDefaultFocus();
            }
        }
        imgui.EndCombo();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("XInput controller indices 0-3 (first to fourth controller).");
    }
    imgui.PopID();
}

void XInputWidget::DrawControllerState(display_commander::ui::IImGuiWrapper& imgui) {
    if (selected_controller_ < 0 || selected_controller_ >= XUSER_MAX_COUNT) {
        imgui.TextColored(::ui::colors::ICON_CRITICAL, "Invalid controller selected");
        imgui.Unindent();
        return;
    }

    // Get controller state (thread-safe read)
    utils::SRWLockShared lock(g_shared_state->state_lock);
    const XINPUT_STATE& state = g_shared_state->controller_states[selected_controller_];
    ControllerState controller_state = g_shared_state->controller_connected[selected_controller_];

    // Show XInput hook status so user can see if hooking is active (even when no controller data yet)
    const bool hooks_installed = display_commanderhooks::IsXInputHooksInstalled();
    if (hooks_installed) {
        imgui.TextColored(::ui::colors::STATUS_ACTIVE, "XInput hooks: active");
    } else {
        imgui.TextColored(::ui::colors::ICON_CRITICAL, "XInput hooks: not installed");
    }

    if (controller_state == ControllerState::Uninitialized) {
        imgui.TextColored(::ui::colors::TEXT_DIMMED, "Controller %d - Uninitialized", selected_controller_);
        const std::uint64_t getstate0_calls = display_commanderhooks::GetXInputGetStateUserIndexZeroCallCount();
        if (getstate0_calls == 0 && hooks_installed) {
            imgui.TextColored(::ui::colors::ICON_CRITICAL,
                              "No game calls to XInputGetState(0) yet. Game may use Windows.Gaming.Input or "
                              "DirectInput instead of XInput.");
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx(
                    "Hollow Knight and some other games use Windows.Gaming.Input for controllers, so XInput is never "
                    "polled. Hooks are active on the XInput DLL when/if the game loads it.");
            }
        }
        return;
    } else if (controller_state == ControllerState::Unconnected) {
        imgui.TextColored(::ui::colors::TEXT_DIMMED, "Controller %d - Disconnected", selected_controller_);
        return;
    }

    // Draw controller info
    imgui.TextColored(::ui::colors::STATUS_ACTIVE, "Controller %d - Connected", selected_controller_);
    imgui.Text("Packet Number: %lu", state.dwPacketNumber);

    const std::uint64_t getstate0_calls = display_commanderhooks::GetXInputGetStateUserIndexZeroCallCount();
    imgui.Text("Game GetState(0) calls: %llu", static_cast<unsigned long long>(getstate0_calls));
    if (getstate0_calls == 0) {
        imgui.TextColored(
            ::ui::colors::ICON_CRITICAL,
            "No game calls to XInputGetState(0) detected. Game may use Windows.Gaming.Input or DirectInput instead.");
    }

    // Debug: Show raw button state
    imgui.Text("Raw Button State: 0x%04X", state.Gamepad.wButtons);
    imgui.Text("Home Button Constant: 0x%04X", XINPUT_GAMEPAD_GUIDE);

    // Get last update time
    uint64_t last_update = g_shared_state->last_update_times[selected_controller_].load();
    if (last_update > 0) {
        // Convert to milliseconds for display
        uint64_t now = GetMonotonicTimeMs();
        uint64_t age_ms = now - last_update;
        imgui.Text("Last Update: %llu ms ago", age_ms);
    }

    imgui.Spacing();

    // Draw button states
    if (imgui.CollapsingHeader("Buttons", 0)) {
        imgui.Indent();
        DrawButtonStates(imgui, state.Gamepad);
        imgui.Unindent();
    }
    imgui.Spacing();

    // Draw stick states
    if (imgui.CollapsingHeader("Analog Sticks", 0)) {
        imgui.Indent();
        DrawStickStates(imgui, state.Gamepad);
        imgui.Unindent();
    }
    imgui.Spacing();

    // Draw trigger states
    if (imgui.CollapsingHeader("Triggers", 0)) {
        imgui.Indent();
        DrawTriggerStates(imgui, state.Gamepad);
        imgui.Unindent();
    }
}

void XInputWidget::DrawButtonStates(display_commander::ui::IImGuiWrapper& imgui, const XINPUT_GAMEPAD& gamepad) {
    // Create a grid of buttons
    const struct {
        WORD mask;
        const char* name;
    } buttons[] = {
        {XINPUT_GAMEPAD_A, "A"},
        {XINPUT_GAMEPAD_B, "B"},
        {XINPUT_GAMEPAD_X, "X"},
        {XINPUT_GAMEPAD_Y, "Y"},
        {XINPUT_GAMEPAD_LEFT_SHOULDER, "LB"},
        {XINPUT_GAMEPAD_RIGHT_SHOULDER, "RB"},
        {XINPUT_GAMEPAD_BACK, "View"},
        {XINPUT_GAMEPAD_START, "Menu"},
        {XINPUT_GAMEPAD_GUIDE, "Home"},
        {XINPUT_GAMEPAD_LEFT_THUMB, "LS"},
        {XINPUT_GAMEPAD_RIGHT_THUMB, "RS"},
        {XINPUT_GAMEPAD_DPAD_UP, "D-Up"},
        {XINPUT_GAMEPAD_DPAD_DOWN, "D-Down"},
        {XINPUT_GAMEPAD_DPAD_LEFT, "D-Left"},
        {XINPUT_GAMEPAD_DPAD_RIGHT, "D-Right"},
    };

    for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); i += 2) {
        if (i + 1 < sizeof(buttons) / sizeof(buttons[0])) {
            // Draw two buttons per row
            bool pressed1 = IsButtonPressed(gamepad.wButtons, buttons[i].mask);
            bool pressed2 = IsButtonPressed(gamepad.wButtons, buttons[i + 1].mask);

            // Special styling for Home button
            if (buttons[i].mask == XINPUT_GAMEPAD_GUIDE) {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed1 ? ::ui::colors::ICON_WARNING : ::ui::colors::ICON_DARK_ORANGE);
            } else {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed1 ? ::ui::colors::STATUS_ACTIVE : ::ui::colors::ICON_DARK_GRAY);
            }
            imgui.Button(buttons[i].name, ImVec2(60, 30));
            imgui.PopStyleColor();

            imgui.SameLine();

            // Special styling for Home button
            if (buttons[i + 1].mask == XINPUT_GAMEPAD_GUIDE) {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed2 ? ::ui::colors::ICON_WARNING : ::ui::colors::ICON_DARK_ORANGE);
            } else {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed2 ? ::ui::colors::STATUS_ACTIVE : ::ui::colors::ICON_DARK_GRAY);
            }
            imgui.Button(buttons[i + 1].name, ImVec2(60, 30));
            imgui.PopStyleColor();
        } else {
            // Single button on last row
            bool pressed = IsButtonPressed(gamepad.wButtons, buttons[i].mask);

            // Special styling for Home button
            if (buttons[i].mask == XINPUT_GAMEPAD_GUIDE) {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed ? ::ui::colors::ICON_WARNING : ::ui::colors::ICON_DARK_ORANGE);
            } else {
                imgui.PushStyleColor(ImGuiCol_Button,
                                     pressed ? ::ui::colors::STATUS_ACTIVE : ::ui::colors::ICON_DARK_GRAY);
            }
            imgui.Button(buttons[i].name, ImVec2(60, 30));
            imgui.PopStyleColor();
        }
    }
}

void XInputWidget::DrawStickStates(display_commander::ui::IImGuiWrapper& imgui, const XINPUT_GAMEPAD& gamepad) {
    float lmin_in_x = g_shared_state->left_stick_x_min_input.load();
    float lmax_in_x = g_shared_state->left_stick_x_max_input.load();
    float lmin_out_x = g_shared_state->left_stick_x_min_output.load();
    float lmax_out_x = g_shared_state->left_stick_x_max_output.load();
    float lmin_in_y = g_shared_state->left_stick_y_min_input.load();
    float lmax_in_y = g_shared_state->left_stick_y_max_input.load();
    float lmin_out_y = g_shared_state->left_stick_y_min_output.load();
    float lmax_out_y = g_shared_state->left_stick_y_max_output.load();
    if (g_shared_state->left_stick_same_axes.load()) {
        lmin_in_y = lmin_in_x;
        lmax_in_y = lmax_in_x;
        lmin_out_y = lmin_out_x;
        lmax_out_y = lmax_out_x;
    }
    float rmin_in_x = g_shared_state->right_stick_x_min_input.load();
    float rmax_in_x = g_shared_state->right_stick_x_max_input.load();
    float rmin_out_x = g_shared_state->right_stick_x_min_output.load();
    float rmax_out_x = g_shared_state->right_stick_x_max_output.load();
    float rmin_in_y = g_shared_state->right_stick_y_min_input.load();
    float rmax_in_y = g_shared_state->right_stick_y_max_input.load();
    float rmin_out_y = g_shared_state->right_stick_y_min_output.load();
    float rmax_out_y = g_shared_state->right_stick_y_max_output.load();
    if (g_shared_state->right_stick_same_axes.load()) {
        rmin_in_y = rmin_in_x;
        rmax_in_y = rmax_in_x;
        rmin_out_y = rmin_out_x;
        rmax_out_y = rmax_out_x;
    }

    // Left stick
    imgui.Text("Left Stick:");
    float lx = ShortToFloat(gamepad.sThumbLX);
    float ly = ShortToFloat(gamepad.sThumbLY);

    float left_center_x = g_shared_state->left_stick_center_x.load();
    float left_center_y = g_shared_state->left_stick_center_y.load();
    float lx_recentered = RecenterStickAxis(lx, left_center_x);
    float ly_recentered = RecenterStickAxis(ly, left_center_y);

    float lx_final = lx_recentered;
    float ly_final = ly_recentered;
    bool left_circular = g_shared_state->left_stick_circular.load();
    if (left_circular) {
        ProcessStickInputRadial(lx_final, ly_final, lmin_in_x, lmax_in_x, lmin_out_x, lmax_out_x);
    } else {
        ProcessStickInputSquare(lx_final, ly_final, lmin_in_x, lmax_in_x, lmin_out_x, lmax_out_x, lmin_in_y, lmax_in_y,
                                lmin_out_y, lmax_out_y);
    }

    imgui.Text("X: %.3f (Raw) -> %.3f (Recentered) -> %.3f (Final) [Raw: %d]", lx, lx_recentered, lx_final,
               gamepad.sThumbLX);
    imgui.Text("Y: %.3f (Raw) -> %.3f (Recentered) -> %.3f (Final) [Raw: %d]", ly, ly_recentered, ly_final,
               gamepad.sThumbLY);

    // Visual representation
    imgui.Text("Position:");
    ImVec2 canvas_pos = imgui.GetCursorScreenPos();
    ImVec2 canvas_size = ImVec2(100, 100);
    display_commander::ui::IImDrawList* draw_list = imgui.GetWindowDrawList();

    // Draw circle
    ImVec2 center = ImVec2(canvas_pos.x + canvas_size.x * 0.5f, canvas_pos.y + canvas_size.y * 0.5f);
    draw_list->AddCircle(center, canvas_size.x * 0.4f, ImColor(100, 100, 100, 255), 32, 2.0f);

    // Draw crosshairs
    draw_list->AddLine(ImVec2(canvas_pos.x, center.y), ImVec2(canvas_pos.x + canvas_size.x, center.y),
                       ImColor(100, 100, 100, 255), 1.0f);
    draw_list->AddLine(ImVec2(center.x, canvas_pos.y), ImVec2(center.x, canvas_pos.y + canvas_size.y),
                       ImColor(100, 100, 100, 255), 1.0f);

    // Draw stick position (using final processed values for visual representation)
    ImVec2 stick_pos = ImVec2(center.x + lx_final * canvas_size.x * 0.4f, center.y - ly_final * canvas_size.y * 0.4f);
    draw_list->AddCircleFilled(stick_pos, 5.0f, ImColor(0, 255, 0, 255));

    imgui.Dummy(canvas_size);

    // Right stick
    imgui.Text("Right Stick:");
    float rx = ShortToFloat(gamepad.sThumbRX);
    float ry = ShortToFloat(gamepad.sThumbRY);

    // Apply center calibration (recenter the stick)
    float right_center_x = g_shared_state->right_stick_center_x.load();
    float right_center_y = g_shared_state->right_stick_center_y.load();
    float rx_recentered = RecenterStickAxis(rx, right_center_x);
    float ry_recentered = RecenterStickAxis(ry, right_center_y);

    float rx_final = rx_recentered;
    float ry_final = ry_recentered;
    bool right_circular = g_shared_state->right_stick_circular.load();
    if (right_circular) {
        ProcessStickInputRadial(rx_final, ry_final, rmin_in_x, rmax_in_x, rmin_out_x, rmax_out_x);
    } else {
        ProcessStickInputSquare(rx_final, ry_final, rmin_in_x, rmax_in_x, rmin_out_x, rmax_out_x, rmin_in_y, rmax_in_y,
                                rmin_out_y, rmax_out_y);
    }

    imgui.Text("X: %.3f (Raw) -> %.3f (Recentered) -> %.3f (Final) [Raw: %d]", rx, rx_recentered, rx_final,
               gamepad.sThumbRX);
    imgui.Text("Y: %.3f (Raw) -> %.3f (Recentered) -> %.3f (Final) [Raw: %d]", ry, ry_recentered, ry_final,
               gamepad.sThumbRY);

    // Visual representation for right stick
    imgui.Text("Position:");
    canvas_pos = imgui.GetCursorScreenPos();
    draw_list = imgui.GetWindowDrawList();

    // Draw circle
    center = ImVec2(canvas_pos.x + canvas_size.x * 0.5f, canvas_pos.y + canvas_size.y * 0.5f);
    draw_list->AddCircle(center, canvas_size.x * 0.4f, ImColor(100, 100, 100, 255), 32, 2.0f);

    // Draw crosshairs
    draw_list->AddLine(ImVec2(canvas_pos.x, center.y), ImVec2(canvas_pos.x + canvas_size.x, center.y),
                       ImColor(100, 100, 100, 255), 1.0f);
    draw_list->AddLine(ImVec2(center.x, canvas_pos.y), ImVec2(center.x, canvas_pos.y + canvas_size.y),
                       ImColor(100, 100, 100, 255), 1.0f);

    // Draw stick position (using final processed values for visual representation)
    stick_pos = ImVec2(center.x + rx_final * canvas_size.x * 0.4f, center.y - ry_final * canvas_size.y * 0.4f);
    draw_list->AddCircleFilled(stick_pos, 5.0f, ImColor(0, 255, 0, 255));

    imgui.Dummy(canvas_size);

    // Draw extended visualization with input/output curves
    if (imgui.CollapsingHeader("Input/Output Curves", 0)) {
        imgui.Indent();
        DrawStickStatesExtended(imgui, lmin_in_x, lmax_in_x, lmin_out_x, lmax_out_x, rmin_in_x, rmax_in_x, rmin_out_x,
                                rmax_out_x);
        imgui.Unindent();
    }
}

void XInputWidget::DrawStickStatesExtended(display_commander::ui::IImGuiWrapper& imgui, float left_min_in,
                                           float left_max_in, float left_min_out, float left_max_out,
                                           float right_min_in, float right_max_in, float right_min_out,
                                           float right_max_out) {
    imgui.TextColored(::ui::colors::TEXT_DEFAULT, "Visual representation of how stick input is processed");
    imgui.Spacing();

    // Generate curve data for both sticks
    const int curve_points = 400;
    std::vector<float> left_curve_x(curve_points);
    std::vector<float> left_curve_y(curve_points);
    std::vector<float> right_curve_x(curve_points);
    std::vector<float> right_curve_y(curve_points);
    std::vector<float> input_values(curve_points);

    // Generate input values from 0.0 to 1.0 (positive side only for clarity)
    for (int i = 0; i < curve_points; ++i) {
        input_values[i] = static_cast<float>(i) / (curve_points - 1);

        // For radial deadzone visualization, simulate moving stick from center to edge
        // This shows the magnitude transformation (radial deadzone preserves direction)
        float x = input_values[i];
        float y = 0.0f;  // Move along X axis for simplicity

        // Left stick - apply processing based on mode (use shared/X params for curve)
        float lx_test = x;
        float ly_test = y;
        bool left_circular = g_shared_state->left_stick_circular.load();
        if (left_circular) {
            ProcessStickInputRadial(lx_test, ly_test, left_min_in, left_max_in, left_min_out, left_max_out);
        } else {
            ProcessStickInputSquare(lx_test, ly_test, left_min_in, left_max_in, left_min_out, left_max_out, left_min_in,
                                    left_max_in, left_min_out, left_max_out);
        }
        left_curve_y[i] = std::sqrt(lx_test * lx_test + ly_test * ly_test);  // Show output magnitude

        // Right stick
        float rx_test = x;
        float ry_test = y;
        bool right_circular = g_shared_state->right_stick_circular.load();
        if (right_circular) {
            ProcessStickInputRadial(rx_test, ry_test, right_min_in, right_max_in, right_min_out, right_max_out);
        } else {
            ProcessStickInputSquare(rx_test, ry_test, right_min_in, right_max_in, right_min_out, right_max_out,
                                    right_min_in, right_max_in, right_min_out, right_max_out);
        }
        right_curve_y[i] = std::sqrt(rx_test * rx_test + ry_test * ry_test);  // Show output magnitude

        left_curve_x[i] = static_cast<float>(i);
        right_curve_x[i] = static_cast<float>(i);
    }

    // Left stick curve
    imgui.TextColored(::ui::colors::STATUS_ACTIVE, "Left Stick Input/Output Curve");
    imgui.Text("Input %.0f%%-%.0f%% -> Output %.0f%%-%.0f%%", left_min_in * 100.0f, left_max_in * 100.0f,
               left_min_out * 100.0f, left_max_out * 100.0f);

    // Create plot for left stick (0.0 to 1.0 input range)
    imgui.PlotLines("##LeftStickCurve", left_curve_y.data(), curve_points, 0, "Left Stick Output", 0.0f, 1.0f,
                    ImVec2(-1, 150));

    // Add reference lines
    display_commander::ui::IImDrawList* draw_list = imgui.GetWindowDrawList();
    ImVec2 plot_pos = imgui.GetItemRectMin();
    ImVec2 plot_size = imgui.GetItemRectSize();

    // Draw min input reference line (vertical)
    float min_in_x = plot_pos.x + left_min_in * plot_size.x;
    draw_list->AddLine(ImVec2(min_in_x, plot_pos.y), ImVec2(min_in_x, plot_pos.y + plot_size.y),
                       ImColor(255, 255, 0, 128), 2.0f);

    // Draw max input reference line (vertical)
    float max_in_x = plot_pos.x + left_max_in * plot_size.x;
    draw_list->AddLine(ImVec2(max_in_x, plot_pos.y), ImVec2(max_in_x, plot_pos.y + plot_size.y),
                       ImColor(255, 0, 255, 128), 2.0f);

    // Draw min output reference line (horizontal)
    float min_out_y = plot_pos.y + plot_size.y - left_min_out * plot_size.y;
    draw_list->AddLine(ImVec2(plot_pos.x, min_out_y), ImVec2(plot_pos.x + plot_size.x, min_out_y),
                       ImColor(0, 255, 255, 128), 2.0f);

    imgui.Spacing();

    // Right stick curve
    imgui.TextColored(::ui::colors::STATUS_ACTIVE, "Right Stick Input/Output Curve");
    imgui.Text("Input %.0f%%-%.0f%% -> Output %.0f%%-%.0f%%", right_min_in * 100.0f, right_max_in * 100.0f,
               right_min_out * 100.0f, right_max_out * 100.0f);

    // Create plot for right stick (0.0 to 1.0 input range)
    imgui.PlotLines("##RightStickCurve", right_curve_y.data(), curve_points, 0, "Right Stick Output", 0.0f, 1.0f,
                    ImVec2(-1, 150));

    // Add reference lines for right stick
    plot_pos = imgui.GetItemRectMin();
    plot_size = imgui.GetItemRectSize();

    // Draw min input reference line (vertical)
    float right_min_in_x = plot_pos.x + right_min_in * plot_size.x;
    draw_list->AddLine(ImVec2(right_min_in_x, plot_pos.y), ImVec2(right_min_in_x, plot_pos.y + plot_size.y),
                       ImColor(255, 255, 0, 128), 2.0f);

    // Draw max input reference line (vertical)
    float right_max_in_x = plot_pos.x + right_max_in * plot_size.x;
    draw_list->AddLine(ImVec2(right_max_in_x, plot_pos.y), ImVec2(right_max_in_x, plot_pos.y + plot_size.y),
                       ImColor(255, 0, 255, 128), 2.0f);

    // Draw min output reference line (horizontal)
    float right_min_out_y = plot_pos.y + plot_size.y - right_min_out * plot_size.y;
    draw_list->AddLine(ImVec2(plot_pos.x, right_min_out_y), ImVec2(plot_pos.x + plot_size.x, right_min_out_y),
                       ImColor(0, 255, 255, 128), 2.0f);

    imgui.Spacing();

    // Legend
    imgui.TextColored(::ui::colors::TEXT_VALUE, "Legend:");
    imgui.SameLine();
    imgui.TextColored(::ui::colors::TEXT_VALUE, "Yellow = Min Input (Vertical)");
    imgui.SameLine();
    imgui.TextColored(::ui::colors::ICON_SPECIAL, "Magenta = Max Input (Vertical)");
    imgui.SameLine();
    imgui.TextColored(::ui::colors::ICON_ANALYSIS, "Cyan = Min Output (Horizontal)");
    imgui.Spacing();
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "Note: Radial deadzone preserves stick direction (circular deadzone)");
    imgui.Spacing();
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "X-axis: Input (0.0 to 1.0) - Positive side only");
    imgui.TextColored(::ui::colors::TEXT_DIMMED, "Y-axis: Output (-1.0 to 1.0)");
}

void XInputWidget::DrawTriggerStates(display_commander::ui::IImGuiWrapper& imgui, const XINPUT_GAMEPAD& gamepad) {
    // Left trigger
    imgui.Text("Left Trigger: %u/255 (%.1f%%)", gamepad.bLeftTrigger,
               (static_cast<float>(gamepad.bLeftTrigger) / 255.0f) * 100.0f);

    // Visual bar for left trigger
    float left_trigger_norm = static_cast<float>(gamepad.bLeftTrigger) / 255.0f;
    imgui.ProgressBar(left_trigger_norm, ImVec2(-1, 0), "");

    // Right trigger
    imgui.Text("Right Trigger: %u/255 (%.1f%%)", gamepad.bRightTrigger,
               (static_cast<float>(gamepad.bRightTrigger) / 255.0f) * 100.0f);

    // Visual bar for right trigger
    float right_trigger_norm = static_cast<float>(gamepad.bRightTrigger) / 255.0f;
    imgui.ProgressBar(right_trigger_norm, ImVec2(-1, 0), "");
}

std::string XInputWidget::GetButtonName(WORD button) const {
    switch (button) {
        case XINPUT_GAMEPAD_A:              return "A";
        case XINPUT_GAMEPAD_B:              return "B";
        case XINPUT_GAMEPAD_X:              return "X";
        case XINPUT_GAMEPAD_Y:              return "Y";
        case XINPUT_GAMEPAD_LEFT_SHOULDER:  return "LB";
        case XINPUT_GAMEPAD_RIGHT_SHOULDER: return "RB";
        case XINPUT_GAMEPAD_BACK:           return "View";
        case XINPUT_GAMEPAD_START:          return "Menu";
        case XINPUT_GAMEPAD_GUIDE:          return "Home";
        case XINPUT_GAMEPAD_LEFT_THUMB:     return "LS";
        case XINPUT_GAMEPAD_RIGHT_THUMB:    return "RS";
        case XINPUT_GAMEPAD_DPAD_UP:        return "D-Up";
        case XINPUT_GAMEPAD_DPAD_DOWN:      return "D-Down";
        case XINPUT_GAMEPAD_DPAD_LEFT:      return "D-Left";
        case XINPUT_GAMEPAD_DPAD_RIGHT:     return "D-Right";
        default:                            return "Unknown";
    }
}

std::string XInputWidget::GetControllerStatus(int controller_index) const {
    if (controller_index < 0 || controller_index >= XUSER_MAX_COUNT) {
        return "Invalid";
    }

    // Thread-safe read
    utils::SRWLockShared lock(g_shared_state->state_lock);
    ControllerState state = g_shared_state->controller_connected[controller_index];
    switch (state) {
        case ControllerState::Uninitialized: return "Uninitialized";
        case ControllerState::Connected:     return "Connected";
        case ControllerState::Unconnected:   return "Disconnected";
        default:                             return "Unknown";
    }
}

bool XInputWidget::IsButtonPressed(WORD buttons, WORD button) const { return (buttons & button) != 0; }

void XInputWidget::LoadSettings() {
    // Load swap A/B buttons setting
    bool swap_buttons;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "SwapABButtons", swap_buttons)) {
        g_shared_state->swap_a_b_buttons.store(swap_buttons);
    }

    // Load stick mapping (new 4 params per axis). Backward compat: migrate old 3 params to new 4.
    float left_min_in, left_max_in, left_min_out, left_max_out;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickXMinInput", left_min_in)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickXMaxInput",
                                                       left_max_in)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickXMinOutput",
                                                       left_min_out)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickXMaxOutput",
                                                       left_max_out)) {
        g_shared_state->left_stick_x_min_input.store(left_min_in);
        g_shared_state->left_stick_x_max_input.store(left_max_in);
        g_shared_state->left_stick_x_min_output.store(left_min_out);
        g_shared_state->left_stick_x_max_output.store(left_max_out);
        float ly_min_in, ly_max_in, ly_min_out, ly_max_out;
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickYMinInput",
                                                        ly_min_in)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickYMaxInput",
                                                           ly_max_in)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickYMinOutput",
                                                           ly_min_out)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickYMaxOutput",
                                                           ly_max_out)) {
            g_shared_state->left_stick_y_min_input.store(ly_min_in);
            g_shared_state->left_stick_y_max_input.store(ly_max_in);
            g_shared_state->left_stick_y_min_output.store(ly_min_out);
            g_shared_state->left_stick_y_max_output.store(ly_max_out);
        } else {
            g_shared_state->left_stick_y_min_input.store(left_min_in);
            g_shared_state->left_stick_y_max_input.store(left_max_in);
            g_shared_state->left_stick_y_min_output.store(left_min_out);
            g_shared_state->left_stick_y_max_output.store(left_max_out);
        }
    } else {
        // Backward compat: old keys (deadzone %, sensitivity 0-1, min_output 0-1) -> new (min_in, max_in=1, min_out,
        // max_out=1)
        float old_deadzone_pct, old_sensitivity, old_min_out;
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickMinInput",
                                                        old_deadzone_pct)) {
            g_shared_state->left_stick_x_min_input.store(old_deadzone_pct / 100.0f);
            g_shared_state->left_stick_y_min_input.store(old_deadzone_pct / 100.0f);
        }
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickSensitivity",
                                                        old_sensitivity)) {
            g_shared_state->left_stick_x_max_input.store(old_sensitivity);
            g_shared_state->left_stick_y_max_input.store(old_sensitivity);
        }
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickMaxOutput",
                                                        old_min_out)) {
            g_shared_state->left_stick_x_min_output.store(old_min_out);
            g_shared_state->left_stick_y_min_output.store(old_min_out);
        }
        g_shared_state->left_stick_x_max_output.store(1.0f);
        g_shared_state->left_stick_y_max_output.store(1.0f);
    }

    float right_min_in, right_max_in, right_min_out, right_max_out;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickXMinInput",
                                                    right_min_in)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickXMaxInput",
                                                       right_max_in)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickXMinOutput",
                                                       right_min_out)
        && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickXMaxOutput",
                                                       right_max_out)) {
        g_shared_state->right_stick_x_min_input.store(right_min_in);
        g_shared_state->right_stick_x_max_input.store(right_max_in);
        g_shared_state->right_stick_x_min_output.store(right_min_out);
        g_shared_state->right_stick_x_max_output.store(right_max_out);
        float ry_min_in, ry_max_in, ry_min_out, ry_max_out;
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickYMinInput",
                                                        ry_min_in)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickYMaxInput",
                                                           ry_max_in)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickYMinOutput",
                                                           ry_min_out)
            && display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickYMaxOutput",
                                                           ry_max_out)) {
            g_shared_state->right_stick_y_min_input.store(ry_min_in);
            g_shared_state->right_stick_y_max_input.store(ry_max_in);
            g_shared_state->right_stick_y_min_output.store(ry_min_out);
            g_shared_state->right_stick_y_max_output.store(ry_max_out);
        } else {
            g_shared_state->right_stick_y_min_input.store(right_min_in);
            g_shared_state->right_stick_y_max_input.store(right_max_in);
            g_shared_state->right_stick_y_min_output.store(right_min_out);
            g_shared_state->right_stick_y_max_output.store(right_max_out);
        }
    } else {
        float old_deadzone_pct, old_sensitivity, old_min_out;
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickMinInput",
                                                        old_deadzone_pct)) {
            g_shared_state->right_stick_x_min_input.store(old_deadzone_pct / 100.0f);
            g_shared_state->right_stick_y_min_input.store(old_deadzone_pct / 100.0f);
        }
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickSensitivity",
                                                        old_sensitivity)) {
            g_shared_state->right_stick_x_max_input.store(old_sensitivity);
            g_shared_state->right_stick_y_max_input.store(old_sensitivity);
        }
        if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickMaxOutput",
                                                        old_min_out)) {
            g_shared_state->right_stick_x_min_output.store(old_min_out);
            g_shared_state->right_stick_y_min_output.store(old_min_out);
        }
        g_shared_state->right_stick_x_max_output.store(1.0f);
        g_shared_state->right_stick_y_max_output.store(1.0f);
    }

    bool left_same_axes, right_same_axes;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickSameAxes",
                                                    left_same_axes)) {
        g_shared_state->left_stick_same_axes.store(left_same_axes);
    }
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickSameAxes",
                                                    right_same_axes)) {
        g_shared_state->right_stick_same_axes.store(right_same_axes);
    }

    // Load stick center calibration settings
    float left_center_x;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickCenterX",
                                                    left_center_x)) {
        g_shared_state->left_stick_center_x.store(left_center_x);
    }

    float left_center_y;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickCenterY",
                                                    left_center_y)) {
        g_shared_state->left_stick_center_y.store(left_center_y);
    }

    float right_center_x;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickCenterX",
                                                    right_center_x)) {
        g_shared_state->right_stick_center_x.store(right_center_x);
    }

    float right_center_y;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickCenterY",
                                                    right_center_y)) {
        g_shared_state->right_stick_center_y.store(right_center_y);
    }

    // Load vibration amplification setting
    float vibration_amp;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "VibrationAmplification",
                                                    vibration_amp)) {
        g_shared_state->vibration_amplification.store(vibration_amp);
    }

    // Load stick processing mode settings
    bool left_circular;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "LeftStickCircular",
                                                    left_circular)) {
        g_shared_state->left_stick_circular.store(left_circular);
    }

    bool right_circular;
    if (display_commander::config::get_config_value("DisplayCommander.XInputWidget", "RightStickCircular",
                                                    right_circular)) {
        g_shared_state->right_stick_circular.store(right_circular);
    }
}

void XInputWidget::SaveSettings() {
    // Save swap A/B buttons setting
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "SwapABButtons",
                                                g_shared_state->swap_a_b_buttons.load());

    // Save stick mapping (4 params per axis × 2 axes × 2 sticks)
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickXMinInput",
                                                g_shared_state->left_stick_x_min_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickXMaxInput",
                                                g_shared_state->left_stick_x_max_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickXMinOutput",
                                                g_shared_state->left_stick_x_min_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickXMaxOutput",
                                                g_shared_state->left_stick_x_max_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickYMinInput",
                                                g_shared_state->left_stick_y_min_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickYMaxInput",
                                                g_shared_state->left_stick_y_max_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickYMinOutput",
                                                g_shared_state->left_stick_y_min_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickYMaxOutput",
                                                g_shared_state->left_stick_y_max_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickXMinInput",
                                                g_shared_state->right_stick_x_min_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickXMaxInput",
                                                g_shared_state->right_stick_x_max_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickXMinOutput",
                                                g_shared_state->right_stick_x_min_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickXMaxOutput",
                                                g_shared_state->right_stick_x_max_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickYMinInput",
                                                g_shared_state->right_stick_y_min_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickYMaxInput",
                                                g_shared_state->right_stick_y_max_input.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickYMinOutput",
                                                g_shared_state->right_stick_y_min_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickYMaxOutput",
                                                g_shared_state->right_stick_y_max_output.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickSameAxes",
                                                g_shared_state->left_stick_same_axes.load());
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickSameAxes",
                                                g_shared_state->right_stick_same_axes.load());

    // Save stick center calibration settings
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickCenterX",
                                                g_shared_state->left_stick_center_x.load());

    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickCenterY",
                                                g_shared_state->left_stick_center_y.load());

    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickCenterX",
                                                g_shared_state->right_stick_center_x.load());

    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickCenterY",
                                                g_shared_state->right_stick_center_y.load());

    // Save vibration amplification setting
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "VibrationAmplification",
                                                g_shared_state->vibration_amplification.load());

    // Save stick processing mode settings
    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "LeftStickCircular",
                                                g_shared_state->left_stick_circular.load());

    display_commander::config::set_config_value("DisplayCommander.XInputWidget", "RightStickCircular",
                                                g_shared_state->right_stick_circular.load());
    display_commander::config::save_config("Controller setting");
}

std::shared_ptr<XInputSharedState> XInputWidget::GetSharedState() { return g_shared_state; }

void XInputWidget::DrawIfReady(display_commander::ui::IImGuiWrapper& imgui) {
    if (g_xinput_widget) {
        g_xinput_widget->OnDraw(imgui);
    }
}

// Global functions for integration
void InitializeXInputWidget() {
    if (!g_xinput_widget) {
        g_xinput_widget = std::make_unique<XInputWidget>();
        g_xinput_widget->Initialize();

        // Initialize UI state - assume closed initially
        auto shared_state = XInputWidget::GetSharedState();
        if (shared_state) {
            shared_state->ui_overlay_open.store(false);
        }
    }
}

// Global functions for hooks to use
void UpdateXInputState(DWORD user_index, const XINPUT_STATE* state) {
    auto shared_state = XInputWidget::GetSharedState();
    if (!shared_state || user_index >= XUSER_MAX_COUNT || !state) {
        return;
    }

    // Thread-safe update
    utils::SRWLockExclusive lock(shared_state->state_lock);

    // Update controller state
    shared_state->controller_states[user_index] = *state;
    shared_state->controller_connected[user_index] = ControllerState::Connected;
    shared_state->last_packet_numbers[user_index] = state->dwPacketNumber;
    shared_state->last_update_times[user_index] = GetMonotonicTimeMs();

    // Increment event counters
    shared_state->total_events.fetch_add(1);
}

void IncrementEventCounter(const std::string& event_type) {
    auto shared_state = XInputWidget::GetSharedState();
    if (!shared_state) return;

    if (event_type == "button") {
        shared_state->button_events.fetch_add(1);
    } else if (event_type == "stick") {
        shared_state->stick_events.fetch_add(1);
    } else if (event_type == "trigger") {
        shared_state->trigger_events.fetch_add(1);
    }
}

// Vibration test functions
void XInputWidget::TestMotors(WORD left, WORD right) {
    if (vibration_test_controller_ != selected_controller_) StopVibration();

    display_commanderhooks::EnsureXInputSetStateForTest();
    XINPUT_VIBRATION vibration = {left, right};
    const DWORD result = display_commanderhooks::XInputSetState_Detour(selected_controller_, &vibration);
    if (result != ERROR_SUCCESS) {
        LogWarn("Vibration test: controller %d does not vibrate, error %lu", selected_controller_, result);
        return;
    }
    vibration_test_controller_ = selected_controller_;
    vibration_test_start_ns_ = utils::get_now_ns();
    LogInfo("Vibration test: controller %d, motors %u and %u", selected_controller_, left, right);
}

void XInputWidget::StopVibration() {
    if (vibration_test_start_ns_.exchange(0) == 0) return;

    XINPUT_VIBRATION vibration = {};
    const DWORD result = display_commanderhooks::XInputSetState_Detour(vibration_test_controller_, &vibration);
    LogInfo("Vibration test: controller %d stopped, result %lu", vibration_test_controller_, result);
}

void XInputWidget::OnPresent() {
    if (!g_xinput_widget) return;
    const uint64_t start_ns = g_xinput_widget->vibration_test_start_ns_.load();
    if (start_ns != 0 && utils::get_now_ns() - start_ns >= VIBRATION_TEST_DURATION_NS) {
        g_xinput_widget->StopVibration();
    }
}

void XInputWidget::TakeRequestedScreenshot(reshade::api::effect_runtime* runtime) {
    if (runtime == GetSelectedReShadeRuntime() && g_shared_state->trigger_screenshot.exchange(false)) {
        runtime->save_screenshot();
    }
}

}  // namespace display_commander::widgets::xinput_widget
