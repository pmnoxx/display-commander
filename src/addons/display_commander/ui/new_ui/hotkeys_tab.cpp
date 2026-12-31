#include "hotkeys_tab.hpp"
#include "../../adhd_multi_monitor/adhd_simple_api.hpp"
#include "../../config/display_commander_config.hpp"
#include "../../globals.hpp"
#include "../../hooks/system/display_settings_hooks.hpp"
#include "../../hooks/windows_hooks/api_hooks.hpp"
#include "../../hooks/windows_hooks/window_proc_hooks.hpp"
#include "../../hooks/windows_hooks/windows_message_hooks.hpp"
#include "../../modules/module_registry.hpp"
#include "../forkawesome.h"
#include "../ui_colors.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/experimental_tab_settings.hpp"
#include "../../settings/hotkeys_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/timing.hpp"
#include "../imgui_wrapper_base.hpp"
#include "../../display/display_cache.hpp"
#include "imgui.h"
#include "settings_wrapper.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace ui::new_ui {

namespace {

namespace keyboard = display_commanderhooks::keyboard_tracker;

struct ParsedHotkey {
    int key_code = 0;  // Virtual key code (VK_*), 0 = no hotkey
    bool ctrl = false;
    bool shift = false;
    bool alt = false;
    bool win = false;

    bool IsValid() const { return key_code != 0; }
};

struct HotkeyDefinition {
    std::string id;                // Unique identifier
    std::string name;              // Display name
    std::string default_shortcut;  // Default shortcut string
    std::string description;       // Tooltip description
    std::function<void()> action;  // Action to execute when triggered

    StringSetting* setting = nullptr;  // Where the shortcut is saved, null for a module's hotkey:
    std::string config_key;            // that one is saved under this key
    ParsedHotkey parsed;
};

// Names of all keys that have one; the first name of a key is shown and saved.
const std::array<std::vector<std::string>, 256>& KeyNames() {
    static const auto s_names = [] {
        std::array<std::vector<std::string>, 256> t;
        t[VK_BACK] = {"backspace"};
        t[VK_TAB] = {"tab"};
        t[VK_RETURN] = {"enter", "return"};
        t[VK_ESCAPE] = {"escape", "esc"};
        t[VK_SPACE] = {"space"};
        t[VK_INSERT] = {"insert", "ins"};
        t[VK_DELETE] = {"delete", "del"};
        t[VK_PRIOR] = {"pageup", "pgup"};
        t[VK_NEXT] = {"pagedown", "pgdn"};
        t[VK_END] = {"end"};
        t[VK_HOME] = {"home"};
        t[VK_LEFT] = {"left"};
        t[VK_UP] = {"up"};
        t[VK_RIGHT] = {"right"};
        t[VK_DOWN] = {"down"};
        for (int i = 0; i <= 9; ++i) {
            t['0' + i] = {std::to_string(i)};
            t[VK_NUMPAD0 + i] = {"numpad" + std::to_string(i), "num" + std::to_string(i)};
        }
        for (int i = 0; i < 26; ++i) {
            t['A' + i] = {std::string(1, static_cast<char>('a' + i))};
        }
        t[VK_MULTIPLY] = {"numpad*", "numpadmultiply", "nummultiply"};
        t[VK_ADD] = {"numpad+", "numpadadd", "numadd"};
        t[VK_SEPARATOR] = {"numpadsep"};
        t[VK_SUBTRACT] = {"numpad-", "numpadsubtract", "numsubtract"};
        t[VK_DECIMAL] = {"numpad.", "numpaddecimal", "numdecimal"};
        t[VK_DIVIDE] = {"numpad/", "numpaddivide", "numdivide"};
        for (int i = 1; i <= 24; ++i) {
            t[VK_F1 - 1 + i] = {"f" + std::to_string(i)};
        }
        t[VK_OEM_3] = {"`", "backtick", "grave"};
        t[VK_OEM_2] = {"/", "slash"};
        t[VK_OEM_5] = {"\\", "backslash"};
        return t;
    }();
    return s_names;
}

// Any other key is called "key" and its code. 0 = no such key.
int KeyFromName(const std::string& name) {
    const auto& names = KeyNames();
    for (int vk = 1; vk < 256; ++vk) {
        if (std::ranges::find(names[vk], name) != names[vk].end()) return vk;
    }
    const int code = name.starts_with("key") ? std::atoi(name.c_str() + 3) : 0;
    return code > 0 && code < 256 ? code : 0;
}

// As in the file: "ctrl shift m". Empty: no hotkey.
std::string FormatHotkey(const ParsedHotkey& hotkey, char separator = ' ') {
    if (!hotkey.IsValid()) return {};
    std::string text;
    if (hotkey.ctrl) (text += "ctrl") += separator;
    if (hotkey.shift) (text += "shift") += separator;
    if (hotkey.alt) (text += "alt") += separator;
    if (hotkey.win) (text += "win") += separator;
    const auto& names = KeyNames()[hotkey.key_code];
    return text + (names.empty() ? "key" + std::to_string(hotkey.key_code) : names.front());
}

// For the user: "Ctrl+Shift+M".
std::string ShortcutText(const ParsedHotkey& hotkey) {
    std::string text = FormatHotkey(hotkey, '+');
    for (size_t i = 0; i < text.size(); ++i) {
        if (i == 0 || text[i - 1] == '+') text[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(text[i])));
    }
    return text;
}

// Reads both forms. Anything that is not one key with modifiers gives no hotkey.
ParsedHotkey ParseHotkey(std::string text) {
    constexpr std::string_view kNumpad = "numpad";
    for (size_t i = 0; i < text.size(); ++i) {
        text[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(text[i])));
        // A plus separates words, except in "numpad+".
        if (text[i] == '+' && !std::string_view(text).substr(0, i).ends_with(kNumpad)) text[i] = ' ';
    }
    ParsedHotkey hotkey;
    std::istringstream words(text);
    for (std::string word; words >> word;) {
        if (word == "ctrl" || word == "control") {
            hotkey.ctrl = true;
        } else if (word == "shift") {
            hotkey.shift = true;
        } else if (word == "alt") {
            hotkey.alt = true;
        } else if (word == "win" || word == "windows") {
            hotkey.win = true;
        } else if (hotkey.IsValid() || (hotkey.key_code = KeyFromName(word)) == 0) {
            return {};
        }
    }
    return hotkey;
}

// Hotkey definitions array (data-driven approach)
std::vector<HotkeyDefinition> g_hotkey_definitions;
std::string g_capturing_id;     // The hotkey that gets the next key; empty = none
std::string g_editing_id;       // The hotkey whose shortcut is a text field now
bool g_editing_starts = false;  // The text field still needs the keyboard focus
LONGLONG g_tab_drawn_ns = 0;

std::atomic<LONGLONG> g_text_input_ns{0};

// Longest time between two frames that still counts as "the window is open".
constexpr LONGLONG kNotDrawnNs = utils::SEC_TO_NS / 2;

std::string NormalizeModuleHotkeyKeyPart(std::string_view text) {
    std::string out;
    out.reserve(text.size());
    for (const char c : text) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            out.push_back(c);
        } else {
            out.push_back('_');
        }
    }
    return out;
}

std::string BuildModuleHotkeyConfigKey(std::string_view module_id, std::string_view hotkey_id) {
    return "ModuleHotkey_" + NormalizeModuleHotkeyKeyPart(module_id) + "_" + NormalizeModuleHotkeyKeyPart(hotkey_id);
}

// Debug tracking for ProcessHotkeys
struct HotkeyDebugInfo {
    LONGLONG last_call_time_ns = 0;
    LONGLONG last_successful_call_time_ns = 0;
    std::string last_block_reason;
    bool hotkeys_enabled = false;
    bool game_in_foreground = false;
    bool ui_open = false;
    bool game_hwnd_valid = false;
    HWND current_foreground_hwnd = nullptr;
    HWND game_hwnd = nullptr;
};
HotkeyDebugInfo g_hotkey_debug_info;

// Index of the hotkey row currently capturing a key (-1 = none). When set, ProcessHotkeys runs capture logic instead of
// normal hotkeys.
static int s_capturing_hotkey_index = -1;
// Capture result from ProcessHotkeys (same thread as Update): UI applies when it next draws.
static bool s_capture_pending = false;
static int s_captured_for_index = -1;
static ParsedHotkey s_captured_parsed;

// Returns true if vk is a modifier-only key (we use it as modifier state, not as main key when capturing).
static bool IsModifierVKey(int vk) {
    return vk == VK_CONTROL || vk == VK_SHIFT || vk == VK_MENU || vk == VK_LWIN || vk == VK_RWIN;
}

// The window hotkeys take as the foreground one: the real one, or what the debug pipe fakes ("host focus").
static HWND HotkeyForegroundWindow() {
    const int spoof = g_debug_focus_spoof.load(std::memory_order_relaxed);
    if (spoof == 0) return display_commanderhooks::GetForegroundWindow_Direct();
    return spoof == 2 ? nullptr : g_last_swapchain_hwnd.load();
}

// Returns true if the current keyboard state (key just pressed + modifiers) matches the given parsed hotkey.
static bool HotkeyMatchesCurrentState(const ParsedHotkey& p) {
    if (!p.IsValid()) return false;
    if (!display_commanderhooks::keyboard_tracker::IsKeyPressed(p.key_code)) return false;
    if (p.ctrl != display_commanderhooks::keyboard_tracker::IsKeyDown(VK_CONTROL)) return false;
    if (p.shift != display_commanderhooks::keyboard_tracker::IsKeyDown(VK_SHIFT)) return false;
    if (p.alt != display_commanderhooks::keyboard_tracker::IsKeyDown(VK_MENU)) return false;
    bool win_down = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_LWIN)
                    || display_commanderhooks::keyboard_tracker::IsKeyDown(VK_RWIN);
    if (p.win != win_down) return false;
    return true;
}

// Draw a single hotkey entry in the table. Display string is derived from def.parsed (no parsing).
void DrawHotkeyEntry(display_commander::ui::IImGuiWrapper& imgui, HotkeyDefinition& def,
                     const std::function<void(const std::string&)>& save_value, int index) {
    imgui.TableNextRow();

    // Source of truth is def.parsed (numeric); display from formatted string
    std::string display_value = FormatHotkeyString(def.parsed);
    const bool this_row_capturing = (s_capturing_hotkey_index == index);

    // Hotkey Name
    imgui.TableNextColumn();
    imgui.Text("%s", def.name.c_str());
    if (imgui.IsItemHovered() && !def.description.empty()) {
        imgui.SetTooltipEx("%s", def.description.c_str());
    }

    // Shortcut Input + Capture
    imgui.TableNextColumn();
    // Apply pending capture from ProcessHotkeys (runs in same thread as keyboard_tracker::Update)
    if (s_capture_pending && s_captured_for_index == index) {
        save_value(SerializeHotkeyToConfigString(s_captured_parsed));
        def.parsed = s_captured_parsed;
        def.parsed.original_string = FormatHotkeyString(s_captured_parsed);
        s_capture_pending = false;
        s_captured_for_index = -1;
    }

    if (this_row_capturing) {
        imgui.TextColored(ImVec4(1.0f, 0.9f, 0.4f, 1.0f), "Press key... (Esc to cancel)");
    } else {
        char buffer[256] = {0};
        strncpy_s(buffer, sizeof(buffer), display_value.c_str(), _TRUNCATE);

        imgui.SetNextItemWidth(-1);
        if (imgui.InputText(("##HotkeyInput" + std::to_string(index)).c_str(), buffer, sizeof(buffer))) {
            std::string new_value(buffer);
            save_value(new_value);
            def.parsed = DeserializeHotkeyFromConfigString(new_value);
        }
    }

    // Status (from parsed state only; no string parsing)
    imgui.TableNextColumn();
    if (this_row_capturing) {
        ui::colors::PushIconColor(&imgui, ui::colors::ICON_WARNING);
        imgui.Text(ICON_FK_PENCIL " Capturing");
        ui::colors::PopIconColor(&imgui);
    } else if (def.parsed.IsValid()) {
        ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
        imgui.Text(ICON_FK_OK " Active");
        ui::colors::PopIconColor(&imgui);
    } else if (!def.parsed.IsEmpty()) {
        ui::colors::PushIconColor(&imgui, ui::colors::ICON_WARNING);
        imgui.Text(ICON_FK_WARNING " Invalid");
        ui::colors::PopIconColor(&imgui);
    } else {
        ui::colors::PushIconColor(&imgui, ui::colors::ICON_DISABLED);
        imgui.Text(ICON_FK_MINUS " Disabled");
        ui::colors::PopIconColor(&imgui);
    }

    // Actions: Capture + Reset
    imgui.TableNextColumn();
    if (this_row_capturing) {
        if (imgui.Button(("Cancel##" + def.id).c_str())) {
            s_capturing_hotkey_index = -1;
        }
    } else {
        if (imgui.Button(("...##Capture" + def.id).c_str())) {
            s_capturing_hotkey_index = index;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Capture shortcut (press key combination including numpad)");
        }
        imgui.SameLine();
        if (imgui.Button(("Reset##" + def.id).c_str())) {
            save_value(def.default_shortcut);
            def.parsed = DeserializeHotkeyFromConfigString(def.default_shortcut);
        }
    }
}
}  // namespace

std::string GetHotkeyDisplayString(const HotkeyDefinition& def) { return FormatHotkeyString(def.parsed); }

// Initialize hotkey definitions with default values
void InitializeHotkeyDefinitions() {
    g_hotkey_definitions = {
        {"adhd_toggle", "Black curtain (other displays)", "ctrl shift d",
         "Toggle black curtain on other monitors (not the game display checkbox)",
         []() {
             bool current_state = settings::g_mainTabSettings.adhd_multi_monitor_enabled.GetValue();
             bool new_state = !current_state;
             settings::g_mainTabSettings.adhd_multi_monitor_enabled.SetValue(new_state);
             bool game_display = settings::g_mainTabSettings.adhd_single_monitor_enabled_for_game_display.GetValue();
             adhd_multi_monitor::api::SetEnabled(game_display, new_state);
             std::ostringstream oss;
             oss << "Black curtain (other displays) " << (new_state ? "enabled" : "disabled") << " via hotkey";
             LogInfo(oss.str().c_str());
         }},
        {"input_blocking", "Input Blocking Toggle", "", "Toggle input blocking",
         []() {
             bool current_state = s_input_blocking_toggle.load();
             bool new_state = !current_state;
             s_input_blocking_toggle.store(new_state);
             std::ostringstream oss;
             oss << "Input Blocking " << (new_state ? "enabled" : "disabled") << " via hotkey";
             LogInfo(oss.str().c_str());
         }},
        {"display_commander_ui", "Display Commander UI Toggle", "end", "Toggle the Display Commander UI overlay",
         []() {
             bool current_state = settings::g_mainTabSettings.show_display_commander_ui.GetValue();
             bool new_state = !current_state;
             settings::g_mainTabSettings.show_display_commander_ui.SetValue(new_state);
             std::ostringstream oss;
             oss << "Display Commander UI " << (new_state ? "enabled" : "disabled") << " via hotkey";
             LogInfo(oss.str().c_str());
         }},
        {"performance_overlay", "OSD Toggle", "ctrl shift o", "Toggle the OSD",
         []() {
             bool current_state = settings::g_mainTabSettings.show_performance_overlay.GetValue();
             bool new_state = !current_state;
             settings::g_mainTabSettings.show_performance_overlay.SetValue(new_state);
             std::ostringstream oss;
             oss << "OSD " << (new_state ? "enabled" : "disabled") << " via hotkey";
             LogInfo(oss.str().c_str());
         }},
        {"win_down", "Win+Down (Minimize)", "win down",
         "Minimize borderless game window. Only when game is in foreground.",
         []() {
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             if (!game_hwnd) return;
             if (HotkeyForegroundWindow() != game_hwnd) return;
             if (display_commanderhooks::WindowHasBorder(game_hwnd)) return;
             LogInfo("Hotkey Win+Down: minimizing game window HWND 0x%p", game_hwnd);
             ShowWindow_Direct(game_hwnd, SW_MINIMIZE);
         }},
        {"win_up", "Win+Up (Restore)", "win up",
         "Restore minimized borderless game. Works in foreground or within 1s grace period.",
         []() {
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             if (!game_hwnd) return;
             if (display_commanderhooks::WindowHasBorder(game_hwnd)) return;
             HWND fg = HotkeyForegroundWindow();
             bool is_fg = (fg == game_hwnd);
             int grace_sec = settings::g_advancedTabSettings.win_up_grace_seconds.GetValue();
             LONGLONG now_ns = utils::get_now_ns();
             LONGLONG last_ns = g_last_foreground_background_switch_ns.load(std::memory_order_acquire);
             bool grace_ok = (grace_sec >= 61)
                             || (grace_sec > 0 && last_ns != 0
                                 && (now_ns - last_ns <= static_cast<LONGLONG>(grace_sec) * utils::SEC_TO_NS));
             if (is_fg || grace_ok) {
                 ShowWindow_Direct(game_hwnd, SW_RESTORE);
             }
         }},
        {"win_left", "Win+Left (Previous display)", "win left",
         "Set target display to previous monitor. Only when game is in foreground.",
         []() {
             if (HotkeyForegroundWindow() != g_last_swapchain_hwnd.load()) return;
             if (!display_cache::g_displayCache.IsInitialized()) return;
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             std::string current_id = settings::g_mainTabSettings.selected_extended_display_device_id.GetValue();
             if (current_id.empty())
                 current_id = settings::g_mainTabSettings.target_extended_display_device_id.GetValue();
             if (current_id.empty() && game_hwnd)
                 current_id = settings::GetExtendedDisplayDeviceIdFromWindow(game_hwnd);
             if (current_id.empty() || current_id == "No Window" || current_id == "No Monitor"
                 || current_id == "Monitor Info Failed")
                 return;
             std::string new_id = display_cache::g_displayCache.GetAdjacentDisplayDeviceId(current_id, true);
             if (new_id.empty()) {
                 LogInfo("Win+Left: no adjacent display.");
                 return;
             }
             const WindowMode mode = GetCurrentWindowMode();
             bool switched_mode = (mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize);
             if (switched_mode) {
                 settings::g_mainTabSettings.window_mode.SetValue(static_cast<int>(WindowMode::kFullscreen));
             }
             settings::g_mainTabSettings.selected_extended_display_device_id.SetValue(new_id);
             settings::g_mainTabSettings.target_extended_display_device_id.SetValue(new_id);
             LogInfo("Win+Left: target display set to \"%s\".", new_id.c_str());
         }},
        {"win_right", "Win+Right (Next display)", "win right",
         "Set target display to next monitor. Only when game is in foreground.",
         []() {
             if (HotkeyForegroundWindow() != g_last_swapchain_hwnd.load()) return;
             if (!display_cache::g_displayCache.IsInitialized()) return;
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             std::string current_id = settings::g_mainTabSettings.selected_extended_display_device_id.GetValue();
             if (current_id.empty())
                 current_id = settings::g_mainTabSettings.target_extended_display_device_id.GetValue();
             if (current_id.empty() && game_hwnd)
                 current_id = settings::GetExtendedDisplayDeviceIdFromWindow(game_hwnd);
             if (current_id.empty() || current_id == "No Window" || current_id == "No Monitor"
                 || current_id == "Monitor Info Failed")
                 return;
             std::string new_id = display_cache::g_displayCache.GetAdjacentDisplayDeviceId(current_id, false);
             if (new_id.empty()) {
                 LogInfo("Win+Right: no adjacent display.");
                 return;
             }
             const WindowMode mode = GetCurrentWindowMode();
             bool switched_mode = (mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize);
             if (switched_mode) {
                 settings::g_mainTabSettings.window_mode.SetValue(static_cast<int>(WindowMode::kFullscreen));
             }
             settings::g_mainTabSettings.selected_extended_display_device_id.SetValue(new_id);
             settings::g_mainTabSettings.target_extended_display_device_id.SetValue(new_id);
             LogInfo("Win+Right: target display set to \"%s\".", new_id.c_str());
         }},
        {"move_to_primary", "Move to primary monitor", "numpad+",
         "Set target display to primary monitor. Only when game is in foreground.",
         []() {
             if (HotkeyForegroundWindow() != g_last_swapchain_hwnd.load()) return;
             if (!display_cache::g_displayCache.IsInitialized()) return;
             auto display_info = display_cache::g_displayCache.GetDisplayInfoForUI();
             std::string primary_id;
             for (const auto& info : display_info) {
                 if (info.is_primary) {
                     primary_id = info.extended_device_id;
                     break;
                 }
             }
             if (primary_id.empty()) {
                 LogInfo("Move to primary: no primary display found.");
                 return;
             }
             const WindowMode mode = GetCurrentWindowMode();
             bool switched_mode = (mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize);
             if (switched_mode) {
                 settings::g_mainTabSettings.window_mode.SetValue(static_cast<int>(WindowMode::kFullscreen));
             }
             settings::g_mainTabSettings.selected_extended_display_device_id.SetValue(primary_id);
             settings::g_mainTabSettings.target_extended_display_device_id.SetValue(primary_id);
             LogInfo("Move to primary: target display set to primary monitor.");
         }},
        {"move_to_secondary", "Move to secondary monitor", "numpad-",
         "Set target display to the first non-primary monitor. Only when game is in foreground.", []() {
             if (HotkeyForegroundWindow() != g_last_swapchain_hwnd.load()) return;
             if (!display_cache::g_displayCache.IsInitialized()) return;
             auto display_info = display_cache::g_displayCache.GetDisplayInfoForUI();
             std::string secondary_id;
             for (const auto& info : display_info) {
                 if (!info.is_primary) {
                     secondary_id = info.extended_device_id;
                     break;
                 }
             }
             if (secondary_id.empty()) {
                 LogInfo("Move to secondary: no non-primary display found.");
                 return;
             }
             const WindowMode mode = GetCurrentWindowMode();
             bool switched_mode = (mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize);
             if (switched_mode) {
                 settings::g_mainTabSettings.window_mode.SetValue(static_cast<int>(WindowMode::kFullscreen));
             }
             settings::g_mainTabSettings.selected_extended_display_device_id.SetValue(secondary_id);
             settings::g_mainTabSettings.target_extended_display_device_id.SetValue(secondary_id);
             LogInfo("Move to secondary: target display set to secondary monitor.");
         }}};

    // Map settings to definitions
    auto& settings = settings::g_hotkeysTabSettings;
    if (g_hotkey_definitions.size() >= kHotkeyDefinitionCount) {
        // Load from config: "0x11;0x10;0x65" or legacy "ctrl+shift+m"
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::AdhdToggle)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_adhd_toggle.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::InputBlocking)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_input_blocking.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::DisplayCommanderUi)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_display_commander_ui.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::PerformanceOverlay)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_performance_overlay.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinDown)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_win_down.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinUp)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_win_up.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinLeft)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_win_left.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinRight)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_win_right.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::MoveToPrimary)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_move_to_primary.GetValue());
        g_hotkey_definitions[static_cast<size_t>(HotkeyId::MoveToSecondary)].parsed =
            DeserializeHotkeyFromConfigString(settings.hotkey_move_to_secondary.GetValue());
    }

    g_module_hotkey_bindings.clear();
    const std::vector<modules::RegisteredModuleHotkey> module_hotkeys = modules::GetEnabledModuleHotkeys();
    g_hotkey_definitions.reserve(g_hotkey_definitions.size() + module_hotkeys.size());
    for (const modules::RegisteredModuleHotkey& module_hotkey : module_hotkeys) {
        HotkeyDefinition definition{};
        definition.id = "module_" + module_hotkey.module_id + "_" + module_hotkey.spec.id;
        definition.name = module_hotkey.module_display_name + ": " + module_hotkey.spec.display_name;
        definition.default_shortcut = module_hotkey.spec.default_shortcut;
        definition.description = module_hotkey.spec.description;
        definition.action = module_hotkey.spec.on_trigger_fn;

        std::string value = definition.default_shortcut;
        const std::string config_key = BuildModuleHotkeyConfigKey(module_hotkey.module_id, module_hotkey.spec.id);
        display_commander::config::get_config_value("DisplayCommander", config_key.c_str(), value);
        definition.parsed = DeserializeHotkeyFromConfigString(value);

        const size_t index = g_hotkey_definitions.size();
        g_hotkey_definitions.push_back(std::move(definition));
        g_module_hotkey_bindings.push_back(ModuleHotkeyBinding{index, config_key, module_hotkey.module_id});
    }
}

void SaveHotkey(HotkeyDefinition& def, const ParsedHotkey& hotkey) {
    def.parsed = hotkey;
    const std::string value = FormatHotkey(hotkey);
    if (def.setting != nullptr) {
        def.setting->SetValue(value);
    } else {
        display_commander::config::set_config_value("DisplayCommander", def.config_key.c_str(), value);
    }
}

// The shortcut is a button that waits for the new keys. "Edit" is for users who would rather type them.
void DrawHotkeyEntry(display_commander::ui::IImGuiWrapper& imgui, HotkeyDefinition& def) {
    imgui.TableNextRow();
    const bool capturing = g_capturing_id == def.id;
    const std::string shortcut = ShortcutText(def.parsed);

    imgui.TableNextColumn();
    ImGui::AlignTextToFramePadding();
    imgui.Text("%s", def.name.c_str());
    if (imgui.IsItemHovered() && !def.description.empty()) {
        imgui.SetTooltipEx("%s", def.description.c_str());
    }

    imgui.TableNextColumn();
    if (g_editing_id == def.id) {
        char text[64];
        strncpy_s(text, shortcut.c_str(), _TRUNCATE);
        if (g_editing_starts) imgui.SetKeyboardFocusHere();
        g_editing_starts = false;
        imgui.SetNextItemWidth(-1);
        imgui.InputText(("##Text" + def.id).c_str(), text, sizeof(text));
        // Not before the field is left: "e" on the way to "end" is no hotkey. Text that is none changes nothing.
        if (imgui.IsItemDeactivatedAfterEdit()) {
            const ParsedHotkey typed = ParseHotkey(text);
            if (typed.IsValid() || text[strspn(text, " ")] == '\0') SaveHotkey(def, typed);
        }
        if (ImGui::IsItemDeactivated()) g_editing_id.clear();
    } else {
        const std::string label = capturing ? "Press the new keys..." : shortcut.empty() ? "Not set" : shortcut;
        imgui.PushStyleColor(ImGuiCol_Text, capturing          ? ui::colors::TEXT_WARNING
                                            : shortcut.empty() ? ui::colors::TEXT_DIMMED
                                                               : ui::colors::TEXT_DEFAULT);
        if (imgui.Button((label + "###Shortcut" + def.id).c_str(), ImVec2(-1.0f, 0.0f))) {
            g_capturing_id = capturing ? std::string() : def.id;
        }
        imgui.PopStyleColor();
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(capturing ? "Esc or another click: keep the old shortcut."
                                         : "Click, then press the new keys, with or without Ctrl, Shift, Alt and Win.");
        }
    }

    imgui.TableNextColumn();
    if (imgui.Button(("Edit##" + def.id).c_str())) {
        g_capturing_id.clear();
        g_editing_id = def.id;
        g_editing_starts = true;
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Type the shortcut, for example Ctrl+Shift+M, Alt+Numpad+ or F9.");
    }
    imgui.SameLine();
    if (imgui.Button(("Clear##" + def.id).c_str())) {
        SaveHotkey(def, {});
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("No shortcut.");
    }
    imgui.SameLine();
    const ParsedHotkey default_hotkey = ParseHotkey(def.default_shortcut);
    if (imgui.Button(("Reset##" + def.id).c_str())) {
        SaveHotkey(def, default_hotkey);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Back to the default: %s.",
                           default_hotkey.IsValid() ? ShortcutText(default_hotkey).c_str() : "no shortcut");
    }
}

// The next key is for the row whose shortcut the user has clicked.
void CaptureHotkey(ParsedHotkey held, bool process_in_front, LONGLONG now_ns) {
    if (now_ns - g_tab_drawn_ns > kNotDrawnNs) {
        g_capturing_id.clear();  // The window was closed
        return;
    }
    int key = 0;
    for (int vk = 1; vk < 256; ++vk) {
        const bool pressed = keyboard::IsKeyPressed(vk);  // Asked for all: only these keys are followed from now on
        const bool part_of_shortcut = vk == VK_CONTROL || vk == VK_SHIFT || vk == VK_MENU || vk == VK_LWIN
                                      || vk == VK_RWIN || (vk >= VK_LSHIFT && vk <= VK_RMENU);
        const bool mouse = vk == VK_LBUTTON || vk == VK_RBUTTON;  // For the buttons of this window
        if (pressed && !part_of_shortcut && !mouse && key == 0) key = vk;
    }
    if (key == 0 || !process_in_front) return;
    if (key != VK_ESCAPE) {
        held.key_code = key;
        for (HotkeyDefinition& def : g_hotkey_definitions) {
            if (def.id == g_capturing_id) SaveHotkey(def, held);
        }
    }
    g_capturing_id.clear();
}

void SyncHotkeySettingsFromParsed() {
    if (g_hotkey_definitions.size() < kHotkeyDefinitionCount) {
        return;
    }
    auto& s = settings::g_hotkeysTabSettings;
    // Store in config as "0x11;0x10;0x65" (VK list: modifiers then key)
    s.hotkey_adhd_toggle.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::AdhdToggle)].parsed));
    s.hotkey_input_blocking.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::InputBlocking)].parsed));
    s.hotkey_display_commander_ui.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::DisplayCommanderUi)].parsed));
    s.hotkey_performance_overlay.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::PerformanceOverlay)].parsed));
    s.hotkey_win_down.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinDown)].parsed));
    s.hotkey_win_up.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinUp)].parsed));
    s.hotkey_win_left.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinLeft)].parsed));
    s.hotkey_win_right.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::WinRight)].parsed));
    s.hotkey_move_to_primary.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::MoveToPrimary)].parsed));
    s.hotkey_move_to_secondary.SetValue(
        SerializeHotkeyToConfigString(g_hotkey_definitions[static_cast<size_t>(HotkeyId::MoveToSecondary)].parsed));

    for (const ModuleHotkeyBinding& binding : g_module_hotkey_bindings) {
        if (binding.definition_index >= g_hotkey_definitions.size()) {
            continue;
        }

        display_commander::config::set_config_value(
            "DisplayCommander", binding.config_key.c_str(),
            SerializeHotkeyToConfigString(g_hotkey_definitions[binding.definition_index].parsed));
    }
}

void DrawHotkeysTab(display_commander::ui::IImGuiWrapper& imgui) {
    InitializeHotkeyDefinitions();
    auto& settings = settings::g_hotkeysTabSettings;

    // Enable Hotkeys Master Toggle
    if (CheckboxSetting(settings.enable_hotkeys, "Enable Hotkeys", imgui)) {
        s_enable_hotkeys.store(settings.enable_hotkeys.GetValue());
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Master toggle for all keyboard shortcuts. When disabled, all hotkeys will not work.");
    }

    imgui.Spacing();
    imgui.Separator();
    imgui.Spacing();

    // Only show individual hotkey settings if hotkeys are enabled.
    // Source of truth is def.parsed (numeric); display via FormatHotkeyString; no per-frame parsing.
    if (settings.enable_hotkeys.GetValue()) {
        // Create a table for hotkeys
        const int table_flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable;
        if (imgui.BeginTable("HotkeysTable", 4, table_flags)) {
            imgui.TableSetupColumn("Hotkey Name", ImGuiTableColumnFlags_WidthFixed, 400.0f);
            imgui.TableSetupColumn("Shortcut", ImGuiTableColumnFlags_WidthFixed, 250.0f);
            imgui.TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 150.0f);
            imgui.TableSetupColumn("Actions", ImGuiTableColumnFlags_WidthFixed, 250.0f);
            imgui.TableHeadersRow();

            // Draw each hotkey configuration
            for (size_t i = 0; i < g_hotkey_definitions.size(); ++i) {
                auto& def = g_hotkey_definitions[i];

                // Get corresponding setting
                const auto save_value = [&](const std::string& value) {
                    settings::StringSetting* setting_ptr = nullptr;
                const auto id = static_cast<HotkeyId>(i);
                switch (id) {
                    case HotkeyId::AdhdToggle: setting_ptr = &settings.hotkey_adhd_toggle; break;
                    case HotkeyId::InputBlocking: setting_ptr = &settings.hotkey_input_blocking; break;
                    case HotkeyId::DisplayCommanderUi: setting_ptr = &settings.hotkey_display_commander_ui; break;
                    case HotkeyId::PerformanceOverlay: setting_ptr = &settings.hotkey_performance_overlay; break;
                    case HotkeyId::WinDown: setting_ptr = &settings.hotkey_win_down; break;
                    case HotkeyId::WinUp: setting_ptr = &settings.hotkey_win_up; break;
                    case HotkeyId::WinLeft: setting_ptr = &settings.hotkey_win_left; break;
                    case HotkeyId::WinRight: setting_ptr = &settings.hotkey_win_right; break;
                    case HotkeyId::MoveToPrimary: setting_ptr = &settings.hotkey_move_to_primary; break;
                    case HotkeyId::MoveToSecondary: setting_ptr = &settings.hotkey_move_to_secondary; break;
                    default: setting_ptr = nullptr; break;
                }
                    if (setting_ptr != nullptr) {
                        setting_ptr->SetValue(value);
                        return;
                    }

    imgui.TextColored(ui::colors::TEXT_DIMMED, "Click a shortcut, then press the new keys. Esc cancels.");
    imgui.Spacing();
    imgui.Separator();
    imgui.Spacing();

    if (imgui.CollapsingHeader("Debug Information", ImGuiTreeNodeFlags_None)) {
        LONGLONG now_ns = utils::get_now_ns();
        LONGLONG last_call_age_ns = now_ns - g_hotkey_debug_info.last_call_time_ns;
        double last_call_age_ms = static_cast<double>(last_call_age_ns) / 1000000.0;

        // Last call time
        if (g_hotkey_debug_info.last_call_time_ns > 0) {
            imgui.Text("Last ProcessHotkeys() call: %.2f ms ago", last_call_age_ms);
            if (last_call_age_ms > 1000.0) {
                imgui.SameLine();
                ui::colors::PushIconColor(&imgui, ui::colors::ICON_WARNING);
                imgui.Text(ICON_FK_WARNING);
                ui::colors::PopIconColor(&imgui);
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "ProcessHotkeys hasn't been called recently - check continuous monitoring thread");
                }
            }
        } else {
            imgui.TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Last ProcessHotkeys() call: Never");
        }

        // Last successful call time
        if (g_hotkey_debug_info.last_successful_call_time_ns > 0) {
            LONGLONG last_success_age_ns = now_ns - g_hotkey_debug_info.last_successful_call_time_ns;
            double last_success_age_ms = static_cast<double>(last_success_age_ns) / 1000000.0;
            imgui.Text("Last successful call: %.2f ms ago", last_success_age_ms);
        } else {
            imgui.TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Last successful call: Never");
        }

        imgui.Spacing();

        // Current state checks
        imgui.Text("Current State:");
        imgui.Indent();

        // Hotkeys enabled
        if (g_hotkey_debug_info.hotkeys_enabled) {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
            imgui.Text(ICON_FK_OK " Hotkeys enabled: Yes");
            ui::colors::PopIconColor(&imgui);
        } else {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_WARNING);
            imgui.Text(ICON_FK_CANCEL " Hotkeys enabled: No");
            ui::colors::PopIconColor(&imgui);
        }

        // Game HWND
        if (g_hotkey_debug_info.game_hwnd_valid) {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
            imgui.Text(ICON_FK_OK " Game window: Valid (0x%p)", g_hotkey_debug_info.game_hwnd);
            ui::colors::PopIconColor(&imgui);
        } else {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_WARNING);
            imgui.Text(ICON_FK_CANCEL " Game window: Invalid (null)");
            ui::colors::PopIconColor(&imgui);
        }

        // Game in foreground
        if (g_hotkey_debug_info.game_in_foreground) {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
            imgui.Text(ICON_FK_OK " Game in foreground: Yes");
            ui::colors::PopIconColor(&imgui);
        } else {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_DISABLED);
            imgui.Text(ICON_FK_MINUS " Game in foreground: No");
            ui::colors::PopIconColor(&imgui);
            if (g_hotkey_debug_info.current_foreground_hwnd != nullptr) {
                imgui.Text("  Foreground window: 0x%p", g_hotkey_debug_info.current_foreground_hwnd);
            }
        }

        // UI open
        if (g_hotkey_debug_info.ui_open) {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
            imgui.Text(ICON_FK_OK " Display Commander UI: Open");
            ui::colors::PopIconColor(&imgui);
        } else {
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_DISABLED);
            imgui.Text(ICON_FK_MINUS " Display Commander UI: Closed");
            ui::colors::PopIconColor(&imgui);
        }

        imgui.Unindent();

        // Block reason
        if (!g_hotkey_debug_info.last_block_reason.empty()) {
            imgui.Spacing();
            imgui.TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Last block reason:");
            imgui.SameLine();
            imgui.Text("%s", g_hotkey_debug_info.last_block_reason.c_str());
        } else if (g_hotkey_debug_info.last_call_time_ns > 0) {
            imgui.Spacing();
            ui::colors::PushIconColor(&imgui, ui::colors::ICON_SUCCESS);
            imgui.Text(ICON_FK_OK " No blocking conditions - hotkeys should work");
            ui::colors::PopIconColor(&imgui);
        }
    }

}

bool IsCapturingHotkey() { return s_capturing_hotkey_index >= 0; }

// Process all hotkeys (call from continuous monitoring loop, same thread as keyboard_tracker::Update)
void ProcessHotkeys() {
    if (IsCapturingHotkey()) {
        // Prime all keys 0-255 so keyboard_tracker::Update() will track them next run
        for (int vk = 0; vk < 256; ++vk) {
            display_commanderhooks::keyboard_tracker::IsKeyDown(vk);
        }
        bool ctrl = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_CONTROL);
        bool shift = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_SHIFT);
        bool alt = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_MENU);
        bool win = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_LWIN)
                   || display_commanderhooks::keyboard_tracker::IsKeyDown(VK_RWIN);
        if (display_commanderhooks::keyboard_tracker::IsKeyPressed(VK_ESCAPE)) {
            s_capturing_hotkey_index = -1;
            return;
        }
        for (int vk = 0; vk < 256; ++vk) {
            if (IsModifierVKey(vk)) continue;
            if (display_commanderhooks::keyboard_tracker::IsKeyPressed(vk)) {
                s_captured_parsed.key_code = vk;
                s_captured_parsed.ctrl = ctrl;
                s_captured_parsed.shift = shift;
                s_captured_parsed.alt = alt;
                s_captured_parsed.win = win;
                s_captured_for_index = s_capturing_hotkey_index;
                s_capture_pending = true;
                s_capturing_hotkey_index = -1;
                return;
            }
        }
        return;
    }

    static LONGLONG last_dynamic_refresh_ns = 0;
    const LONGLONG now_for_refresh = utils::get_now_ns();
    if (last_dynamic_refresh_ns == 0 || now_for_refresh - last_dynamic_refresh_ns > utils::SEC_TO_NS) {
        InitializeHotkeyDefinitions();
        last_dynamic_refresh_ns = now_for_refresh;
    }

    // Update debug info - always track when this function is called
    LONGLONG now_ns = utils::get_now_ns();
    g_hotkey_debug_info.last_call_time_ns = now_ns;

    // Check if hotkeys are enabled globally
    bool hotkeys_enabled = s_enable_hotkeys.load();
    g_hotkey_debug_info.hotkeys_enabled = hotkeys_enabled;
    if (!hotkeys_enabled) {
        g_hotkey_debug_info.last_block_reason = "Hotkeys disabled (master toggle off)";
        return;
    }

    // Ensure all keys are being tracked
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_CONTROL);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_SHIFT);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_MENU);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_LWIN);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_RWIN);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_DOWN);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_UP);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_LEFT);
    display_commanderhooks::keyboard_tracker::IsKeyDown(VK_RIGHT);

    // Handle keyboard shortcuts when game is in foreground or overlay UI is open
    HWND game_hwnd = g_last_swapchain_hwnd.load();
    HWND foreground_hwnd = HotkeyForegroundWindow();
    bool is_game_in_foreground = (game_hwnd != nullptr && foreground_hwnd == game_hwnd);
    // Keys are read globally (GetAsyncKeyState): an open DC window counts only while this process has the foreground,
    // or a background game would act on keys meant for the game in front.
    DWORD foreground_pid = 0;
    if (foreground_hwnd != nullptr) GetWindowThreadProcessId(foreground_hwnd, &foreground_pid);
    bool is_ui_open = settings::g_mainTabSettings.show_display_commander_ui.GetValue()
                      && foreground_pid == GetCurrentProcessId();
    bool allow_hotkeys = is_game_in_foreground || is_ui_open;

    // Update debug info
    g_hotkey_debug_info.game_hwnd = game_hwnd;
    g_hotkey_debug_info.game_hwnd_valid = (game_hwnd != nullptr);
    g_hotkey_debug_info.current_foreground_hwnd = foreground_hwnd;
    g_hotkey_debug_info.game_in_foreground = is_game_in_foreground;
    g_hotkey_debug_info.ui_open = is_ui_open;

    static auto last_foreground_time_ns = utils::get_now_ns();
    if (is_game_in_foreground) {
        last_foreground_time_ns = now_ns;
    }

    // Successfully passed all checks - update successful call time
    g_hotkey_debug_info.last_successful_call_time_ns = now_ns;
    g_hotkey_debug_info.last_block_reason = "";

    // Win+Down / Win+Up / Win+Left / Win+Right are handled by configurable hotkeys (see definitions with id win_down,
    // win_up, win_left, win_right) and processed in the generic loop below.

    // Allow hotkeys if game in foreground or overlay UI open
    if (!allow_hotkeys) {
        // Win+Up (restore) grace: allow for a short time after leaving foreground (fixed to 1s).
        // Use the configured Win+Up hotkey (may be remapped in Hotkeys tab).
        int grace_sec = settings::g_advancedTabSettings.win_up_grace_seconds.GetValue();
        bool grace_ok =
            (grace_sec >= 61)
            || (grace_sec > 0 && last_foreground_time_ns != 0
                && (now_ns - last_foreground_time_ns <= static_cast<LONGLONG>(grace_sec) * utils::SEC_TO_NS));
        for (const auto& def : g_hotkey_definitions) {
            if (def.id == "win_up" && def.parsed.IsValid() && HotkeyMatchesCurrentState(def.parsed) && grace_ok
                && game_hwnd != nullptr && !display_commanderhooks::WindowHasBorder(game_hwnd)) {
                ShowWindow_Direct(game_hwnd, SW_RESTORE);
                break;
            }
        }
        if (game_hwnd == nullptr) {
            g_hotkey_debug_info.last_block_reason = "No game window detected (swapchain not initialized)";
        } else {
            g_hotkey_debug_info.last_block_reason = "Game not in foreground and UI not open";
        }
        return;
    }

    // Process each hotkey definition
    for (size_t i = 0; i < g_hotkey_definitions.size(); ++i) {
        auto& def = g_hotkey_definitions[i];
        bool skip_module_hotkey = false;
        for (const ModuleHotkeyBinding& binding : g_module_hotkey_bindings) {
            if (binding.definition_index == i && !modules::IsModuleEnabled(binding.module_id)) {
                skip_module_hotkey = true;
                break;
            }
        }
        if (skip_module_hotkey) {
            continue;
        }

        if (!def.parsed.IsValid() || def.parsed.IsEmpty()) {
            continue;
        }

        const auto& hotkey = def.parsed;

        // Check if the key was pressed
        bool key_pressed = display_commanderhooks::keyboard_tracker::IsKeyPressed(hotkey.key_code);
        if (!key_pressed) {
            continue;
        }

        // Check modifier states (must match exactly - if hotkey requires modifier, it must be pressed; if not, it must
        // not be pressed)
        bool ctrl_down = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_CONTROL);
        bool shift_down = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_SHIFT);
        bool alt_down = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_MENU);
        bool win_down = display_commanderhooks::keyboard_tracker::IsKeyDown(VK_LWIN)
                        || display_commanderhooks::keyboard_tracker::IsKeyDown(VK_RWIN);

        // Check if modifiers match exactly
        if (hotkey.ctrl != ctrl_down) continue;
        if (hotkey.shift != shift_down) continue;
        if (hotkey.alt != alt_down) continue;
        if (hotkey.win != win_down) continue;

        // All conditions met - execute the action
        if (def.action) {
            def.action();
        }
    }
}

}  // namespace ui::new_ui
