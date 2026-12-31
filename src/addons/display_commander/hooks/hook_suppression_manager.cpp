#include "hook_suppression_manager.hpp"
#include <atomic>
#include <cstdint>
#include "../settings/hook_suppression_settings.hpp"
#include "../utils/logging.hpp"

namespace display_commanderhooks {

HookSuppressionManager& HookSuppressionManager::GetInstance() {
    static HookSuppressionManager instance;
    return instance;
}

namespace {

// nullptr: these hooks cannot be switched off.
ui::new_ui::BoolSetting* GetSuppressionSetting(HookType hookType) {
    auto& s = settings::g_hook_suppression_settings;
    switch (hookType) {
        case HookType::DXGI_SWAPCHAIN: return &s.suppress_dxgi_swapchain_hooks;
        case HookType::XINPUT: return &s.suppress_xinput_hooks;
        case HookType::STREAMLINE: return &s.suppress_streamline_hooks;
        case HookType::NGX: return &s.suppress_ngx_hooks;
        case HookType::WINDOWS_GAMING_INPUT: return &s.suppress_windows_gaming_input_hooks;
        case HookType::WINDOW_API: return &s.suppress_window_api_hooks;
        case HookType::LOADLIBRARY: return &s.suppress_loadlibrary_hooks;
        case HookType::DISPLAY_SETTINGS: return &s.suppress_display_settings_hooks;
        case HookType::WINDOWS_MESSAGE: return &s.suppress_windows_message_hooks;
        case HookType::OPENGL: return &s.suppress_opengl_hooks;
        case HookType::NVAPI: return &s.suppress_nvapi_hooks;
        case HookType::PROCESS_EXIT: return &s.suppress_process_exit_hooks;
        case HookType::VULKAN_LOADER: return &s.suppress_vulkan_loader_hooks;
        default: return nullptr;
    }
}

// True the first time for each type. Hooks are installed from any thread.
bool FirstTime(std::atomic<uint32_t>& seen, HookType hookType) {
    const uint32_t bit = 1u << static_cast<int>(hookType);
    return (seen.fetch_or(bit) & bit) == 0;
}

}  // namespace

bool HookSuppressionManager::ShouldSuppressHook(HookType hookType) {
    static std::atomic<uint32_t> hinted{0};
    const ui::new_ui::BoolSetting* setting = GetSuppressionSetting(hookType);
    if (setting == nullptr) return false;
    const bool suppress = setting->GetValue();
    if (!suppress && FirstTime(hinted, hookType)) {
        LogInfo("To suppress %s hooks, set %s=1 in [%s] section of DisplayCommander.ini",
                GetHookTypeName(hookType).c_str(), setting->GetKey().c_str(), setting->GetSection().c_str());
    }
    return suppress;
}

void HookSuppressionManager::MarkHookInstalled(HookType hookType) {
    static std::atomic<uint32_t> installed{0};
    ui::new_ui::BoolSetting* setting = GetSuppressionSetting(hookType);
    // Writes the key into the file, where users find it.
    if (setting != nullptr && FirstTime(installed, hookType)) setting->Save();
    LogInfo("%s hooks installed", GetHookTypeName(hookType).c_str());
}

std::string HookSuppressionManager::GetHookTypeName(HookType hookType) {
    switch (hookType) {
        case HookType::DXGI_FACTORY:            return "DXGI Factory";
        case HookType::DXGI_SWAPCHAIN:          return "DXGI Swapchain";
        case HookType::XINPUT:                  return "XInput";
        case HookType::STREAMLINE:              return "Streamline";
        case HookType::NGX:                     return "NGX";
        case HookType::WINDOWS_GAMING_INPUT:    return "Windows Gaming Input";
        case HookType::API:                     return "API";
        case HookType::WINDOW_API:              return "Window API";
        case HookType::LOADLIBRARY:             return "LoadLibrary";
        case HookType::DISPLAY_SETTINGS:        return "Display Settings";
        case HookType::WINDOWS_MESSAGE:         return "Windows Message";
        case HookType::OPENGL:                  return "OpenGL";
        case HookType::NVAPI:                   return "NVAPI";
        case HookType::PROCESS_EXIT:            return "Process Exit";
        case HookType::VULKAN_LOADER:           return "Vulkan Loader";
        default:
            LogError("HookSuppressionManager::GetHookTypeName - Invalid hook type: %d", static_cast<int>(hookType));
            return "Unknown";
    }
}

}  // namespace display_commanderhooks
