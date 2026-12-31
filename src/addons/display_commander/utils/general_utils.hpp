#pragma once

#include "../settings/main_tab_settings.hpp"
#include "../globals.hpp"
#include "logging.hpp"

#define ImTextureID ImU64
#define WIN32_LEAN_AND_MEAN

#include <windows.h>

#include <windef.h>

#include <MinHook.h>
#include <atomic>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include "../../../../external/nvidia-dlss/include/nvsdk_ngx_defs.h"

// Forward declaration for HookType enum
namespace display_commanderhooks {
enum class HookType;
}

// Structs needed for utility functions
struct AspectRatio {
    int w;
    int h;
};

// Forward declarations for utility functions
RECT RectFromWH(int width, int height);
// Window state detection
AspectRatio GetAspectByIndex(int index);
int GetAspectWidthValue(int display_width);

// XInput processing functions
// Map one signed axis: input [min_input, max_input] -> output [min_output, max_output] (0-1 ranges)
float MapStickAxisValue(float value, float min_input, float max_input, float min_output, float max_output);
// Radial: one mapping applied to magnitude
float RecenterStickAxis(float value, float center);
void ProcessStickInputRadial(float& x, float& y, float min_input, float max_input, float min_output, float max_output);
// Square: separate mapping per axis
void ProcessStickInputSquare(float& x, float& y, float min_in_x, float max_in_x, float min_out_x, float max_out_x,
                             float min_in_y, float max_in_y, float min_out_y, float max_out_y);

// XInput thumbstick scaling helpers (handles asymmetric SHORT range: -32768 to 32767)
float ShortToFloat(SHORT value);
SHORT FloatToShort(float value);

// DLL version information
std::string GetDLLVersionString(const std::wstring& dllPath);
// ProductName from version resource (UTF-8), empty if absent or on error
std::string GetDLLProductNameUtf8(const std::wstring& dllPath);

// DLSS preset support functions
bool isBetween(int major, int minor, int patch, int minMajor, int minMinor, int minPatch, int maxMajor, int maxMinor,
               int maxPatch);
std::string GetSupportedDLSSSRPresets(int major, int minor, int patch);
std::string GetSupportedDLSSSRPresetsFromVersionString(const std::string& versionString);
std::string GetSupportedDLSSRRPresets(int major, int minor, int patch);
std::string GetSupportedDLSSRRPresetsFromVersionString(const std::string& versionString);
/** Parse nvngx DLL file version (major.minor.patch or major.minor.build.revision → patch = build). False if missing or
 * sentinel strings (N/A, Not loaded, …). */
bool TryParseDlssDllVersionTriplet(const std::string& version_string, int& major, int& minor, int& patch);
/** NGX stack-default render preset letter for SR when user picks DLSS Default (0); unknown range → empty. */
std::string GetNgxDlssDefaultSrRenderPresetLetterFromVersionString(const std::string& version_string);
/** Same for RR / nvngx_dlssd.dll; table not filled yet → empty until mapped. */
std::string GetNgxDlssDefaultRrRenderPresetLetterFromVersionString(const std::string& version_string);
std::vector<std::string> GetDLSSPresetOptions(const std::string& supportedPresets);
int GetDLSSPresetValue(const std::string& presetString);
// DLSS Quality Preset: returns NVSDK_NGX_PerfQuality_Value; (NVSDK_NGX_PerfQuality_Value)-1 = Game Default (no
// override).
NVSDK_NGX_PerfQuality_Value GetDLSSQualityPresetValue(const std::string& presetString);
std::string ConvertRenderPresetToLetter(
    int preset_value);  // Convert render preset number to letter (0=Default, 1=A, 2=B, etc.)

// Display Commander folder in Local App Data: %LocalAppData%\Programs\Display_Commander (shared across games)
std::filesystem::path GetDisplayCommanderAppDataFolder();
// Same path as above but does not create the directory (empty if LocalAppData is unavailable).
std::filesystem::path GetDisplayCommanderAppDataRootPathNoCreate();

// Private system DLL copies (dbghelp_dc*.dll, future xinput1_4_dc*.dll, etc.):
// %LocalAppData%\Programs\Display_Commander\dlls
std::filesystem::path GetDisplayCommanderPrivateDllsFolder();

// Display Commander ReShade root: %LocalAppData%\Programs\Display_Commander\Reshade (contains Shaders, Textures)
std::filesystem::path GetDisplayCommanderReshadeRootFolder();

// Display Commander Addons folder: %LocalAppData%\Programs\Display_Commander\Reshade\Addons (.addon64/.addon32 files)
std::filesystem::path GetDisplayCommanderAddonsFolder();

// Display Commander ReShade configs root: %LocalAppData%\Programs\Display_Commander\Reshade\Configs (per-game subfolders)
std::filesystem::path GetDisplayCommanderReshadeConfigsFolder();

// Folder name for per-game paths: walks up from the exe directory, skipping generic segments (Client, Binaries,
// Win64, Win32, Bin, x64, x86); falls back to exe stem. Empty on failure.
std::string GetGameNameFromProcess();

// Same walk as GetGameNameFromProcess; wide form for path construction (no ACP/UTF-8 round trip).
std::wstring GetGameInstallFolderNameWideFromProcess();

// Install root used with .DC_CONFIG_GLOBAL (same walk as GetGameNameFromProcess): e.g. ...\Steam\...\Wuthering Waves.
// Falls back to the exe directory when every segment is generic. Empty on failure.
std::filesystem::path GetGameInstallRootPathFromProcess();

// Process exe's parent directory (game folder). Empty on failure.
std::filesystem::path GetGameFolderFromProcess();

// Backup all .ini files from the game folder into the ReShade config backup folder (Configs\<GameName>) only if they
// do not already exist there. Creates the backup directory if needed. No overwrite. Call when enabling auto backup.
void CopyGameIniFilesToReshadeConfigBackupFolder();

// Default DLSS override folder: AppData\Local\Programs\Display_Commander\dlss_override (centralized location)
std::filesystem::path GetDefaultDlssOverrideFolder();

// Effective default path when using a subfolder: base (dlss_override) or base/subfolder (subfolder empty = base only)
std::filesystem::path GetEffectiveDefaultDlssOverrideFolder(const std::string& subfolder);

// Subfolder names under the default DLSS override folder (for UI dropdown). Returns directory names only.
std::vector<std::string> GetDlssOverrideSubfolderNames();

// Create a subfolder under dlss_override (e.g. "310.5.2"). Sanitizes name (no path separators). Returns true on
// success. out_error optional; set on failure.
bool CreateDlssOverrideSubfolder(const std::string& subfolder_name, std::string* out_error = nullptr);

// Per-DLL state in the override folder: name, present, and version string (empty if missing).
struct DlssOverrideDllEntry {
    std::string name;  // e.g. "nvngx_dlss.dll"
    bool present = false;
    std::string version;  // file version if present, else empty
};
// Status of all 3 DLSS DLLs in the override folder; all_required_present = every enabled override has its DLL.
struct DlssOverrideDllStatus {
    bool all_required_present = true;
    std::vector<std::string> missing_dlls;   // required (enabled) but missing
    std::vector<DlssOverrideDllEntry> dlls;  // always 3 entries: nvngx_dlss, nvngx_dlssd, nvngx_dlssg
};
DlssOverrideDllStatus GetDlssOverrideFolderDllStatus(const std::string& folder_path, bool override_dlss,
                                                     bool override_dlss_fg, bool override_dlss_rr);

// Forward declaration for ReShade API types
namespace reshade {
namespace api {
enum class device_api;
}
}  // namespace reshade

// Graphics API version string conversion
const char* GetDeviceApiString(reshade::api::device_api api);
std::string GetDeviceApiVersionString(reshade::api::device_api api, uint32_t api_version);

// Rolling average (exponential moving average) calculation
// Formula: (new_value + (alpha - 1) * old_value) / alpha
// Default alpha=64 provides good smoothing for frame timing metrics
template <typename T>
inline T UpdateRollingAverage(T new_value, T old_value, int alpha = 64) {
    return (new_value + (alpha - 1) * old_value) / alpha;
}

// MinHook wrapper functions
bool CreateAndEnableHook(LPVOID pTarget, LPVOID pDetour, LPVOID* ppOriginal, const char* hookName);
// Create and enable hook by resolving proc from the given module (uses GetProcAddress + CreateAndEnableHook).
bool CreateAndEnableHookFromModule(HMODULE hModule, const char* procName, LPVOID pDetour, LPVOID* ppOriginal,
                                   const char* hookName);
MH_STATUS SafeInitializeMinHook(display_commanderhooks::HookType hookType);

// D3D9 present mode and flags string conversion functions
const char* D3DSwapEffectToString(uint32_t swapEffect);
std::string D3DPresentFlagsToString(uint32_t presentFlags);

// Window style modification helper function
// Modifies window styles to prevent fullscreen/always-on-top behavior
template <typename T>
inline void ModifyWindowStyle(int nIndex, T& dwNewLong, bool prevent_always_on_top) {
    // do nothing if no changes mode
    if (settings::g_mainTabSettings.window_mode.GetValue() == static_cast<int>(WindowMode::kNoChanges)) {
        return;
    }

    if (nIndex == GWL_STYLE) {
        // WS_POPUP added to fix godstrike
        auto old_dwNewLong = dwNewLong;
        dwNewLong &= ~(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU); //  | WS_POPUP
        if (old_dwNewLong != dwNewLong) {
            LogInfoThrottled(1, "[WindowsApiHooks] ModifyWindowStyle: GWL_STYLE: %08X -> %08X", old_dwNewLong,
                             dwNewLong);
        }
    }
    if (nIndex == GWL_EXSTYLE) {
        auto old_dwNewLong = dwNewLong;
        dwNewLong &= ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE);

        if (prevent_always_on_top) {
            dwNewLong &= ~WS_EX_TOOLWINDOW;  // WS_EX_TOPMOST: only SetWindowPos can change it
        }
        if (old_dwNewLong != dwNewLong) {
            LogInfoThrottled(1, "[WindowsApiHooks] ModifyWindowStyle: GWL_EXSTYLE: %08X -> %08X", old_dwNewLong,
                             dwNewLong);
        }
    }
}

// Current process path (fully qualified path of the main executable)
// Returns path from GetModuleFileNameW(nullptr, ...); empty on failure.
std::wstring GetCurrentProcessPathW();

// Architecture detection utility
// Returns true if code was built for 64-bit, false for 32-bit
inline bool Is64BitBuild() {
#ifdef _WIN64
    return true;
#else
    return false;
#endif
}

// Same as Is64BitBuild(); use where build bitness matters (e.g. NVAPI stats overlay).
inline bool is_64_bit() {
    return Is64BitBuild();
}

// True when Reflex UI/controls should be shown: native Reflex was detected or ReflexProvider
// initialized with D3D device. Use for Reflex mode selector and related UI.
bool IsReflexAvailable();

// Calling DLL detection utility
// Returns the HMODULE of the DLL that contains the given address
// Default parameter uses _ReturnAddress() to get the caller's return address
#pragma intrinsic(_ReturnAddress)
HMODULE GetCallingDLL(LPCVOID pReturn = _ReturnAddress());
