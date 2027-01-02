// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "input_remapping.hpp"

// Source Code <Display Commander>
#include "../../adhd_multi_monitor/adhd_simple_api.hpp"
#include "../../config/display_commander_config.hpp"
#include "../../globals.hpp"
#include "../../hooks/windows_hooks/api_hooks.hpp"
#include "../../modules/module_registry.hpp"
#include "../../settings/experimental_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../utils/key_scan_code.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"
#include "xinput_widget.hpp"

// Libraries <ReShade> / <imgui>
#include <reshade.hpp>

// Libraries <standard C++>
#include <algorithm>

namespace display_commander::input_remapping {

// Monotonic time in ms (QPC via utils::get_time_ns; uses QPC original when time-slowdown is active).
static ULONGLONG GetMonotonicTimeMs() {
    const LONGLONG ns = utils::get_time_ns();
    return (ns > 0) ? static_cast<ULONGLONG>(ns / utils::NS_TO_MS) : 0;
}

InputRemapper& InputRemapper::get_instance() {
    static InputRemapper instance;
    return instance;
}

InputRemapper::InputRemapper() {
    // SRWLOCK is statically initialized, no explicit initialization needed

    // Initialize button state tracking
    for (int i = 0; i < XUSER_MAX_COUNT; ++i) {
        _current_button_states[i].store(0);
        _guide_solo_candidate[i].store(false);
        _guide_other_button_pressed[i].store(false);
    }
}

InputRemapper::~InputRemapper() {
    cleanup();
    // SRWLOCK doesn't need explicit cleanup
}

bool InputRemapper::initialize() {
    if (_initialized.load()) return true;

    LogInfo("InputRemapper::initialize() - Starting input remapping initialization");

    // Load settings
    load_settings();

    // Add default chords if enabled
    if (settings::g_mainTabSettings.enable_default_chords.GetValue()) {
        add_default_chords();
    }

    _initialized.store(true);
    LogInfo("InputRemapper::initialize() - Input remapping initialization complete");

    return true;
}

void InputRemapper::cleanup() {
    if (!_initialized.load()) return;

    // Not clear_all_remaps(): it would save the empty list over the user's.
    {
        utils::SRWLockExclusive lock(_srwlock);
        save_settings();
        _remappings.clear();
    }

    _initialized.store(false);
    LogInfo("InputRemapper::cleanup() - Input remapping cleanup complete");
}

void InputRemapper::process_gamepad_input(DWORD user_index, XINPUT_STATE* state) {
    if (state == nullptr || user_index >= XUSER_MAX_COUNT) return;

    const WORD pressed = state->Gamepad.wButtons;
    const WORD changed = _current_button_states[user_index].exchange(pressed) ^ pressed;
    for (int i = 0; i < 16; ++i) {
        const WORD button_mask = 1 << i;
        if ((changed & button_mask) == 0) continue;
        if ((pressed & button_mask) != 0) {
            handle_button_press(button_mask, user_index, pressed);
        } else {
            handle_button_release(button_mask, user_index);
        }
    }
    release_tapped_keys();

    // Home held: the game gets only the Home button, plus the buttons of chords added below.
    bool blocked = _block_input_on_home_button.load() && (pressed & XINPUT_GAMEPAD_GUIDE) != 0;
    if (blocked) {
        // Home that stands for another button is not a shortcut key.
        const auto home = get_button_remap(XINPUT_GAMEPAD_GUIDE);
        blocked = home == nullptr || !is_active(*home) || home->remap_type != RemapType::Gamepad;
    }
    if (blocked) {
        state->Gamepad = {};
        state->Gamepad.wButtons = XINPUT_GAMEPAD_GUIDE;
    }
    apply_gamepad_remapping(pressed, blocked, state);
}

void InputRemapper::release_disconnected_gamepad(DWORD user_index) {
    if (user_index >= XUSER_MAX_COUNT) return;
    // Holding Home is how many controllers are switched off: that is not a Home press for the UI toggle.
    _guide_solo_candidate[user_index].store(false);
    XINPUT_STATE idle{};
    process_gamepad_input(user_index, &idle);
}

void InputRemapper::add_default_chord_type(DefaultChordType chord_type) {
    utils::SRWLockExclusive lock(_srwlock);

    WORD button = 0;
    std::string action_name;
    const char* log_name = "";
    bool hold_mode = false;
    bool chord_mode = true;

    // Map chord type to button and action
    switch (chord_type) {
        case DefaultChordType::VolumeUp:
            button = XINPUT_GAMEPAD_DPAD_UP;
            action_name = "increase volume";
            log_name = "Home + D-Pad Up = Increase Volume";
            break;
        case DefaultChordType::VolumeDown:
            button = XINPUT_GAMEPAD_DPAD_DOWN;
            action_name = "decrease volume";
            log_name = "Home + D-Pad Down = Decrease Volume";
            break;
        case DefaultChordType::MuteUnmute:
            button = XINPUT_GAMEPAD_RIGHT_SHOULDER;
            action_name = "mute/unmute audio";
            log_name = "Home + Right Shoulder = Mute/Unmute Audio";
            break;
        case DefaultChordType::PerformanceOverlay:
            button = XINPUT_GAMEPAD_START;
            action_name = "osd toggle";
            log_name = "Home + Menu = Toggle OSD";
            break;
        case DefaultChordType::Screenshot:
            button = XINPUT_GAMEPAD_BACK;
            action_name = "screenshot";
            log_name = "Home + View = Take Screenshot";
            break;
        case DefaultChordType::IncreaseGameSpeed:
            button = XINPUT_GAMEPAD_DPAD_RIGHT;
            action_name = "increase game speed";
            log_name = "Home + D-Pad Right = Increase Game Speed (10%)";
            break;
        case DefaultChordType::DecreaseGameSpeed:
            button = XINPUT_GAMEPAD_DPAD_LEFT;
            action_name = "decrease game speed";
            log_name = "Home + D-Pad Left = Decrease Game Speed (10%)";
            break;
        case DefaultChordType::DisplayCommanderUI:
            // Guide-alone toggle for Display Commander UI
            button = XINPUT_GAMEPAD_GUIDE;
            action_name = "display commander ui toggle";
            log_name = "Home = Toggle Display Commander UI";
            // For this action we want release-based handling with optional solo requirement
            hold_mode = true;    // ensure release handler runs
            chord_mode = false;  // no Guide chord for Guide itself
            break;
        case DefaultChordType::SystemVolumeUp:
            button = XINPUT_GAMEPAD_RIGHT_THUMB;
            action_name = "increase system volume";
            log_name = "Home + Right Thumbstick = Increase System Volume";
            break;
        case DefaultChordType::SystemVolumeDown:
            button = XINPUT_GAMEPAD_LEFT_THUMB;
            action_name = "decrease system volume";
            log_name = "Home + Left Thumbstick = Decrease System Volume";
            break;
        default: return;
    }

    // Neither over the user's own, nor again after the user deleted it.
    if (find_remap(button) != _remappings.end() || (_removed_buttons & button) != 0) return;
    ButtonRemap remap(button, action_name, true, hold_mode, chord_mode);
    remap.is_default_chord = true;
    store_remap(remap);
    save_settings();
    LogInfo("InputRemapper::add_default_chord_type() - Added default chord: %s", log_name);
}

void InputRemapper::add_default_chords() {
    // Add all default chord types
    add_default_chord_type(DefaultChordType::VolumeUp);
    add_default_chord_type(DefaultChordType::VolumeDown);
    add_default_chord_type(DefaultChordType::MuteUnmute);
    add_default_chord_type(DefaultChordType::PerformanceOverlay);
    add_default_chord_type(DefaultChordType::Screenshot);
    add_default_chord_type(DefaultChordType::DisplayCommanderUI);
    add_default_chord_type(DefaultChordType::SystemVolumeUp);
    add_default_chord_type(DefaultChordType::SystemVolumeDown);

    // Add experimental game speed chords only if experimental features are enabled
    if (enabled_experimental_features) {
        add_default_chord_type(DefaultChordType::IncreaseGameSpeed);
        add_default_chord_type(DefaultChordType::DecreaseGameSpeed);
    }
}

void InputRemapper::remove_default_chords() {
    const auto take_defaults = [this] {
        utils::SRWLockExclusive lock(_srwlock);
        std::vector<std::shared_ptr<ButtonRemap>> taken;
        std::ranges::copy_if(_remappings, std::back_inserter(taken), &ButtonRemap::is_default_chord);
        std::erase_if(_remappings, [](const auto& remap) { return remap->is_default_chord; });
        _removed_buttons = 0;  // switched on again, all of them come back
        return taken;
    };
    // Those that the user has changed stay: compared with new ones.
    const auto old = take_defaults();
    add_default_chords();
    const auto factory = take_defaults();
    utils::SRWLockExclusive lock(_srwlock);
    for (const auto& remap : old) {
        const bool unchanged = std::ranges::any_of(factory, [&remap](const auto& other) {
            return other->gamepad_button == remap->gamepad_button && other->remap_type == remap->remap_type
                   && other->action_name == remap->action_name && other->enabled == remap->enabled
                   && other->hold_mode == remap->hold_mode && other->chord_mode == remap->chord_mode;
        });
        if (!unchanged) store_remap(*remap);
    }
    save_settings();
}

std::vector<std::shared_ptr<ButtonRemap>>::const_iterator InputRemapper::find_remap(WORD gamepad_button) const {
    return std::find_if(_remappings.begin(), _remappings.end(),
                        [gamepad_button](const auto& remap) { return remap->gamepad_button == gamepad_button; });
}

void InputRemapper::store_remap(const ButtonRemap& remap) {
    // A new object: another thread may be using the old one.
    auto stored = std::make_shared<ButtonRemap>(remap);
    const auto it = find_remap(remap.gamepad_button);
    if (it != _remappings.end()) {
        _remappings[it - _remappings.begin()] = std::move(stored);
    } else {
        _remappings.push_back(std::move(stored));
    }
}

bool InputRemapper::is_active(const ButtonRemap& remap) const {
    return remap.enabled
           && (_remapping_enabled.load()
               || (remap.is_default_chord && settings::g_mainTabSettings.enable_default_chords.GetValue()));
}

void InputRemapper::add_button_remap(const ButtonRemap& remap, bool save) {
    utils::SRWLockExclusive lock(_srwlock);
    store_remap(remap);

    // Auto-save settings when remappings change
    if (save) save_settings();

    LogInfo("InputRemapper::add_button_remap() - Added remap for button 0x%04X to key %s", remap.gamepad_button,
            remap.keyboard_name.c_str());
}

void InputRemapper::replace_button_remap(WORD old_button, ButtonRemap remap) {
    utils::SRWLockExclusive lock(_srwlock);
    const auto old = find_remap(old_button);
    if (old != _remappings.end()) {
        remap.is_default_chord = (*old)->is_default_chord;
        if (old_button != remap.gamepad_button) {
            _remappings.erase(old);
            _removed_buttons |= old_button;
        }
    }
    store_remap(remap);
    save_settings();
}

void InputRemapper::remove_button_remap(WORD gamepad_button) {
    utils::SRWLockExclusive lock(_srwlock);
    const auto it = find_remap(gamepad_button);
    if (it != _remappings.end()) _remappings.erase(it);
    _removed_buttons |= gamepad_button;

    // Auto-save settings when remappings change
    save_settings();

    LogInfo("InputRemapper::remove_button_remap() - Removed remap for button 0x%04X", gamepad_button);
}

void InputRemapper::clear_all_remaps() {
    utils::SRWLockExclusive lock(_srwlock);
    _remappings.clear();
    _removed_buttons = 0xFFFF;

    // Auto-save settings when remappings change
    save_settings();

    LogInfo("InputRemapper::clear_all_remaps() - Cleared all remappings");
}

void InputRemapper::set_remapping_enabled(bool enabled) {
    _remapping_enabled.store(enabled);

    // Save the setting to config immediately
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "Enabled", enabled);
    display_commander::config::save_config("Input remapping");
}

void InputRemapper::set_block_input_on_home_button(bool enabled) {
    _block_input_on_home_button.store(enabled);

    // Save the setting to config immediately
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "BlockInputOnHomeButton", enabled);
    display_commander::config::save_config("Input remapping");

    LogInfo("InputRemapper::set_block_input_on_home_button() - Block input on home button %s",
            enabled ? "enabled" : "disabled");
}

void InputRemapper::set_default_input_method(KeyboardInputMethod method) {
    utils::SRWLockExclusive lock(_srwlock);
    _default_input_method = method;
    save_settings();
    LogInfo("InputRemapper::set_default_input_method() - Set to %s", get_keyboard_input_method_name(method).c_str());
}

std::vector<std::shared_ptr<ButtonRemap>> InputRemapper::get_remappings() const {
    utils::SRWLockShared lock(_srwlock);
    return _remappings;
}

std::shared_ptr<ButtonRemap> InputRemapper::get_button_remap(WORD gamepad_button) const {
    utils::SRWLockShared lock(_srwlock);
    const auto it = find_remap(gamepad_button);
    return it != _remappings.end() ? *it : nullptr;
}

void InputRemapper::load_settings() {
    // Load remapping enabled state
    bool remapping_enabled = _remapping_enabled.load();  // Get current default value
    display_commander::config::get_config_value("DisplayCommander.InputRemapping", "Enabled", remapping_enabled);
    _remapping_enabled.store(remapping_enabled);

    // Load block input on home button setting
    bool block_input_on_home_button = _block_input_on_home_button.load();  // Get current default value
    display_commander::config::get_config_value("DisplayCommander.InputRemapping", "BlockInputOnHomeButton",
                                                block_input_on_home_button);
    _block_input_on_home_button.store(block_input_on_home_button);

    // Load default input method
    int default_method = static_cast<int>(_default_input_method);  // Get current default value
    display_commander::config::get_config_value("DisplayCommander.InputRemapping", "DefaultMethod", default_method);
    _default_input_method = static_cast<KeyboardInputMethod>(std::clamp(default_method, 0, 3));

    display_commander::config::get_config_value("DisplayCommander.InputRemapping", "RemovedButtons", _removed_buttons);

    // Load remappings count
    int remapping_count;
    if (display_commander::config::get_config_value("DisplayCommander.InputRemapping", "Count", remapping_count)) {
        // Load each remapping
        for (int i = 0; i < remapping_count; ++i) {
            std::string key_prefix = "Remapping" + std::to_string(i) + ".";

            int gamepad_button, remap_type_int = 0;
            bool enabled, hold_mode, chord_mode = false;

            // Load common fields
            if (!display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                             (key_prefix + "GamepadButton").c_str(), gamepad_button)
                || !display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "RemapType").c_str(), remap_type_int)
                || !display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "Enabled").c_str(), enabled)
                || !display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "HoldMode").c_str(), hold_mode)) {
                continue;
            }

            // Load chord_mode (optional, defaults to false for backward compatibility)
            display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "ChordMode").c_str(), chord_mode);

            // Load is_default_chord (optional, defaults to false for backward compatibility)
            bool is_default_chord = false;
            display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "IsDefaultChord").c_str(), is_default_chord);

            RemapType remap_type = static_cast<RemapType>(remap_type_int);
            ButtonRemap remap;
            remap.gamepad_button = static_cast<WORD>(gamepad_button);
            remap.remap_type = remap_type;
            remap.enabled = enabled;
            remap.hold_mode = hold_mode;
            remap.chord_mode = chord_mode;
            remap.is_default_chord = is_default_chord;

            // Load type-specific fields
            if (remap_type == RemapType::Keyboard) {
                int keyboard_vk, input_method;
                char keyboard_name[256] = {0};
                size_t keyboard_name_size = sizeof(keyboard_name);

                if (display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "KeyboardVk").c_str(), keyboard_vk)
                    && display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                   (key_prefix + "InputMethod").c_str(), input_method)
                    && display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                   (key_prefix + "KeyboardName").c_str(), keyboard_name,
                                                                   &keyboard_name_size)) {
                    remap.keyboard_vk = keyboard_vk;
                    remap.keyboard_name = keyboard_name;
                    remap.input_method = static_cast<KeyboardInputMethod>(input_method);
                    add_button_remap(remap, false);
                }
            } else if (remap_type == RemapType::Gamepad) {
                int gamepad_target_button;
                if (display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "GamepadTargetButton").c_str(),
                                                                gamepad_target_button)) {
                    remap.gamepad_target_button = static_cast<WORD>(gamepad_target_button);
                    add_button_remap(remap, false);
                }
            } else if (remap_type == RemapType::Action) {
                char action_name[256] = {0};
                size_t action_name_size = sizeof(action_name);
                if (display_commander::config::get_config_value("DisplayCommander.InputRemapping",
                                                                (key_prefix + "ActionName").c_str(), action_name,
                                                                &action_name_size)) {
                    remap.action_name = action_name;
                    add_button_remap(remap, false);
                }
            }
        }
    }

    LogInfo("InputRemapper::load_settings() - Loaded %zu remappings", _remappings.size());
}

void InputRemapper::save_settings() {
    // Save remapping enabled state
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "Enabled",
                                                _remapping_enabled.load());

    // Save block input on home button setting
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "BlockInputOnHomeButton",
                                                _block_input_on_home_button.load());

    // Save default input method
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "DefaultMethod",
                                                static_cast<int>(_default_input_method));

    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "RemovedButtons", _removed_buttons);

    // Save remappings count
    display_commander::config::set_config_value("DisplayCommander.InputRemapping", "Count",
                                                static_cast<int>(_remappings.size()));

    // Save each remapping
    for (size_t i = 0; i < _remappings.size(); ++i) {
        const auto& remap = *_remappings[i];
        std::string key_prefix = "Remapping" + std::to_string(i) + ".";

        // Save common fields
        display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                    (key_prefix + "GamepadButton").c_str(),
                                                    static_cast<int>(remap.gamepad_button));
        display_commander::config::set_config_value(
            "DisplayCommander.InputRemapping", (key_prefix + "RemapType").c_str(), static_cast<int>(remap.remap_type));
        display_commander::config::set_config_value("DisplayCommander.InputRemapping", (key_prefix + "Enabled").c_str(),
                                                    remap.enabled);
        display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                    (key_prefix + "HoldMode").c_str(), remap.hold_mode);
        display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                    (key_prefix + "ChordMode").c_str(), remap.chord_mode);
        display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                    (key_prefix + "IsDefaultChord").c_str(), remap.is_default_chord);

        // Save type-specific fields
        if (remap.remap_type == RemapType::Keyboard) {
            display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "KeyboardVk").c_str(), remap.keyboard_vk);
            display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "InputMethod").c_str(),
                                                        static_cast<int>(remap.input_method));
            display_commander::config::set_config_value(
                "DisplayCommander.InputRemapping", (key_prefix + "KeyboardName").c_str(), remap.keyboard_name.c_str());
        } else if (remap.remap_type == RemapType::Gamepad) {
            display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "GamepadTargetButton").c_str(),
                                                        static_cast<int>(remap.gamepad_target_button));
        } else if (remap.remap_type == RemapType::Action) {
            display_commander::config::set_config_value("DisplayCommander.InputRemapping",
                                                        (key_prefix + "ActionName").c_str(), remap.action_name.c_str());
        }
    }

    display_commander::config::save_config("Input remapping");
    LogInfo("InputRemapper::save_settings() - Saved %zu remappings", _remappings.size());
}

bool InputRemapper::send_keyboard_input_sendinput(int vk_code, bool key_down) {
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk_code;
    input.ki.wScan = static_cast<WORD>(utils::KeyScanCode(vk_code) & 0xFF);
    input.ki.dwFlags = utils::KeyEventFlags(vk_code, key_down);
    input.ki.time = 0;
    input.ki.dwExtraInfo = GetMessageExtraInfo();

    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputRemapper::send_keyboard_input_keybdevent(int vk_code, bool key_down) {
    keybd_event(vk_code, static_cast<BYTE>(utils::KeyScanCode(vk_code)), utils::KeyEventFlags(vk_code, key_down), 0);
    return true;
}

bool InputRemapper::send_keyboard_input_sendmessage(int vk_code, bool key_down) {
    HWND hwnd = get_game_window();
    if (hwnd == nullptr) {
        return false;
    }

    UINT message = key_down ? WM_KEYDOWN : WM_KEYUP;
    WPARAM wParam = vk_code;
    LPARAM lParam = utils::KeyMessageBits(vk_code, key_down);

    SendMessage(hwnd, message, wParam, lParam);  // the result is 0 when the window handled the key
    return true;
}

bool InputRemapper::send_keyboard_input_postmessage(int vk_code, bool key_down) {
    HWND hwnd = get_game_window();
    if (hwnd == nullptr) {
        return false;
    }

    UINT message = key_down ? WM_KEYDOWN : WM_KEYUP;
    WPARAM wParam = vk_code;
    LPARAM lParam = utils::KeyMessageBits(vk_code, key_down);

    BOOL result = PostMessage(hwnd, message, wParam, lParam);
    return result != FALSE;
}

bool InputRemapper::send_keyboard_input(const ButtonRemap& remap, bool key_down) {
    // Controllers also reach games in the background: do not type into the program the user is working in.
    // Key up always goes out, so a key held while switching away does not stay down.
    if (key_down
        && (remap.input_method == KeyboardInputMethod::SendInput
            || remap.input_method == KeyboardInputMethod::KeybdEvent)
        && IsAppInBackground()) {
        return false;
    }
    switch (remap.input_method) {
        case KeyboardInputMethod::SendInput:   return send_keyboard_input_sendinput(remap.keyboard_vk, key_down);
        case KeyboardInputMethod::KeybdEvent:  return send_keyboard_input_keybdevent(remap.keyboard_vk, key_down);
        case KeyboardInputMethod::SendMessage: return send_keyboard_input_sendmessage(remap.keyboard_vk, key_down);
        case KeyboardInputMethod::PostMessage: return send_keyboard_input_postmessage(remap.keyboard_vk, key_down);
        default:                               return false;
    }
}

void InputRemapper::release_tapped_keys() {
    // Hold Mode off: the key is a short tap, long enough for games that read the key state once per frame.
    constexpr ULONGLONG kTapMs = 50;
    for (int i = 0; i < 16; ++i) {
        const auto remap = get_button_remap(static_cast<WORD>(1 << i));
        if (remap == nullptr || remap->hold_mode || remap->remap_type != RemapType::Keyboard
            || !remap->is_pressed.load() || GetMonotonicTimeMs() - remap->last_press_time.load() < kTapMs) {
            continue;
        }
        if (remap->is_pressed.exchange(false) && send_keyboard_input(*remap, false)) {
            LogInfo("InputRemapper::release_tapped_keys() - Released keyboard %s", remap->keyboard_name.c_str());
        }
    }
}

std::string InputRemapper::get_button_name(WORD button) const {
    switch (button) {
        case XINPUT_GAMEPAD_DPAD_UP:        return "D-Pad Up";
        case XINPUT_GAMEPAD_DPAD_DOWN:      return "D-Pad Down";
        case XINPUT_GAMEPAD_DPAD_LEFT:      return "D-Pad Left";
        case XINPUT_GAMEPAD_DPAD_RIGHT:     return "D-Pad Right";
        case XINPUT_GAMEPAD_START:          return "Menu";
        case XINPUT_GAMEPAD_BACK:           return "View";
        case XINPUT_GAMEPAD_LEFT_THUMB:     return "Left Stick";
        case XINPUT_GAMEPAD_RIGHT_THUMB:    return "Right Stick";
        case XINPUT_GAMEPAD_LEFT_SHOULDER:  return "Left Bumper";
        case XINPUT_GAMEPAD_RIGHT_SHOULDER: return "Right Bumper";
        case XINPUT_GAMEPAD_A:              return "A";
        case XINPUT_GAMEPAD_B:              return "B";
        case XINPUT_GAMEPAD_X:              return "X";
        case XINPUT_GAMEPAD_Y:              return "Y";
        case XINPUT_GAMEPAD_GUIDE:          return "Home";
        default:                            return "Unknown";
    }
}

HWND InputRemapper::get_game_window() const {
    const HWND game = g_last_swapchain_hwnd.load();
    return game != nullptr && IsWindow(game) ? game : display_commanderhooks::GetForegroundWindow_Direct();
}

void InputRemapper::handle_button_press(WORD gamepad_button, DWORD user_index, WORD current_button_state) {
    // If Home-based Display Commander UI solo toggle is pending, any other button press (mapped or not) cancels "solo"
    if (gamepad_button != XINPUT_GAMEPAD_GUIDE && user_index < XUSER_MAX_COUNT) {
        if (_guide_solo_candidate[user_index].load()) {
            _guide_other_button_pressed[user_index].store(true);
        }
    }

    const auto remap = get_button_remap(gamepad_button);
    if (remap == nullptr || !is_active(*remap)) return;

    // Special handling for Home button mapped to Display Commander UI toggle:
    // - We want to trigger the action on Home RELEASE, optionally only if no other buttons were pressed.
    // - So we do NOT execute the action here on press; we just start tracking a potential solo press.
    if (remap->remap_type == RemapType::Action && remap->action_name == "display commander ui toggle"
        && gamepad_button == XINPUT_GAMEPAD_GUIDE && user_index < XUSER_MAX_COUNT) {
        _guide_solo_candidate[user_index].store(true);

        // If any other button is currently held down, this cannot be a "solo" press
        const WORD guide_mask = XINPUT_GAMEPAD_GUIDE;
        WORD other_down = current_button_state & static_cast<WORD>(~guide_mask);
        _guide_other_button_pressed[user_index].store(other_down != 0);
        return;
    }

    // Check chord mode: if enabled, home button must also be pressed
    if (remap->chord_mode) {
        if ((current_button_state & XINPUT_GAMEPAD_GUIDE) == 0) {
            // Home button not pressed, ignore this remapping
            return;
        }
    }

    remap->is_pressed.store(true);
    remap->last_press_time.store(GetMonotonicTimeMs());

    bool success = false;

    // Handle different remap types
    switch (remap->remap_type) {
        case RemapType::Keyboard: {
            success = send_keyboard_input(*remap, true);
            if (!success) remap->is_pressed.store(false);

            if (success) {
                LogInfo("InputRemapper::handle_button_press() - Mapped %s to keyboard %s (Controller %lu)",
                        get_button_name(gamepad_button).c_str(), remap->keyboard_name.c_str(), user_index);
            } else {
                LogInfo("InputRemapper::handle_button_press() - Keyboard %s not sent (game in background?)",
                        remap->keyboard_name.c_str());
            }
            break;
        }
        case RemapType::Gamepad:
            // Gamepad remapping is handled in apply_gamepad_remapping
            // Just mark as success for logging
            success = true;
            LogInfo("InputRemapper::handle_button_press() - Mapped %s to gamepad %s (Controller %lu)",
                    get_button_name(gamepad_button).c_str(), get_button_name(remap->gamepad_target_button).c_str(),
                    user_index);
            break;
        case RemapType::Action:
            // Execute action
            execute_action(remap->action_name);
            success = true;
            LogInfo("InputRemapper::handle_button_press() - Mapped %s to action %s (Controller %lu)",
                    get_button_name(gamepad_button).c_str(), remap->action_name.c_str(), user_index);
            break;
        case RemapType::Count:
            // Should never happen
            break;
    }

    if (success) {
        // Increment trigger counter
        remap->trigger_count.fetch_add(1);
    }
}

void InputRemapper::handle_button_release(WORD gamepad_button, DWORD user_index) {
    // Also when it was switched off meanwhile: what went down must come up.
    const auto remap = get_button_remap(gamepad_button);
    if (remap == nullptr) return;

    // Home mapped to the Display Commander UI toggle: the action runs on Home RELEASE, optionally only if no other button
    // was pressed while Home was held.
    if (remap->remap_type == RemapType::Action && remap->action_name == "display commander ui toggle"
        && gamepad_button == XINPUT_GAMEPAD_GUIDE && user_index < XUSER_MAX_COUNT) {
        const bool candidate_active = _guide_solo_candidate[user_index].exchange(false);
        const bool other_pressed = _guide_other_button_pressed[user_index].exchange(false);
        if (candidate_active
            && (!other_pressed || !settings::g_mainTabSettings.guide_button_solo_ui_toggle_only.GetValue())) {
            execute_action(remap->action_name);
            LogInfo("InputRemapper::handle_button_release() - Home solo Display Commander UI toggle (Controller %lu)",
                    user_index);
        }
        return;
    }

    if (!remap->hold_mode) return;

    // A key that went down must come up, also when Home of a chord was let go first.
    if (remap->is_pressed.exchange(false) && remap->remap_type == RemapType::Keyboard
        && send_keyboard_input(*remap, false)) {
        LogInfo("InputRemapper::handle_button_release() - Released keyboard %s (Controller %lu)",
                remap->keyboard_name.c_str(), user_index);
    }
}

// Global functions
void initialize_input_remapping() { InputRemapper::get_instance().initialize(); }

void release_disconnected_gamepad_for_remapping(DWORD user_index) {
    InputRemapper::get_instance().release_disconnected_gamepad(user_index);
}

void process_gamepad_input_for_remapping(DWORD user_index, XINPUT_STATE* state) {
    InputRemapper::get_instance().process_gamepad_input(user_index, state);
}

// Utility functions
std::string get_keyboard_input_method_name(KeyboardInputMethod method) {
    switch (method) {
        case KeyboardInputMethod::SendInput:   return "SendInput";
        case KeyboardInputMethod::KeybdEvent:  return "keybd_event";
        case KeyboardInputMethod::SendMessage: return "SendMessage";
        case KeyboardInputMethod::PostMessage: return "PostMessage";
        default:                               return "Unknown";
    }
}

std::vector<std::string> get_available_keyboard_input_methods() {
    return {"SendInput", "keybd_event", "SendMessage", "PostMessage"};
}

std::vector<std::string> get_available_gamepad_buttons() {
    return {"A",    "B",    "X",    "Y",          "D-Pad Up",    "D-Pad Down",  "D-Pad Left",  "D-Pad Right",
            "Menu", "View", "Home", "Left Stick", "Right Stick", "Left Bumper", "Right Bumper"};
}

std::vector<std::string> get_available_keyboard_keys() {
    return {"Space",
            "Enter",
            "Escape",
            "Tab",
            "Shift",
            "Ctrl",
            "Alt",
            "F1",
            "F2",
            "F3",
            "F4",
            "F5",
            "F6",
            "F7",
            "F8",
            "F9",
            "F10",
            "F11",
            "F12",
            "F13",
            "F14",
            "F15",
            "F16",
            "F17",
            "F18",
            "F19",
            "F20",
            "F21",
            "F22",
            "F23",
            "F24",
            "~",
            "A",
            "B",
            "C",
            "D",
            "E",
            "F",
            "G",
            "H",
            "I",
            "J",
            "K",
            "L",
            "M",
            "N",
            "O",
            "P",
            "Q",
            "R",
            "S",
            "T",
            "U",
            "V",
            "W",
            "X",
            "Y",
            "Z",
            "Volume Mute",
            "Volume Down",
            "Volume Up",
            "Next Track",
            "Previous Track",
            "Stop Media",
            "Play/Pause Media",
            "Print Screen",
            "Scroll Lock",
            "Pause",
            "Insert",
            "Home",
            "Page Up",
            "Delete",
            "End",
            "Page Down"};
}

void InputRemapper::apply_gamepad_remapping(WORD pressed, bool chords_only, XINPUT_STATE* state) {
    utils::SRWLockShared lock(_srwlock);

    // All remaps work on the buttons as pressed, so A -> B together with B -> A swaps the two.
    WORD targets = 0;
    for (const auto& entry : _remappings) {
        const ButtonRemap& remap = *entry;
        if (!is_active(remap) || remap.remap_type != RemapType::Gamepad || (pressed & remap.gamepad_button) == 0) continue;
        if (remap.chord_mode ? (pressed & XINPUT_GAMEPAD_GUIDE) == 0 : chords_only) continue;
        state->Gamepad.wButtons &= ~remap.gamepad_button;
        targets |= remap.gamepad_target_button;
    }
    state->Gamepad.wButtons |= targets;
}

void InputRemapper::execute_action(const std::string& action_name) {
    // Helper function to trigger generic action notification
    auto trigger_action_notification = [](const std::string& name) {
        ActionNotification notification = {};
        notification.type = ActionNotificationType::GenericAction;
        notification.timestamp_ns = utils::get_now_ns();
        notification.float_value = 0.0f;
        notification.bool_value = false;
        size_t copy_len = (std::min)(name.length(), sizeof(notification.action_name) - 1);
        name.copy(notification.action_name, copy_len);
        notification.action_name[copy_len] = '\0';
        g_action_notification.store(notification);
    };

    if (action_name == "screenshot") {
        // Not here: this is the thread in which the game reads the controller.
        display_commander::widgets::xinput_widget::XInputWidget::GetSharedState()->trigger_screenshot.store(true);
        trigger_action_notification("Screenshot");
    } else if (action_name == "osd toggle" || action_name == "performance overlay toggle") {
        // Toggle OSD (legacy action id: performance overlay toggle)
        bool current_state = settings::g_mainTabSettings.show_performance_overlay.GetValue();
        bool new_state = !current_state;
        settings::g_mainTabSettings.show_performance_overlay.SetValue(new_state);
        trigger_action_notification("OSD " + std::string(new_state ? "On" : "Off"));
        LogInfo("InputRemapper::execute_action() - OSD %s via action", new_state ? "enabled" : "disabled");
    } else if (modules::TriggerEnabledModuleActionById(action_name)) {
        trigger_action_notification(action_name);
        LogInfo("InputRemapper::execute_action() - Module action triggered: %s", action_name.c_str());
    } else if (action_name == "display commander ui toggle") {
        // Toggle Display Commander UI
        bool current_state = settings::g_mainTabSettings.show_display_commander_ui.GetValue();
        bool new_state = !current_state;
        settings::g_mainTabSettings.show_display_commander_ui.SetValue(new_state);
        trigger_action_notification("Display Commander UI " + std::string(new_state ? "On" : "Off"));
        LogInfo("InputRemapper::execute_action() - Display Commander UI %s via action",
                new_state ? "enabled" : "disabled");
    } else if (action_name == "adhd toggle" || action_name == "adhd multi-monitor toggle") {
        // Toggle black curtain on other displays (same setting as Main tab second checkbox / hotkey)
        bool current_state = settings::g_mainTabSettings.adhd_multi_monitor_enabled.GetValue();
        bool new_state = !current_state;
        settings::g_mainTabSettings.adhd_multi_monitor_enabled.SetValue(new_state);
        trigger_action_notification("Black curtain (other displays) " + std::string(new_state ? "On" : "Off"));
        LogInfo("InputRemapper::execute_action() - Black curtain (other displays) %s via action",
                new_state ? "enabled" : "disabled");
    } else {
        LogError("InputRemapper::execute_action() - Unknown action: %s", action_name.c_str());
    }
}

std::string get_remap_type_name(RemapType type) {
    switch (type) {
        case RemapType::Keyboard: return "Keyboard";
        case RemapType::Gamepad:  return "Gamepad";
        case RemapType::Action:   return "Action";
        case RemapType::Count:    return "Unknown";
    }
    return "Unknown";
}

std::vector<std::string> get_available_actions() {
    std::vector<std::string> actions = {"screenshot",
                                        "osd toggle",
                                        "display commander ui toggle",
                                        "adhd toggle"};
    const std::vector<modules::RegisteredModuleAction> module_actions = modules::GetEnabledModuleActions();
    actions.reserve(actions.size() + module_actions.size());
    for (const modules::RegisteredModuleAction& module_action : module_actions) {
        if (!module_action.spec.id.empty()) {
            actions.push_back(module_action.spec.id);
        }
    }
    return actions;
}
}  // namespace display_commander::input_remapping
