#include "hotkeys_tab.hpp"
#include "../../adhd_multi_monitor/adhd_simple_api.hpp"
#include "../../config/display_commander_config.hpp"
#include "../../display/display_cache.hpp"
#include "../../globals.hpp"
#include "../../hooks/system/display_settings_hooks.hpp"
#include "../../hooks/windows_hooks/api_hooks.hpp"
#include "../../hooks/windows_hooks/window_proc_hooks.hpp"
#include "../../hooks/windows_hooks/windows_message_hooks.hpp"
#include "../../modules/module_registry.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/hotkeys_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"
#include "../imgui_wrapper_base.hpp"
#include "../ui_colors.hpp"
#include "../ui_display_tab.hpp"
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

// The render thread draws and changes the hotkeys, the monitoring thread rebuilds and reads them.
SRWLOCK g_hotkeys_lock = SRWLOCK_INIT;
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

// The window hotkeys take as the foreground one: the real one, or what the debug pipe fakes ("host focus").
HWND HotkeyForegroundWindow() {
    const int spoof = g_debug_focus_spoof.load(std::memory_order_relaxed);
    if (spoof == 0) return display_commanderhooks::GetForegroundWindow_Direct();
    return spoof == 2 ? nullptr : g_last_swapchain_hwnd.load();
}

bool Toggle(BoolSetting& setting, const char* name) {
    const bool on = !setting.GetValue();
    setting.SetValue(on);
    LogInfo("%s %s via hotkey", name, on ? "enabled" : "disabled");
    return on;
}

// These modes leave the game's window where it is.
bool IsWindowLeftAlone() {
    const WindowMode mode = GetCurrentWindowMode();
    return mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize;
}

// The four hotkeys that move the game to another display. find_display gets the id of the current one.
void MoveToDisplay(const char* hotkey, std::string (*find_display)(const std::string& current_id)) {
    const HWND game_hwnd = g_last_swapchain_hwnd.load();
    if (HotkeyForegroundWindow() != game_hwnd || !display_cache::g_displayCache.IsInitialized()) return;

    auto& selected = settings::g_mainTabSettings.selected_extended_display_device_id;
    const std::string window_id = settings::GetExtendedDisplayDeviceIdFromWindow(game_hwnd);
    const bool left_alone = IsWindowLeftAlone();
    const std::string chosen_id = selected.GetValue();
    const bool moved_to_chosen = !left_alone && ui::FindMonitorIndexByDeviceId(chosen_id) >= 0;
    const std::string new_id = find_display(moved_to_chosen ? chosen_id : window_id);
    if (new_id.empty()) {
        LogInfo("%s: no such display.", hotkey);
        return;
    }
    if (left_alone) {
        if (new_id == window_id) return;  // Already there: no reason to change the window mode
        settings::g_mainTabSettings.window_mode.SetValue(static_cast<int>(WindowMode::kFullscreen));
    }
    selected.SetValue(new_id);
    settings::g_mainTabSettings.target_extended_display_device_id.SetValue(new_id);
    LogInfo("%s: target display set to \"%s\".", hotkey, new_id.c_str());
}

std::string FirstDisplay(bool primary) {
    for (const auto& info : display_cache::g_displayCache.GetDisplayInfoForUI()) {
        if (info.is_primary == primary) return info.extended_device_id;
    }
    return {};
}

// Again once a second: modules can be switched on and off.
void BuildHotkeyDefinitions() {
    constexpr const char* kMoveDescription =
        "While the game is in front. With the window mode \"No changes\" the game becomes borderless fullscreen.";
    auto& settings = settings::g_hotkeysTabSettings;
    g_hotkey_definitions = {
        {"adhd_toggle", "Black curtain (other displays)", "ctrl shift d",
         "Switch the black curtain on the other displays on or off.",
         []() {
             const bool on =
                 Toggle(settings::g_mainTabSettings.adhd_multi_monitor_enabled, "Black curtain (other displays)");
             adhd_multi_monitor::api::SetEnabled(
                 settings::g_mainTabSettings.adhd_single_monitor_enabled_for_game_display.GetValue(), on);
         },
         &settings.hotkey_adhd_toggle},
        {"input_blocking", "Block mouse and keyboard", "",
         "The game gets no mouse and keyboard input until you press the shortcut again.",
         []() {
             const bool on = !s_input_blocking_toggle.load();
             s_input_blocking_toggle.store(on);
             LogInfo("Input Blocking %s via hotkey", on ? "enabled" : "disabled");
         },
         &settings.hotkey_input_blocking},
        {"display_commander_ui", "Open or close Display Commander", "end", "This window.",
         []() { Toggle(settings::g_mainTabSettings.show_display_commander_ui, "Display Commander UI"); },
         &settings.hotkey_display_commander_ui},
        {"performance_overlay", "Show or hide the OSD", "ctrl shift o",
         "The text and graphs that Display Commander draws over the game.",
         []() { Toggle(settings::g_mainTabSettings.show_performance_overlay, "OSD"); },
         &settings.hotkey_performance_overlay},
        {"win_down", "Minimize the game", "win down",
         "Only for games without a window frame, while the game is in front.",
         []() {
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             if (HotkeyForegroundWindow() != game_hwnd || display_commanderhooks::WindowHasBorder(game_hwnd)) return;
             LogInfo("Minimizing the game's window 0x%p via hotkey", game_hwnd);
             ShowWindow_Direct(game_hwnd, SW_MINIMIZE);
         },
         &settings.hotkey_win_down},
        {"win_up", "Restore the minimized game", "win up",
         "Only for games without a window frame, up to one second after the game was in front.",
         []() {
             HWND game_hwnd = g_last_swapchain_hwnd.load();
             if (!display_commanderhooks::IsIconic_direct(game_hwnd)
                 || display_commanderhooks::WindowHasBorder(game_hwnd)) {
                 return;
             }
             ShowWindow_Direct(game_hwnd, SW_RESTORE);
         },
         &settings.hotkey_win_up},
        {"win_left", "Move to the previous display", "win left", kMoveDescription,
         []() {
             MoveToDisplay("Move to the previous display", [](const std::string& current_id) {
                 return display_cache::g_displayCache.GetAdjacentDisplayDeviceId(current_id, true);
             });
         },
         &settings.hotkey_win_left},
        {"win_right", "Move to the next display", "win right", kMoveDescription,
         []() {
             MoveToDisplay("Move to the next display", [](const std::string& current_id) {
                 return display_cache::g_displayCache.GetAdjacentDisplayDeviceId(current_id, false);
             });
         },
         &settings.hotkey_win_right},
        {"move_to_primary", "Move to the primary display", "numpad+", kMoveDescription,
         []() { MoveToDisplay("Move to the primary display", [](const std::string&) { return FirstDisplay(true); }); },
         &settings.hotkey_move_to_primary},
        {"move_to_secondary", "Move to the second display", "numpad-", kMoveDescription,
         []() { MoveToDisplay("Move to the second display", [](const std::string&) { return FirstDisplay(false); }); },
         &settings.hotkey_move_to_secondary}};
    for (HotkeyDefinition& def : g_hotkey_definitions) {
        def.parsed = ParseHotkey(def.setting->GetValue());
    }

    for (const modules::RegisteredModuleHotkey& module_hotkey : modules::GetEnabledModuleHotkeys()) {
        HotkeyDefinition definition{};
        definition.id = "module_" + module_hotkey.module_id + "_" + module_hotkey.spec.id;
        definition.name = module_hotkey.spec.display_name;
        definition.default_shortcut = module_hotkey.spec.default_shortcut;
        definition.description = module_hotkey.spec.description;
        definition.action = module_hotkey.spec.on_trigger_fn;
        definition.config_key = BuildModuleHotkeyConfigKey(module_hotkey.module_id, module_hotkey.spec.id);

        std::string value = definition.default_shortcut;
        display_commander::config::get_config_value("DisplayCommander", definition.config_key.c_str(), value);
        definition.parsed = ParseHotkey(value);
        g_hotkey_definitions.push_back(std::move(definition));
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

std::vector<std::function<void()>> FindPressedHotkeys() {
    if (!s_enable_hotkeys.load()) return {};

    utils::SRWLockExclusive lock(g_hotkeys_lock);
    const LONGLONG now_ns = utils::get_now_ns();
    static LONGLONG s_last_build_ns = 0;
    if (now_ns - s_last_build_ns > utils::SEC_TO_NS) {
        BuildHotkeyDefinitions();
        s_last_build_ns = now_ns;
    }

    ParsedHotkey held;
    held.ctrl = keyboard::IsKeyDown(VK_CONTROL);
    held.shift = keyboard::IsKeyDown(VK_SHIFT);
    held.alt = keyboard::IsKeyDown(VK_MENU);
    held.win = keyboard::IsKeyDown(VK_LWIN) || keyboard::IsKeyDown(VK_RWIN);

    // Keys are read globally (GetAsyncKeyState): an open DC window counts only while this process has the foreground,
    // or a background game would act on keys meant for the game in front.
    const HWND game_hwnd = g_last_swapchain_hwnd.load();
    const HWND foreground_hwnd = HotkeyForegroundWindow();
    DWORD foreground_pid = 0;
    if (foreground_hwnd != nullptr) GetWindowThreadProcessId(foreground_hwnd, &foreground_pid);
    const bool process_in_front = foreground_pid == GetCurrentProcessId();
    const bool game_in_front = game_hwnd != nullptr && foreground_hwnd == game_hwnd;
    static LONGLONG s_last_in_front_ns = 0;
    if (game_in_front) s_last_in_front_ns = now_ns;

    if (!g_capturing_id.empty()) {
        CaptureHotkey(held, process_in_front, now_ns);
        return {};
    }

    if (game_hwnd == nullptr || now_ns - g_text_input_ns.load(std::memory_order_relaxed) < kNotDrawnNs) return {};
    bool only_win_up = false;
    if (!game_in_front && !(process_in_front && settings::g_mainTabSettings.show_display_commander_ui.GetValue())) {
        // "Restore the minimized game" also works shortly after minimizing it, when another window is in front already.
        const int grace_sec = settings::g_advancedTabSettings.win_up_grace_seconds.GetValue();
        only_win_up = grace_sec >= 61 || now_ns - s_last_in_front_ns <= grace_sec * utils::SEC_TO_NS;
        if (!only_win_up) return {};
    }

    std::vector<std::function<void()>> actions;
    for (const HotkeyDefinition& def : g_hotkey_definitions) {
        const ParsedHotkey& hotkey = def.parsed;
        if (!hotkey.IsValid() || !keyboard::IsKeyPressed(hotkey.key_code)) continue;
        // Exactly these modifiers: ctrl+m must not work as m
        if (hotkey.ctrl != held.ctrl || hotkey.shift != held.shift || hotkey.alt != held.alt || hotkey.win != held.win) {
            continue;
        }
        if (!only_win_up || def.id == "win_up") actions.push_back(def.action);
    }
    return actions;
}

}  // namespace

void DrawHotkeysTab(display_commander::ui::IImGuiWrapper& imgui) {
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

    if (!settings.enable_hotkeys.GetValue()) return;

    utils::SRWLockExclusive lock(g_hotkeys_lock);
    const LONGLONG now_ns = utils::get_now_ns();
    if (now_ns - g_tab_drawn_ns > kNotDrawnNs) g_editing_id.clear();  // The window was closed meanwhile
    g_tab_drawn_ns = now_ns;

    imgui.TextColored(ui::colors::TEXT_DIMMED, "Click a shortcut, then press the new keys. Esc cancels.");
    imgui.Spacing();
    if (imgui.BeginTable("HotkeysTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        // Shares of the width: fixed ones cut off the last column with a small font.
        imgui.TableSetupColumn("Hotkey", ImGuiTableColumnFlags_WidthStretch, 4.0f);
        imgui.TableSetupColumn("Shortcut", ImGuiTableColumnFlags_WidthStretch, 3.0f);
        imgui.TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.0f);
        imgui.TableHeadersRow();
        for (HotkeyDefinition& def : g_hotkey_definitions) {
            DrawHotkeyEntry(imgui, def);
        }
        imgui.EndTable();
    }
}

void NoteHotkeysTextInput() { g_text_input_ns.store(utils::get_now_ns(), std::memory_order_relaxed); }

// The actions run without the lock: some wait for the thread that draws.
void ProcessHotkeys() {
    for (const auto& action : FindPressedHotkeys()) {
        action();
    }
}

}  // namespace ui::new_ui
