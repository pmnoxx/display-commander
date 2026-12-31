
#include "hotkeys_file.hpp"
#include "../utils/general_utils.hpp"
#include "../utils/logging.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include "../utils/string_utils.hpp"
#include "../utils/symlink_safe_file.hpp"
#include "toml_line_parser.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

#include <windows.h>

namespace display_commander::config {

namespace {

const char* const HOTKEY_KEYS[] = {
    "EnableHotkeys",
    "HotkeyMuteUnmute",
    "HotkeyTimeslowdown",
    "HotkeyAdhdToggle",
    "HotkeyInputBlocking",
    "HotkeyDisplayCommanderUi",
    "HotkeyPerformanceOverlay",
    "HotkeyVolumeUp",
    "HotkeyVolumeDown",
    "HotkeySystemVolumeUp",
    "HotkeySystemVolumeDown",
    "HotkeyWinDown",
    "HotkeyWinUp",
    "HotkeyWinLeft",
    "HotkeyWinRight",
    "HotkeyMoveToPrimary",
    "HotkeyMoveToSecondary",
};
// Where the hotkeys of the Audio module were before it had its own; read while the new one is not set.
const char* const AUDIO_HOTKEYS[][2] = {
    {"ModuleHotkey_audio_mute_unmute", "HotkeyMuteUnmute"},
    {"ModuleHotkey_audio_volume_up", "HotkeyVolumeUp"},
    {"ModuleHotkey_audio_volume_down", "HotkeyVolumeDown"},
    {"ModuleHotkey_audio_system_volume_up", "HotkeySystemVolumeUp"},
    {"ModuleHotkey_audio_system_volume_down", "HotkeySystemVolumeDown"},
};
constexpr size_t NUM_HOTKEY_KEYS = sizeof(HOTKEY_KEYS) / sizeof(HOTKEY_KEYS[0]);

SRWLOCK g_hotkeys_file_lock = SRWLOCK_INIT;  // For Get- and SetHotkeyValue: the user interface and the monitoring thread
std::map<std::string, std::string> g_hotkeys_cache;
bool g_hotkeys_loaded = false;

// Normalize bool for storage: "true"/"false" -> "1"/"0" for consistency with INI/ReShade
std::string NormalizeBoolValue(const std::string& value) {
    std::string v = value;
    std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (v == "true" || v == "1") return "1";
    if (v == "false" || v == "0") return "0";
    return value;
}

// Helper: migrate hotkey keys from a [DisplayCommander] key-value map into g_hotkeys_cache. Returns count migrated.
static int MigrateHotkeyKeysFromMap(const std::map<std::string, std::string>& kv_map) {
    int migrated = 0;
    for (const auto& [k, v] : kv_map) {
        if (!IsHotkeyConfigKey(k.c_str())) continue;
        std::string val = v;
        if (k == "EnableHotkeys") {
            val = NormalizeBoolValue(v);
        }
        g_hotkeys_cache[k] = val;
        ++migrated;
    }
    return migrated;
}

// One-time migration: when hotkeys.toml doesn't exist, copy hotkey keys from game's DisplayCommander.ini or .toml
void TryMigrateFromGameIni() {
    wchar_t exe_path[MAX_PATH];
    if (GetModuleFileNameW(nullptr, exe_path, MAX_PATH) == 0) return;
    std::filesystem::path exe_dir = std::filesystem::path(exe_path).parent_path();
    std::filesystem::path ini_path = exe_dir / "DisplayCommander.ini";
    std::filesystem::path toml_path = exe_dir / "DisplayCommander.toml";

    // Try .ini first (legacy)
    if (std::filesystem::exists(ini_path)) {
        std::ifstream file(ini_path);
        if (!file.is_open()) return;
        bool in_display_commander = false;
        std::string line;
        int migrated = 0;
        while (std::getline(file, line)) {
            size_t start = line.find_first_not_of(" \t\r\n");
            if (start != std::string::npos) line = line.substr(start);
            line.erase(line.find_last_not_of(" \t\r\n") + 1);
            if (line.empty() || line[0] == ';' || line[0] == '#') continue;
            if (line.front() == '[' && line.back() == ']') {
                std::string section = line.substr(1, line.size() - 2);
                in_display_commander = (section == "DisplayCommander");
                continue;
            }
            if (!in_display_commander) continue;
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string k = line.substr(0, eq);
            std::string v = line.substr(eq + 1);
            k.erase(0, k.find_first_not_of(" \t"));
            k.erase(k.find_last_not_of(" \t") + 1);
            v.erase(0, v.find_first_not_of(" \t"));
            v.erase(v.find_last_not_of(" \t") + 1);
            if (!IsHotkeyConfigKey(k.c_str())) continue;
            if (k == "EnableHotkeys") {
                v = NormalizeBoolValue(v);
            }
            g_hotkeys_cache[k] = v;
            ++migrated;
        }
        if (migrated > 0) {
            LogInfo("Hotkeys: migrated %d keys from %s to hotkeys.toml (shared)", migrated,
                    display_commander::utils::FilesystemPathToUtf8(ini_path).c_str());
            SaveHotkeysFile();
        }
        return;
    }

    // Try .toml (old/current formats were simple [section] + key = "value" lines).
    if (!std::filesystem::exists(toml_path)) return;

    std::ifstream file(toml_path);
    if (!file.is_open()) return;

    bool in_display_commander = false;
    std::map<std::string, std::string> kv_map;
    std::string line;

    while (std::getline(file, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        line = line.substr(start);
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;

        if (line.front() == '[' && line.back() == ']') {
            std::string section = line.substr(1, line.size() - 2);
            in_display_commander = (section == "DisplayCommander");
            continue;
        }

        if (!in_display_commander) continue;

        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string k = line.substr(0, eq);
        std::string v = line.substr(eq + 1);
        k.erase(0, k.find_first_not_of(" \t"));
        k.erase(k.find_last_not_of(" \t") + 1);
        v.erase(0, v.find_first_not_of(" \t"));
        v.erase(v.find_last_not_of(" \t") + 1);

        if (v.size() >= 2
            && ((v.front() == '"' && v.back() == '"') || (v.front() == '\'' && v.back() == '\''))) {
            v = v.substr(1, v.size() - 2);
        }

        kv_map[k] = v;
    }

    int migrated = MigrateHotkeyKeysFromMap(kv_map);
    if (migrated > 0) {
        LogInfo("Hotkeys: migrated %d keys from %s to hotkeys.toml (shared)", migrated,
                display_commander::utils::FilesystemPathToUtf8(toml_path).c_str());
        SaveHotkeysFile();
    }
}

}  // namespace

std::string GetHotkeysFilePath() {
    std::filesystem::path dir = GetDisplayCommanderAppDataFolder();
    if (dir.empty()) return {};
    return display_commander::utils::FilesystemPathToUtf8(dir / "hotkeys.toml");
}

bool IsHotkeyConfigKey(const char* key) {
    if (!key) return false;
    constexpr const char* kModuleHotkeyPrefix = "ModuleHotkey_";
    if (strncmp(key, kModuleHotkeyPrefix, strlen(kModuleHotkeyPrefix)) == 0) {
        return true;
    }
    for (size_t i = 0; i < NUM_HOTKEY_KEYS; ++i) {
        if (strcmp(key, HOTKEY_KEYS[i]) == 0) return true;
    }
    return false;
}

bool LoadHotkeysFile() {
    std::string path = GetHotkeysFilePath();
    if (path.empty()) return false;

    std::filesystem::path dir = display_commander::utils::Utf8ToFilesystemPath(path).parent_path();
    if (!dir.empty() && !std::filesystem::exists(dir)) {
        std::error_code ec;
        if (!std::filesystem::create_directories(dir, ec)) {
            LogError("Hotkeys file: failed to create directory %s: %s",
                     display_commander::utils::FilesystemPathToUtf8(dir).c_str(), ec.message().c_str());
            return false;
        }
    }

    std::ifstream file = display_commander::utils::OpenTextFile(display_commander::utils::Utf8ToFilesystemPath(path));
    if (!file.is_open()) {
        g_hotkeys_loaded = true;
        std::error_code ec;
        if (std::filesystem::exists(display_commander::utils::Utf8ToFilesystemPath(path), ec)) {
            LogWarn("Hotkeys file: failed to read %s", path.c_str());
            return false;
        }
        TryMigrateFromGameIni();  // One-time migration from game's DisplayCommander.ini if it exists
        return true;  // No file yet, use defaults (or migrated cache)
    }

    std::string line;
    bool in_hotkeys = false;
    while (std::getline(file, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        line = line.substr(start);
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        if (line.empty() || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            std::string section = line.substr(1, line.size() - 2);
            in_hotkeys = (section == "hotkeys");
            continue;
        }
        if (!in_hotkeys) continue;
        std::string k, v;
        if (ParseTomlLine(line, k, v)) {
            if (k == "EnableHotkeys") {
                v = NormalizeBoolValue(v);
            }
            g_hotkeys_cache[k] = v;
        }
    }
    g_hotkeys_loaded = true;
    return true;
}

bool SaveHotkeysFile() {
    std::string path = GetHotkeysFilePath();
    if (path.empty()) return false;

    std::filesystem::path dir = display_commander::utils::Utf8ToFilesystemPath(path).parent_path();
    if (!dir.empty() && !std::filesystem::exists(dir)) {
        std::error_code ec;
        if (!std::filesystem::create_directories(dir, ec)) {
            LogError("Hotkeys file: failed to create directory %s: %s",
                     display_commander::utils::FilesystemPathToUtf8(dir).c_str(), ec.message().c_str());
            return false;
        }
    }

    std::ostringstream out;
    out << "[hotkeys]\n";
    for (const auto& kv : g_hotkeys_cache) {
        const std::string& v = kv.second;
        const bool is_bool = kv.first == "EnableHotkeys" && (v == "0" || v == "1");  // "1" is a key too
        if (is_bool) {
            out << kv.first << " = " << (v == "1" ? "true" : "false") << "\n";
        } else {
            out << kv.first << " = \"" << v << "\"\n";
        }
    }

    if (!display_commander::utils::WriteTextFileReplace(display_commander::utils::Utf8ToFilesystemPath(path), out.str(),
                                                        "Hotkeys")) {
        LogError("Hotkeys file: failed to write: %s", path.c_str());
        return false;
    }
    return true;
}

bool GetHotkeyValue(const char* key, std::string& value) {
    if (!key) return false;
    ::utils::SRWLockExclusive lock(g_hotkeys_file_lock);
    if (!g_hotkeys_loaded && !LoadHotkeysFile()) return false;
    auto it = g_hotkeys_cache.find(key);
    if (it == g_hotkeys_cache.end()) {
        for (const auto& [name, old_name] : AUDIO_HOTKEYS) {
            if (strcmp(key, name) == 0) it = g_hotkeys_cache.find(old_name);
        }
    }
    if (it == g_hotkeys_cache.end()) return false;
    value = it->second;
    return true;
}

void SetHotkeyValue(const char* key, const std::string& value) {
    if (!key) return;
    ::utils::SRWLockExclusive lock(g_hotkeys_file_lock);
    // Read again before every save (another running game may have changed the file); never save over a file that
    // cannot be read.
    const bool can_save = LoadHotkeysFile();
    g_hotkeys_cache[key] = value;
    if (can_save) SaveHotkeysFile();
}

}  // namespace display_commander::config
