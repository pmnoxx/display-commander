#pragma once

#include <string>

namespace display_commanderhooks {

// Families of hooks. All but DXGI_FACTORY and API have a switch in [DisplayCommander.HookSuppression].
enum class HookType {
    DXGI_FACTORY,
    DXGI_SWAPCHAIN,
    XINPUT,
    STREAMLINE,
    NGX,
    WINDOWS_GAMING_INPUT,
    API,
    WINDOW_API,
    LOADLIBRARY,
    DISPLAY_SETTINGS,
    WINDOWS_MESSAGE,
    OPENGL,
    NVAPI,
    PROCESS_EXIT,
    VULKAN_LOADER  // vulkan-1.dll vkGetInstanceProcAddr / vkGetDeviceProcAddr (VK_NV_low_latency2, extensions)
};

// Hook suppression manager
class HookSuppressionManager {
   public:
    static HookSuppressionManager& GetInstance();

    // Check if a specific hook type should be suppressed
    bool ShouldSuppressHook(HookType hookType);

    // Mark a hook as successfully installed
    void MarkHookInstalled(HookType hookType);

    // Get the human-readable name for a hook type
    std::string GetHookTypeName(HookType hookType);

   private:
    HookSuppressionManager() = default;
    ~HookSuppressionManager() = default;
    HookSuppressionManager(const HookSuppressionManager&) = delete;
    HookSuppressionManager& operator=(const HookSuppressionManager&) = delete;
};

}  // namespace display_commanderhooks
