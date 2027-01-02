#include "loadlibrary_hooks.hpp"
#include <MinHook.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <iomanip>
#include <optional>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include "../globals.hpp"
#include "../features/smooth_motion/smooth_motion.hpp"
#include "../settings/streamline_tab_settings.hpp"
#include "../utils/detour_call_tracker.hpp"
#include "../utils/general_utils.hpp"  // GetDefaultDlssOverrideFolder, GetCallingDLL
#include "../utils/logging.hpp"
#include "../utils/timing.hpp"
#include "hook_suppression_manager.hpp"
#include "nvidia/dlss_bin_module_identification.hpp"
#include "nvidia/ngx_hooks.hpp"
#include "nvidia/nvapi_hooks.hpp"
#include "nvidia/pclstats_etw_hooks.hpp"
#include "nvidia/streamline_hooks.hpp"
#include "opengl/opengl_hooks.hpp"
#include "../modules/module_registry.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include "vulkan/nvlowlatencyvk_hooks.hpp"
#include "vulkan/vulkan_loader_hooks.hpp"

#include <reshade.hpp>

namespace display_commanderhooks {

// Returns true if path or filename contains "renodx" (case-insensitive) but not "renodx-devkit". Used to detect RenoDX
// game addons.
static bool IsRenoDxAddonPath(const std::wstring& path_or_name) {
    std::filesystem::path p(path_or_name);
    std::wstring filename = p.filename().wstring();
    std::transform(filename.begin(), filename.end(), filename.begin(), ::towlower);
    if (filename.find(L"renodx") == std::wstring::npos) return false;
    if (filename.find(L"renodx-devkit") != std::wstring::npos) return false;
    return true;
}

static void OnRenoDxAddonLoaded() {
    g_is_renodx_loaded.store(true, std::memory_order_relaxed);
}

// Helper function to check if a DLL should be overridden and get the override path (per-DLL checkbox + subfolder)
std::wstring GetDLSSOverridePath(const std::wstring& dll_path) {
    if (!settings::g_streamlineTabSettings.dlss_override_enabled.GetValue()) {
        return L"";
    }

    std::filesystem::path path(dll_path);
    std::wstring filename = path.filename().wstring();
    std::transform(filename.begin(), filename.end(), filename.begin(), ::towlower);

    std::string subfolder;
    bool enabled = false;
    if (filename == L"nvngx_dlss.dll") {
        enabled = settings::g_streamlineTabSettings.dlss_override_dlss.GetValue();
        subfolder = settings::g_streamlineTabSettings.dlss_override_subfolder.GetValue();
    } else if (filename == L"nvngx_dlssd.dll") {
        // D = denoiser (RR)
        enabled = settings::g_streamlineTabSettings.dlss_override_dlss_rr.GetValue();
        subfolder = settings::g_streamlineTabSettings.dlss_override_subfolder_dlssd.GetValue();
    } else if (filename == L"nvngx_dlssg.dll") {
        // G = generation (FG)
        enabled = settings::g_streamlineTabSettings.dlss_override_dlss_fg.GetValue();
        subfolder = settings::g_streamlineTabSettings.dlss_override_subfolder_dlssg.GetValue();
    } else {
        return L"";
    }

    if (!enabled) {
        return L"";
    }
    std::filesystem::path primary_dir = GetEffectiveDefaultDlssOverrideFolder(subfolder);
    if (primary_dir.empty()) {
        return L"";
    }
    std::filesystem::path primary_file = primary_dir / std::filesystem::path(filename);
    if (std::filesystem::exists(primary_file)) {
        return primary_file.wstring();
    }
    return primary_file.wstring();
}

// Original function pointers
LoadLibraryA_pfn LoadLibraryA_Original = nullptr;
LoadLibraryW_pfn LoadLibraryW_Original = nullptr;
LoadLibraryExA_pfn LoadLibraryExA_Original = nullptr;
LoadLibraryExW_pfn LoadLibraryExW_Original = nullptr;
LoadPackagedLibrary_pfn LoadPackagedLibrary_Original = nullptr;
FreeLibrary_pfn FreeLibrary_Original = nullptr;
FreeLibraryAndExitThread_pfn FreeLibraryAndExitThread_Original = nullptr;

// LoadPackagedLibrary is resolved at runtime (Windows 8+); store target for Uninstall.
static LPVOID g_LoadPackagedLibrary_target = nullptr;

// LdrLoadDll (ntdll) - resolved at runtime; store target for Uninstall.
LdrLoadDll_pfn LdrLoadDll_Original = nullptr;
static LPVOID g_LdrLoadDll_target = nullptr;

// UNICODE_STRING layout (ntdll) for parsing DllName in LdrLoadDll_Detour
struct UnicodeStringNtdll {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
};
static constexpr LONG STATUS_ACCESS_DENIED_NT = 0xC0000022L;

// GetModuleHandle / GetModuleHandleEx (for DLSS override: return override module so hooks and version reporting use it)
using GetModuleHandleW_pfn = HMODULE(WINAPI*)(LPCWSTR);
using GetModuleHandleA_pfn = HMODULE(WINAPI*)(LPCSTR);
using GetModuleHandleExW_pfn = BOOL(WINAPI*)(DWORD, LPCWSTR, HMODULE*);
using GetModuleHandleExA_pfn = BOOL(WINAPI*)(DWORD, LPCSTR, HMODULE*);
static GetModuleHandleW_pfn GetModuleHandleW_Original = nullptr;
static GetModuleHandleA_pfn GetModuleHandleA_Original = nullptr;
static GetModuleHandleExW_pfn GetModuleHandleExW_Original = nullptr;
static GetModuleHandleExA_pfn GetModuleHandleExA_Original = nullptr;

// DLSS override: logical module name (lowercase) -> HMODULE we loaded via redirect (so GetModuleHandle returns this)
static std::unordered_map<std::wstring, HMODULE> g_dlss_override_handles;

static const wchar_t* k_dlss_dll_names[] = {L"nvngx_dlss.dll", L"nvngx_dlssd.dll", L"nvngx_dlssg.dll"};

static std::wstring ToLowerModuleName(LPCWSTR name) {
    if (!name || !*name) return std::wstring();
    std::wstring s = std::filesystem::path(name).filename().wstring();
    std::transform(s.begin(), s.end(), s.begin(), ::towlower);
    return s;
}

static std::wstring FileNameToWide(LPCSTR name) {
    const UINT code_page = AreFileApisANSI() ? CP_ACP : CP_OEMCP;
    const int size = name != nullptr ? MultiByteToWideChar(code_page, 0, name, -1, nullptr, 0) : 0;
    if (size <= 1) return {};
    std::wstring wide(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(code_page, 0, name, -1, wide.data(), size);
    wide.pop_back();  // the terminating 0
    return wide;
}

static std::wstring ToLowerModuleName(LPCSTR name) { return ToLowerModuleName(FileNameToWide(name).c_str()); }

static bool IsDlssOverrideDllName(const std::wstring& lowerName) {
    for (const wchar_t* dll : k_dlss_dll_names) {
        std::wstring lower(dll);
        std::transform(lower.begin(), lower.end(), lower.begin(), ::towlower);
        if (lowerName == lower) return true;
    }
    return false;
}

// Keep DLL load logs concise: emit only for allowlisted module names.
static bool ShouldLogWhitelistedDllLoad(const std::wstring& dll_path_or_name) {
    if (dll_path_or_name.empty()) return false;

    std::wstring lower = std::filesystem::path(dll_path_or_name).filename().wstring();
    if (lower.empty()) lower = dll_path_or_name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::towlower);

    static const std::unordered_set<std::wstring> k_whitelist = {
        L"dxgi.dll",          L"d3d11.dll",           L"d3d12.dll",          L"d3d9.dll",
        L"nvapi64.dll",       L"nvapi.dll",           L"nvngx_dlss.dll",     L"nvngx_dlssd.dll",
        L"nvngx_dlssg.dll",   L"sl.interposer.dll",   L"sl.common.dll",      L"nvpresent64.dll",
        L"nvpresent32.dll",   L"gameoverlayrenderer.dll", L"gameoverlayrenderer64.dll"};

    return k_whitelist.find(lower) != k_whitelist.end();
}

static void RecordDlssOverrideHandle(const std::wstring& logicalName, HMODULE hMod) {
    std::wstring key = ToLowerModuleName(logicalName.c_str());
    if (!IsDlssOverrideDllName(key)) return;
    utils::SRWLockExclusive lock(utils::g_dlss_override_handles_srwlock);
    g_dlss_override_handles[key] = hMod;
}

static HMODULE GetDlssOverrideHandle(const std::wstring& logicalName) {
    std::wstring key = ToLowerModuleName(logicalName.c_str());
    if (!IsDlssOverrideDllName(key)) return nullptr;
    utils::SRWLockShared lock(utils::g_dlss_override_handles_srwlock);
    auto it = g_dlss_override_handles.find(key);
    return (it != g_dlss_override_handles.end()) ? it->second : nullptr;
}

static void RemoveDlssOverrideHandle(HMODULE hMod) {
    if (!hMod) return;
    utils::SRWLockExclusive lock(utils::g_dlss_override_handles_srwlock);
    for (auto it = g_dlss_override_handles.begin(); it != g_dlss_override_handles.end();) {
        if (it->second == hMod)
            it = g_dlss_override_handles.erase(it);
        else
            ++it;
    }
}

// Hook state
std::atomic<bool> g_hooked_before_reshade{false};
static std::atomic<bool> g_loadlibrary_hooks_installed{false};

// Module tracking
static std::vector<ModuleInfo> g_loaded_modules;
static std::unordered_set<HMODULE> g_module_handles;
static std::unordered_set<HMODULE> g_on_module_loaded_seen_handles;

// Display Commander module handle (caller detection for LoadLibrary detours)
static HMODULE g_display_commander_module = nullptr;

// Host-loaded graphics/API libraries (loaded by game/host, not by us). Display names e.g. "dxgi", "d3d11".
static std::set<std::string> g_host_loaded_graphics_apis;

// Graphics API module filenames (lowercase) -> display name for UI. Only these are shown as "loaded by host".
static const std::pair<const wchar_t*, const char*> k_host_graphics_api_list[] = {
    {L"dxgi.dll", "dxgi"},         {L"d3d9.dll", "d3d9"},           {L"d3d10.dll", "d3d10"},
    {L"d3d10_1.dll", "d3d10_1"},   {L"d3d10core.dll", "d3d10core"}, {L"d3d11.dll", "d3d11"},
    {L"d3d12.dll", "d3d12"},       {L"ddraw.dll", "ddraw"},         {L"opengl32.dll", "opengl32"},
    {L"vulkan-1.dll", "vulkan-1"}, {L"libEGL.dll", "libEGL"},       {L"libGLESv2.dll", "libGLESv2"},
};
static std::string GetGraphicsApiDisplayName(const std::wstring& filename_lower) {
    for (const auto& p : k_host_graphics_api_list) {
        std::wstring w(p.first);
        std::transform(w.begin(), w.end(), w.begin(), ::towlower);
        if (filename_lower == w) return std::string(p.second);
    }
    return std::string();
}
// Record a module as "host-loaded" only if caller is not Display Commander and not ReShade.
static void RecordHostLoadedApiIfAppropriate(HMODULE caller_module, const std::wstring& module_name) {
    if (caller_module == g_display_commander_module || caller_module == g_reshade_module) return;
    std::wstring fn = std::filesystem::path(module_name).filename().wstring();
    std::transform(fn.begin(), fn.end(), fn.begin(), ::towlower);
    std::string display = GetGraphicsApiDisplayName(fn);
    if (display.empty()) return;
    utils::SRWLockExclusive lock(utils::g_host_loaded_apis_srwlock);
    g_host_loaded_graphics_apis.insert(display);
}
// When enumerating existing modules we don't have a caller; treat all graphics APIs as host-loaded.
static void RecordHostLoadedApiFromEnum(const std::wstring& module_name) {
    std::wstring fn = std::filesystem::path(module_name).filename().wstring();
    std::transform(fn.begin(), fn.end(), fn.begin(), ::towlower);
    std::string display = GetGraphicsApiDisplayName(fn);
    if (display.empty()) return;
    utils::SRWLockExclusive lock(utils::g_host_loaded_apis_srwlock);
    g_host_loaded_graphics_apis.insert(display);
}

// Helper function to get current timestamp as string
std::string GetCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;

    std::stringstream ss;
    struct tm timeinfo;
    if (localtime_s(&timeinfo, &time_t) == 0) {
        ss << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S");
    } else {
        ss << "0000-00-00 00:00:00";
    }
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

// Helper function to convert wide string to narrow string
std::string WideToNarrow(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

// Caller module path for LoadLibrary/LdrLoadDll log lines (returns "(unknown)" if unavailable).
static std::string GetCallerModulePathForLog(HMODULE h) {
    if (h == nullptr) return "(unknown)";
    WCHAR buf[MAX_PATH] = {};
    if (GetModuleFileNameW(h, buf, MAX_PATH) == 0) return "(unknown)";
    return WideToNarrow(buf);
}

// Helper function to get file time from module
FILETIME GetModuleFileTime(HMODULE hModule) {
    FILETIME ft = {0};
    wchar_t modulePath[MAX_PATH];
    if (GetModuleFileNameW(hModule, modulePath, MAX_PATH)) {
        HANDLE hFile = CreateFileW(modulePath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            GetFileTime(hFile, nullptr, nullptr, &ft);
            CloseHandle(hFile);
        }
    }
    return ft;
}

// Fills ModuleInfo from HMODULE using system calls. Call without holding g_module_srwlock.
static void FillModuleInfoFromHandle(HMODULE hMod, const std::wstring& moduleName, ModuleInfo& out) {
    {
        // Known already: TryAddModuleUnderLock will not use it, and reading the file takes time.
        utils::SRWLockShared lock(utils::g_module_srwlock);
        if (g_module_handles.contains(hMod)) return;
    }
    out.hModule = hMod;
    out.moduleName = moduleName;
    out.loadedBeforeHooks = false;
    wchar_t modulePath[MAX_PATH];
    if (GetModuleFileNameW(hMod, modulePath, MAX_PATH)) {
        out.fullPath = modulePath;
    }
    MODULEINFO modInfo;
    if (GetModuleInformation(GetCurrentProcess(), hMod, &modInfo, sizeof(modInfo))) {
        out.baseAddress = modInfo.lpBaseOfDll;
        out.sizeOfImage = modInfo.SizeOfImage;
        out.entryPoint = modInfo.EntryPoint;
    }
    out.loadTime = GetModuleFileTime(hMod);
}

// Only uses g_module_srwlock; no system calls. Returns true if module was added; sets callback outputs when added.
static bool TryAddModuleUnderLock(HMODULE hMod, ModuleInfo info, std::wstring* out_callback_name,
                                  HMODULE* out_callback_handle) {
    utils::SRWLockExclusive lock(utils::g_module_srwlock);
    if (g_module_handles.find(hMod) != g_module_handles.end()) {
        return false;
    }
    if (out_callback_name != nullptr) {
        *out_callback_name = info.moduleName;
    }
    if (out_callback_handle != nullptr) {
        *out_callback_handle = hMod;
    }
    g_loaded_modules.push_back(std::move(info));
    g_module_handles.insert(hMod);
    return true;
}

// Helper function to extract module name from full path
std::wstring ExtractModuleName(const std::wstring& fullPath) {
    std::filesystem::path path(fullPath);
    return path.filename().wstring();
}

// The caller gets the error of the failed load, whatever our log and clean-up do after it. To be declared first.
struct LoadError {
    DWORD error = 0;
    DWORD Keep() { return error = GetLastError(); }
    ~LoadError() {
        if (error != 0) SetLastError(error);
    }
};

// Opened only for reading: that is no loaded DLL.
static bool IsOnlyForReading(DWORD flags) {
    return (flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) != 0;
}

// Hooked LoadLibraryA function
HMODULE WINAPI LoadLibraryA_Detour(LPCSTR lpLibFileName) {
    CALL_GUARD_NO_TS();
    LoadError load_error;
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    std::string timestamp = GetCurrentTimestamp();
    std::string dll_name = lpLibFileName ? WideToNarrow(FileNameToWide(lpLibFileName)) : "NULL";

    const bool already_loaded = (lpLibFileName && GetModuleHandleA(lpLibFileName) != nullptr);
    if (!already_loaded) {
        LogInfo("[%s] LoadLibraryA called: %s (caller: %s)", timestamp.c_str(), dll_name.c_str(), caller_str.c_str());
    }

    // Check for DLSS override
    std::wstring override_path;
    bool used_dlss_override = false;

    if (lpLibFileName) {
        override_path = GetDLSSOverridePath(FileNameToWide(lpLibFileName));

        if (!override_path.empty()) {
            // Check if override file exists
            if (std::filesystem::exists(override_path)) {
                used_dlss_override = true;
                LogInfo("[%s] DLSS Override: Redirecting %s to %s (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            } else {
                LogInfo("[%s] DLSS Override: Override file not found: %s (caller: %s)", timestamp.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            }
        }
    }

    // Call original function with potentially overridden path
    HMODULE result = used_dlss_override      ? LoadLibraryW_Direct(override_path.c_str())
                     : LoadLibraryA_Original ? LoadLibraryA_Original(lpLibFileName)
                                             : LoadLibraryA(lpLibFileName);

    if (result && used_dlss_override) {
        RecordDlssOverrideHandle(FileNameToWide(lpLibFileName), result);
    }

    if (result) {
        if (!already_loaded) {
            LogInfo("[%s] LoadLibraryA success: %s -> HMODULE: 0x%p (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                    result, caller_str.c_str());
        }

        std::wstring module_name_wide = FileNameToWide(lpLibFileName);
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(result, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        DWORD size_img = moduleInfo.sizeOfImage;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        if (TryAddModuleUnderLock(result, std::move(moduleInfo), &callback_module_name, &callback_hmodule)) {
            LogInfo("Added new module to tracking: %s (0x%p, %u bytes)", dll_name.c_str(), base_addr, size_img);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
        } else if (IsRenoDxAddonPath(module_name_wide)) {
            OnRenoDxAddonLoaded();
        }
    } else {
        const DWORD error = load_error.Keep();
        LogInfo("[%s] LoadLibraryA failed: %s -> Error: %lu (caller: %s)", timestamp.c_str(), dll_name.c_str(), error,
                caller_str.c_str());
    }

    return result;
}

HMODULE WINAPI LoadLibraryW_Direct(LPCWSTR lpLibFileName) {
    CALL_GUARD_NO_TS();
    if (LoadLibraryW_Original) {
        return LoadLibraryW_Original(lpLibFileName);
    }
    return LoadLibraryW(lpLibFileName);
}

// Hooked LoadLibraryW function
HMODULE WINAPI LoadLibraryW_Detour(LPCWSTR lpLibFileName) {
    CALL_GUARD_NO_TS();
    LoadError load_error;
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    std::string timestamp = GetCurrentTimestamp();
    std::string dll_name = lpLibFileName ? WideToNarrow(lpLibFileName) : "NULL";

    const bool already_loaded = (lpLibFileName && GetModuleHandleW(lpLibFileName) != nullptr);
    // Check for DLSS override
    LPCWSTR actual_lib_file_name = lpLibFileName;
    std::wstring override_path;

    if (lpLibFileName) {
        std::wstring w_dll_name = lpLibFileName;
        override_path = GetDLSSOverridePath(w_dll_name);

        if (!override_path.empty()) {
            // Check if override file exists
            if (std::filesystem::exists(override_path)) {
                actual_lib_file_name = override_path.c_str();
                LogInfo("[%s] DLSS Override: Redirecting %s to %s (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            } else {
                LogInfo("[%s] DLSS Override: Override file not found: %s (caller: %s)", timestamp.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            }
        }
    }

    // Call original function with potentially overridden path
    HMODULE result =
        LoadLibraryW_Original ? LoadLibraryW_Original(actual_lib_file_name) : LoadLibraryW(actual_lib_file_name);

    if (result && !override_path.empty() && std::filesystem::exists(override_path)) {
        RecordDlssOverrideHandle(lpLibFileName, result);
    }

    if (result) {

        std::wstring module_name_wide = lpLibFileName;
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(result, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        DWORD size_img = moduleInfo.sizeOfImage;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        if (TryAddModuleUnderLock(result, std::move(moduleInfo), &callback_module_name, &callback_hmodule)) {
            LogInfo("Added new module to tracking: %s (0x%p, %u bytes)", dll_name.c_str(), base_addr, size_img);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
        } else if (IsRenoDxAddonPath(module_name_wide)) {
            OnRenoDxAddonLoaded();
        }
    } else {
        const DWORD error = load_error.Keep();
        LogInfo("[%s] LoadLibraryW failed: %s -> Error: %lu (caller: %s)", timestamp.c_str(), dll_name.c_str(), error,
                caller_str.c_str());
    }

    return result;
}

// Hooked LoadLibraryExA function
HMODULE WINAPI LoadLibraryExA_Detour(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    CALL_GUARD_NO_TS();
    if (IsOnlyForReading(dwFlags)) {
        return LoadLibraryExA_Original ? LoadLibraryExA_Original(lpLibFileName, hFile, dwFlags)
                                       : LoadLibraryExA(lpLibFileName, hFile, dwFlags);
    }
    LoadError load_error;
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    std::string timestamp = GetCurrentTimestamp();
    std::string dll_name = lpLibFileName ? WideToNarrow(FileNameToWide(lpLibFileName)) : "NULL";


    // Check for DLSS override
    std::wstring override_path;
    bool used_dlss_override_exa = false;

    if (lpLibFileName) {
        override_path = GetDLSSOverridePath(FileNameToWide(lpLibFileName));

        if (!override_path.empty()) {
            // Check if override file exists
            if (std::filesystem::exists(override_path)) {
                used_dlss_override_exa = true;
                LogInfo("[%s] DLSS Override: Redirecting %s to %s (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            } else {
                LogInfo("[%s] DLSS Override: Override file not found: %s (caller: %s)", timestamp.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            }
        }
    }

    // Call original function with potentially overridden path
    HMODULE result = used_dlss_override_exa && LoadLibraryExW_Original
                         ? LoadLibraryExW_Original(override_path.c_str(), hFile, dwFlags)
                     : LoadLibraryExA_Original ? LoadLibraryExA_Original(lpLibFileName, hFile, dwFlags)
                                               : LoadLibraryExA(lpLibFileName, hFile, dwFlags);

    if (result && used_dlss_override_exa) {
        RecordDlssOverrideHandle(FileNameToWide(lpLibFileName), result);
    }

    if (result) {
        LogInfo("[%s] LoadLibraryExA success: %s -> HMODULE: 0x%p (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                result, caller_str.c_str());

        std::wstring module_name_wide = FileNameToWide(lpLibFileName);
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(result, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        DWORD size_img = moduleInfo.sizeOfImage;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        if (TryAddModuleUnderLock(result, std::move(moduleInfo), &callback_module_name, &callback_hmodule)) {
            LogInfo("Added new module to tracking: %s (0x%p, %u bytes)", dll_name.c_str(), base_addr, size_img);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
        } else if (IsRenoDxAddonPath(module_name_wide)) {
            OnRenoDxAddonLoaded();
        }
    } else {
        const DWORD error = load_error.Keep();
        LogInfo("[%s] LoadLibraryExA failed: %s -> Error: %lu (caller: %s)", timestamp.c_str(), dll_name.c_str(), error,
                caller_str.c_str());
    }

    return result;
}

// Hooked LoadLibraryExW function
HMODULE WINAPI LoadLibraryExW_Detour(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    CALL_GUARD_NO_TS();
    if (IsOnlyForReading(dwFlags)) {
        return LoadLibraryExW_Original ? LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags)
                                       : LoadLibraryExW(lpLibFileName, hFile, dwFlags);
    }
    LoadError load_error;
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    std::string timestamp = GetCurrentTimestamp();
    std::string dll_name = lpLibFileName ? WideToNarrow(lpLibFileName) : "NULL";

    const bool should_log = lpLibFileName != nullptr && ShouldLogWhitelistedDllLoad(lpLibFileName);
    if (should_log) {
        LogInfo("[%s] LoadLibraryExW called: %s, hFile: 0x%p, dwFlags: 0x%08X (caller: %s)", timestamp.c_str(),
                dll_name.c_str(), hFile, dwFlags, caller_str.c_str());
    }

    // Check for DLSS override
    LPCWSTR actual_lib_file_name = lpLibFileName;
    std::wstring override_path;

    if (lpLibFileName) {
        std::wstring w_dll_name = lpLibFileName;
        override_path = GetDLSSOverridePath(w_dll_name);

        if (!override_path.empty()) {
            // Check if override file exists
            if (std::filesystem::exists(override_path)) {
                actual_lib_file_name = override_path.c_str();
                LogInfo("[%s] DLSS Override: Redirecting %s to %s (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            } else {
                LogInfo("[%s] DLSS Override: Override file not found: %s (caller: %s)", timestamp.c_str(),
                        WideToNarrow(override_path).c_str(), caller_str.c_str());
            }
        }
    }

    // Call original function with potentially overridden path
    HMODULE result = LoadLibraryExW_Original ? LoadLibraryExW_Original(actual_lib_file_name, hFile, dwFlags)
                                             : LoadLibraryExW(actual_lib_file_name, hFile, dwFlags);

    if (result && !override_path.empty() && std::filesystem::exists(override_path)) {
        RecordDlssOverrideHandle(lpLibFileName, result);
    }

    if (result) {
        if (should_log) {
            LogInfo("[%s] LoadLibraryExW success: %s -> HMODULE: 0x%p (caller: %s)", timestamp.c_str(),
                    dll_name.c_str(), result, caller_str.c_str());
        }

        std::wstring module_name_wide = lpLibFileName ? lpLibFileName : L"Unknown";
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(result, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        DWORD size_img = moduleInfo.sizeOfImage;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        if (TryAddModuleUnderLock(result, std::move(moduleInfo), &callback_module_name, &callback_hmodule)) {
            LogInfo("Added new module to tracking: %s (0x%p, %u bytes)", dll_name.c_str(), base_addr, size_img);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
        } else if (IsRenoDxAddonPath(module_name_wide)) {
            OnRenoDxAddonLoaded();
        }
    } else {
        const DWORD error = load_error.Keep();
        if (should_log) {
            LogInfo("[%s] LoadLibraryExW failed: %s -> Error: %lu (caller: %s)", timestamp.c_str(), dll_name.c_str(),
                    error, caller_str.c_str());
        }
    }

    return result;
}

#if 0
// Hooked LoadPackagedLibrary (Windows 8+; UWP packaged apps). Same blocking/tracking as LoadLibraryW; no DLSS path
// override (package full name is not a file path).
HMODULE WINAPI LoadPackagedLibrary_Detour(LPCWSTR lpwszPackageFullName, DWORD Reserved) {
    CALL_GUARD_NO_TS();
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    std::string timestamp = GetCurrentTimestamp();
    std::string name_str = lpwszPackageFullName ? WideToNarrow(lpwszPackageFullName) : "NULL";

    LogInfo("[%s] LoadPackagedLibrary called: %s, Reserved: 0x%08X (caller: %s)", timestamp.c_str(), name_str.c_str(),
            Reserved, caller_str.c_str());

    // Original is always set when this hook is installed; no fallback (API resolved at install time).
    HMODULE result =
        LoadPackagedLibrary_Original ? LoadPackagedLibrary_Original(lpwszPackageFullName, Reserved) : nullptr;

    if (result) {
        LogInfo("[%s] LoadPackagedLibrary success: %s -> HMODULE: 0x%p (caller: %s)", timestamp.c_str(),
                name_str.c_str(), result, caller_str.c_str());
        std::wstring module_name_wide(name_str.begin(), name_str.end());
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(result, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        if (TryAddModuleUnderLock(result, std::move(moduleInfo), &callback_module_name, &callback_hmodule)) {
            LogInfo("Added new module to tracking (LoadPackagedLibrary): %s (0x%p)", name_str.c_str(), base_addr);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
        }
    } else {
        DWORD error = GetLastError();
        LogInfo("[%s] LoadPackagedLibrary failed: %s -> Error: %lu (caller: %s)", timestamp.c_str(), name_str.c_str(),
                error, caller_str.c_str());
    }

    return result;
}

#endif
// Hooked LdrLoadDll (ntdll). Catches loads that bypass kernel32 (e.g. direct ntdll calls). Blocking + tracking only
// (no DLSS path override from this path).
/*
causes crashes in ForzaHorizon5
LONG NTAPI LdrLoadDll_Detour(PWSTR DllPath, PULONG DllCharacteristics, const void* DllName, PVOID* DllHandle) {
    CALL_GUARD_NO_TS();
    const HMODULE load_caller = GetCallingDLL();
    const std::string caller_str = GetCallerModulePathForLog(load_caller);
    const auto* name = static_cast<const UnicodeStringNtdll*>(DllName);
    std::wstring dll_name_wide;
    if (name != nullptr && name->Buffer != nullptr && name->Length > 0) {
        size_t char_count = name->Length / sizeof(wchar_t);
        dll_name_wide.assign(name->Buffer, char_count);
    }
    std::string dll_name = WideToNarrow(dll_name_wide);
    std::string timestamp = GetCurrentTimestamp();
    const bool should_log = ShouldLogWhitelistedDllLoad(dll_name_wide);
    // Only log "called" when the library is not already in our tracked set (avoids spam for e.g. gdi32.dll)
    const bool already_loaded = !dll_name_wide.empty() && IsModuleLoaded(dll_name_wide);
    if (should_log && !already_loaded) {
        LogInfo("[%s] LdrLoadDll called: %s (caller: %s)", timestamp.c_str(),
                dll_name.empty() ? "(no name)" : dll_name.c_str(), caller_str.c_str());
    }

    if (!LdrLoadDll_Original || DllHandle == nullptr) {
        return STATUS_ACCESS_DENIED_NT;
    }
    LONG status = LdrLoadDll_Original(DllPath, DllCharacteristics, DllName, DllHandle);
    PVOID base = *DllHandle;

    if (status == 0 && base != nullptr) {
        HMODULE hMod = static_cast<HMODULE>(base);
        std::wstring module_name_wide = dll_name_wide.empty() ? L"Unknown" : dll_name_wide;
        ModuleInfo moduleInfo;
        FillModuleInfoFromHandle(hMod, module_name_wide, moduleInfo);
        LPVOID base_addr = moduleInfo.baseAddress;
        std::wstring callback_module_name;
        HMODULE callback_hmodule = nullptr;
        const bool added = TryAddModuleUnderLock(hMod, std::move(moduleInfo), &callback_module_name, &callback_hmodule);
        if (added) {
            LogInfo("Added new module to tracking (LdrLoadDll): %s (0x%p)",
                    dll_name.empty() ? "Unknown" : dll_name.c_str(), base_addr);
            RecordHostLoadedApiIfAppropriate(load_caller, callback_module_name);
            OnModuleLoaded(callback_module_name, callback_hmodule);
            if (should_log) {
                LogInfo("[%s] LdrLoadDll success: %s -> 0x%p (caller: %s)", timestamp.c_str(),
                        dll_name.empty() ? "(no name)" : dll_name.c_str(), base, caller_str.c_str());
            }
        }
    } else if (status != 0) {
        if (should_log) {
            LogInfo("[%s] LdrLoadDll failed: %s -> NTSTATUS 0x%08lX (caller: %s)", timestamp.c_str(),
                    dll_name.empty() ? "(no name)" : dll_name.c_str(), static_cast<unsigned long>(status),
                    caller_str.c_str());
        }
    }

    return status;
}
*/

// Hooked GetModuleHandleW: return DLSS override module when we loaded it via redirect (so hooks and version use it)
HMODULE WINAPI GetModuleHandleW_Detour(LPCWSTR lpModuleName) {
    CALL_GUARD_NO_TS();
    HMODULE override_handle = GetDlssOverrideHandle(lpModuleName ? lpModuleName : L"");
    if (override_handle != nullptr) {
        return override_handle;
    }
    return GetModuleHandleW_Original ? GetModuleHandleW_Original(lpModuleName) : GetModuleHandleW(lpModuleName);
}

// Hooked GetModuleHandleA: same for ANSI
HMODULE WINAPI GetModuleHandleA_Detour(LPCSTR lpModuleName) {
    CALL_GUARD_NO_TS();
    if (lpModuleName && *lpModuleName) {
        std::wstring wkey = ToLowerModuleName(lpModuleName);
        HMODULE override_handle = GetDlssOverrideHandle(wkey);
        if (override_handle != nullptr) {
            return override_handle;
        }
    }
    return GetModuleHandleA_Original ? GetModuleHandleA_Original(lpModuleName) : GetModuleHandleA(lpModuleName);
}

// Hooked GetModuleHandleExW: return override when querying by name (not by FROM_ADDRESS)
BOOL WINAPI GetModuleHandleExW_Detour(DWORD dwFlags, LPCWSTR lpModuleName, HMODULE* phModule) {
    CALL_GUARD_NO_TS();
    constexpr DWORD k_from_address = 0x00000004;  // GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
    if (phModule == nullptr) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    if ((dwFlags & k_from_address) == 0 && lpModuleName && *lpModuleName) {
        HMODULE override_handle = GetDlssOverrideHandle(lpModuleName);
        if (override_handle != nullptr) {
            // By address, so that the reference is counted: the caller gives it back with FreeLibrary.
            dwFlags |= k_from_address;
            lpModuleName = reinterpret_cast<LPCWSTR>(override_handle);
        }
    }
    return GetModuleHandleExW_Original ? GetModuleHandleExW_Original(dwFlags, lpModuleName, phModule)
                                       : GetModuleHandleExW(dwFlags, lpModuleName, phModule);
}

// Hooked GetModuleHandleExA: same for ANSI
BOOL WINAPI GetModuleHandleExA_Detour(DWORD dwFlags, LPCSTR lpModuleName, HMODULE* phModule) {
    CALL_GUARD_NO_TS();
    constexpr DWORD k_from_address = 0x00000004;  // GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
    if (phModule == nullptr) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    if ((dwFlags & k_from_address) == 0 && lpModuleName && *lpModuleName) {
        std::wstring wkey = ToLowerModuleName(lpModuleName);
        HMODULE override_handle = GetDlssOverrideHandle(wkey);
        if (override_handle != nullptr) {
            // By address, so that the reference is counted: the caller gives it back with FreeLibrary.
            dwFlags |= k_from_address;
            lpModuleName = reinterpret_cast<LPCSTR>(override_handle);
        }
    }
    return GetModuleHandleExA_Original ? GetModuleHandleExA_Original(dwFlags, lpModuleName, phModule)
                                       : GetModuleHandleExA(dwFlags, lpModuleName, phModule);
}

// True when caller is ReShade and the handle is the Display Commander addon (used to no-op in FreeLibrary hooks)
static bool IsReshadeTryingToFreeDisplayCommander(HMODULE hLibModule, HMODULE caller_module) {
    HMODULE const reshade = g_reshade_module.load(std::memory_order_relaxed);
    return hLibModule != nullptr && reshade != nullptr && g_display_commander_module != nullptr
           && hLibModule == g_display_commander_module && caller_module == reshade;
}

// Hooked FreeLibrary function
BOOL WINAPI FreeLibrary_Detour(HMODULE hLibModule) {
    CALL_GUARD_NO_TS();

    if (IsReshadeTryingToFreeDisplayCommander(hLibModule, GetCallingDLL())) {
        LogInfo("[FreeLibrary] ReShade unloading Display Commander (0x%p) - unregistering addon and overlays first",
                hLibModule);

        // Wait until ContinuousMonitoring is in its sleep phase so it sees g_reshade_module == nullptr before we return.
        // Not for ever: it may be waiting for the loader lock, which this thread has while ReShade itself is unloaded.
        bool waited = TryAcquireSRWLockExclusive(&utils::g_continuous_monitoring_loop_lock) != FALSE;
        for (int i = 0; !waited && i < 100; ++i) {
            Sleep(10);
            waited = TryAcquireSRWLockExclusive(&utils::g_continuous_monitoring_loop_lock) != FALSE;
        }
        // unregister_addon automatically unregisters all events and overlays registered by this addon
        reshade::unregister_addon(hLibModule);
        g_reshade_module.store(nullptr);
        if (waited) ReleaseSRWLockExclusive(&utils::g_continuous_monitoring_loop_lock);
        LogInfo("[FreeLibrary] ReShade unloaded Display Commander (0x%p)", hLibModule);

        return TRUE;
    }

    // ReShade unloading is detected by the loader's unload notification (OnDllNotification), not here: FreeLibrary
    // returns TRUE whether or not the reference count reached 0.
    BOOL result = FreeLibrary_Original ? FreeLibrary_Original(hLibModule) : FreeLibrary(hLibModule);

    return result;
}

// Hooked FreeLibraryAndExitThread function
VOID WINAPI FreeLibraryAndExitThread_Detour(HMODULE hLibModule, DWORD dwExitCode) {
    // No CALL_GUARD: this function never returns.
    auto caller_module = GetCallingDLL();

    if (IsReshadeTryingToFreeDisplayCommander(hLibModule, caller_module)) {
        LogInfo(
            "FreeLibraryAndExitThread: ReShade unloading Display Commander (0x%p) - unregistering addon and "
            "overlays first",
            hLibModule);
        // unregister_addon automatically unregisters all events and overlays registered by this addon
        reshade::unregister_addon(hLibModule);
    }

    // FreeLibraryAndExitThread only releases one reference (ReShade's worker threads release ReShade this way every
    // time they finish); a real ReShade unload is reported by OnDllNotification.

    // Call original function (this function never returns)
    if (FreeLibraryAndExitThread_Original) {
        FreeLibraryAndExitThread_Original(hLibModule, dwExitCode);
    } else {
        FreeLibraryAndExitThread(hLibModule, dwExitCode);
    }
}

// GetProcAddress hook: log when a caller requests an export from one of our proxy DLLs and it is missing.
using GetProcAddress_pfn = FARPROC(WINAPI*)(HMODULE hModule, LPCSTR lpProcName);
static GetProcAddress_pfn GetProcAddress_Original = nullptr;

// Base names (lowercase) of DLLs we ship as proxies. If GetProcAddress fails for such a module, we log.
static const std::wstring* GetProxyDllNames() {
    static const std::wstring names[] = {
        L"dxgi.dll", L"d3d11.dll", L"d3d12.dll", L"version.dll", L"opengl32.dll", L"dbghelp.dll", L"vulkan-1.dll",
    };
    return names;
}
static constexpr size_t kProxyDllNamesCount = 7;

// Proc names we have already logged for GetProcAddress(our proxy, result found). One log per name.
static std::set<std::string> g_proxy_getproc_logged_names;

static bool IsOurProxyModule(const std::wstring& module_path) {
    std::wstring path_lower = module_path;
    std::transform(path_lower.begin(), path_lower.end(), path_lower.begin(), ::towlower);
    // Don't treat system copies as our proxy (e.g. C:\Windows\System32\dxgi.dll).
    if (path_lower.find(L"\\system32\\") != std::wstring::npos
        || path_lower.find(L"\\syswow64\\") != std::wstring::npos) {
        return false;
    }
    std::filesystem::path p(module_path);
    std::wstring filename = p.filename().wstring();
    std::transform(filename.begin(), filename.end(), filename.begin(), ::towlower);
    const std::wstring* names = GetProxyDllNames();
    for (size_t i = 0; i < kProxyDllNamesCount; ++i) {
        if (filename == names[i]) return true;
    }
    return false;
}

FARPROC WINAPI GetProcAddress_Detour(HMODULE hModule, LPCSTR lpProcName) {
    CALL_GUARD_NO_TS();
    FARPROC result =
        GetProcAddress_Original ? GetProcAddress_Original(hModule, lpProcName) : GetProcAddress(hModule, lpProcName);
    // When someone resolved a proc from our proxy and it was found, log each lpProcName once.
    if (result != nullptr && hModule != nullptr) {
        WCHAR path[MAX_PATH] = {};
        if (GetModuleFileNameW(hModule, path, MAX_PATH) != 0) {
            std::wstring path_str(path);
            if (IsOurProxyModule(path_str)) {
                std::string key;
                if (IS_INTRESOURCE(lpProcName)) {
                    key = "ordinal " + std::to_string(reinterpret_cast<uintptr_t>(lpProcName) & 0xFFFF);
                } else {
                    key = lpProcName;
                }
                {
                    utils::SRWLockExclusive lock(utils::g_proxy_getproc_logged_srwlock);
                    if (g_proxy_getproc_logged_names.insert(key).second) {
                        LogInfo("GetProcAddress(our proxy): %s", key.c_str());
                    }
                }
            }
        }
    }
    if (result != nullptr || lpProcName == nullptr || hModule == nullptr) return result;

    WCHAR path[MAX_PATH] = {};
    if (GetModuleFileNameW(hModule, path, MAX_PATH) == 0) return result;
    std::wstring path_str(path);
    if (!IsOurProxyModule(path_str)) return result;

    // ReShade probes for these in addon DLLs; ignore when our proxy is loaded as e.g. dxgi.dll.
    if (!IS_INTRESOURCE(lpProcName)) {
        const char* name = lpProcName;
        if (strcmp(name, "ReShadeVersion") == 0 || strcmp(name, "ReShadeRegisterAddon") == 0
            || strcmp(name, "ReShadeUnregisterAddon") == 0 || strcmp(name, "AUTHOR") == 0
            || strcmp(name, "WEBSITE") == 0 || strcmp(name, "ISSUES") == 0) {
            return result;
        }
    }

    std::string path_narrow = WideToNarrow(path_str);
    if (IS_INTRESOURCE(lpProcName)) {
        LogError(
            "Proxy DLL missing export: module=%s, ordinal=%u (GetProcAddress returned NULL). Consider adding this "
            "export to the proxy.",
            path_narrow.c_str(), static_cast<unsigned>(reinterpret_cast<uintptr_t>(lpProcName) & 0xFFFF));
    } else {
        LogError(
            "Proxy DLL missing export: module=%s, symbol=%s (GetProcAddress returned NULL). Consider adding this "
            "export to the proxy.",
            path_narrow.c_str(), lpProcName);
    }
    return result;
}

namespace {

// LDR_DLL_LOADED_NOTIFICATION_DATA / LDR_DLL_UNLOADED_NOTIFICATION_DATA (same layout; not in the Windows SDK headers).
struct LdrDllNotificationData {
    ULONG Flags;
    const void* FullDllName;
    const void* BaseDllName;
    void* DllBase;
    ULONG SizeOfImage;
};
using LdrDllNotificationFn = VOID(CALLBACK*)(ULONG reason, const LdrDllNotificationData* data, PVOID context);
using LdrRegisterDllNotificationFn = NTSTATUS(NTAPI*)(ULONG flags, LdrDllNotificationFn callback, PVOID context,
                                                      PVOID* cookie);
using LdrUnregisterDllNotificationFn = NTSTATUS(NTAPI*)(PVOID cookie);
constexpr ULONG kLdrDllNotificationReasonUnloaded = 2;

PVOID g_dll_notification_cookie = nullptr;

// Called by the loader (under the loader lock) when a DLL is really unmapped: FreeLibrary's return value does not say
// whether the reference count reached 0.
VOID CALLBACK OnDllNotification(ULONG reason, const LdrDllNotificationData* data, PVOID context) {
    (void)context;
    if (reason != kLdrDllNotificationReasonUnloaded || data == nullptr) {
        return;
    }
    // An unloaded DLSS override DLL must no longer be returned from GetModuleHandle (only map edits under that lock,
    // so it is safe under the loader lock).
    RemoveDlssOverrideHandle(reinterpret_cast<HMODULE>(data->DllBase));
    HMODULE const reshade = g_reshade_module.load(std::memory_order_acquire);
    if (reshade != nullptr && data->DllBase == reinterpret_cast<void*>(reshade)) {
        OnReshadeUnload();
    }
}

void RegisterDllUnloadNotification() {
    if (g_dll_notification_cookie != nullptr) {
        return;
    }
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto register_fn = ntdll != nullptr ? reinterpret_cast<LdrRegisterDllNotificationFn>(
                                              GetProcAddress(ntdll, "LdrRegisterDllNotification"))
                                        : nullptr;
    if (register_fn == nullptr || register_fn(0, &OnDllNotification, nullptr, &g_dll_notification_cookie) < 0) {
        g_dll_notification_cookie = nullptr;
        LogWarn("LdrRegisterDllNotification unavailable; ReShade unload will not be detected");
    }
}

}  // namespace

void UnregisterDllUnloadNotification() {
    if (g_dll_notification_cookie == nullptr) {
        return;
    }
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto unregister_fn = ntdll != nullptr ? reinterpret_cast<LdrUnregisterDllNotificationFn>(
                                                GetProcAddress(ntdll, "LdrUnregisterDllNotification"))
                                          : nullptr;
    if (unregister_fn != nullptr) {
        unregister_fn(g_dll_notification_cookie);
    }
    g_dll_notification_cookie = nullptr;
}

bool InstallLoadLibraryHooks() {
    RegisterDllUnloadNotification();
    // Initialize MinHook before enumerating modules so that OnModuleLoaded -> InstallNGXHooks (etc.)
    // can use CreateAndEnableHook when _nvngx.dll or other modules are already loaded at startup.
    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::LOADLIBRARY);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("Failed to initialize MinHook for LoadLibrary hooks - Status: %d", init_status);
        if (!EnumerateLoadedModules()) {
            LogError("Failed to enumerate loaded modules, but continuing with hook installation");
        }
        return false;
    }

    if (init_status == MH_ERROR_ALREADY_INITIALIZED) {
        LogInfo("MinHook already initialized, proceeding with LoadLibrary hooks");
    } else {
        LogInfo("MinHook initialized successfully for LoadLibrary hooks");
    }

    if (g_loadlibrary_hooks_installed.load()) {
        if (!EnumerateLoadedModules()) {
            LogError("Failed to enumerate loaded modules, but continuing with hook installation");
        }
        LogInfo("LoadLibrary hooks already installed");
        return true;
    }

    // Our module handle for caller detection (ignore loads where caller is us or ReShade)
    if (g_display_commander_module == nullptr) {
        (void)GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                                 reinterpret_cast<LPCWSTR>(&InstallLoadLibraryHooks), &g_display_commander_module);
    }

    // Check if LoadLibrary hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::LOADLIBRARY)) {
        if (!EnumerateLoadedModules()) {
            LogError("Failed to enumerate loaded modules, but continuing with hook installation");
        }
        LogInfo("LoadLibrary hooks installation suppressed by user setting");
        return false;
    }
    // Hook LoadLibraryA
    if (!CreateAndEnableHook(LoadLibraryA, LoadLibraryA_Detour, (LPVOID*)&LoadLibraryA_Original, "LoadLibraryA")) {
        LogError("Failed to create and enable LoadLibraryA hook");
        return false;
    }

    // Hook LoadLibraryW
    if (!CreateAndEnableHook(LoadLibraryW, LoadLibraryW_Detour, (LPVOID*)&LoadLibraryW_Original, "LoadLibraryW")) {
        LogError("Failed to create and enable LoadLibraryW hook");
        return false;
    }

    // Hook LoadLibraryExA
    if (!CreateAndEnableHook(LoadLibraryExA, LoadLibraryExA_Detour, (LPVOID*)&LoadLibraryExA_Original,
                             "LoadLibraryExA")) {
        LogError("Failed to create and enable LoadLibraryExA hook");
        return false;
    }

    // Hook LoadLibraryExW
    if (!CreateAndEnableHook(LoadLibraryExW, LoadLibraryExW_Detour, (LPVOID*)&LoadLibraryExW_Original,
                             "LoadLibraryExW")) {
        LogError("Failed to create and enable LoadLibraryExW hook");
        return false;
    }


    // Hook GetModuleHandleW / GetModuleHandleA / GetModuleHandleEx (so DLSS override handle is returned for
    // hooks/version)
    if (!CreateAndEnableHook(GetModuleHandleW, GetModuleHandleW_Detour, (LPVOID*)&GetModuleHandleW_Original,
                             "GetModuleHandleW")) {
        LogError("Failed to create and enable GetModuleHandleW hook");
        return false;
    }
    if (!CreateAndEnableHook(GetModuleHandleA, GetModuleHandleA_Detour, (LPVOID*)&GetModuleHandleA_Original,
                             "GetModuleHandleA")) {
        LogError("Failed to create and enable GetModuleHandleA hook");
        return false;
    }
    if (!CreateAndEnableHook(GetModuleHandleExW, GetModuleHandleExW_Detour, (LPVOID*)&GetModuleHandleExW_Original,
                             "GetModuleHandleExW")) {
        LogError("Failed to create and enable GetModuleHandleExW hook");
        return false;
    }
    if (!CreateAndEnableHook(GetModuleHandleExA, GetModuleHandleExA_Detour, (LPVOID*)&GetModuleHandleExA_Original,
                             "GetModuleHandleExA")) {
        LogError("Failed to create and enable GetModuleHandleExA hook");
        return false;
    }

    // Hook FreeLibrary
    if (!CreateAndEnableHook(FreeLibrary, FreeLibrary_Detour, (LPVOID*)&FreeLibrary_Original, "FreeLibrary")) {
        LogError("Failed to create and enable FreeLibrary hook");
        return false;
    }

    // Hook FreeLibraryAndExitThread
    if (!CreateAndEnableHook(FreeLibraryAndExitThread, FreeLibraryAndExitThread_Detour,
                             (LPVOID*)&FreeLibraryAndExitThread_Original, "FreeLibraryAndExitThread")) {
        LogError("Failed to create and enable FreeLibraryAndExitThread hook");
        return false;
    }

    g_loadlibrary_hooks_installed.store(true);
    LogInfo("LoadLibrary hooks installed successfully");

    if (!EnumerateLoadedModules()) {
        LogError("Failed to enumerate loaded modules, but continuing with hook installation");
    }
    // Mark LoadLibrary hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::LOADLIBRARY);

    return true;
}

void UninstallLoadLibraryHooks() {
    if (!g_loadlibrary_hooks_installed.load()) {
        LogInfo("LoadLibrary hooks not installed");
        return;
    }

    // Disable all hooks
    MH_DisableHook(MH_ALL_HOOKS);

    // Remove hooks
    MH_RemoveHook(LoadLibraryA);
    MH_RemoveHook(LoadLibraryW);
    MH_RemoveHook(LoadLibraryExA);
    MH_RemoveHook(LoadLibraryExW);
    if (g_LoadPackagedLibrary_target != nullptr) {
        MH_RemoveHook(g_LoadPackagedLibrary_target);
        g_LoadPackagedLibrary_target = nullptr;
    }
    if (g_LdrLoadDll_target != nullptr) {
        MH_RemoveHook(g_LdrLoadDll_target);
        g_LdrLoadDll_target = nullptr;
    }
    MH_RemoveHook(GetModuleHandleW);
    MH_RemoveHook(GetModuleHandleA);
    MH_RemoveHook(GetModuleHandleExW);
    MH_RemoveHook(GetModuleHandleExA);
    MH_RemoveHook(FreeLibrary);
    MH_RemoveHook(FreeLibraryAndExitThread);

    // Uninstall library-specific hooks
    UninstallNVAPIHooks();

    // Clean up
    LoadLibraryA_Original = nullptr;
    LoadLibraryW_Original = nullptr;
    LoadLibraryExA_Original = nullptr;
    LoadLibraryExW_Original = nullptr;
    LoadPackagedLibrary_Original = nullptr;
    LdrLoadDll_Original = nullptr;
    GetModuleHandleW_Original = nullptr;
    GetModuleHandleA_Original = nullptr;
    GetModuleHandleExW_Original = nullptr;
    GetModuleHandleExA_Original = nullptr;
    FreeLibrary_Original = nullptr;
    FreeLibraryAndExitThread_Original = nullptr;
    {
        utils::SRWLockExclusive lock(utils::g_dlss_override_handles_srwlock);
        g_dlss_override_handles.clear();
    }

    g_loadlibrary_hooks_installed.store(false);
    LogInfo("LoadLibrary hooks uninstalled successfully");
}

// modules_loaded_late_without_noticing is needed for Doom Dark Ages
// NvLowLatencyVk.dll - gets loaded by unknown api
// dinput9_1.dll - gets loaded by unknown api
bool EnumerateLoadedModules(bool modules_loaded_late_without_noticing) {
    // Collect graphics API names to add to host-loaded set after we release g_module_srwlock
    // (avoid holding both g_module_srwlock and g_host_loaded_apis_srwlock to prevent deadlock).
    std::vector<std::wstring> host_apis_to_record;

    {
        {
            utils::SRWLockExclusive lock(utils::g_module_srwlock);

            if (!modules_loaded_late_without_noticing) {
                g_loaded_modules.clear();
                g_module_handles.clear();
                // Keep g_on_module_loaded_seen_handles: LoadLibrary/LdrLoadDll may have run OnModuleLoaded before
                // enumerate, and InstallLoadLibraryHooks can call full enumerate more than once — avoid re-logging
                // every module and re-running hook setup for the same HMODULE.
                {
                    utils::SRWLockExclusive lock_apis(utils::g_host_loaded_apis_srwlock);
                    g_host_loaded_graphics_apis.clear();
                }
            }
        }

        constexpr DWORD kMaxModules = 1024;
        HMODULE hModules[kMaxModules];
        DWORD cbNeeded = 0;

        HANDLE hProcess = GetCurrentProcess();
        if (!EnumProcessModules(hProcess, hModules, sizeof(hModules), &cbNeeded)) {
            LogError("Failed to enumerate process modules - Error: %lu", GetLastError());
            return false;
        }

        const DWORD moduleCount =
            (cbNeeded / sizeof(HMODULE) < kMaxModules) ? (cbNeeded / sizeof(HMODULE)) : kMaxModules;
        if (!modules_loaded_late_without_noticing) {
            LogInfo("Found %lu loaded modules", moduleCount);
        }

        int added = 0;
        for (DWORD i = 0; i < moduleCount; i++) {
            bool already_reported = false;
            {
                // The game's LoadLibrary calls change these at the same time.
                utils::SRWLockExclusive lock(utils::g_module_srwlock);
                if (g_module_handles.contains(hModules[i])) {
                    continue;
                }
                already_reported =
                    !modules_loaded_late_without_noticing && g_on_module_loaded_seen_handles.contains(hModules[i]);
            }

            ModuleInfo moduleInfo;
            moduleInfo.hModule = hModules[i];

            // Get module file name
            wchar_t modulePath[MAX_PATH];
            if (GetModuleFileNameW(hModules[i], modulePath, MAX_PATH)) {
                moduleInfo.fullPath = modulePath;
                moduleInfo.moduleName = ExtractModuleName(modulePath);
            } else {
                moduleInfo.moduleName = L"Unknown";
                moduleInfo.fullPath = L"Unknown";
            }

            // Get module information
            MODULEINFO modInfo;
            if (GetModuleInformation(hProcess, hModules[i], &modInfo, sizeof(modInfo))) {
                moduleInfo.baseAddress = modInfo.lpBaseOfDll;
                moduleInfo.sizeOfImage = modInfo.SizeOfImage;
                moduleInfo.entryPoint = modInfo.EntryPoint;
            }

            // Get file time
            moduleInfo.loadTime = GetModuleFileTime(hModules[i]);

            // Late enumeration: we discovered this module now; initial enumeration: loaded before our hooks
            moduleInfo.loadedBeforeHooks = !modules_loaded_late_without_noticing;

            {
                utils::SRWLockExclusive lock(utils::g_module_srwlock);
                g_loaded_modules.push_back(moduleInfo);
                g_module_handles.insert(hModules[i]);
            }
            host_apis_to_record.push_back(moduleInfo.moduleName);
            added++;

            if (modules_loaded_late_without_noticing) {
                LogInfo("Late enumeration: added %ws (0x%p) - was loaded without us noticing",
                        moduleInfo.moduleName.c_str(), moduleInfo.baseAddress);
            } else if (!already_reported) {
                LogInfo("Module %lu: %ws (0x%p, %u bytes)", i, moduleInfo.moduleName.c_str(), moduleInfo.baseAddress,
                        moduleInfo.sizeOfImage);
            }

            // Call the module loaded callback (so hooks can be installed for this module)
            if (!already_reported) {
                OnModuleLoaded(moduleInfo.moduleName, hModules[i]);
            }
        }

        if (modules_loaded_late_without_noticing && added > 0) {
            LogInfo("Late enumeration: %d new module(s) added", added);
        }
    }  // release g_module_srwlock before taking g_host_loaded_apis_srwlock

    for (const std::wstring& module_name : host_apis_to_record) {
        RecordHostLoadedApiFromEnum(module_name);
    }

    return true;
}

std::vector<ModuleInfo> GetLoadedModules() {
    utils::SRWLockShared lock(utils::g_module_srwlock);
    return g_loaded_modules;
}

bool IsModuleLoaded(const std::wstring& moduleName) {
    utils::SRWLockShared lock(utils::g_module_srwlock);

    for (const auto& module : g_loaded_modules) {
        if (_wcsicmp(module.moduleName.c_str(), moduleName.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

// Module name substrings we install hooks for (must match OnModuleLoaded logic)
static const std::wstring* GetInterestingModulePatterns(size_t* out_count) {
    static const std::wstring k_patterns[] = {L"dxgi.dll",          L"d3d11.dll",   L"d3d12.dll",
                                              L"sl.interposer.dll", L"xinput",      L"windows.gaming.input",
                                              L"gameinput",         L"nvapi64.dll", L"nvapi.dll",
                                              L"nvlowlatencyvk.dll",
                                              L"vulkan-1.dll",      L"_nvngx.dll",  L"dbghelp.dll"};
    *out_count = sizeof(k_patterns) / sizeof(k_patterns[0]);
    return k_patterns;
}

static bool IsInterestingModule(const std::wstring& lowerFilename) {
    size_t count = 0;
    const std::wstring* patterns = GetInterestingModulePatterns(&count);
    for (size_t i = 0; i < count; ++i) {
        if (lowerFilename.find(patterns[i]) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> ReportMissedModulesOnExit() {
    std::vector<std::string> missed;
    std::unordered_set<std::wstring> tracked;
    {
        utils::SRWLockShared lock(utils::g_module_srwlock);
        for (const auto& m : g_loaded_modules) {
            std::wstring path = m.fullPath.empty() ? m.moduleName : m.fullPath;
            std::wstring fn = ExtractModuleName(path);
            std::transform(fn.begin(), fn.end(), fn.begin(), ::towlower);
            tracked.insert(fn);
        }
    }

    // Set of module names we've already added to missed (avoids duplicates when using multiple enumeration methods)
    std::unordered_set<std::wstring> reported;

    constexpr DWORD kMaxModules = 1024;
    HMODULE hModules[kMaxModules];
    DWORD cbNeeded = 0;
    if (EnumProcessModules(GetCurrentProcess(), hModules, sizeof(hModules), &cbNeeded)) {
        const DWORD moduleCount =
            (cbNeeded / sizeof(HMODULE) < kMaxModules) ? (cbNeeded / sizeof(HMODULE)) : kMaxModules;
        for (DWORD i = 0; i < moduleCount; i++) {
            wchar_t modulePath[MAX_PATH];
            if (GetModuleFileNameW(hModules[i], modulePath, MAX_PATH) == 0) {
                continue;
            }
            std::wstring fn = ExtractModuleName(modulePath);
            std::transform(fn.begin(), fn.end(), fn.begin(), ::towlower);
            if (!IsInterestingModule(fn)) {
                continue;
            }
            if (tracked.find(fn) != tracked.end() || reported.find(fn) != reported.end()) {
                continue;
            }
            reported.insert(fn);
            std::string narrow_fn(fn.begin(), fn.end());
            LogError(
                "Missed module on exit: '%s' was loaded in process but we never received OnModuleLoaded for it "
                "(e.g. loaded via LdrLoadDll, static import before hooks, or manual map)",
                narrow_fn.c_str());
            missed.push_back(narrow_fn);
        }
    }

    // Fallback: enumerate via Tool Help API (CreateToolhelp32Snapshot). Some modules (e.g. NvLowLatencyVk.dll)
    // can be missed by EnumProcessModules but appear in the snapshot.
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (hSnap != INVALID_HANDLE_VALUE) {
        MODULEENTRY32W me;
        me.dwSize = sizeof(me);
        if (Module32FirstW(hSnap, &me)) {
            do {
                std::wstring fn = me.szModule;
                std::transform(fn.begin(), fn.end(), fn.begin(), ::towlower);
                if (!IsInterestingModule(fn)) {
                    continue;
                }
                if (tracked.find(fn) != tracked.end() || reported.find(fn) != reported.end()) {
                    continue;
                }
                reported.insert(fn);
                std::string narrow_fn(fn.begin(), fn.end());
                LogError(
                    "Missed module on exit (Toolhelp32): '%s' was loaded in process but we never received "
                    "OnModuleLoaded for it",
                    narrow_fn.c_str());
                missed.push_back(narrow_fn);
            } while (Module32NextW(hSnap, &me));
        }
        CloseHandle(hSnap);
    }

    return missed;
}

// Helper: get module path as UTF-8 string for SetDlssTracked
static std::string GetModulePathUtf8(HMODULE hMod) {
    wchar_t path[MAX_PATH];
    if (GetModuleFileNameW(hMod, path, MAX_PATH) == 0) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, path, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0) return {};
    std::string result(static_cast<size_t>(size - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, path, -1, result.data(), size, nullptr, nullptr);
    return result;
}

static bool TryUtf8ToWide(const std::string& input, std::wstring& out) {
    out.clear();
    if (input.empty()) {
        return false;
    }
    const int wide_len = MultiByteToWideChar(CP_UTF8, 0, input.c_str(), -1, nullptr, 0);
    if (wide_len <= 1) {
        return false;
    }
    std::wstring wide(static_cast<size_t>(wide_len - 1), L'\0');
    if (MultiByteToWideChar(CP_UTF8, 0, input.c_str(), -1, wide.data(), wide_len) <= 0) {
        return false;
    }
    out = std::move(wide);
    return true;
}

static bool TryParseDottedVersionQuad(const std::string& version, int out_parts[4]) {
    if (version.empty()) {
        return false;
    }
    std::array<int, 4> parsed = {0, 0, 0, 0};
    std::stringstream ss(version);
    std::string token;
    int index = 0;
    while (std::getline(ss, token, '.')) {
        if (index >= 4 || token.empty()) {
            return false;
        }
        for (char ch : token) {
            if (ch < '0' || ch > '9') {
                return false;
            }
        }
        try {
            parsed[static_cast<size_t>(index)] = std::stoi(token);
        } catch (...) {
            return false;
        }
        ++index;
    }
    if (index < 3) {
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        out_parts[i] = parsed[static_cast<size_t>(i)];
    }
    return true;
}

static int CompareVersionQuad(const int lhs[4], const int rhs[4]) {
    for (int i = 0; i < 4; ++i) {
        if (lhs[i] < rhs[i]) return -1;
        if (lhs[i] > rhs[i]) return 1;
    }
    return 0;
}

static bool TryParseNgxPathVersionNumber(const std::string& path_utf8, unsigned long long& out_version_n) {
    std::string normalized = path_utf8;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char c) -> char {
        if (c == '\\') return '/';
        return static_cast<char>(std::tolower(c));
    });
    const std::string needle = "/versions/";
    const size_t pos = normalized.find(needle);
    if (pos == std::string::npos) {
        return false;
    }
    size_t i = pos + needle.size();
    if (i >= normalized.size() || normalized[i] < '0' || normalized[i] > '9') {
        return false;
    }
    unsigned long long value = 0;
    while (i < normalized.size() && normalized[i] >= '0' && normalized[i] <= '9') {
        const unsigned long long digit = static_cast<unsigned long long>(normalized[i] - '0');
        const unsigned long long next = value * 10ull + digit;
        if (next < value) {
            return false;
        }
        value = next;
        ++i;
    }
    out_version_n = value;
    return true;
}

static bool ShouldReplaceTrackedDlssBin(const std::string& current_path_utf8, const std::string& candidate_path_utf8,
                                        std::string& out_reason) {
    out_reason = "kept existing tracked module";
    if (current_path_utf8.empty()) {
        out_reason = "no current tracked module";
        return true;
    }
    if (current_path_utf8 == candidate_path_utf8) {
        out_reason = "same module path";
        return false;
    }

    std::wstring current_wpath;
    std::wstring candidate_wpath;
    const bool current_wpath_ok = TryUtf8ToWide(current_path_utf8, current_wpath);
    const bool candidate_wpath_ok = TryUtf8ToWide(candidate_path_utf8, candidate_wpath);
    const std::string current_ver = current_wpath_ok ? GetDLLVersionString(current_wpath) : std::string();
    const std::string candidate_ver = candidate_wpath_ok ? GetDLLVersionString(candidate_wpath) : std::string();

    int current_parts[4] = {};
    int candidate_parts[4] = {};
    const bool current_ver_ok = TryParseDottedVersionQuad(current_ver, current_parts);
    const bool candidate_ver_ok = TryParseDottedVersionQuad(candidate_ver, candidate_parts);
    if (current_ver_ok && candidate_ver_ok) {
        const int cmp = CompareVersionQuad(candidate_parts, current_parts);
        if (cmp > 0) {
            out_reason = "higher Deep Learn version";
            return true;
        }
        if (cmp < 0) {
            out_reason = "lower Deep Learn version";
            return false;
        }
        out_reason = "same Deep Learn version";
        return false;
    }
    if (!current_ver_ok && candidate_ver_ok) {
        out_reason = "candidate has parseable Deep Learn version";
        return true;
    }
    if (current_ver_ok && !candidate_ver_ok) {
        out_reason = "current has parseable Deep Learn version";
        return false;
    }

    unsigned long long current_n = 0;
    unsigned long long candidate_n = 0;
    const bool current_n_ok = TryParseNgxPathVersionNumber(current_path_utf8, current_n);
    const bool candidate_n_ok = TryParseNgxPathVersionNumber(candidate_path_utf8, candidate_n);
    if (current_n_ok && candidate_n_ok) {
        if (candidate_n > current_n) {
            out_reason = "higher versions/<N> path segment";
            return true;
        }
        if (candidate_n < current_n) {
            out_reason = "lower versions/<N> path segment";
            return false;
        }
        out_reason = "same versions/<N> path segment";
        return false;
    }
    if (!current_n_ok && candidate_n_ok) {
        out_reason = "candidate has parseable versions/<N>";
        return true;
    }
    if (current_n_ok && !candidate_n_ok) {
        out_reason = "current has parseable versions/<N>";
        return false;
    }
    out_reason = "no parseable version information";
    return false;
}

void OnModuleLoaded(const std::wstring& requestedName, HMODULE hModule) {
    CALL_GUARD_NO_TS();
    std::wstring moduleName = requestedName;
    // Like Windows: a name without an extension means a .dll.
    if (!moduleName.empty() && std::filesystem::path(moduleName).filename().wstring().find(L'.') == std::wstring::npos) {
        moduleName += L".dll";
    }
    {
        utils::SRWLockExclusive lock(utils::g_module_srwlock);
        if (g_on_module_loaded_seen_handles.find(hModule) != g_on_module_loaded_seen_handles.end()) {
            LogInfo("[OnModuleLoaded] Duplicate callback ignored for hModule=0x%p (%ws)", hModule, moduleName.c_str());
            return;
        }
        g_on_module_loaded_seen_handles.insert(hModule);
    }

    const bool has_dc_export = (GetProcAddress(hModule, "GetDisplayCommanderState") != nullptr);
    std::string product_and_version;
    wchar_t module_path[MAX_PATH];
    if (GetModuleFileNameW(hModule, module_path, MAX_PATH) > 0) {
        const std::wstring path_w(module_path);
        const std::string product = GetDLLProductNameUtf8(path_w);
        const std::string version = GetDLLVersionString(path_w);
        if (!product.empty() || !version.empty()) {
            if (!product.empty() && !version.empty()) {
                product_and_version = " - " + product + " " + version;
            } else if (!product.empty()) {
                product_and_version = " - " + product;
            } else {
                product_and_version = " - " + version;
            }
        }
    }
    const std::wstring module_display_name = moduleName;
    LogInfo("[OnModuleLoaded] %ws (0x%p)%s%s", module_display_name.c_str(), hModule, has_dc_export ? " (DC proxy)" : "",
            product_and_version.c_str());

    if (IsRenoDxAddonPath(moduleName)) {
        OnRenoDxAddonLoaded();
    }

    // Convert to lowercase for case-insensitive comparison
    std::wstring lowerModuleName = moduleName;
    std::transform(lowerModuleName.begin(), lowerModuleName.end(), lowerModuleName.begin(), ::towlower);

    modules::NotifyEnabledModulesOnLibraryLoaded(hModule, lowerModuleName.c_str());

    // DLSS tracking: set global module/path for nvngx_dlss.dll, nvngx_dlssg.dll, nvngx_dlssd.dll, or NGX model .bin
    // (identification rules: docs/specs/dlss_bin_module_identification.md)
    {
        std::wstring filename = std::filesystem::path(moduleName).filename().wstring();
        std::transform(filename.begin(), filename.end(), filename.begin(), ::towlower);

        if (filename == L"nvngx_dlss.dll") {
            SetDlssTracked(DlssTrackedKind::DLSS, hModule);
            LogInfo("[OnModuleLoaded] DLSS tracked: nvngx_dlss.dll (0x%p) %s", hModule,
                    GetModulePathUtf8(hModule).c_str());
        } else if (filename == L"nvngx_dlssg.dll") {
            SetDlssTracked(DlssTrackedKind::DLSSG, hModule);
            LogInfo("[OnModuleLoaded]   DLSS tracked: nvngx_dlssg.dll (0x%p) %s", hModule,
                    GetModulePathUtf8(hModule).c_str());
        } else if (filename == L"nvngx_dlssd.dll") {
            SetDlssTracked(DlssTrackedKind::DLSSD, hModule, false);
            LogInfo("[OnModuleLoaded] DLSS tracked: nvngx_dlssd.dll (0x%p) %s", hModule,
                    GetModulePathUtf8(hModule).c_str());
        } else if (filename.size() >= 4 && filename.compare(filename.size() - 4, 4, L".bin") == 0) {
            // NGX model .bin: hooks/nvidia/dlss_bin_module_identification.cpp; spec: docs/specs/dlss_bin_module_identification.md
            std::optional<DlssTrackedKind> kind = IdentifyDlssBinKind(hModule);
            if (kind.has_value()) {
                const std::string candidate_path = GetModulePathUtf8(hModule);
                const std::optional<std::string> current_path = GetDlssTrackedPath(*kind);
                std::string decision_reason;
                const bool replace_tracked =
                    !current_path.has_value() || ShouldReplaceTrackedDlssBin(*current_path, candidate_path, decision_reason);
                if (replace_tracked) {
                    SetDlssTracked(*kind, hModule, true);
                    // The driver also loads files for parts of DLSS that the game does not have: they override nothing.
                    if (*kind == DlssTrackedKind::DLSS || current_path.has_value()) g_dlss_from_nvidia_app_bin.store(true);
                }
                const char* name = (*kind == DlssTrackedKind::DLSS)    ? "nvngx_dlss"
                                   : (*kind == DlssTrackedKind::DLSSG) ? "nvngx_dlssg"
                                                                       : "nvngx_dlssd";
                if (replace_tracked) {
                    LogInfo("[OnModuleLoaded] DLSS tracked: .bin identified as %s (0x%p) %s [%s]", name, hModule,
                            candidate_path.c_str(), decision_reason.c_str());
                } else {
                    LogInfo("[OnModuleLoaded] DLSS tracked: .bin identified as %s but kept existing [%s] candidate=%s",
                            name, decision_reason.c_str(), candidate_path.c_str());
                }
            }
        }
    }

    // ReShade: when ReShade is loaded via LoadLibrary (e.g. by game), set g_reshade_module so UI and other code see it
    {
        std::wstring filename = std::filesystem::path(moduleName).filename().wstring();
        std::transform(filename.begin(), filename.end(), filename.begin(), ::towlower);
        bool is_reshade_dll = (filename == L"reshade64.dll" || filename == L"reshade32.dll");
        // DC proxy also exports ReShadeRegisterAddon (MFG Unlocker dxgi Eligible); never treat self as ReShade.
        if (!is_reshade_dll && !has_dc_export && GetProcAddress(hModule, "ReShadeRegisterAddon") != nullptr) {
            is_reshade_dll = true;
        }
        if (is_reshade_dll) {
            HMODULE expected = nullptr;
            if (g_reshade_module.compare_exchange_strong(expected, hModule))
                LogInfo("[OnModuleLoaded] ReShade module set from LoadLibrary: %ws (0x%p)", module_display_name.c_str(),
                        hModule);
        }
    }

    // NVIDIA Smooth Motion (nvpresent64.dll / nvpresent32.dll)
    display_commander::features::smooth_motion::OnModuleLoaded(moduleName);

    if (lowerModuleName.find(L"sl.interposer.dll") != std::wstring::npos) {
        g_streamline_loaded.store(true, std::memory_order_release);
        if (InstallStreamlineHooks(hModule)) {
            LogInfo("[OnModuleLoaded] Streamline hooks installed successfully");
        } else {
            LogError("[OnModuleLoaded] Failed to install Streamline hooks");
        }
    }

    // NVAPI hooks (nvapi64.dll on x64, nvapi.dll on WoW64 / 32-bit process)
#if defined(_M_AMD64) || defined(__x86_64__)
    else if (lowerModuleName.find(L"nvapi64.dll") != std::wstring::npos) {
#else
    else if (lowerModuleName.find(L"nvapi.dll") != std::wstring::npos) {
#endif
        if (InstallNVAPIHooks(hModule)) {
            LogInfo("NVAPI hooks installed successfully");
        } else {
            LogError("Failed to install NVAPI hooks");
        }
    }
    // NvLowLatencyVk (Vulkan Reflex) hooks
    else if (lowerModuleName.find(L"nvlowlatencyvk.dll") != std::wstring::npos) {
        if (InstallNvLowLatencyVkHooks(hModule)) {
            LogInfo("[OnModuleLoaded] NvLowLatencyVk hooks installed successfully");
        } else {
            LogInfo("[OnModuleLoaded] NvLowLatencyVk hooks not installed (disabled by setting or already installed)");
        }
    }
    // vulkan-1.dll (Vulkan loader) – VK_NV_low_latency2: hook vkGetDeviceProcAddr to wrap vkSetLatencyMarkerNV
    else if (lowerModuleName.find(L"vulkan-1.dll") != std::wstring::npos) {
        if (InstallVulkanLoaderHooks(hModule)) {
            LogInfo("[OnModuleLoaded] Vulkan loader (VK_NV_low_latency2) hooks installed successfully");
        } else {
            LogInfo("[OnModuleLoaded] Vulkan loader hooks not installed (disabled by setting or already installed)");
        }
    }
    // NGX hooks
    else if (lowerModuleName.find(L"_nvngx.dll") != std::wstring::npos) {
        if (InstallNGXHooks(hModule)) {
            LogInfo("[OnModuleLoaded] NGX hooks installed successfully");
        } else {
            LogError("[OnModuleLoaded] Failed to install NGX hooks");
        }
    }
    // opengl32.dll – WGL / OpenGL present and context hooks
    else if (lowerModuleName.find(L"opengl32.dll") != std::wstring::npos) {
        if (InstallOpenGLHooks(hModule)) {
            LogInfo("[OnModuleLoaded] opengl32.dll: %ws", moduleName.c_str());
        } else {
            LogInfo(
                "[OnModuleLoaded] OpenGL hooks not installed (e.g. suppressed, already installed, or opengl32 not "
                "ready)");
        }
    }
    // advapi32.dll – PCLStats (another module that registers the provider; skips duplicate PCLSTATS_INIT)
    else if (lowerModuleName.find(L"advapi32.dll") != std::wstring::npos) {
        if (InstallPCLStatsEtwHooks(hModule)) {
            LogInfo("[OnModuleLoaded] PCLStats ETW hooks installed (advapi32.dll)");
        } else {
            LogInfo("[OnModuleLoaded] PCLStats ETW hooks not installed (e.g. already installed or advapi32 not ready)");
        }
    }
    // Generic logging for other modules
    else {
        LogInfo("[OnModuleLoaded] Other module loaded: %ws (0x%p)", module_display_name.c_str(), hModule);
    }
}

std::string GetHostLoadedGraphicsApisString() {
    utils::SRWLockShared lock(utils::g_host_loaded_apis_srwlock);
    std::string result;
    for (const auto& name : g_host_loaded_graphics_apis) {
        if (!result.empty()) result += ' ';
        result += name;
    }
    return result;
}

}  // namespace display_commanderhooks
