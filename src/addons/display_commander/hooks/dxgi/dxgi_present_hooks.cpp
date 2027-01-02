#include "dxgi_present_hooks.hpp"
#include "../../features/smooth_motion/smooth_motion.hpp"
#include "../../globals.hpp"
#include "../../latency/frame_ready.hpp"
#include "../../latency/present_mode.hpp"
#include "../../performance_types.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../swapchain_events.hpp"
#include "../../ui/new_ui/new_ui_tabs.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/perf_measurement.hpp"
#include "../../utils/timing.hpp"
#include "../hook_suppression_manager.hpp"
#include "../present_traffic_tracking.hpp"

#include <dwmapi.h>
#include <MinHook.h>

#include <d3d11_4.h>
#include <d3d12.h>
#include <wrl/client.h>
#include <cmath>
#include <memory>
#include <string>

/*
 * IDXGISwapChain VTable Layout Documentation
 * ==========================================
 *
 * IDXGISwapChain inherits from IDXGIDeviceSubObject, which inherits from IDXGIObject,
 * which inherits from IUnknown. The vtable contains all methods from the inheritance chain.
 *
 * VTable Indices 0-18:
 * [0-2]   IUnknown methods (QueryInterface, AddRef, Release)
 * [3-5]   IDXGIObject methods (SetPrivateData, SetPrivateDataInterface, GetPrivateData)
 * [6-7]   IDXGIDeviceSubObject methods (GetDevice, GetParent)
 * [8-18]  IDXGISwapChain methods (Present, GetBuffer, SetFullscreenState, etc.)
 *
 * Note: Index 18 (GetDesc1) is only available in IDXGISwapChain1 and later versions.
 * The base IDXGISwapChain interface only goes up to index 17.
 */

namespace display_commanderhooks::dxgi {

// Log DXGI error up to 10 times per method (each detour has its own static counter).
inline void LogDxgiErrorUpTo10(const char* method, HRESULT hr, int* pCount) {
    if (SUCCEEDED(hr) || pCount == nullptr || *pCount >= 10) return;
    LogError("[DXGI error] %s returned 0x%08X", method, static_cast<unsigned>(hr));
    (*pCount)++;
}

// Original function pointers (methods we actually detour)
IDXGISwapChain_Present_pfn IDXGISwapChain_Present_Original = nullptr;
IDXGISwapChain_Present1_pfn IDXGISwapChain_Present1_Original = nullptr;

IDXGISwapChain_CheckColorSpaceSupport_pfn IDXGISwapChain_CheckColorSpaceSupport_Original = nullptr;

IDXGISwapChain_SetFullscreenState_pfn IDXGISwapChain_SetFullscreenState_Original = nullptr;
IDXGISwapChain_GetFullscreenState_pfn IDXGISwapChain_GetFullscreenState_Original = nullptr;
IDXGISwapChain_ResizeBuffers_pfn IDXGISwapChain_ResizeBuffers_Original = nullptr;
IDXGISwapChain_ResizeTarget_pfn IDXGISwapChain_ResizeTarget_Original = nullptr;
IDXGISwapChain_ResizeBuffers1_pfn IDXGISwapChain_ResizeBuffers1_Original = nullptr;

// Helper function for common Present/Present1 logic after calling original
void HandlePresentAfter(bool frame_generation_aware) {
    CALL_GUARD_NO_TS();
    if (perf_measurement::IsSuppressionEnabled()
        && perf_measurement::IsMetricSuppressed(perf_measurement::Metric::HandlePresentAfter)) {
        return;
    }

    perf_measurement::ScopedTimer perf_timer(perf_measurement::Metric::HandlePresentAfter);

    // Get device from swapchain for latency manager
    ::OnPresentUpdateAfter2(frame_generation_aware);
}

std::atomic<int> g_dxgi_present_nested_depth{0};

int GetVsyncOverrideInterval() {
    // Combo index -> SyncInterval: 0 = no override, 1 = Force ON, 2-4 = 1/2-1/4, 5 = FORCED OFF.
    static const int kMap[] = {-1, 1, 2, 3, 4, 0};
    const int index = settings::g_mainTabSettings.vsync_override.GetValue();
    return index > 0 && index <= 5 ? kMap[index] : -1;
}

void ApplyVsyncOverride(IDXGISwapChain* swapchain, UINT* sync_interval, UINT* present_flags) {
    const int interval = GetVsyncOverrideInterval();
    const bool forced_off = interval == 0;
    if (interval >= 0) *sync_interval = static_cast<UINT>(interval);
    if (!forced_off && (*present_flags & DXGI_PRESENT_ALLOW_TEARING) == 0) return;
    // ALLOW_TEARING is valid only without VSync on a windowed swapchain created with DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
    // anywhere else Present fails and the game freezes (issue #11: RE Engine). The game itself can ask for it on a
    // swapchain without that flag: it does not know that "Prevent Tearing" took it away when the swapchain was created.
    DXGI_SWAP_CHAIN_DESC desc{};
    const bool can_tear = *sync_interval == 0 && swapchain != nullptr && SUCCEEDED(swapchain->GetDesc(&desc))
                          && desc.Windowed && (desc.Flags & DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING) != 0;
    if (!can_tear) {
        *present_flags &= ~DXGI_PRESENT_ALLOW_TEARING;
    } else if (forced_off) {
        *present_flags |= DXGI_PRESENT_ALLOW_TEARING;
    }
}

// Of the Vulkan driver: ReShade does not see it, and DC only watches it.
bool IsVulkanDriverSwapchain(const DCDxgiSwapchainData& data) {
    return data.command_queue == nullptr
           && g_last_reshade_device_api.load() == reshade::api::device_api::vulkan;
}

static HWND OutputWindow(IDXGISwapChain* swapchain) {
    DXGI_SWAP_CHAIN_DESC desc{};
    return swapchain != nullptr && SUCCEEDED(swapchain->GetDesc(&desc)) ? desc.OutputWindow : nullptr;
}

// Hooked IDXGISwapChain::Present function
HRESULT STDMETHODCALLTYPE IDXGISwapChain_Present_Detour(IDXGISwapChain* This, UINT SyncInterval, UINT PresentFlags) {
    display_commanderhooks::dxgi::DCDxgiSwapchainData data{};
    if (This != nullptr) {
        display_commanderhooks::dxgi::LoadDCDxgiSwapchainData(This, &data);
    }
    CALL_GUARD_NO_TS();
    if (IsVulkanDriverSwapchain(data)) {
        const HRESULT hr = IDXGISwapChain_Present_Original(This, SyncInterval, PresentFlags);
        display_commander::frame_ready::OnDriverPresented(This, PresentFlags);
        display_commander::present_mode::OnPresented(This, PresentFlags);
        return hr;
    }

    // Only asks whether the window can be seen, shows no frame.
    if ((PresentFlags & DXGI_PRESENT_TEST) != 0) {
        return IDXGISwapChain_Present_Original(This, SyncInterval, PresentFlags);
    }
    if (g_dxgi_present_nested_depth.load() > 0) {
        return IDXGISwapChain_Present_Original(This, SyncInterval, PresentFlags);
    }
    if (::NoteWindowFrame(OutputWindow(This))) {
        ApplyVsyncOverride(This, &SyncInterval, &PresentFlags);
        return IDXGISwapChain_Present_Original(This, SyncInterval, PresentFlags);
    }
    CALL_GUARD_NO_TS();
    if (ShouldActivateFg2Limiter()) {
        HandleFpsLimiterFg2Pre();
    }
    CALL_GUARD_NO_TS();
    ApplyVsyncOverride(This, &SyncInterval, &PresentFlags);
    const LONGLONG now_ns = utils::get_now_ns();
    display_commanderhooks::g_last_dxgi_present_time_ns.store(static_cast<uint64_t>(now_ns), std::memory_order_relaxed);
    CALL_GUARD(now_ns);

    // Flush command queue before present when we have it from this swapchain's private data (optional, default on)
    CALL_GUARD_NO_TS();
    if (settings::g_advancedTabSettings.flush_command_queue_before_sleep.GetValue()) {
        // don't do it if smooth motion is enabled
        const bool smooth_motion_loaded = display_commander::features::smooth_motion::IsSmoothMotionLoaded();
        if (!smooth_motion_loaded && data.command_queue != nullptr) {
            data.command_queue->flush_immediate_command_list();
        }
    }
    CALL_GUARD_NO_TS();

    ChooseFpsLimiter(static_cast<uint64_t>(utils::get_now_ns()), FpsLimiterCallSite::dxgi_swapchain);
    CALL_GUARD_NO_TS();
    bool use_fps_limiter = GetChosenFpsLimiter(FpsLimiterCallSite::dxgi_swapchain);
    // Skip common present logic if wrapper is handling it
    CALL_GUARD_NO_TS();
    if (use_fps_limiter) {
        ::OnPresentFlags2(true, false);  // Called from present_detour
        RecordNativeFrameTime();
    }


    CALL_GUARD_NO_TS();
    if (GetChosenFrameTimeLocation() == FpsLimiterCallSite::dxgi_swapchain) {
        RecordFrameTime();
    }

    CALL_GUARD_NO_TS();
    if (IDXGISwapChain_Present_Original == nullptr) {
        LogError("IDXGISwapChain_Present_Detour: IDXGISwapChain_Present_Original is null");
        return This->Present(SyncInterval, PresentFlags);
    }
    CALL_GUARD_NO_TS();

    CALL_GUARD_NO_TS();
    display_commander::frame_ready::OnPresent(data.command_queue, PresentFlags);
    auto res = IDXGISwapChain_Present_Original(This, SyncInterval, PresentFlags);
    display_commander::frame_ready::OnPresented(data.command_queue, This, PresentFlags);
    display_commander::present_mode::OnPresented(This, PresentFlags);
    CALL_GUARD_NO_TS();
    {
        static int s_err_count = 0;
        LogDxgiErrorUpTo10("IDXGISwapChain::Present", res, &s_err_count);
    }
    CALL_GUARD_NO_TS();
    if (use_fps_limiter) {
        // Handle common after logic
        HandlePresentAfter(false);
    }
    CALL_GUARD_NO_TS();

    return res;
}

// Hooked IDXGISwapChain1::Present1 function
HRESULT STDMETHODCALLTYPE IDXGISwapChain_Present1_Detour(IDXGISwapChain1* This, UINT SyncInterval, UINT PresentFlags,
                                                         const DXGI_PRESENT_PARAMETERS* pPresentParameters) {
    IDXGISwapChain* baseSwapChain = reinterpret_cast<IDXGISwapChain*>(This);
    display_commanderhooks::dxgi::DCDxgiSwapchainData data{};
    if (baseSwapChain != nullptr) {
        display_commanderhooks::dxgi::LoadDCDxgiSwapchainData(baseSwapChain, &data);
    }
    if (IsVulkanDriverSwapchain(data)) {
        const HRESULT hr = IDXGISwapChain_Present1_Original(This, SyncInterval, PresentFlags, pPresentParameters);
        display_commander::frame_ready::OnDriverPresented(This, PresentFlags);
        display_commander::present_mode::OnPresented(This, PresentFlags);
        return hr;
    }

    // Only asks whether the window can be seen, shows no frame.
    if ((PresentFlags & DXGI_PRESENT_TEST) != 0) {
        return IDXGISwapChain_Present1_Original(This, SyncInterval, PresentFlags, pPresentParameters);
    }
    if (::NoteWindowFrame(OutputWindow(baseSwapChain))) {
        ApplyVsyncOverride(baseSwapChain, &SyncInterval, &PresentFlags);
        return IDXGISwapChain_Present1_Original(This, SyncInterval, PresentFlags, pPresentParameters);
    }
    if (ShouldActivateFg2Limiter()) {
        HandleFpsLimiterFg2Pre();
    }
    CALL_GUARD_NO_TS();
    ApplyVsyncOverride(baseSwapChain, &SyncInterval, &PresentFlags);

    // Flush command queue before present when we have it from this swapchain's private data (optional, default on)
    if (settings::g_advancedTabSettings.flush_command_queue_before_sleep.GetValue()) {
        // don't do it if smooth motion is enabled
        const bool smooth_motion_loaded = display_commander::features::smooth_motion::IsSmoothMotionLoaded();
        if (!smooth_motion_loaded && data.command_queue != nullptr) {
            data.command_queue->flush_immediate_command_list();
        }
    }

    ChooseFpsLimiter(static_cast<uint64_t>(utils::get_now_ns()), FpsLimiterCallSite::dxgi_swapchain1);
    bool use_fps_limiter = GetChosenFpsLimiter(FpsLimiterCallSite::dxgi_swapchain1);

    if (use_fps_limiter) {
        // Handle common before logic (with D3D10 check enabled)
        ::OnPresentFlags2(true, false);  // Called from present_detour
        RecordNativeFrameTime();
    }
    if (GetChosenFrameTimeLocation() == FpsLimiterCallSite::dxgi_swapchain1) {
        RecordFrameTime();
    }
    g_dxgi_present_nested_depth.fetch_add(1);
    if (IDXGISwapChain_Present1_Original == nullptr) {
        LogError("IDXGISwapChain_Present1_Detour: IDXGISwapChain_Present1_Original is null");
        auto res = This->Present1(SyncInterval, PresentFlags, pPresentParameters);

        g_dxgi_present_nested_depth.fetch_sub(1);
        return res;
    }

    display_commander::frame_ready::OnPresent(data.command_queue, PresentFlags);
    auto res = IDXGISwapChain_Present1_Original(This, SyncInterval, PresentFlags, pPresentParameters);
    display_commander::frame_ready::OnPresented(data.command_queue, This, PresentFlags);
    display_commander::present_mode::OnPresented(This, PresentFlags);
    g_dxgi_present_nested_depth.fetch_sub(1);
    {
        static int s_err_count = 0;
        LogDxgiErrorUpTo10("IDXGISwapChain1::Present1", res, &s_err_count);
    }
    if (use_fps_limiter) {
        // Handle common after logic
        HandlePresentAfter(false);
    }

    return res;
}

// Hooked IDXGISwapChain3::CheckColorSpaceSupport function
HRESULT STDMETHODCALLTYPE IDXGISwapChain_CheckColorSpaceSupport_Detour(IDXGISwapChain3* This,
                                                                       DXGI_COLOR_SPACE_TYPE ColorSpace,
                                                                       UINT* pColorSpaceSupport) {
    CALL_GUARD_NO_TS();

    if (IDXGISwapChain_CheckColorSpaceSupport_Original != nullptr) {
        HRESULT hr = IDXGISwapChain_CheckColorSpaceSupport_Original(This, ColorSpace, pColorSpaceSupport);
        {
            static int s_err_count = 0;
            LogDxgiErrorUpTo10("IDXGISwapChain3::CheckColorSpaceSupport", hr, &s_err_count);
        }

        return hr;
    }

    return This->CheckColorSpaceSupport(ColorSpace, pColorSpaceSupport);
}

std::atomic<int> g_last_set_fullscreen_state{-1};  // -1 for not set, 0 for false, 1 for true
std::atomic<IDXGIOutput*> g_last_set_fullscreen_target{nullptr};

bool IsExclusiveFullscreen() { return g_last_set_fullscreen_state.load() == TRUE && !ShouldPreventExclusiveFullscreen(); }

HRESULT STDMETHODCALLTYPE IDXGISwapChain_SetFullscreenState_Detour(IDXGISwapChain* This, BOOL Fullscreen,
                                                                   IDXGIOutput* pTarget) {
    CALL_GUARD_NO_TS();

    // Otherwise the game has to be able to ask again: Windows refuses the request of a window that is not in front, and
    // takes fullscreen away with the focus.
    if (ShouldPreventExclusiveFullscreen() && Fullscreen == g_last_set_fullscreen_state.load()
        && pTarget == g_last_set_fullscreen_target.load()) {
        return S_OK;
    }

    g_last_set_fullscreen_target.store(pTarget);
    g_last_set_fullscreen_state.store(Fullscreen);

    HRESULT hr;
    if (ShouldPreventExclusiveFullscreen()) {
        hr = IDXGISwapChain_SetFullscreenState_Original(This, FALSE, nullptr);  // no target allowed here
    } else {
        hr = IDXGISwapChain_SetFullscreenState_Original(This, Fullscreen, pTarget);
    }
    static int s_err_count = 0;
    LogDxgiErrorUpTo10("IDXGISwapChain::SetFullscreenState", hr, &s_err_count);
    return hr;
}

HRESULT STDMETHODCALLTYPE IDXGISwapChain_GetFullscreenState_Detour(IDXGISwapChain* This, BOOL* pFullscreen,
                                                                 IDXGIOutput** ppTarget) {
    CALL_GUARD_NO_TS();
    auto hr = IDXGISwapChain_GetFullscreenState_Original(This, pFullscreen, ppTarget);
    {
        static int s_err_count = 0;
        LogDxgiErrorUpTo10("IDXGISwapChain::GetFullscreenState", hr, &s_err_count);
    }

    if (SUCCEEDED(hr) && ShouldPreventExclusiveFullscreen() && g_last_set_fullscreen_state.load() != -1
        && pFullscreen != nullptr) {
        *pFullscreen = g_last_set_fullscreen_state.load();
        // Fullscreen always comes with a display: games use it without a check.
        if (*pFullscreen == TRUE && ppTarget != nullptr && *ppTarget == nullptr) This->GetContainingOutput(ppTarget);
    }

    return hr;
}

// The format may be another one now (HDR <-> SDR): AutoSetColorSpace runs again with the next frame.
static void RearmAutoColorSpace(IDXGISwapChain* swapchain) {
    DCDxgiSwapchainData data{};
    if (LoadDCDxgiSwapchainData(swapchain, &data) && data.auto_colorspace_applied) {
        data.auto_colorspace_applied = false;
        SaveDCDxgiSwapchainData(swapchain, &data);
    }
}

// ResizeBuffers fails (E_INVALIDARG) when ALLOW_TEARING differs from the flag the swapchain was created with: "Prevent
// Tearing" switched on or off in a running game makes them differ.
static UINT KeepTearingFlag(IDXGISwapChain* swapchain, UINT flags) {
    DXGI_SWAP_CHAIN_DESC desc{};
    if (FAILED(swapchain->GetDesc(&desc))) return flags;
    return (flags & ~DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING) | (desc.Flags & DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING);
}

HRESULT STDMETHODCALLTYPE IDXGISwapChain_ResizeBuffers_Detour(IDXGISwapChain* This, UINT BufferCount, UINT Width,
                                                                UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags) {
    CALL_GUARD_NO_TS();

    if (Width != 0 && Height != 0 && !::IsSecondWindow(OutputWindow(This))) {
        g_game_render_width.store(Width);
        g_game_render_height.store(Height);
        LogInfo("IDXGISwapChain_ResizeBuffers_Detour - Game render resolution: %ux%u", Width, Height);
    }

    SwapChainFlags = KeepTearingFlag(This, SwapChainFlags);
    HRESULT hr = IDXGISwapChain_ResizeBuffers_Original(This, BufferCount, Width, Height, NewFormat, SwapChainFlags);
    static int s_err_count = 0;
    LogDxgiErrorUpTo10("IDXGISwapChain::ResizeBuffers", hr, &s_err_count);
    if (SUCCEEDED(hr)) RearmAutoColorSpace(This);
    return hr;
}

HRESULT STDMETHODCALLTYPE IDXGISwapChain_ResizeTarget_Detour(IDXGISwapChain* This,
                                                             const DXGI_MODE_DESC* pNewTargetParameters) {
    CALL_GUARD_NO_TS();

    if (pNewTargetParameters != nullptr) {
        if (pNewTargetParameters->Width != 0 && pNewTargetParameters->Height != 0
            && !::IsSecondWindow(OutputWindow(This))) {
            g_game_render_width.store(pNewTargetParameters->Width);
            g_game_render_height.store(pNewTargetParameters->Height);
            LogInfo("IDXGISwapChain_ResizeTarget_Detour - Game render resolution: %ux%u", pNewTargetParameters->Width,
                    pNewTargetParameters->Height);
        }
    }

    HRESULT hr = IDXGISwapChain_ResizeTarget_Original(This, pNewTargetParameters);
    static int s_err_count = 0;
    LogDxgiErrorUpTo10("IDXGISwapChain::ResizeTarget", hr, &s_err_count);
    return hr;
}

HRESULT STDMETHODCALLTYPE IDXGISwapChain_ResizeBuffers1_Detour(IDXGISwapChain3* This, UINT BufferCount, UINT Width,
                                                              UINT Height, DXGI_FORMAT Format, UINT SwapChainFlags,
                                                              const UINT* pCreationNodeMask,
                                                              IUnknown* const* ppPresentQueue) {
    CALL_GUARD_NO_TS();

    if (Width != 0 && Height != 0 && !::IsSecondWindow(OutputWindow(This))) {
        g_game_render_width.store(Width);
        g_game_render_height.store(Height);
        LogInfo("IDXGISwapChain_ResizeBuffers1_Detour - Game render resolution: %ux%u", Width, Height);
    }

    SwapChainFlags = KeepTearingFlag(This, SwapChainFlags);
    HRESULT hr = IDXGISwapChain_ResizeBuffers1_Original(This, BufferCount, Width, Height, Format, SwapChainFlags,
                                                      pCreationNodeMask, ppPresentQueue);
    static int s_err_count = 0;
    LogDxgiErrorUpTo10("IDXGISwapChain3::ResizeBuffers1", hr, &s_err_count);
    if (SUCCEEDED(hr)) RearmAutoColorSpace(This);
    return hr;
}

namespace {
IDXGISwapChain* g_hooked_swapchain = nullptr;
}  // namespace

// Hook a specific swapchain's vtable — only Present/Present1, fullscreen, resize, CheckColorSpaceSupport (HDR hide).
bool HookSwapchain(IDXGISwapChain* swapchain) {
    if (g_dx9_swapchain_detected.load()) {
        return false;
    }
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::DXGI_SWAPCHAIN)) {
        LogInfo("[HookSwapchain] installation suppressed by user setting");
        return false;
    }

    if (g_swapchainTrackingManager.IsSwapchainTracked(swapchain)) {
        return false;
    }
    LogInfo("[HookSwapchain] hooking swapchain: 0x%p", swapchain);
    static bool installed = false;
    if (installed) {
        LogInfo("[HookSwapchain] IDXGISwapChain hooks already installed");
        return true;
    }
    installed = true;

    g_hooked_swapchain = swapchain;
    g_swapchainTrackingManager.AddSwapchain(swapchain);

    Microsoft::WRL::ComPtr<IDXGISwapChain1> swapchain1;
    Microsoft::WRL::ComPtr<IDXGISwapChain2> swapchain2;
    Microsoft::WRL::ComPtr<IDXGISwapChain3> swapchain3;
    Microsoft::WRL::ComPtr<IDXGISwapChain4> swapchain4;
    auto vtable_version = 0;

    void** vtable = nullptr;

    if (vtable == nullptr) {
        HRESULT hr = swapchain->QueryInterface(IID_PPV_ARGS(&swapchain4));
        if (SUCCEEDED(hr)) {
            vtable_version = 4;
            vtable = *(void***)swapchain4.Get();
        } else {
            LogError(
                "[HookSwapchain] Failed to query IDXGISwapChain4 interface (HRESULT: 0x%08X). Swapchain hooking "
                "aborted.",
                hr);
        }
    }
    if (vtable == nullptr) {
        HRESULT hr = swapchain->QueryInterface(IID_PPV_ARGS(&swapchain3));
        if (SUCCEEDED(hr)) {
            vtable_version = 3;
            vtable = *(void***)swapchain3.Get();
        } else {
            LogError(
                "[HookSwapchain] Failed to query IDXGISwapChain3 interface (HRESULT: 0x%08X). Swapchain hooking "
                "aborted.",
                hr);
        }
    }

    if (vtable == nullptr) {
        HRESULT hr = swapchain->QueryInterface(IID_PPV_ARGS(&swapchain2));
        if (SUCCEEDED(hr)) {
            vtable_version = 2;
            vtable = *(void***)swapchain2.Get();
        } else {
            LogError(
                "[HookSwapchain] Failed to query IDXGISwapChain2 interface (HRESULT: 0x%08X). Swapchain hooking "
                "aborted.",
                hr);
        }
    }

    if (vtable == nullptr) {
        HRESULT hr = swapchain->QueryInterface(IID_PPV_ARGS(&swapchain1));
        if (SUCCEEDED(hr)) {
            vtable_version = 1;
            vtable = *(void***)swapchain1.Get();
        } else {
            LogError(
                "[HookSwapchain] Failed to query IDXGISwapChain1 interface (HRESULT: 0x%08X). Swapchain hooking "
                "aborted.",
                hr);
        }
    }

    if (vtable == nullptr) {
        vtable_version = 0;
        vtable = *(void***)swapchain;
    }
    LogInfo("[HookSwapchain] Hooking swapchain vtable version: %d", vtable_version);

    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::DXGI_SWAPCHAIN);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("[HookSwapchain] Failed to initialize MinHook for DXGI hooks - Status: %d", init_status);
        return false;
    }
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::DXGI_SWAPCHAIN);

    LogInfo("[HookSwapchain] Installing IDXGISwapChain detours (Present, fullscreen, resize; Present1/SC3 if available)");

    // Indices 8 Present, 10–11 fullscreen, 13–14 ResizeBuffers/ResizeTarget
    // Present and Present1 can be hooked already: HookVulkanDriverPresent
    if (IDXGISwapChain_Present_Original == nullptr
        && !CreateAndEnableHook(vtable[8], IDXGISwapChain_Present_Detour, (LPVOID*)&IDXGISwapChain_Present_Original,
                                "IDXGISwapChain::Present")) {
        LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain::Present hook");
        return false;
    }

    if (!CreateAndEnableHook(vtable[10], IDXGISwapChain_SetFullscreenState_Detour,
                             (LPVOID*)&IDXGISwapChain_SetFullscreenState_Original, "IDXGISwapChain::SetFullscreenState")) {
        LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain::SetFullscreenState hook");
    }
    if (!CreateAndEnableHook(vtable[11], IDXGISwapChain_GetFullscreenState_Detour,
                             (LPVOID*)&IDXGISwapChain_GetFullscreenState_Original, "IDXGISwapChain::GetFullscreenState")) {
        LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain::GetFullscreenState hook");
    }
    if (!CreateAndEnableHook(vtable[13], IDXGISwapChain_ResizeBuffers_Detour,
                             (LPVOID*)&IDXGISwapChain_ResizeBuffers_Original, "IDXGISwapChain::ResizeBuffers")) {
        LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain::ResizeBuffers hook");
    }
    if (!CreateAndEnableHook(vtable[14], IDXGISwapChain_ResizeTarget_Detour,
                             (LPVOID*)&IDXGISwapChain_ResizeTarget_Original, "IDXGISwapChain::ResizeTarget")) {
        LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain::ResizeTarget hook");
    }

    if (vtable_version >= 1 && IDXGISwapChain_Present1_Original == nullptr) {
        if (!CreateAndEnableHook(vtable[22], IDXGISwapChain_Present1_Detour, (LPVOID*)&IDXGISwapChain_Present1_Original,
                                 "IDXGISwapChain1::Present1")) {
            LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain1::Present1 hook");
        }
    }

    if (vtable_version >= 3) {
        if (!CreateAndEnableHook(vtable[37], IDXGISwapChain_CheckColorSpaceSupport_Detour,
                                 (LPVOID*)&IDXGISwapChain_CheckColorSpaceSupport_Original,
                                 "IDXGISwapChain3::CheckColorSpaceSupport")) {
            LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain3::CheckColorSpaceSupport hook");
        }
        if (!CreateAndEnableHook(vtable[39], IDXGISwapChain_ResizeBuffers1_Detour,
                                 (LPVOID*)&IDXGISwapChain_ResizeBuffers1_Original, "IDXGISwapChain3::ResizeBuffers1")) {
            LogError("[HookSwapchain] Failed to create and enable IDXGISwapChain3::ResizeBuffers1 hook");
        }
    }

    LogInfo("Successfully hooked IDXGISwapChain for swapchain: %x%p", swapchain);

    return true;
}

HRESULT CreateUnusedSwapchain(IDXGIFactory2* factory, IUnknown* device, IDXGISwapChain1** swapchain) {
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Width = desc.Height = 8;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    return factory->CreateSwapChainForComposition(device, &desc, nullptr, swapchain);
}

bool HookVulkanDriverPresent() {
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::DXGI_SWAPCHAIN)
        || IDXGISwapChain_Present_Original != nullptr) {
        return IDXGISwapChain_Present_Original != nullptr;
    }
    // All swapchains share the Present functions. ReShade does not wrap WARP devices, so no add-on sees this one, and its
    // factory is not ReShade's either.
    const HMODULE d3d11 = LoadLibraryW(L"d3d11.dll");
    const auto create_device = reinterpret_cast<PFN_D3D11_CREATE_DEVICE>(
        d3d11 != nullptr ? GetProcAddress(d3d11, "D3D11CreateDevice") : nullptr);
    if (create_device == nullptr) return false;
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<IDXGIDevice> dxgi_device;
    Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
    Microsoft::WRL::ComPtr<IDXGIFactory2> factory;
    Microsoft::WRL::ComPtr<IDXGISwapChain1> swapchain;
    HRESULT hr = create_device(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, &device, nullptr, nullptr);
    if (SUCCEEDED(hr)) hr = device.As(&dxgi_device);
    if (SUCCEEDED(hr)) hr = dxgi_device->GetAdapter(&adapter);
    if (SUCCEEDED(hr)) hr = adapter->GetParent(IID_PPV_ARGS(&factory));
    if (SUCCEEDED(hr)) hr = CreateUnusedSwapchain(factory.Get(), device.Get(), &swapchain);
    if (FAILED(hr)) {
        LogWarn("[HookVulkanDriverPresent] no swapchain to find Present with: 0x%08X", static_cast<unsigned>(hr));
        return false;
    }
    const MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::DXGI_SWAPCHAIN);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) return false;
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::DXGI_SWAPCHAIN);
    void** const vtable = *reinterpret_cast<void***>(swapchain.Get());
    return CreateAndEnableHook(vtable[8], IDXGISwapChain_Present_Detour, (LPVOID*)&IDXGISwapChain_Present_Original,
                               "IDXGISwapChain::Present (Vulkan driver)")
           && CreateAndEnableHook(vtable[22], IDXGISwapChain_Present1_Detour, (LPVOID*)&IDXGISwapChain_Present1_Original,
                                  "IDXGISwapChain1::Present1 (Vulkan driver)");
}

// GUID for Display Commander per-swapchain data (DCDxgiSwapchainData blob). Do not conflict with ReShade SKID.
constexpr GUID kDcDxgiSwapchainData = {0xdc7b2f81, 0xc4d5, 0x4e0f, {0x9b, 0x3e, 0x2d, 0x5f, 0x6c, 0x7e, 0x8f, 0x9a}};

bool LoadDCDxgiSwapchainData(IDXGISwapChain* swapchain, DCDxgiSwapchainData* out) {
    if (swapchain == nullptr || out == nullptr) return false;
    *out = DCDxgiSwapchainData{};
    UINT size = sizeof(DCDxgiSwapchainData);
    HRESULT hr = swapchain->GetPrivateData(kDcDxgiSwapchainData, &size, out);
    return SUCCEEDED(hr) && size == sizeof(DCDxgiSwapchainData);
}

void SaveDCDxgiSwapchainData(IDXGISwapChain* swapchain, const DCDxgiSwapchainData* data) {
    if (swapchain == nullptr || data == nullptr) return;
    swapchain->SetPrivateData(kDcDxgiSwapchainData, sizeof(DCDxgiSwapchainData), data);
}

std::atomic<std::shared_ptr<DCDxgiSwapchainData>> g_last_d3d9_dc_swapchain_data{nullptr};

void SaveDCDxgiSwapchainDataForD3D9(const DCDxgiSwapchainData* data) {
    if (data == nullptr) return;
    g_last_d3d9_dc_swapchain_data.store(std::make_shared<DCDxgiSwapchainData>(*data),
                                        std::memory_order_release);
}

}  // namespace display_commanderhooks::dxgi
