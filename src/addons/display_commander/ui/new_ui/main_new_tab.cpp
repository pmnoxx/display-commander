#include "main_new_tab.hpp"
#include "../../addon.hpp"
#include "../../adhd_multi_monitor/adhd_simple_api.hpp"
#include "../../config/default_overrides.hpp"
#include "../../config/default_settings_file.hpp"
#include "../../config/display_commander_config.hpp"
#include "../../dlss/dlss_indicator_manager.hpp"
#include "../../dxgi/vram_info.hpp"
#include "../../globals.hpp"
#include "../../hooks/loadlibrary_hooks.hpp"
#include "../../hooks/nvidia/nvapi_hooks.hpp"
#include "../../hooks/present_traffic_tracking.hpp"
#include "../../hooks/vulkan/nvlowlatencyvk_hooks.hpp"
#include "../../hooks/vulkan/vulkan_loader_hooks.hpp"
#include "../../hooks/windows_hooks/api_hooks.hpp"
#include "../../hooks/windows_hooks/window_proc_hooks.hpp"
#include "../../hooks/windows_hooks/windows_message_hooks.hpp"
#include "../../latency/reflex_provider.hpp"
#include "../../modules/module_registry.hpp"
#include "../../nvapi/nvapi_init.hpp"
#include "../forkawesome.h"
#include "../ui_colors.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/experimental_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../settings/swapchain_tab_settings.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "new_ui_tabs.hpp"
#include "settings_wrapper.hpp"
#include "feedback.hpp"
#include "controls/main_tab_optional_panels.hpp"
#include "controls/display_settings/display_settings.hpp"
#include "controls/performance_overlay/important_info.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../version.hpp"
#include "../../reshade_module_detection.hpp"
#include "../../utils/string_utils.hpp"

#include "imgui.h"

#include <d3d9.h>
#include <d3d9types.h>
#include <dxgi.h>
#include <minwindef.h>
#include <psapi.h>
#include <shellapi.h>
#include <sysinfoapi.h>
#include <reshade_imgui.hpp>

// Define IID for IDirect3DDevice9 if not already defined
#ifndef IID_IDirect3DDevice9
EXTERN_C const GUID IID_IDirect3DDevice9 = {
    0xd0223b96, 0xbf7a, 0x43fd, {0x92, 0xbd, 0xa4, 0x3b, 0x8d, 0x82, 0x9a, 0x7b}};
#endif

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <iomanip>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace ui::new_ui {

namespace {

// Store SDK loaded in the game (Steam is checked first: Steam games may also load EOS for crossplay).
const char* DetectGameStore(const std::wstring& exe_path) {
    if (GetModuleHandleW(L"steam_api64.dll") != nullptr || GetModuleHandleW(L"steam_api.dll") != nullptr
        || exe_path.find(L"\\steamapps\\") != std::wstring::npos) {
        return "Steam";
    }
    if (GetModuleHandleW(L"Galaxy64.dll") != nullptr || GetModuleHandleW(L"Galaxy.dll") != nullptr) {
        return "GOG";
    }
    if (GetModuleHandleW(L"EOSSDK-Win64-Shipping.dll") != nullptr
        || GetModuleHandleW(L"EOSSDK-Win32-Shipping.dll") != nullptr) {
        return "Epic Games Store";
    }
    if (exe_path.find(L"\\WindowsApps\\") != std::wstring::npos || exe_path.find(L"\\XboxGames\\") != std::wstring::npos) {
        return "Microsoft Store / Xbox app";
    }
    return "(Steam / GOG / Epic / Microsoft Store / other)";
}

std::string WindowsVersionText() {
    const HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    std::string windows = "unknown";
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOEXW*);
    if (const auto rtl_get_version = reinterpret_cast<RtlGetVersionFn>(
            GetProcAddress(ntdll, "RtlGetVersion"))) {
        OSVERSIONINFOEXW os = {};
        os.dwOSVersionInfoSize = sizeof(os);
        if (rtl_get_version(&os) == 0) {
            // Windows 11 still calls itself 10.0.
            windows = os.dwBuildNumber >= 22000 ? std::string("11")
                                                : std::to_string(os.dwMajorVersion) + "." + std::to_string(os.dwMinorVersion);
            windows += " build " + std::to_string(os.dwBuildNumber);
        }
    }
    if (GetProcAddress(ntdll, "wine_get_version") != nullptr) windows += " (Wine / Proton)";
    return windows;
}

std::string GraphicsApiText() {
    const reshade::api::device_api api = g_last_reshade_device_api.load();
    const uint32_t api_version = g_last_api_version.load();
    if (api == static_cast<reshade::api::device_api>(0)) return "unknown";
    return api_version != 0 ? GetDeviceApiVersionString(api, api_version) : GetDeviceApiString(api);
}

std::string GpuText() {
    const std::string gpu = display_commander::utils::WideToUtf8(display_commander::dxgi::GetGpuDescription());
    return gpu.empty() ? "unknown" : gpu;
}

}  // anonymous namespace

std::string GetSystemSummary() {
    return "Windows " + WindowsVersionText() + " | " + GpuText() + " | " + GraphicsApiText()
           + (is_64_bit() ? " | 64-bit" : " | 32-bit");
}

// GitHub link with the title and body filled in, a new issue or a new idea in the discussions, where people can vote:
// questions for the user, then system info. No paths: they can contain the Windows user name and the issue is public.
std::string BuildIssueUrl(bool feature_request) {
    wchar_t exe_buf[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, exe_buf, MAX_PATH);
    const std::wstring exe_path = exe_buf;
    const std::string exe_name =
        display_commander::utils::WideToUtf8(exe_path.substr(exe_path.find_last_of(L"\\/") + 1));

    std::string game = exe_name;
    const HWND hwnd = g_last_swapchain_hwnd.load();
    wchar_t title_buf[256] = {};
    // InternalGetWindowText: GetWindowTextW sends WM_GETTEXT and deadlocks when the window thread waits on this one.
    if (hwnd != nullptr && InternalGetWindowText(hwnd, title_buf, 256) > 0) {
        game = display_commander::utils::WideToUtf8(title_buf) + " (" + exe_name + ")";
    }

    std::string reshade = "unknown";
    for (const auto& m : g_reshade_debug_info.modules) {
        if (!m.version.empty() && (reshade == "unknown" || m.handle == g_reshade_module.load())) {
            reshade = m.version;
        }
    }

    const int render_w = g_game_render_width.load();
    const int render_h = g_game_render_height.load();

    std::string body;
    if (feature_request) {
        body += "**What would you like Display Commander to do?**\n\n\n";
        body += "**Which games would it help, and how?**\n\n\n";
        body += "**Anything else?** (how you work around it today, other tools that do it, screenshots)\n\n\n";
    } else {
        body += "**What happened?**\n\n\n";
        body += "**Steps to reproduce**\n1. \n\n";
        body += "**What did you expect?**\n\n\n";
    }
    body += "**System**\n";
    body += "- Game: " + game + "\n";
    body += "- Store: " + std::string(DetectGameStore(exe_path)) + "\n";
    body += "- GPU: " + GpuText() + "\n";
    body += "- Windows: " + WindowsVersionText() + "\n";
#ifdef _WIN64
    body += "- Display Commander: " DISPLAY_COMMANDER_VERSION_STRING " (64-bit)\n";
#else
    body += "- Display Commander: " DISPLAY_COMMANDER_VERSION_STRING " (32-bit)\n";
#endif
    body += "- ReShade: " + reshade + "\n";
    body += "- Graphics API: " + GraphicsApiText() + "\n";
    if (render_w > 0 && render_h > 0) {
        body += "- Render resolution: " + std::to_string(render_w) + "x" + std::to_string(render_h) + "\n";
    }
    if (!feature_request) {
        body += "\nPlease attach DisplayCommander.log (the Log button in the main tab opens it) and ReShade.log.\n";
    }

    std::string title_game = exe_name;
    if (const size_t dot = title_game.find_last_of('.'); dot != std::string::npos) {
        title_game.resize(dot);
    }
    using display_commander::utils::UrlEncode;
    if (feature_request) {
        return "https://github.com/pmnoxx/display-commander/discussions/new?category=ideas&body=" + UrlEncode(body);
    }
    return "https://github.com/pmnoxx/display-commander/issues/new?title=" + UrlEncode(title_game + ": ")
           + "&body=" + UrlEncode(body);
}

namespace {

// Draw NVAPI stats subsection. Whole subsection is disabled when NVAPI is not initialized.
// (Optional NVAPI overlay stats remain 64-bit build only via is_64_bit().)
void DrawNvapiStatsOverlaySubsection(display_commander::ui::IImGuiWrapper& imgui) {
    imgui.Columns(1);  // Reset to single column
    imgui.Separator();
    imgui.TextWrapped(
        "NVAPI stats (NVIDIA only). These options may cause occasional hiccups; not available on Intel/AMD, "
        "Linux, or 32-bit builds.");
    imgui.Columns(4, "overlay_checkboxes", false);

    const bool nvapi_initialized = nvapi::EnsureNvApiInitialized();
    const bool nvapi_stats_available = nvapi_initialized && is_64_bit();
    if (!nvapi_stats_available) {
        imgui.BeginDisabled();
    }

    bool show_vrr_status = settings::g_mainTabSettings.show_vrr_status.GetValue();
    if (imgui.Checkbox("VRR Status", &show_vrr_status)) {
        settings::g_mainTabSettings.show_vrr_status.SetValue(show_vrr_status);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Shows whether Variable Refresh Rate (VRR) is active on the OSD. "
            "Uses NVAPI (NVIDIA only; may cause occasional hiccups).");
    }
    imgui.NextColumn();

    #if 0
    bool vrr_debug_mode = settings::g_mainTabSettings.vrr_debug_mode.GetValue();
    if (imgui.Checkbox("VRR Debug Mode", &vrr_debug_mode)) {
        settings::g_mainTabSettings.vrr_debug_mode.SetValue(vrr_debug_mode);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Shows detailed VRR debugging on the OSD: Fixed Hz, Threshold, Samples, and NVAPI "
            "fields from NvAPI_Disp_GetVRRInfo (NV_GET_VRR_INFO):\n"
            "  enabled: VRR is enabled for the display (driver/app has enabled it).\n"
            "  req: VRR has been requested (e.g. by the application or swap chain).\n"
            "  poss: The display and link support VRR (capability).\n"
            "  in_mode: The display is currently operating in VRR mode (authoritative hardware state).\n"
            "Uses NVAPI (NVIDIA only; may cause occasional hiccups).");
    }
    imgui.NextColumn();
    #endif

    bool show_nvapi_latency_stats = settings::g_mainTabSettings.show_nvapi_latency_stats.GetValue();
    if (imgui.Checkbox("Latency PCL(AV)", &show_nvapi_latency_stats)) {
        settings::g_mainTabSettings.show_nvapi_latency_stats.SetValue(show_nvapi_latency_stats);
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Shows NVIDIA Reflex NVAPI latency stats (PC latency and GPU frame time) on the OSD.\n"
            "Requires a D3D11/D3D12 device with Reflex latency reporting available. Uses NvAPI_D3D_GetLatency, "
            "which may add minor overhead when enabled.");
    }

    imgui.Columns(1);  // Reset to single column

    if (!nvapi_stats_available) {
        imgui.EndDisabled();
    }
}

void ShowMainTabTopWarnings(display_commander::ui::IImGuiWrapper& imgui) {
    // Config save failure warning at the top
    g_rendering_ui_section.store("ui:tab:main_new:warnings:config", std::memory_order_release);
    auto config_save_failure_path = g_config_save_failure_path.load();
    if (config_save_failure_path != nullptr && !config_save_failure_path->empty()) {
        imgui.Spacing();
        imgui.TextColored(ui::colors::TEXT_ERROR, ICON_FK_WARNING " Error: Failed to save config to %s",
                          config_save_failure_path->c_str());
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("The configuration file could not be saved. Check file permissions and disk space.");
        }
        imgui.Spacing();
    }
    g_rendering_ui_section.store("ui:tab:main_new:warnings:vulkan1_not_loaded", std::memory_order_release);
    static bool vulkan1loaded = (GetModuleHandleW(L"vulkan-1.dll") != nullptr);
    if (!g_vulkan1_loaded_during_process_attach_init.load(std::memory_order_acquire) && vulkan1loaded) {
        imgui.TextColored(ui::colors::TEXT_WARNING,
                          ICON_FK_WARNING
                          "Display Commander was loaded before Vulkan Layer got initialized, "
                          "consider loading Display Commander as vulkan-1.dll or .addon64");
    }
}

}  // anonymous namespace

// OSD / graphs / timeline implementations were extracted into:
// `ui/new_ui/controls/performance_overlay/*.cpp`

// DLSS UI was extracted into:
// `ui/new_ui/controls/dlss/dlss_info.*`

// OSD / graphs implementations were extracted into:
// `ui/new_ui/controls/performance_overlay/*.cpp`

void InitMainNewTab() {
    CALL_GUARD_NO_TS();
    static bool settings_loaded_once = false;
    if (!settings_loaded_once) {
        // Settings already loaded at startup
        settings::g_mainTabSettings.LoadSettings();
        s_aspect_index = static_cast<AspectRatioType>(settings::g_mainTabSettings.aspect_index.GetValue());
        s_window_alignment = static_cast<WindowAlignment>(settings::g_mainTabSettings.alignment.GetValue());
        // FPS limits are now automatically synced via FloatSettingRef
        // Audio mute settings are automatically synced via BoolSettingRef
        // Background mute settings are automatically synced via BoolSettingRef
        // VSync & Tearing - all automatically synced via BoolSettingRef

        // Apply loaded mute state immediately if manual mute is enabled
        // Apply mute setting to the audio system
     /*   if (settings::g_mainTabSettings.audio_mute.GetValue()) {
            if (::SetMuteForCurrentProcess(true)) {
                ::g_muted_applied.store(true);
                LogInfo("Audio mute state loaded and applied from settings");
            } else {
                LogWarn("Failed to apply loaded mute state");
            }
        }*/

        // Update input blocking system with loaded settings
        // Input blocking is now handled by Windows message hooks

        settings_loaded_once = true;

        // FPS limiter: enabled checkbox + mode (0=OnPresentSync, 1=Reflex; clamp to 0-1)
        s_fps_limiter_enabled.store(settings::g_mainTabSettings.fps_limiter_enabled.GetValue());
        int mode_val = settings::g_mainTabSettings.fps_limiter_mode.GetValue();
        if (mode_val < 0 || mode_val > 1) {
            mode_val = (mode_val < 0) ? 0 : 1;
            settings::g_mainTabSettings.fps_limiter_mode.SetValue(mode_val);
        }
        s_fps_limiter_mode.store(static_cast<FpsLimiterMode>(mode_val));

        // Log level is read directly from settings::g_mainTabSettings.log_level when needed (GetMinLogLevel()).
    }
}

// Main tab > Misc (last section): Ko-fi support button, logging level.
void DrawMiscSection(display_commander::ui::IImGuiWrapper& imgui) {
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_SPECIAL);
    if (imgui.Button(ICON_FK_PLUS " Buy me a coffee on Ko-fi")) {
        ShellExecuteA(nullptr, "open", "https://ko-fi.com/pmnox", nullptr, nullptr, SW_SHOW);
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Support Display Commander development with a coffee!");
    }

    imgui.Spacing();

    if (ComboSettingEnumWrapper(settings::g_mainTabSettings.log_level, "Logging Level", imgui)) {
        // Always log the level change (using LogCurrentLogLevel which uses LogError)
        LogCurrentLogLevel();
    }
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx(
            "Controls the minimum log level to display:\n\n"
            "- Error Only: Only error messages\n"
            "- Warning: Errors and warnings\n"
            "- Info: Errors, warnings, and info messages\n"
            "- Debug (Everything): All log messages (default)");
    }

    imgui.Spacing();
}

void DrawAdvancedSettings(display_commander::ui::IImGuiWrapper& imgui) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    // Advanced Settings Control
    {
        bool advanced_settings = settings::g_mainTabSettings.advanced_settings_enabled.GetValue();
        if (imgui.Checkbox(ICON_FK_FILE_CODE " Show All Tabs", &advanced_settings)) {
            settings::g_mainTabSettings.advanced_settings_enabled.SetValue(advanced_settings);
            LogInfo("Advanced settings %s", advanced_settings ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Enable advanced settings to show advanced tabs (Advanced, Debug, etc.).\n"
                "When disabled, advanced tabs will be hidden to simplify the interface.");
        }
    }

    imgui.Spacing();

    // Individual Tab Visibility Settings
    imgui.Text("Show Individual Tabs:");
    imgui.Indent();

    if (ui::new_ui::g_tab_manager.HasTab("hotkeys")) {
        if (CheckboxSetting(settings::g_mainTabSettings.show_hotkeys_tab, "Show Hotkeys Tab", imgui)) {
            LogInfo("Show Hotkeys tab %s",
                    settings::g_mainTabSettings.show_hotkeys_tab.GetValue() ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Show the Hotkeys tab (keyboard shortcuts for volume, overlay, window actions, etc.).");
        }
    }


    if (ui::new_ui::g_tab_manager.HasTab("controller")) {
        if (CheckboxSetting(settings::g_mainTabSettings.show_controller_tab, "Show Controller Tab", imgui)) {
            LogInfo("Show Controller tab %s",
                    settings::g_mainTabSettings.show_controller_tab.GetValue() ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Shows the Controller tab (XInput monitoring and remapping) even when 'Show All Tabs' is disabled.");
        }
    }

    if (ui::new_ui::g_tab_manager.HasTab("reshade")) {
        if (CheckboxSetting(settings::g_mainTabSettings.show_reshade_tab, "Show ReShade Tab", imgui)) {
            LogInfo("Show ReShade tab %s",
                    settings::g_mainTabSettings.show_reshade_tab.GetValue() ? "enabled" : "disabled");
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Shows the ReShade/Addons tab even when 'Show All Tabs' is disabled.");
        }
    }

    imgui.Unindent();

    const std::vector<modules::ModuleDescriptor> modules_list = modules::GetModules();
    if (!modules_list.empty()) {
        imgui.Spacing();
        imgui.Text("Modules:");
        imgui.Indent();
        for (const modules::ModuleDescriptor& module : modules_list) {
            bool enabled = module.enabled;
            const std::string checkbox_label = "Enable " + module.display_name;
            if (imgui.Checkbox(checkbox_label.c_str(), &enabled)) {
                modules::SetModuleEnabled(module.id, enabled);
                LogInfo("Module '%s' %s", module.id.c_str(), enabled ? "enabled" : "disabled");
            }
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx("%s", module.description.c_str());
            }

            if (enabled && module.has_tab) {
                imgui.SameLine();
                bool show_tab = module.show_tab;
                const std::string tab_label = "Tab##" + module.id;
                if (imgui.Checkbox(tab_label.c_str(), &show_tab)) {
                    modules::SetModuleTabShown(module.id, show_tab);
                    LogInfo("Module '%s' tab %s", module.id.c_str(), show_tab ? "shown" : "hidden");
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx("Show the %s tab in the overlay tab bar.", module.tab_name.c_str());
                }
            }
            if (enabled && module.has_overlay) {
                imgui.SameLine();
                bool show_overlay = module.show_in_overlay;
                const std::string overlay_label = "Overlay##" + module.id;
                if (imgui.Checkbox(overlay_label.c_str(), &show_overlay)) {
                    modules::SetModuleOverlayEnabled(module.id, show_overlay);
                    LogInfo("Module '%s' overlay %s", module.id.c_str(), show_overlay ? "enabled" : "disabled");
                }
            }

            modules::DrawModuleMainTabInlineById(module.id, imgui, nullptr);
        }
        imgui.Unindent();
    }
}

display_commander::ui::GraphicsApi GetGraphicsApiFromRuntime(reshade::api::effect_runtime* runtime) {
    if (!runtime) return display_commander::ui::GraphicsApi::Unknown;
    auto rapi = runtime->get_device()->get_api();
    switch (rapi) {
        case reshade::api::device_api::d3d9:   return display_commander::ui::GraphicsApi::D3D9;
        case reshade::api::device_api::d3d10:  return display_commander::ui::GraphicsApi::D3D10;
        case reshade::api::device_api::d3d11:  return display_commander::ui::GraphicsApi::D3D11;
        case reshade::api::device_api::d3d12:  return display_commander::ui::GraphicsApi::D3D12;
        case reshade::api::device_api::opengl: return display_commander::ui::GraphicsApi::OpenGL;
        case reshade::api::device_api::vulkan: return display_commander::ui::GraphicsApi::Vulkan;
        default:                               return display_commander::ui::GraphicsApi::Unknown;
    }
}

display_commander::ui::GraphicsApi GetGraphicsApiFromLastDeviceApi() {
    if (!(g_reshade_module != nullptr)) return display_commander::ui::GraphicsApi::Unknown;
    const reshade::api::device_api api = g_last_reshade_device_api.load();
    switch (api) {
        case reshade::api::device_api::d3d9:   return display_commander::ui::GraphicsApi::D3D9;
        case reshade::api::device_api::d3d10:  return display_commander::ui::GraphicsApi::D3D10;
        case reshade::api::device_api::d3d11:  return display_commander::ui::GraphicsApi::D3D11;
        case reshade::api::device_api::d3d12:  return display_commander::ui::GraphicsApi::D3D12;
        case reshade::api::device_api::opengl: return display_commander::ui::GraphicsApi::OpenGL;
        case reshade::api::device_api::vulkan: return display_commander::ui::GraphicsApi::Vulkan;
        default:                               return display_commander::ui::GraphicsApi::Unknown;
    }
}


void DrawMainNewTab(display_commander::ui::GraphicsApi api, display_commander::ui::IImGuiWrapper& imgui,
                    reshade::api::effect_runtime* runtime) {
    CALL_GUARD_NO_TS();
    RefreshReShadeModuleIfNeeded();
    // Load saved settings once and sync legacy globals
    g_rendering_ui_section.store("ui:tab:main_new:entry", std::memory_order_release);

    // Game default overrides info banner (when overrides are in use for this exe)
    if (display_commander::config::HasActiveOverrides()) {
        g_rendering_ui_section.store("ui:tab:main_new:default_overrides", std::memory_order_release);
        imgui.Spacing();
        imgui.TextColored(ImVec4(0.4f, 0.6f, 0.9f, 1.0f),
                          ICON_FK_FILE " Game default overrides are in use for this game.");
        if (imgui.IsItemHovered()) {
            std::string tooltip = "Active overrides (per-exe defaults):\n";
            for (const auto& e : display_commander::config::GetActiveOverrideEntries()) {
                std::string value_display = (e.value == "1") ? "On" : (e.value == "0") ? "Off" : e.value;
                tooltip += "  - " + e.display_name + " = " + value_display + "\n";
            }
            tooltip += "\nClick \"Apply to config\" to save these to DisplayCommander.ini.";
            imgui.SetTooltipEx("%s", tooltip.c_str());
        }
        imgui.SameLine();
        if (imgui.Button("Apply to config")) {
            display_commander::config::ApplyDefaultOverridesToConfig();
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Save the current override values to this game's DisplayCommander.ini.");
        }
        imgui.Spacing();
    }

    ShowMainTabTopWarnings(imgui);

    g_rendering_ui_section.store("ui:tab:main_new:warnings:multi_version", std::memory_order_release);
    // Multiple Display Commander versions warning
    auto other_dc_version = g_other_dc_version_detected.load();
    if (other_dc_version != nullptr && !other_dc_version->empty()) {
        imgui.Spacing();
        imgui.TextColored(ui::colors::TEXT_ERROR,
                          ICON_FK_WARNING " ERROR: Multiple Display Commander versions detected!");
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Another Display Commander instance (v%s) is loaded in this process. "
                "This may cause conflicts and unexpected behavior. Please ensure only one version is loaded.",
                other_dc_version->c_str());
        }
        imgui.SameLine();
        imgui.TextColored(ui::colors::TEXT_ERROR, "Other version: v%s", other_dc_version->c_str());
        imgui.Spacing();
    }

    g_rendering_ui_section.store("ui:tab:main_new:warnings:multi_swapchain", std::memory_order_release);
    // Multiple swapchains (ReShade runtimes) warning — skip when RenoDX is loaded (expected multiple runtimes)
    const size_t runtime_count = GetReShadeRuntimeCount();
    if (runtime_count > 1 && !g_is_renodx_loaded.load(std::memory_order_relaxed)) {
        imgui.Spacing();
        imgui.TextColored(ui::colors::TEXT_WARNING,
                          ICON_FK_WARNING " WARNING: Multiple swapchains detected (%zu ReShade runtimes)",
                          runtime_count);
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "More than one swapchain/runtime is active. Some Display Commander options may target only the first "
                "runtime. "
                "This can happen with multi-window or multi-context games.");
        }
        imgui.Spacing();
    }

    g_rendering_ui_section.store("ui:tab:main_new:version_build", std::memory_order_release);
    // Version and build information at the top
    {
        imgui.TextColored(ui::colors::TEXT_DEFAULT, "Version: %s", DISPLAY_COMMANDER_VERSION_STRING);

        // Display current graphics API with feature level/version
        const reshade::api::device_api api = g_last_reshade_device_api.load();
        imgui.SameLine();
        if (api != static_cast<reshade::api::device_api>(0)) {
            uint32_t api_version = g_last_api_version.load();

            // Display API with version/feature level and bitness
#ifdef _WIN64
            const char* bitness_label = "64-bit";
#else
            const char* bitness_label = "32-bit";
#endif
            if (api_version != 0) {
                std::string api_string = GetDeviceApiVersionString(api, api_version);
                imgui.TextColored(ui::colors::TEXT_LABEL, "| %s: %s", bitness_label, api_string.c_str());
            } else {
                imgui.TextColored(ui::colors::TEXT_LABEL, "| %s: %s", bitness_label, GetDeviceApiString(api));
            }
        } else {
#ifdef _WIN64
            const char* bitness_label = "64-bit";
#else
            const char* bitness_label = "32-bit";
#endif
            imgui.TextColored(ui::colors::TEXT_LABEL, "| %s", bitness_label);
        }
    }

    // Display Settings Section
    g_rendering_ui_section.store("ui:tab:main_new:display_settings", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool display_settings_open = imgui.CollapsingHeader("Display Settings", ImGuiTreeNodeFlags_DefaultOpen);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (display_settings_open) {
        imgui.Indent();
        DrawDisplaySettings(api, imgui, runtime);
        imgui.Unindent();
    }

    imgui.Spacing();

    g_rendering_ui_section.store("ui:tab:main_new:window_control", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool window_control_open = imgui.CollapsingHeader("Window Control", ImGuiTreeNodeFlags_None);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (window_control_open) {
        imgui.Indent();

        CheckboxSetting(settings::g_advancedTabSettings.prevent_always_on_top, "Prevent Always On Top", imgui);
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Prevents windows from becoming always on top, even if they are moved or resized.");
        }

        imgui.SameLine();
        CheckboxSetting(settings::g_advancedTabSettings.prevent_minimize, "Prevent Minimize", imgui);
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Prevents the game window from being minimized (e.g. via taskbar or system menu).");
        }


        // Continue rendering in background (also labeled "Fake Fullscreen" for discoverability)
        static bool continue_rendering_changed = false;
        if (CheckboxSetting(settings::g_advancedTabSettings.continue_rendering,
                            "Continue Rendering in Background (Fake Fullscreen)", imgui)) {
            continue_rendering_changed = true;
            bool new_value = settings::g_advancedTabSettings.continue_rendering.GetValue();
            LogInfo("Continue rendering in background %s", new_value ? "enabled" : "disabled");

            // Install or uninstall window proc hooks based on the setting
            HWND game_window = display_commanderhooks::GetGameWindow();
            if (new_value) {
                // Enable: Install hooks if we have a valid window
                if (game_window != nullptr && IsWindow(game_window)) {
                    if (display_commanderhooks::InstallWindowProcHooks(game_window)) {
                        LogInfo("Window procedure hooks installed after enabling continue rendering");
                    } else {
                        LogWarn("Failed to install window procedure hooks after enabling continue rendering");
                    }
                } else {
                    LogInfo("Window procedure hooks will be installed when a valid window is available");
                }
            } else {
                // Disable: Uninstall hooks
                display_commanderhooks::UninstallWindowProcHooks();
                LogInfo("Window procedure hooks uninstalled after disabling continue rendering");
            }
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Prevent games from pausing or reducing performance when alt-tabbed. Blocks window focus "
                "messages so the game keeps running in the background. Also called fake fullscreen.");
        }

        /*
        if (display_commanderhooks::g_wgi_state.wgi_called.load() && continue_rendering_changed) {
            imgui.TextColored(ui::colors::TEXT_WARNING,
                              ICON_FK_WARNING " Game restart may be required for changes to take full effect.");
        }
        imgui.Spacing();
*/
        // Prevent display sleep & screensaver mode
        if (RadioSettingEnumWrapper(
                settings::g_mainTabSettings.screensaver_mode, "Prevent display sleep & screensaver",
                "Controls display sleep and screensaver while the game is running:\n\n"
                "- Default: Preserves original game behavior\n"
                "- In foreground: Prevents display sleep & screensaver while the game window is focused\n"
                "- Always: Prevents display sleep & screensaver for the whole session\n\n"
                "Note: Enable \"Prevent display sleep & screensaver\" in the Advanced tab for this to take effect.",
                imgui, RadioSettingLayout::Horizontal)) {
            LogInfo("Prevent display sleep & screensaver mode changed to %d",
                    settings::g_mainTabSettings.screensaver_mode.GetValue());
        }

        imgui.Unindent();
    }

    imgui.Spacing();

    g_rendering_ui_section.store("ui:tab:main_new:performance_overlay", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool performance_overlay_open = imgui.CollapsingHeader("OSD", ImGuiTreeNodeFlags_None);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (performance_overlay_open) {
        imgui.Indent();
        DrawImportantInfo(imgui);
        imgui.Unindent();
    }
    imgui.Spacing();
    g_rendering_ui_section.store("ui:tab:main_new:modules", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool advanced_settings_open = imgui.CollapsingHeader("Modules", ImGuiTreeNodeFlags_None);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (advanced_settings_open) {
        imgui.Indent();
        DrawAdvancedSettings(imgui);
        imgui.Unindent();
    }

    DrawMainTabOptionalPanelsInOrder(api, imgui, runtime);

    // Misc: last section of the Main tab.
    imgui.Spacing();
    g_rendering_ui_section.store("ui:tab:main_new:misc", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool misc_open = imgui.CollapsingHeader("Misc", ImGuiTreeNodeFlags_None);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (misc_open) {
        imgui.Indent();
        DrawMiscSection(imgui);
        imgui.Unindent();
    }

    imgui.Spacing();
    g_rendering_ui_section.store("ui:tab:main_new:feedback", std::memory_order_release);
    DrawFeedbackSection(imgui);

    imgui.Spacing();
    g_rendering_ui_section.store("ui:tab:main_new:support", std::memory_order_release);
    ui::colors::PushHeaderColors(&imgui);
    const bool support_open = imgui.CollapsingHeader("Support", ImGuiTreeNodeFlags_None);
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (support_open) {
        imgui.Indent();
        if (imgui.Button(ICON_FK_BUG " Report issue")) {
            ShellExecuteA(nullptr, "open", BuildIssueUrl(false).c_str(), nullptr, nullptr, SW_SHOW);
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Opens a new issue on GitHub in your browser, filled in with the game, GPU, Windows and version "
                "info. Nothing is sent until you submit it there.");
        }
        imgui.SameLine();
        if (imgui.Button(ICON_FK_OK " Vote for features")) {
            ShellExecuteA(nullptr, "open",
                          "https://github.com/pmnoxx/display-commander/discussions/categories/ideas"
                          "?discussions_q=is%3Aopen+category%3AIdeas+sort%3Atop",
                          nullptr, nullptr, SW_SHOW);
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Opens the list of ideas on GitHub in your browser, the most wanted first. Vote for new features, or "
                "for removed ones to come back. Voting needs a GitHub account.");
        }
        imgui.SameLine();
        if (imgui.Button(ICON_FK_PENCIL " Suggest a feature")) {
            ShellExecuteA(nullptr, "open", BuildIssueUrl(true).c_str(), nullptr, nullptr, SW_SHOW);
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx(
                "Not in the list yet? Opens a new idea on GitHub in your browser, filled in with the game, GPU, Windows "
                "and version info. Others can vote for it. Nothing is sent until you submit it there.");
        }
        imgui.Unindent();
    }
}

void DrawWindowControlButtons(display_commander::ui::IImGuiWrapper& imgui) {
    (void)imgui;
    CALL_GUARD_NO_TS();
    HWND hwnd = g_last_swapchain_hwnd.load();
    if (hwnd == nullptr) {
        LogWarn("Maximize Window: no window handle available");
        return;
    }
    // Window Control Buttons (Minimize, Restore, and Maximize side by side)
    imgui.BeginGroup();

    // Minimize Window Button
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
    if (imgui.Button(ICON_FK_MINUS " Minimize Window")) {
        HWND hwnd = g_last_swapchain_hwnd.load();
        std::thread([hwnd]() {
            LogDebug("Minimize Window button pressed (bg thread)");
            ShowWindow(hwnd, SW_MINIMIZE);
        }).detach();
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Minimize the current game window.");
    }


    imgui.SameLine();

    // Close Window Button (graceful close via WM_CLOSE)
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
    if (imgui.Button(ICON_FK_CANCEL " Close")) {
        HWND close_hwnd = g_last_swapchain_hwnd.load();
        std::thread([close_hwnd]() {
            LogDebug("Close button pressed (bg thread)");
            PostMessageW(close_hwnd, WM_CLOSE, 0, 0);
        }).detach();
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Request graceful close of the game window (sends WM_CLOSE).");
    }

    imgui.SameLine();

    // Open Game Folder Button
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
    if (imgui.Button(ICON_FK_FOLDER_OPEN " Open Game Folder")) {
        std::thread([]() {
            LogDebug("Open Game Folder button pressed (bg thread)");

            // Get current process executable path
            const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
            const size_t path_length = process_path.size();

            if (path_length == 0) {
                LogError("Failed to get current process path for folder opening");
                return;
            }

            // Get the parent directory of the executable
            std::string full_path(process_path);
            size_t last_slash = full_path.find_last_of("\\/");

            if (last_slash == std::string::npos) {
                LogError("Invalid process path format: %s", full_path.c_str());
                return;
            }

            std::string game_folder = full_path.substr(0, last_slash);
            LogInfo("Opening game folder: %s", game_folder.c_str());

            // Open the folder in Windows Explorer
            HINSTANCE result =
                ShellExecuteW(nullptr, L"explore", display_commander::utils::Utf8ToWide(game_folder).c_str(), nullptr,
                              nullptr, SW_SHOW);

            if (reinterpret_cast<intptr_t>(result) <= 32) {
                LogError("Failed to open game folder: %s (Error: %ld)", game_folder.c_str(),
                         reinterpret_cast<intptr_t>(result));
            } else {
                LogInfo("Successfully opened game folder: %s", game_folder.c_str());
            }
        }).detach();
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        imgui.SetTooltipEx("Open the game's installation folder in Windows Explorer.");
    }

    imgui.SameLine();

    // Open DisplayCommander.ini (config) Button
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
    if (imgui.Button(ICON_FK_FILE " Config")) {
        std::string config_path =
            display_commander::config::DisplayCommanderConfigManager::GetInstance().GetConfigPath();
        if (!config_path.empty()) {
            std::thread([config_path]() {
                LogDebug("Open DisplayCommander.toml button pressed (bg thread)");
                LogInfo("Opening DisplayCommander.ini: %s", config_path.c_str());
                HINSTANCE result =
                    ShellExecuteW(nullptr, L"open", display_commander::utils::Utf8ToWide(config_path).c_str(), nullptr,
                                  nullptr, SW_SHOW);
                if (reinterpret_cast<intptr_t>(result) <= 32) {
                    LogError("Failed to open DisplayCommander.ini: %s (Error: %ld)", config_path.c_str(),
                             reinterpret_cast<intptr_t>(result));
                } else {
                    LogInfo("Successfully opened DisplayCommander.ini: %s", config_path.c_str());
                }
            }).detach();
        }
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        std::string config_path =
            display_commander::config::DisplayCommanderConfigManager::GetInstance().GetConfigPath();
        if (!config_path.empty()) {
            imgui.SetTooltipEx("Open DisplayCommander config in the default text editor.\nFull path: %s",
                               config_path.c_str());
        } else {
            imgui.SetTooltipEx("Open DisplayCommander.ini (config path not available).");
        }
    }

    imgui.SameLine();

    // Open DisplayCommander.log Button
    imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
    if (imgui.Button(ICON_FK_FILE " Log")) {
        std::thread([]() {
            LogDebug("Open DisplayCommander.log button pressed (bg thread)");

            // Get current process executable path
            const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
            const size_t path_length = process_path.size();

            if (path_length == 0) {
                LogError("Failed to get current process path for log file opening");
                return;
            }

            // Get the parent directory of the executable
            std::string full_path(process_path);
            size_t last_slash = full_path.find_last_of("\\/");

            if (last_slash == std::string::npos) {
                LogError("Invalid process path format: %s", full_path.c_str());
                return;
            }

            std::string log_path = full_path.substr(0, last_slash) + "\\DisplayCommander.log";
            LogInfo("Opening DisplayCommander.log: %s", log_path.c_str());

            // Open the log file with default text editor
            HINSTANCE result = ShellExecuteW(nullptr, L"open", display_commander::utils::Utf8ToWide(log_path).c_str(),
                                             nullptr, nullptr, SW_SHOW);

            if (reinterpret_cast<intptr_t>(result) <= 32) {
                LogError("Failed to open DisplayCommander.log: %s (Error: %ld)", log_path.c_str(),
                         reinterpret_cast<intptr_t>(result));
            } else {
                LogInfo("Successfully opened DisplayCommander.log: %s", log_path.c_str());
            }
        }).detach();
    }
    imgui.PopStyleColor();
    if (imgui.IsItemHovered()) {
        const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
        if (!process_path.empty()) {
            std::string full_path(process_path);
            size_t last_slash = full_path.find_last_of("\\/");
            if (last_slash != std::string::npos) {
                std::string log_path = full_path.substr(0, last_slash) + "\\DisplayCommander.log";
                imgui.SetTooltipEx("Open DisplayCommander.log in the default text editor.\nFull path: %s",
                                   log_path.c_str());
            } else {
                imgui.SetTooltipEx("Open DisplayCommander.log in the default text editor.");
            }
        } else {
            imgui.SetTooltipEx("Open DisplayCommander.log in the default text editor.");
        }
    }

    if ((g_reshade_module != nullptr)) {
        imgui.SameLine();

        // Open reshade.log Button
        imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
        if (imgui.Button(ICON_FK_FILE " reshade.log")) {
            std::thread([]() {
                LogDebug("Open reshade.log button pressed (bg thread)");

                // Get current process executable path
                const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
                const size_t path_length = process_path.size();

                if (path_length == 0) {
                    LogError("Failed to get current process path for log file opening");
                    return;
                }

                // Get the parent directory of the executable
                std::string full_path(process_path);
                size_t last_slash = full_path.find_last_of("\\/");

                if (last_slash == std::string::npos) {
                    LogError("Invalid process path format: %s", full_path.c_str());
                    return;
                }

                std::string log_path = full_path.substr(0, last_slash) + "\\reshade.log";
                LogInfo("Opening reshade.log: %s", log_path.c_str());

                // Open the log file with default text editor
                HINSTANCE result =
                    ShellExecuteW(nullptr, L"open", display_commander::utils::Utf8ToWide(log_path).c_str(), nullptr,
                                  nullptr, SW_SHOW);

                if (reinterpret_cast<intptr_t>(result) <= 32) {
                    LogError("Failed to open reshade.log: %s (Error: %ld)", log_path.c_str(),
                             reinterpret_cast<intptr_t>(result));
                } else {
                    LogInfo("Successfully opened reshade.log: %s", log_path.c_str());
                }
            }).detach();
        }
        imgui.PopStyleColor();
        if (imgui.IsItemHovered()) {
            const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
            if (!process_path.empty()) {
                std::string full_path(process_path);
                size_t last_slash = full_path.find_last_of("\\/");
                if (last_slash != std::string::npos) {
                    std::string log_path = full_path.substr(0, last_slash) + "\\reshade.log";
                    imgui.SetTooltipEx("Open reshade.log in the default text editor.\nFull path: %s", log_path.c_str());
                } else {
                    imgui.SetTooltipEx("Open reshade.log in the default text editor.");
                }
            } else {
                imgui.SetTooltipEx("Open reshade.log in the default text editor.");
            }
        }

        imgui.SameLine();

        // Open reshade.ini Button
        imgui.PushStyleColor(ImGuiCol_Text, ui::colors::ICON_ACTION);
        if (imgui.Button(ICON_FK_FILE " reshade.ini")) {
            std::thread([]() {
                LogDebug("Open reshade.ini button pressed (bg thread)");

                const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
                const size_t path_length = process_path.size();

                if (path_length == 0) {
                    LogError("Failed to get current process path for reshade.ini opening");
                    return;
                }

                std::string full_path(process_path);
                size_t last_slash = full_path.find_last_of("\\/");

                if (last_slash == std::string::npos) {
                    LogError("Invalid process path format: %s", full_path.c_str());
                    return;
                }

                std::string ini_path = full_path.substr(0, last_slash) + "\\reshade.ini";
                LogInfo("Opening reshade.ini: %s", ini_path.c_str());

                HINSTANCE result =
                    ShellExecuteW(nullptr, L"open", display_commander::utils::Utf8ToWide(ini_path).c_str(), nullptr,
                                  nullptr, SW_SHOW);

                if (reinterpret_cast<intptr_t>(result) <= 32) {
                    LogError("Failed to open reshade.ini: %s (Error: %ld)", ini_path.c_str(),
                             reinterpret_cast<intptr_t>(result));
                } else {
                    LogInfo("Successfully opened reshade.ini: %s", ini_path.c_str());
                }
            }).detach();
        }
        imgui.PopStyleColor();
        if (imgui.IsItemHovered()) {
            const std::string process_path = display_commander::utils::WideToUtf8(GetCurrentProcessPathW());
            if (!process_path.empty()) {
                std::string full_path(process_path);
                size_t last_slash = full_path.find_last_of("\\/");
                if (last_slash != std::string::npos) {
                    std::string ini_path = full_path.substr(0, last_slash) + "\\reshade.ini";
                    imgui.SetTooltipEx("Open reshade.ini (ReShade config) in the default text editor.\nFull path: %s",
                                       ini_path.c_str());
                } else {
                    imgui.SetTooltipEx("Open reshade.ini (ReShade config) in the default text editor.");
                }
            } else {
                imgui.SetTooltipEx("Open reshade.ini (ReShade config) in the default text editor.");
            }
        }
    }

    imgui.EndGroup();
}

void DrawAdhdMultiMonitorControls(display_commander::ui::IImGuiWrapper& imgui) {
    CALL_GUARD_NO_TS();
    // Black curtain (game display) is shown even with one monitor; other displays only when multiple monitors
    bool hasMultipleMonitors = adhd_multi_monitor::api::HasMultipleMonitors();

    imgui.BeginGroup();
    // Use CheckboxSetting so the checkbox always reflects the current setting (e.g. when toggled via hotkey)
    if (CheckboxSetting(settings::g_mainTabSettings.adhd_single_monitor_enabled_for_game_display,
                        "Black curtain (game display)", imgui)) {
        LogInfo("Black curtain (game display) %s",
                settings::g_mainTabSettings.adhd_single_monitor_enabled_for_game_display.GetValue() ? "enabled"
                                                                                                    : "disabled");
    }

    if (hasMultipleMonitors) {
        imgui.SameLine();
        if (CheckboxSetting(settings::g_mainTabSettings.adhd_multi_monitor_enabled, "Black curtain (other displays)",
                            imgui)) {
            LogInfo("Black curtain (other displays) %s",
                    settings::g_mainTabSettings.adhd_multi_monitor_enabled.GetValue() ? "enabled" : "disabled");
        }
    }
    imgui.Unindent();
    imgui.EndGroup();
    if (imgui.IsItemHovered()) {
        adhd_multi_monitor::BackgroundWindowDebugInfo info = {};
        adhd_multi_monitor::api::GetBackgroundWindowDebugInfo(&info);
        char buf[384];
        int n = std::snprintf(buf, sizeof(buf),
                              "Black curtain (game display): black window on the game's monitor.\n"
                              "Black curtain (other displays): covers all other monitors.\n\n"
                              "Background window: HWND %p, %s\n"
                              "Position: (%d, %d), Size: %d x %d\n"
                              "Visible: %s",
                              info.hwnd, info.not_null ? "not null" : "null", info.left, info.top, info.width,
                              info.height, info.is_visible ? "yes" : "no");
        if (n > 0 && n < static_cast<int>(sizeof(buf))) {
            imgui.SetTooltipEx("%s", buf);
        } else {
            imgui.SetTooltipEx(
                "Black curtain (game display): black window on the game's monitor.\n"
                "Black curtain (other displays): covers all other monitors.");
        }
    }
}

}  // namespace ui::new_ui
