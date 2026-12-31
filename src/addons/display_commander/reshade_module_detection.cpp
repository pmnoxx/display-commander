// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "reshade_module_detection.hpp"

#include "utils/logging.hpp"
#include "utils/string_utils.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows>
#include <psapi.h>
#include <winver.h>

namespace {
// 6.6.0 is the first one with the add-on API that Display Commander uses.
bool IsNewEnough(const std::string& version) {
    int major = 0;
    int minor = 0;
    sscanf_s(version.c_str(), "%d.%d", &major, &minor);
    return major > 6 || (major == 6 && minor >= 6);
}

// "6.9.1.1", or empty if the file has no version.
std::string FileVersion(const wchar_t* path) {
    DWORD unused = 0;
    std::vector<uint8_t> data(GetFileVersionInfoSizeW(path, &unused));
    VS_FIXEDFILEINFO* info = nullptr;
    UINT size = 0;
    if (data.empty() || GetFileVersionInfoW(path, 0, static_cast<DWORD>(data.size()), data.data()) == 0
        || VerQueryValueW(data.data(), L"\\", reinterpret_cast<LPVOID*>(&info), &size) == 0 || info == nullptr) {
        return {};
    }
    char text[64];
    snprintf(text, sizeof(text), "%hu.%hu.%hu.%hu", HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS),
             HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
    return text;
}
}  // namespace

ReShadeDetectionDebugInfo g_reshade_debug_info;

void DetectMultipleReShadeVersions() {
    g_reshade_debug_info = ReShadeDetectionDebugInfo();
    HMODULE modules[1024];
    DWORD num_modules = 0;
    if (K32EnumProcessModules(GetCurrentProcess(), modules, sizeof(modules), &num_modules) == 0) {
        LogWarn("Failed to enumerate process modules: %lu", GetLastError());
        return;
    }
    num_modules = (std::min)(num_modules, static_cast<DWORD>(sizeof(modules))) / sizeof(HMODULE);
    for (DWORD i = 0; i < num_modules; ++i) {
        HMODULE module = modules[i];
        // Display Commander itself exports ReShadeRegisterAddon too (for MFG Unlocker).
        if (module == nullptr || GetProcAddress(module, "GetDisplayCommanderState") != nullptr
            || GetProcAddress(module, "ReShadeRegisterAddon") == nullptr
            || GetProcAddress(module, "ReShadeUnregisterAddon") == nullptr) {
            continue;
        }
        wchar_t path[MAX_PATH] = {};
        GetModuleFileNameW(module, path, MAX_PATH);
        ReShadeModuleInfo info;
        info.handle = module;
        info.version = FileVersion(path);
        LogInfo("ReShade module 0x%p, version %s: %s", module, info.version.empty() ? "unknown" : info.version.c_str(),
                display_commander::utils::WideToUtf8(path).c_str());
        g_reshade_debug_info.modules.push_back(info);
    }
    if (g_reshade_debug_info.modules.size() > 1) {
        LogWarn("%zu ReShade modules are loaded. This may cause conflicts, only the first one is used.",
                g_reshade_debug_info.modules.size());
    }
}

void WarnIfReShadeIsTooOld() {
    DetectMultipleReShadeVersions();
    std::string versions;
    for (const ReShadeModuleInfo& module : g_reshade_debug_info.modules) {
        if (module.version.empty() || IsNewEnough(module.version)) {
            return;
        }
        versions += (versions.empty() ? "" : ", ") + module.version;
    }
    if (versions.empty()) {
        return;
    }
    const std::string text = "Display Commander needs ReShade 6.6.2 or newer. This game uses ReShade " + versions
                             + ".\n\nGet the latest version from https://reshade.me and install it for this game again.";
    MessageBoxA(nullptr, text.c_str(), "Display Commander - ReShade is too old", MB_OK | MB_ICONWARNING | MB_TOPMOST);
}
