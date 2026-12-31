#pragma once

#include "../ui/new_ui/settings_wrapper.hpp"

#include <vector>

namespace settings {

// Bring setting types into scope
using ui::new_ui::BoolSetting;
using ui::new_ui::SettingBase;

// Settings manager for hook suppression
// Hooks with suppress_xxx_hooks = true are blacklisted by default
// Currently blacklisted: DEBUG_OUTPUT (can be noisy)
class HookSuppressionSettings {
   public:
    HookSuppressionSettings();
    ~HookSuppressionSettings() = default;

    // Load all settings from ReShade config
    void LoadAll();

    // Get all settings for loading
    std::vector<SettingBase*> GetAllSettings();

    // Hook suppression settings
    BoolSetting suppress_dxgi_factory_hooks;
    BoolSetting suppress_dxgi_swapchain_hooks;
    BoolSetting suppress_xinput_hooks;
    BoolSetting suppress_streamline_hooks;
    BoolSetting suppress_ngx_hooks;
    BoolSetting suppress_windows_gaming_input_hooks;
    BoolSetting suppress_api_hooks;
    BoolSetting suppress_window_api_hooks;
    BoolSetting suppress_timeslowdown_hooks;
    BoolSetting suppress_debug_output_hooks;
    BoolSetting suppress_loadlibrary_hooks;
    BoolSetting suppress_display_settings_hooks;
    BoolSetting suppress_windows_message_hooks;
    BoolSetting suppress_opengl_hooks;
    BoolSetting suppress_nvapi_hooks;
    BoolSetting suppress_process_exit_hooks;
    BoolSetting suppress_vulkan_loader_hooks;

   private:
    std::vector<SettingBase*> all_settings_;
};

// Global instance
extern HookSuppressionSettings g_hook_suppression_settings;

}  // namespace settings
