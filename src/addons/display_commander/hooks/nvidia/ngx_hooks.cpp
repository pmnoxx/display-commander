#include "ngx_hooks.hpp"
#include <excpt.h>
#include <MinHook.h>
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "../../../../external/nvidia-dlss/include/nvsdk_ngx_defs.h"
#include "../../../../external/nvidia-dlss/include/nvsdk_ngx_defs_dlssg.h"
#include "../../globals.hpp"
#include "../../settings/advanced_tab_settings.hpp"
#include "../../settings/swapchain_tab_settings.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"
#include "../hook_suppression_manager.hpp"

// NGX type definitions (minimal subset needed for hooks)
#define NVSDK_CONV __cdecl

// Forward declarations for DirectX types
struct ID3D12Device;
struct ID3D12GraphicsCommandList;
struct ID3D11Device;
struct ID3D11DeviceContext;

// Forward declarations for Vulkan NGX (opaque handles; nvsdk_ngx_vk.h)
struct VkInstance_T;
typedef VkInstance_T* VkInstance;
struct VkPhysicalDevice_T;
typedef VkPhysicalDevice_T* VkPhysicalDevice;
struct VkDevice_T;
typedef VkDevice_T* VkDevice;
struct VkCommandBuffer_T;
typedef VkCommandBuffer_T* VkCommandBuffer;

// Loader proc types for NVSDK_NGX_VULKAN_Init / Init_with_ProjectID (x64 same as PFN_vk* in Vulkan)
typedef void* (*PFN_vkGetInstanceProcAddr)(VkInstance instance, const char* pName);
typedef void* (*PFN_vkGetDeviceProcAddr)(VkDevice device, const char* pName);

// NGX types
typedef struct NVSDK_NGX_Parameter NVSDK_NGX_Parameter;
typedef struct NVSDK_NGX_Handle NVSDK_NGX_Handle;
typedef struct NVSDK_NGX_FeatureCommonInfo NVSDK_NGX_FeatureCommonInfo;

// Using official NVIDIA NGX enums from nvsdk_ngx_defs.h

// Helper function to get feature name from enum
const char* GetNGXFeatureName(NVSDK_NGX_Feature feature) {
    switch (feature) {
        case NVSDK_NGX_Feature_Reserved0:             return "Reserved0";
        case NVSDK_NGX_Feature_SuperSampling:         return "SuperSampling (DLSS)";
        case NVSDK_NGX_Feature_InPainting:            return "InPainting";
        case NVSDK_NGX_Feature_ImageSuperResolution:  return "ImageSuperResolution";
        case NVSDK_NGX_Feature_SlowMotion:            return "SlowMotion";
        case NVSDK_NGX_Feature_VideoSuperResolution:  return "VideoSuperResolution";
        case NVSDK_NGX_Feature_Reserved1:             return "Reserved1";
        case NVSDK_NGX_Feature_Reserved2:             return "Reserved2";
        case NVSDK_NGX_Feature_Reserved3:             return "Reserved3";
        case NVSDK_NGX_Feature_ImageSignalProcessing: return "ImageSignalProcessing";
        case NVSDK_NGX_Feature_DeepResolve:           return "DeepResolve";
        case NVSDK_NGX_Feature_FrameGeneration:       return "FrameGeneration (DLSS-G)";
        case NVSDK_NGX_Feature_DeepDVC:               return "DeepDVC";
        case NVSDK_NGX_Feature_RayReconstruction:     return "RayReconstruction";
        case NVSDK_NGX_Feature_Reserved14:            return "Reserved14";
        case NVSDK_NGX_Feature_Reserved15:            return "Reserved15";
        case NVSDK_NGX_Feature_Reserved16:            return "Reserved16";
        case NVSDK_NGX_Feature_Reserved_SDK:          return "Reserved SDK";
        case NVSDK_NGX_Feature_Reserved_Core:         return "Reserved Core";
        case NVSDK_NGX_Feature_Reserved_Unknown:      return "Reserved Unknown";
        default:                                      return "Unknown Feature";
    }
}

// Helper function to get engine type name from enum
const char* GetNGXEngineTypeName(NVSDK_NGX_EngineType engineType) {
    switch (engineType) {
        case NVSDK_NGX_ENGINE_TYPE_CUSTOM:    return "Custom";
        case NVSDK_NGX_ENGINE_TYPE_UNREAL:    return "Unreal Engine";
        case NVSDK_NGX_ENGINE_TYPE_UNITY:     return "Unity";
        case NVSDK_NGX_ENGINE_TYPE_OMNIVERSE: return "Omniverse";
        default:                              return "Unknown Engine";
    }
}

// Progress callback type
typedef void(NVSDK_CONV* PFN_NVSDK_NGX_ProgressCallback)(float InCurrentProgress, bool& OutShouldCancel);

// Handle tracking for NGX features
static std::map<NVSDK_NGX_Handle*, NVSDK_NGX_Feature> g_ngx_handle_map;

namespace {
// Debug tab: session-only overrides for frame generation on D3D11/D3D12/Vulkan EvaluateFeature (-1 = use game values).
std::atomic<int> s_debug_dlssg_multiframe_mfc{-1};
std::atomic<int> s_debug_dlssg_mfc_max{-1};
std::atomic<int> s_debug_dlssg_mode{-1};
std::atomic<int> s_debug_dlssg_enable_interp{-1};

std::atomic<uint64_t> s_debug_dlssg_evaluate_override_apply_count{0};
std::atomic<uint64_t> s_debug_dlssg_evaluate_override_last_ns{0};

// Not defined in bundled nvsdk_ngx_defs_dlssg.h; int via SetI (matches sl::DLSSGMode: off=0, on=1, auto=2).
static constexpr const char* kNgxDlssgParameterMode = "DLSSG.Mode";
static constexpr const char* kNgxDlssgParameterEnableInterp = "DLSSG.EnableInterp";

// No frames are generated until the next evaluation says so. The mode stays: it is the game's setting, and many games
// tell it only when it changes, not again after a new resolution or window.
static void NoteFrameGenerationStopped() { g_ngx_parameters.update_int(kNgxDlssgParameterEnableInterp, 0); }
} // namespace

int GetDebugDLSSGMultiFrameCountOverride() {
    return s_debug_dlssg_multiframe_mfc.load(std::memory_order_relaxed);
}

void SetDebugDLSSGMultiFrameCountOverride(int multiframe_count) {
    if (multiframe_count < -1 || multiframe_count > 5) {
        return;
    }
    s_debug_dlssg_multiframe_mfc.store(multiframe_count, std::memory_order_relaxed);
}

int GetDebugDLSSGMultiFrameCountMaxOverride() {
    return s_debug_dlssg_mfc_max.load(std::memory_order_relaxed);
}

void SetDebugDLSSGMultiFrameCountMaxOverride(int multiframe_count_max) {
    if (multiframe_count_max < -1 || multiframe_count_max > 5) {
        return;
    }
    s_debug_dlssg_mfc_max.store(multiframe_count_max, std::memory_order_relaxed);
}

int GetDebugDLSSGModeOverride() {
    return s_debug_dlssg_mode.load(std::memory_order_relaxed);
}

void SetDebugDLSSGModeOverride(int mode) {
    if (mode < -1 || mode > 2) {
        return;
    }
    s_debug_dlssg_mode.store(mode, std::memory_order_relaxed);
}

int GetDebugDLSSGEnableInterpOverride() {
    return s_debug_dlssg_enable_interp.load(std::memory_order_relaxed);
}

void SetDebugDLSSGEnableInterpOverride(int enable_interp) {
    if (enable_interp < -1 || enable_interp > 1) {
        return;
    }
    s_debug_dlssg_enable_interp.store(enable_interp, std::memory_order_relaxed);
}

uint64_t GetDebugDLSSGEvaluateOverrideApplyCount() {
    return s_debug_dlssg_evaluate_override_apply_count.load(std::memory_order_relaxed);
}

uint64_t GetDebugDLSSGEvaluateOverrideLastApplyTimeNs() {
    return s_debug_dlssg_evaluate_override_last_ns.load(std::memory_order_relaxed);
}

// Using official NVIDIA NGX enums from nvsdk_ngx_defs.h

#define NVSDK_NGX_SUCCEED(value) (((value) & 0xFFF00000) != NVSDK_NGX_Result_Fail)
#define NVSDK_NGX_FAILED(value)  (((value) & 0xFFF00000) == NVSDK_NGX_Result_Fail)

// Helper functions for handle tracking
static void TrackNGXHandle(NVSDK_NGX_Handle* handle, NVSDK_NGX_Feature feature) {
    CALL_GUARD_NO_TS();
    if (handle == nullptr) return;

    utils::SRWLockExclusive lock(utils::g_ngx_handle_mutex);
    g_ngx_handle_map[handle] = feature;

    // Update global tracking variables (reference count: game can create another feature before releasing previous)
    switch (feature) {
        case NVSDK_NGX_Feature_SuperSampling:
            g_dlss_enabled.fetch_add(1);
            g_dlss_was_active_once.store(true);
            // Many games enable Ray Reconstruction as part of DLSS (params/mode), not a separate CreateFeature.
            // Mark RR as "seen" when DLSS is created so the UI shows CreateFeature seen for RR in those cases.
            g_ray_reconstruction_was_active_once.store(true);
            LogInfo("NGX DLSS Super Resolution enabled (count=%u)", g_dlss_enabled.load());
            break;
        case NVSDK_NGX_Feature_FrameGeneration:
            g_dlssg_enabled.fetch_add(1);
            g_dlssg_was_active_once.store(true);
            LogInfo("NGX DLSS Frame Generation enabled (count=%u)", g_dlssg_enabled.load());
            break;
        case NVSDK_NGX_Feature_RayReconstruction:
            g_ray_reconstruction_enabled.fetch_add(1);
            g_ray_reconstruction_was_active_once.store(true);
            LogInfo("NGX Ray Reconstruction enabled (count=%u)", g_ray_reconstruction_enabled.load());
            break;
    }
}

static void UntrackNGXHandle(NVSDK_NGX_Handle* handle) {
    CALL_GUARD_NO_TS();
    if (handle == nullptr) return;

    utils::SRWLockExclusive lock(utils::g_ngx_handle_mutex);
    auto it = g_ngx_handle_map.find(handle);
    if (it != g_ngx_handle_map.end()) {
        NVSDK_NGX_Feature feature = it->second;
        g_ngx_handle_map.erase(it);

        // Update global tracking variables (decrement ref count; saturate at 0 to avoid underflow)
        switch (feature) {
            case NVSDK_NGX_Feature_SuperSampling: {
                uint32_t before = g_dlss_enabled.fetch_sub(1);
                if (before == 0) g_dlss_enabled.fetch_add(1);
                LogInfo("NGX DLSS Super Resolution disabled (count=%u)", g_dlss_enabled.load());
                break;
            }
            case NVSDK_NGX_Feature_FrameGeneration: {
                uint32_t before = g_dlssg_enabled.fetch_sub(1);
                if (before == 0) g_dlssg_enabled.fetch_add(1);
                LogInfo("NGX DLSS Frame Generation disabled (count=%u)", g_dlssg_enabled.load());
                if (g_dlssg_enabled.load() == 0) NoteFrameGenerationStopped();
                break;
            }
            case NVSDK_NGX_Feature_RayReconstruction: {
                uint32_t before = g_ray_reconstruction_enabled.fetch_sub(1);
                if (before == 0) g_ray_reconstruction_enabled.fetch_add(1);
                LogInfo("NGX Ray Reconstruction disabled (count=%u)", g_ray_reconstruction_enabled.load());
                break;
            }
        }
    }
}

static NVSDK_NGX_Feature GetFeatureFromHandle(NVSDK_NGX_Handle* handle) {
    CALL_GUARD_NO_TS();
    if (handle == nullptr) return static_cast<NVSDK_NGX_Feature>(-1);

    utils::SRWLockExclusive lock(utils::g_ngx_handle_mutex);
    auto it = g_ngx_handle_map.find(handle);
    return (it != g_ngx_handle_map.end()) ? it->second : static_cast<NVSDK_NGX_Feature>(-1);
}

// Cleanup function to clear handle map and reset tracking variables
static void CleanupNGXHandleTracking() {
    CALL_GUARD_NO_TS();
    utils::SRWLockExclusive lock(utils::g_ngx_handle_mutex);
    g_ngx_handle_map.clear();

    // Reset all tracking counters and "was active once" flags
    g_dlss_enabled.store(0);
    g_dlssg_enabled.store(0);
    g_ray_reconstruction_enabled.store(0);
    g_dlss_was_active_once.store(false);
    g_dlssg_was_active_once.store(false);
    g_ray_reconstruction_was_active_once.store(false);

    NoteFrameGenerationStopped();

    LogInfo("NGX handle tracking cleaned up");
}

// NGX function pointer type definitions
using NVSDK_NGX_Parameter_SetF_pfn = void(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                       float InValue);
using NVSDK_NGX_Parameter_SetD_pfn = void(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                       double InValue);
using NVSDK_NGX_Parameter_SetI_pfn = void(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                       int InValue);
using NVSDK_NGX_Parameter_SetUI_pfn = void(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                        unsigned int InValue);
using NVSDK_NGX_Parameter_SetULL_pfn = void(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                         unsigned long long InValue);

// NGX parameter getter function pointer types
using NVSDK_NGX_Parameter_GetI_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                                   int* OutValue);
using NVSDK_NGX_Parameter_GetUI_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter,
                                                                    const char* InName, unsigned int* OutValue);
using NVSDK_NGX_Parameter_GetULL_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter,
                                                                     const char* InName, unsigned long long* OutValue);
using NVSDK_NGX_Parameter_GetVoidPointer_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter* InParameter,
                                                                             const char* InName, void** OutValue);

// #define DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI 1

// nvsdk_ngx.h: several exports share one name but differ by NGX_SNIPPET_BUILD / #else (see file note ~L114). Summary:
// - D3D11/D3D12 Init: NGX_SNIPPET_BUILD -> 4 args (device then InSDKVersion). Else -> 5 args (+ InFeatureInfo before
//   InSDKVersion). Same export name; detour arity must match the loaded module + caller. Build-time: define
//   DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI=1 (CMake option DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI) to compile 4-arg Init
//   detours/typedefs like the snippet branch; default OFF = 5-arg SDK Init.
// - D3D11/D3D12 Init_Ext: Prototypes appear only under NGX_SNIPPET_BUILD in nvsdk_ngx.h (5 args). The SDK #else branch
//   does not declare D3D Init_Ext (Init + FeatureInfo is the public Init surface there).
// - D3D11/D3D12 Init_with_ProjectID: Prototypes only when NGX_SNIPPET_BUILD is undefined (7 args). Snippet branch omits
//   these declarations entirely (not a different count—absent vs present in the header).
// - D3D11/D3D12 CreateFeature: Always 4 parameter slots in the header; InParameters is const* under NGX_SNIPPET_BUILD
//   and non-const* in the #else branch (qualifier differs, not the argument count).
// - UpdateFeature: Prototype only in #else (2 args). Omitted when NGX_SNIPPET_BUILD (export may be absent for snippet
//   builds).

#if defined(DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI) && DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI
// 4-arg Init (nvsdk_ngx.h NGX_SNIPPET_BUILD branch) — DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI in CMake.
using NVSDK_NGX_D3D12_Init_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                               const wchar_t* InApplicationDataPath,
                                                               ID3D12Device* InDevice, NVSDK_NGX_Version InSDKVersion);
#else
// 5-arg Init (public SDK #else) — default build.
using NVSDK_NGX_D3D12_Init_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                               const wchar_t* InApplicationDataPath,
                                                               ID3D12Device* InDevice,
                                                               const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                                               NVSDK_NGX_Version InSDKVersion);
#endif
// 5-arg Init_Ext as in nvsdk_ngx.h NGX_SNIPPET_BUILD block; not declared for D3D in SDK #else — see block above.
using NVSDK_NGX_D3D12_Init_Ext_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                                   const wchar_t* InApplicationDataPath,
                                                                   ID3D12Device* InDevice,
                                                                   NVSDK_NGX_Version InSDKVersion,
                                                                   const NVSDK_NGX_Parameter* InParameters);
// 7-arg Init_with_ProjectID; declarations skipped in nvsdk_ngx.h when NGX_SNIPPET_BUILD — see block above.
using NVSDK_NGX_D3D12_Init_with_ProjectID_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, ID3D12Device* InDevice, const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
    NVSDK_NGX_Version InSDKVersion);
using NVSDK_NGX_D3D12_GetParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_D3D12_GetCapabilityParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_D3D12_AllocateParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
// 4 param slots; InParameters is const* here (NGX_SNIPPET_BUILD style); header #else uses non-const* — see ABI block.
using NVSDK_NGX_D3D12_CreateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D12GraphicsCommandList* InCmdList,
                                                                        NVSDK_NGX_Feature InFeatureID,
                                                                        const NVSDK_NGX_Parameter* InParameters,
                                                                        NVSDK_NGX_Handle** OutHandle);
using NVSDK_NGX_D3D12_ReleaseFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Handle* InHandle);
using NVSDK_NGX_D3D12_EvaluateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D12GraphicsCommandList* InCmdList,
                                                                          const NVSDK_NGX_Handle* InFeatureHandle,
                                                                          const NVSDK_NGX_Parameter* InParameters,
                                                                          PFN_NVSDK_NGX_ProgressCallback InCallback);

#if defined(DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI) && DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI
using NVSDK_NGX_D3D11_Init_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                               const wchar_t* InApplicationDataPath,
                                                               ID3D11Device* InDevice, NVSDK_NGX_Version InSDKVersion);
#else
using NVSDK_NGX_D3D11_Init_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                               const wchar_t* InApplicationDataPath,
                                                               ID3D11Device* InDevice,
                                                               const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                                               NVSDK_NGX_Version InSDKVersion);
#endif
// 5-arg Init_Ext (snippet branch only in header for D3D) — see ABI block above.
using NVSDK_NGX_D3D11_Init_Ext_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(unsigned long long InApplicationId,
                                                                   const wchar_t* InApplicationDataPath,
                                                                   ID3D11Device* InDevice,
                                                                   NVSDK_NGX_Version InSDKVersion,
                                                                   const NVSDK_NGX_Parameter* InParameters);
// 7-arg Init_with_ProjectID (SDK branch only in header) — see ABI block above.
using NVSDK_NGX_D3D11_Init_with_ProjectID_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, ID3D11Device* InDevice, const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
    NVSDK_NGX_Version InSDKVersion);
using NVSDK_NGX_D3D11_GetParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_D3D11_GetCapabilityParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_D3D11_AllocateParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
// 4 param slots; const* InParameters = NGX_SNIPPET_BUILD branch; #else is non-const* — see ABI block above.
using NVSDK_NGX_D3D11_CreateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D11DeviceContext* InDevCtx,
                                                                        NVSDK_NGX_Feature InFeatureID,
                                                                        const NVSDK_NGX_Parameter* InParameters,
                                                                        NVSDK_NGX_Handle** OutHandle);
using NVSDK_NGX_D3D11_ReleaseFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Handle* InHandle);
using NVSDK_NGX_D3D11_EvaluateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D11DeviceContext* InDevCtx,
                                                                          const NVSDK_NGX_Handle* InFeatureHandle,
                                                                          const NVSDK_NGX_Parameter* InParameters,
                                                                          PFN_NVSDK_NGX_ProgressCallback InCallback);

// ProgressCallback_C: OutShouldCancel is pointer (C ABI)
typedef void(NVSDK_CONV* PFN_NVSDK_NGX_ProgressCallback_C)(float InCurrentProgress, bool* OutShouldCancel);
using NVSDK_NGX_D3D11_Shutdown1_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D11Device* InDevice);
using NVSDK_NGX_D3D12_Shutdown1_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(ID3D12Device* InDevice);
using NVSDK_NGX_D3D11_EvaluateFeature_C_pfn =
    NVSDK_NGX_Result(NVSDK_CONV*)(ID3D11DeviceContext* InDevCtx, const NVSDK_NGX_Handle* InFeatureHandle,
                                  const NVSDK_NGX_Parameter* InParameters, PFN_NVSDK_NGX_ProgressCallback_C InCallback);
using NVSDK_NGX_D3D12_EvaluateFeature_C_pfn =
    NVSDK_NGX_Result(NVSDK_CONV*)(ID3D12GraphicsCommandList* InCmdList, const NVSDK_NGX_Handle* InFeatureHandle,
                                  const NVSDK_NGX_Parameter* InParameters, PFN_NVSDK_NGX_ProgressCallback_C InCallback);

using NVSDK_NGX_VULKAN_EvaluateFeature_pfn =
    NVSDK_NGX_Result(NVSDK_CONV*)(VkCommandBuffer InCmdList, const NVSDK_NGX_Handle* InFeatureHandle,
                                  const NVSDK_NGX_Parameter* InParameters, PFN_NVSDK_NGX_ProgressCallback InCallback);
using NVSDK_NGX_VULKAN_EvaluateFeature_C_pfn =
    NVSDK_NGX_Result(NVSDK_CONV*)(VkCommandBuffer InCmdList, const NVSDK_NGX_Handle* InFeatureHandle,
                                  const NVSDK_NGX_Parameter* InParameters, PFN_NVSDK_NGX_ProgressCallback_C InCallback);

// Public SDK #else nvsdk_ngx_vk.h — 9-arg Init, 10-arg Init_with_ProjectID (not NGX_SNIPPET_BUILD).
using NVSDK_NGX_VULKAN_Init_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(
    unsigned long long InApplicationId, const wchar_t* InApplicationDataPath, VkInstance InInstance,
    VkPhysicalDevice InPD, VkDevice InDevice, PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
    const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo, NVSDK_NGX_Version InSDKVersion);
using NVSDK_NGX_VULKAN_Init_with_ProjectID_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, VkInstance InInstance, VkPhysicalDevice InPD, VkDevice InDevice,
    PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
    const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo, NVSDK_NGX_Version InSDKVersion);
using NVSDK_NGX_VULKAN_Shutdown1_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(VkDevice InDevice);
using NVSDK_NGX_VULKAN_GetParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
/** D3D11/D3D12/Vulkan GetParameters share this signature (prime vtable after Init without per-API casts at call sites). */
using NVSDK_NGX_GetParameters_Outlet_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_VULKAN_GetCapabilityParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_VULKAN_AllocateParameters_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Parameter** OutParameters);
using NVSDK_NGX_VULKAN_CreateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(VkCommandBuffer InCmdList,
                                                                        NVSDK_NGX_Feature InFeatureID,
                                                                        const NVSDK_NGX_Parameter* InParameters,
                                                                        NVSDK_NGX_Handle** OutHandle);
using NVSDK_NGX_VULKAN_CreateFeature1_pfn =
    NVSDK_NGX_Result(NVSDK_CONV*)(VkDevice InDevice, VkCommandBuffer InCmdList, NVSDK_NGX_Feature InFeatureID,
                                  const NVSDK_NGX_Parameter* InParameters, NVSDK_NGX_Handle** OutHandle);
using NVSDK_NGX_VULKAN_ReleaseFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(NVSDK_NGX_Handle* InHandle);

// 2 args; nvsdk_ngx.h declares UpdateFeature only when NGX_SNIPPET_BUILD is undefined — see ABI block above.
using NVSDK_NGX_UpdateFeature_pfn = NVSDK_NGX_Result(NVSDK_CONV*)(const NVSDK_NGX_Application_Identifier* ApplicationId,
                                                                  const NVSDK_NGX_Feature FeatureID);

// Original function pointers
NVSDK_NGX_Parameter_SetF_pfn NVSDK_NGX_Parameter_SetF_Original = nullptr;
NVSDK_NGX_Parameter_SetD_pfn NVSDK_NGX_Parameter_SetD_Original = nullptr;
NVSDK_NGX_Parameter_SetI_pfn NVSDK_NGX_Parameter_SetI_Original = nullptr;
NVSDK_NGX_Parameter_SetUI_pfn NVSDK_NGX_Parameter_SetUI_Original = nullptr;
NVSDK_NGX_Parameter_SetULL_pfn NVSDK_NGX_Parameter_SetULL_Original = nullptr;

// NGX parameter getter original function pointers
NVSDK_NGX_Parameter_GetI_pfn NVSDK_NGX_Parameter_GetI_Original = nullptr;
NVSDK_NGX_Parameter_GetUI_pfn NVSDK_NGX_Parameter_GetUI_Original = nullptr;
NVSDK_NGX_Parameter_GetULL_pfn NVSDK_NGX_Parameter_GetULL_Original = nullptr;
NVSDK_NGX_Parameter_GetVoidPointer_pfn NVSDK_NGX_Parameter_GetVoidPointer_Original = nullptr;

// DLSS optimal settings callback: NGX fills OutWidth/OutHeight (and related) into InParams
typedef NVSDK_NGX_Result(NVSDK_CONV* PFN_NVSDK_NGX_DLSS_GetOptimalSettingsCallback)(NVSDK_NGX_Parameter* InParams);
static PFN_NVSDK_NGX_DLSS_GetOptimalSettingsCallback g_ngx_dlss_optimal_settings_callback_original = nullptr;

static NVSDK_NGX_Result NVSDK_CONV DLSSOptimalSettingsCallback_Proxy(NVSDK_NGX_Parameter* InParams) {
    CALL_GUARD_NO_TS();
    if (g_ngx_dlss_optimal_settings_callback_original == nullptr) {
        return NVSDK_NGX_Result_Fail;
    }
    unsigned int width = 0;
    unsigned int height = 0;
    NVSDK_NGX_Parameter_GetUI_Original(InParams, NVSDK_NGX_Parameter_Width, &width);
    NVSDK_NGX_Parameter_GetUI_Original(InParams, NVSDK_NGX_Parameter_Height, &height);

    // Use last real value of PerfQualityValue (from GetI/GetUI/SetI detours), fallback to InParams if not yet set
    int perf_quality_val = -1;
    if (!g_ngx_parameters.get_as_int(std::string(NVSDK_NGX_Parameter_PerfQualityValue), perf_quality_val)
        && NVSDK_NGX_Parameter_GetI_Original != nullptr) {
        NVSDK_NGX_Parameter_GetI_Original(InParams, NVSDK_NGX_Parameter_PerfQualityValue, &perf_quality_val);
    }
    if (perf_quality_val >= 0 && perf_quality_val <= 4) {
        const float scale = settings::g_swapchainTabSettings.dlss_internal_resolution_scale.GetValue();
        if (scale > 0.3f && width > 0 && height > 0 && NVSDK_NGX_Parameter_SetUI_Original != nullptr) {
            const unsigned int outWidth = static_cast<unsigned int>(static_cast<float>(width) * scale);
            const unsigned int outHeight = static_cast<unsigned int>(static_cast<float>(height) * scale);
            NVSDK_NGX_Parameter_SetUI_Original(InParams, NVSDK_NGX_Parameter_OutWidth, outWidth);
            NVSDK_NGX_Parameter_SetUI_Original(InParams, NVSDK_NGX_Parameter_OutHeight, outHeight);
            return NVSDK_NGX_Result_Success;
        }
    }
    return g_ngx_dlss_optimal_settings_callback_original(InParams);
}

// NGX initialization function originals
NVSDK_NGX_D3D12_Init_pfn NVSDK_NGX_D3D12_Init_Original = nullptr;
NVSDK_NGX_D3D12_Init_Ext_pfn NVSDK_NGX_D3D12_Init_Ext_Original = nullptr;
NVSDK_NGX_D3D12_Init_with_ProjectID_pfn NVSDK_NGX_D3D12_Init_with_ProjectID_Original = nullptr;
NVSDK_NGX_D3D12_GetParameters_pfn NVSDK_NGX_D3D12_GetParameters_Original = nullptr;
NVSDK_NGX_D3D12_GetCapabilityParameters_pfn NVSDK_NGX_D3D12_GetCapabilityParameters_Original = nullptr;
NVSDK_NGX_D3D12_AllocateParameters_pfn NVSDK_NGX_D3D12_AllocateParameters_Original = nullptr;
NVSDK_NGX_D3D12_CreateFeature_pfn NVSDK_NGX_D3D12_CreateFeature_Original = nullptr;
NVSDK_NGX_D3D12_ReleaseFeature_pfn NVSDK_NGX_D3D12_ReleaseFeature_Original = nullptr;
NVSDK_NGX_D3D12_EvaluateFeature_pfn NVSDK_NGX_D3D12_EvaluateFeature_Original = nullptr;
NVSDK_NGX_D3D12_Shutdown1_pfn NVSDK_NGX_D3D12_Shutdown1_Original = nullptr;
NVSDK_NGX_D3D12_EvaluateFeature_C_pfn NVSDK_NGX_D3D12_EvaluateFeature_C_Original = nullptr;

NVSDK_NGX_D3D11_Init_pfn NVSDK_NGX_D3D11_Init_Original = nullptr;
NVSDK_NGX_D3D11_Init_Ext_pfn NVSDK_NGX_D3D11_Init_Ext_Original = nullptr;
NVSDK_NGX_D3D11_Init_with_ProjectID_pfn NVSDK_NGX_D3D11_Init_with_ProjectID_Original = nullptr;
NVSDK_NGX_D3D11_GetParameters_pfn NVSDK_NGX_D3D11_GetParameters_Original = nullptr;
NVSDK_NGX_D3D11_GetCapabilityParameters_pfn NVSDK_NGX_D3D11_GetCapabilityParameters_Original = nullptr;
NVSDK_NGX_D3D11_AllocateParameters_pfn NVSDK_NGX_D3D11_AllocateParameters_Original = nullptr;
NVSDK_NGX_D3D11_CreateFeature_pfn NVSDK_NGX_D3D11_CreateFeature_Original = nullptr;
NVSDK_NGX_D3D11_ReleaseFeature_pfn NVSDK_NGX_D3D11_ReleaseFeature_Original = nullptr;
NVSDK_NGX_D3D11_EvaluateFeature_pfn NVSDK_NGX_D3D11_EvaluateFeature_Original = nullptr;
NVSDK_NGX_D3D11_Shutdown1_pfn NVSDK_NGX_D3D11_Shutdown1_Original = nullptr;
NVSDK_NGX_D3D11_EvaluateFeature_C_pfn NVSDK_NGX_D3D11_EvaluateFeature_C_Original = nullptr;

NVSDK_NGX_VULKAN_Init_pfn NVSDK_NGX_VULKAN_Init_Original = nullptr;
NVSDK_NGX_VULKAN_Init_with_ProjectID_pfn NVSDK_NGX_VULKAN_Init_with_ProjectID_Original = nullptr;
NVSDK_NGX_VULKAN_Shutdown1_pfn NVSDK_NGX_VULKAN_Shutdown1_Original = nullptr;
NVSDK_NGX_VULKAN_GetParameters_pfn NVSDK_NGX_VULKAN_GetParameters_Original = nullptr;
NVSDK_NGX_VULKAN_GetCapabilityParameters_pfn NVSDK_NGX_VULKAN_GetCapabilityParameters_Original = nullptr;
NVSDK_NGX_VULKAN_AllocateParameters_pfn NVSDK_NGX_VULKAN_AllocateParameters_Original = nullptr;
NVSDK_NGX_VULKAN_CreateFeature_pfn NVSDK_NGX_VULKAN_CreateFeature_Original = nullptr;
NVSDK_NGX_VULKAN_CreateFeature1_pfn NVSDK_NGX_VULKAN_CreateFeature1_Original = nullptr;
NVSDK_NGX_VULKAN_ReleaseFeature_pfn NVSDK_NGX_VULKAN_ReleaseFeature_Original = nullptr;
NVSDK_NGX_VULKAN_EvaluateFeature_pfn NVSDK_NGX_VULKAN_EvaluateFeature_Original = nullptr;
NVSDK_NGX_VULKAN_EvaluateFeature_C_pfn NVSDK_NGX_VULKAN_EvaluateFeature_C_Original = nullptr;

// UpdateFeature original function pointer
NVSDK_NGX_UpdateFeature_pfn NVSDK_NGX_UpdateFeature_Original = nullptr;

/** Table-driven NGX hook install: name, detour, original. Export names: use Init_with_ProjectID (not Init_ProjectID).
 * Init / Init_Ext / CreateFeature / UpdateFeature: see nvsdk_ngx.h NGX_SNIPPET_BUILD vs #else (ABI block above typedefs). */
struct NGXHookEntry {
    const char* name;
    LPVOID detour;
    LPVOID* original;
};

// Global flag to track if vtable hooks are installed
static bool g_ngx_vtable_hooks_installed = false;
// True after InstallNGXHooks successfully applied export hooks (not suppressed / not null module).
static bool g_ngx_init_hooks_installed = false;

// DLSS preset parameter names arrays
static const std::vector<std::string> g_dlss_sr_preset_params = {
    "DLSS.Hint.Render.Preset.Quality",      "DLSS.Hint.Render.Preset.Balanced",
    "DLSS.Hint.Render.Preset.Performance",  "DLSS.Hint.Render.Preset.UltraPerformance",
    "DLSS.Hint.Render.Preset.UltraQuality", "DLSS.Hint.Render.Preset.DLAA"};

static const std::vector<std::string> g_dlss_rr_preset_params = {
    "RayReconstruction.Hint.Render.Preset.Quality",      "RayReconstruction.Hint.Render.Preset.Balanced",
    "RayReconstruction.Hint.Render.Preset.Performance",  "RayReconstruction.Hint.Render.Preset.UltraPerformance",
    "RayReconstruction.Hint.Render.Preset.UltraQuality", "RayReconstruction.Hint.Render.Preset.DLAA"};

// Helper function to check if a parameter name is in the DLSS preset array
static bool IsDLSSPresetParameter(const std::string& param_name, const std::vector<std::string>& preset_params) {
    return std::find(preset_params.begin(), preset_params.end(), param_name) != preset_params.end();
}

// Function to automatically set DLSS preset parameters during initialization
static void ApplyDLSSPresetParameters(NVSDK_NGX_Parameter* InParameters) {
    CALL_GUARD_NO_TS();
    if (InParameters == nullptr) {
        return;
    }

    // Check if presets have already been applied
    if (g_ngx_presets_initialized.load()) {
        return;
    }

    const bool preset_override_enabled = settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue();
    const NVSDK_NGX_PerfQuality_Value quality_preset =
        GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());

    // Nothing to apply: skip if neither SR/RR nor Quality preset override is active
    if (!preset_override_enabled && static_cast<int>(quality_preset) < 0) {
        return;
    }

    LogInfo("Applying DLSS preset parameters during NGX initialization...");

    // Get preset values for SR/RR (only used when preset override is enabled)
    int sr_preset = preset_override_enabled
                        ? GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue())
                        : -1;
    int rr_preset = preset_override_enabled
                        ? GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue())
                        : -1;

    // Apply DLSS Super Resolution preset parameters
    if (sr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
        for (const auto& param_name : g_dlss_sr_preset_params) {
            if (NVSDK_NGX_Parameter_SetI_Original != nullptr) {
                NVSDK_NGX_Parameter_SetI_Original(InParameters, param_name.c_str(), sr_preset);
                g_ngx_parameters.update_int(param_name, sr_preset);
                if (sr_preset == 0) {
                    LogInfo("Applied DLSS SR preset: %s -> %d (DLSS Default)", param_name.c_str(), sr_preset);
                } else {
                    LogInfo("Applied DLSS SR preset: %s -> %d (Preset %c)", param_name.c_str(), sr_preset,
                            'A' + sr_preset - 1);
                }
            }
        }
    }

    // Apply DLSS Ray Reconstruction preset parameters
    if (rr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
        for (const auto& param_name : g_dlss_rr_preset_params) {
            if (NVSDK_NGX_Parameter_SetI_Original != nullptr) {
                NVSDK_NGX_Parameter_SetI_Original(InParameters, param_name.c_str(), rr_preset);
                g_ngx_parameters.update_int(param_name, rr_preset);
                if (rr_preset == 0) {
                    LogInfo("Applied DLSS RR preset: %s -> %d (DLSS Default)", param_name.c_str(), rr_preset);
                } else {
                    LogInfo("Applied DLSS RR preset: %s -> %d (Preset %c)", param_name.c_str(), rr_preset,
                            'A' + rr_preset - 1);
                }
            }
        }
    }

    // Apply DLSS Quality Preset (PerfQualityValue: Performance, Balanced, Quality, etc.)
    if (static_cast<int>(quality_preset) >= 0 && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
        const int quality_preset_int = static_cast<int>(quality_preset);
        NVSDK_NGX_Parameter_SetI_Original(InParameters, NVSDK_NGX_Parameter_PerfQualityValue, quality_preset_int);
        g_ngx_parameters.update_int(NVSDK_NGX_Parameter_PerfQualityValue, quality_preset_int);
        LogInfo("Applied DLSS Quality Preset (PerfQualityValue) -> %d", quality_preset_int);
    }

    // Mark as initialized
    g_ngx_presets_initialized.store(true);
    LogInfo("DLSS preset parameters applied successfully");
}

// Shared path when GetParameters / GetCapabilityParameters / AllocateParameters (or Init-time prime) yields a parameter
// object: install parameter vtable hooks (once), track last pointer, apply DLSS preset overrides.
static void OnNGXParameterOutletSuccess(NVSDK_NGX_Parameter* params, const char* context) {
    CALL_GUARD_NO_TS();
    if (params == nullptr) {
        return;
    }
    HookNGXParameterVTable(params, context);
    g_last_ngx_parameter.store(params);
    ApplyDLSSPresetParameters(params);
}

// Call NGX GetParameters via original (not detour) after successful Init so vtable hooks can install early when the
// runtime supports it. No-op if hooks already installed or export was not hooked.
static void TryPrimeNGXParameterHooksViaGetParameters(NVSDK_NGX_GetParameters_Outlet_pfn get_parameters_original,
                                                      const char* context) {
    CALL_GUARD_NO_TS();
    if (get_parameters_original == nullptr || g_ngx_vtable_hooks_installed) {
        return;
    }
    NVSDK_NGX_Parameter* params = nullptr;
    const NVSDK_NGX_Result ret = get_parameters_original(&params);
    if (ret == NVSDK_NGX_Result_Success && params != nullptr) {
        OnNGXParameterOutletSuccess(params, context);
    }
}

// Function to reset NGX preset initialization flag
void ResetNGXPresetInitialization() {
    CALL_GUARD_NO_TS();
    g_ngx_presets_initialized.store(false);
    LogInfo("NGX preset initialization flag reset - presets will be reapplied on next initialization");
}

// Hooked NVSDK_NGX_Parameter_SetF function
void NVSDK_CONV NVSDK_NGX_Parameter_SetF_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName, float InValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_setf_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Store parameter in thread-safe storage (store original game value)
    if (InName != nullptr) {
        g_ngx_parameters.update_float(std::string(InName), InValue);
    }

    // Check for override value
    float override_value = InValue;
    bool has_override = false;
    if (InName != nullptr) {
        float override_val;
        if (g_ngx_parameter_overrides.get_as_float(std::string(InName), override_val)) {
            override_value = override_val;
            has_override = true;
        }
    }

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        if (has_override) {
            LogInfo("NGX Parameter SetF called - Name: %s, Game Value: %f, Override: %f", InName ? InName : "null",
                    InValue, override_value);
        } else {
            LogInfo("NGX Parameter SetF called - Name: %s, Value: %f", InName ? InName : "null", InValue);
        }
        log_count++;
    }

    // Call original function with override value if present
    if (NVSDK_NGX_Parameter_SetF_Original != nullptr) {
        NVSDK_NGX_Parameter_SetF_Original(InParameter, InName, override_value);
    }
}

// Hooked NVSDK_NGX_Parameter_SetD function
void NVSDK_CONV NVSDK_NGX_Parameter_SetD_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName, double InValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_setd_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Store parameter in thread-safe storage (store original game value)
    if (InName != nullptr) {
        g_ngx_parameters.update_double(std::string(InName), InValue);
    }

    // Check for override value
    double override_value = InValue;
    bool has_override = false;
    if (InName != nullptr) {
        double override_val;
        if (g_ngx_parameter_overrides.get_as_double(std::string(InName), override_val)) {
            override_value = override_val;
            has_override = true;
        }
    }

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        if (has_override) {
            LogInfo("NGX Parameter SetD called - Name: %s, Game Value: %f, Override: %f", InName ? InName : "null",
                    InValue, override_value);
        } else {
            LogInfo("NGX Parameter SetD called - Name: %s, Value: %f", InName ? InName : "null", InValue);
        }
        log_count++;
    }

    // Call original function with override value if present
    if (NVSDK_NGX_Parameter_SetD_Original != nullptr) {
        NVSDK_NGX_Parameter_SetD_Original(InParameter, InName, override_value);
    }
}

// Hooked NVSDK_NGX_Parameter_SetI function
void NVSDK_CONV NVSDK_NGX_Parameter_SetI_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName, int InValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_seti_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // DLSS preset override logic
    if (InName != nullptr && settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue()) {
        std::string param_name = std::string(InName);

        // Check for DLSS Super Resolution preset parameters
        if (IsDLSSPresetParameter(param_name, g_dlss_sr_preset_params)) {
            int sr_preset = GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue());
            if (sr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
                InValue = sr_preset;
                if (sr_preset == 0) {
                    LogInfoThrottled(100, "DLSS SR preset override: %s -> %d (DLSS Default)", param_name.c_str(),
                                     InValue);
                } else {
                    LogInfoThrottled(100, "DLSS SR preset override: %s -> %d (Preset %c)", param_name.c_str(), InValue,
                                     'A' + sr_preset - 1);
                }
            }
        }

        // Check for DLSS Ray Reconstruction preset parameters
        if (IsDLSSPresetParameter(param_name, g_dlss_rr_preset_params)) {
            int rr_preset = GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue());
            if (rr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
                InValue = rr_preset;
                if (rr_preset == 0) {
                    LogInfoThrottled(100, "DLSS RR preset override: %s -> %d (DLSS Default)", param_name.c_str(),
                                     InValue);
                } else {
                    LogInfoThrottled(100, "DLSS RR preset override: %s -> %d (Preset %c)", param_name.c_str(), InValue,
                                     'A' + rr_preset - 1);
                }
            }
        }
    }
    if (InName != nullptr && strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
        const NVSDK_NGX_PerfQuality_Value quality_preset =
            GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
        const int quality_preset_int = static_cast<int>(quality_preset);
        if (quality_preset_int >= 0 && static_cast<int>(InValue) >= 0 && quality_preset_int != InValue) {
            LogInfoThrottled(100, "DLSS Quality Preset override: %s -> %d -> %d", InName, InValue, quality_preset_int);
            InValue = quality_preset_int;
        }
    }

    // DLSS auto-exposure override (override DLSS.Feature.Create.Flags)
    if (InName != nullptr && strcmp(InName, "DLSS.Feature.Create.Flags") == 0) {
        const std::string force_ae = settings::g_swapchainTabSettings.dlss_forced_auto_exposure.GetValue();
        const unsigned int flags = static_cast<unsigned int>(InValue);
        constexpr unsigned int k_auto_exposure = NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
        if (force_ae == "Force Off") {
            if ((flags & k_auto_exposure) == k_auto_exposure) {
                InValue = static_cast<int>(flags & ~k_auto_exposure);
                LogInfoThrottled(100, "DLSS auto-exposure override: Force Off");
            }
        } else if (force_ae == "Force On") {
            if ((flags & k_auto_exposure) == 0) {
                InValue = static_cast<int>(flags | k_auto_exposure);
                LogInfoThrottled(100, "DLSS auto-exposure override: Force On");
            }
        }
    }

    // Store parameter in thread-safe storage (store original game value before override check)
    int original_value = InValue;
    if (InName != nullptr) {
        g_ngx_parameters.update_int(std::string(InName), original_value);
    }

    // Check for override value (after DLSS preset override logic)
    int override_value = InValue;
    bool has_override = false;
    if (InName != nullptr) {
        int override_val;
        if (g_ngx_parameter_overrides.get_as_int(std::string(InName), override_val)) {
            override_value = override_val;
            has_override = true;
        }
    }

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        if (has_override) {
            LogInfo("NGX Parameter SetI called - Name: %s, Game Value: %d, Override: %d", InName ? InName : "null",
                    original_value, override_value);
        } else {
            LogInfo("NGX Parameter SetI called - Name: %s, Value: %d", InName ? InName : "null", InValue);
        }
        log_count++;
    }

    // Call original function with override value if present
    if (NVSDK_NGX_Parameter_SetI_Original != nullptr) {
        NVSDK_NGX_Parameter_SetI_Original(InParameter, InName, override_value);
    }
}

// Hooked NVSDK_NGX_Parameter_SetUI function
void NVSDK_CONV NVSDK_NGX_Parameter_SetUI_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                 unsigned int InValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_setui_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // DLSS preset override logic
    if (InName != nullptr && settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue()) {
        std::string param_name = std::string(InName);

        // Check for DLSS Super Resolution preset parameters
        if (IsDLSSPresetParameter(param_name, g_dlss_sr_preset_params)) {
            int sr_preset = GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue());
            if (sr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
                InValue = static_cast<unsigned int>(sr_preset);
                if (sr_preset == 0) {
                    LogInfoThrottled(20, "DLSS SR preset override: %s -> %u (DLSS Default)", param_name.c_str(),
                                     InValue);
                } else {
                    LogInfoThrottled(20, "DLSS SR preset override: %s -> %u (Preset %c)", param_name.c_str(), InValue,
                                     'A' + sr_preset - 1);
                }
            }
        }

        // Check for DLSS Ray Reconstruction preset parameters
        if (IsDLSSPresetParameter(param_name, g_dlss_rr_preset_params)) {
            int rr_preset = GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue());
            if (rr_preset >= 0) {  // -1 = Game Default (no override), 0 = DLSS Default, 1+ = Preset A+
                InValue = static_cast<unsigned int>(rr_preset);
                if (rr_preset == 0) {
                    LogInfoThrottled(20, "DLSS RR preset override: %s -> %u (DLSS Default)", param_name.c_str(),
                                     InValue);
                } else {
                    LogInfoThrottled(20, "DLSS RR preset override: %s -> %u (Preset %c)", param_name.c_str(), InValue,
                                     'A' + rr_preset - 1);
                }
            }
        }
    }
    if (InName != nullptr && strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
        const NVSDK_NGX_PerfQuality_Value quality_preset =
            GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
        const int quality_preset_int = static_cast<int>(quality_preset);
        if (quality_preset_int >= 0 && static_cast<int>(InValue) >= 0 && quality_preset_int != InValue) {
            LogInfoThrottled(20, "DLSS Quality Preset override: %s -> %d -> %d", InName, InValue, quality_preset_int);
            InValue = quality_preset_int;
        }
    }

    // DLSS auto-exposure override (override DLSS.Feature.Create.Flags)
    if (InName != nullptr && strcmp(InName, "DLSS.Feature.Create.Flags") == 0) {
        const std::string force_ae = settings::g_swapchainTabSettings.dlss_forced_auto_exposure.GetValue();
        unsigned int flags = InValue;
        constexpr unsigned int k_auto_exposure = NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
        if (force_ae == "Force Off") {
            if ((flags & k_auto_exposure) == k_auto_exposure) {
                InValue = flags & ~k_auto_exposure;
                LogInfoThrottled(20, "DLSS auto-exposure override (SetUI): Force Off");
            }
        } else if (force_ae == "Force On") {
            if ((flags & k_auto_exposure) == 0) {
                InValue = flags | k_auto_exposure;
                LogInfoThrottled(20, "DLSS auto-exposure override (SetUI): Force On");
            }
        }
    }

    // Store parameter in thread-safe storage (store original game value before override check)
    unsigned int original_value = InValue;
    if (InName != nullptr) {
        g_ngx_parameters.update_uint(std::string(InName), original_value);
    }

    // Check for override value (after DLSS preset override logic)
    unsigned int override_value = InValue;
    bool has_override = false;
    if (InName != nullptr) {
        unsigned int override_val;
        if (g_ngx_parameter_overrides.get_as_uint(std::string(InName), override_val)) {
            override_value = override_val;
            has_override = true;
        }
    }

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        if (has_override) {
            LogInfo("NGX Parameter SetUI called - Name: %s, Game Value: %u, Override: %u", InName ? InName : "null",
                    original_value, override_value);
        } else {
            LogInfo("NGX Parameter SetUI called - Name: %s, Value: %u", InName ? InName : "null", InValue);
        }
        log_count++;
    }

    // Call original function with override value if present
    if (NVSDK_NGX_Parameter_SetUI_Original != nullptr) {
        NVSDK_NGX_Parameter_SetUI_Original(InParameter, InName, override_value);
    }
}

// Hooked NVSDK_NGX_Parameter_SetULL function
void NVSDK_CONV NVSDK_NGX_Parameter_SetULL_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                  unsigned long long InValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_setull_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // DLSS auto-exposure override (DLSS.Feature.Create.Flags may be set as 32-bit value in low bits)
    if (InName != nullptr && strcmp(InName, "DLSS.Feature.Create.Flags") == 0) {
        const std::string force_ae = settings::g_swapchainTabSettings.dlss_forced_auto_exposure.GetValue();
        unsigned int flags = static_cast<unsigned int>(InValue & 0xFFFFFFFFu);
        constexpr unsigned int k_auto_exposure = NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
        if (force_ae == "Force Off") {
            if ((flags & k_auto_exposure) == k_auto_exposure) {
                InValue = (InValue & ~0xFFFFFFFFULL) | (flags & ~k_auto_exposure);
                LogInfoThrottled(20, "DLSS auto-exposure override (SetULL): Force Off");
            }
        } else if (force_ae == "Force On") {
            if ((flags & k_auto_exposure) == 0) {
                InValue = (InValue & ~0xFFFFFFFFULL) | (flags | k_auto_exposure);
                LogInfoThrottled(20, "DLSS auto-exposure override (SetULL): Force On");
            }
        }
    }
    if (InName != nullptr && strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
        const NVSDK_NGX_PerfQuality_Value quality_preset =
            GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
        const int quality_preset_int = static_cast<int>(quality_preset);
        if (quality_preset_int >= 0 && static_cast<int>(InValue) >= 0 && quality_preset_int != InValue) {
            LogInfoThrottled(20, "DLSS Quality Preset override: %s -> %d -> %d", InName, InValue, quality_preset_int);
            InValue = quality_preset_int;
        }
    }

    // Store parameter in thread-safe storage (store original game value)
    if (InName != nullptr) {
        g_ngx_parameters.update_ull(std::string(InName), InValue);
    }

    // Check for override value
    unsigned long long override_value = InValue;
    bool has_override = false;
    if (InName != nullptr) {
        uint64_t override_val;
        if (g_ngx_parameter_overrides.get_as_ull(std::string(InName), override_val)) {
            override_value = override_val;
            has_override = true;
        }
    }

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        if (has_override) {
            LogInfo("NGX Parameter SetULL called - Name: %s, Game Value: %llu, Override: %llu",
                    InName ? InName : "null", InValue, override_value);
        } else {
            LogInfo("NGX Parameter SetULL called - Name: %s, Value: %llu", InName ? InName : "null", InValue);
        }
        log_count++;
    }

    // Call original function with override value if present
    if (NVSDK_NGX_Parameter_SetULL_Original != nullptr) {
        NVSDK_NGX_Parameter_SetULL_Original(InParameter, InName, override_value);
    }
}

// Hooked NVSDK_NGX_Parameter_GetI function
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_Parameter_GetI_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                            int* OutValue) {
    CALL_GUARD_NO_TS();
    ApplyDLSSPresetParameters(InParameter);
    // Increment NGX counters
    g_ngx_counters.parameter_geti_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Call original function
    if (NVSDK_NGX_Parameter_GetI_Original != nullptr) {
        auto res = NVSDK_NGX_Parameter_GetI_Original(InParameter, InName, OutValue);
        if (res == NVSDK_NGX_Result_Success && OutValue != nullptr && InName != nullptr) {
            /*
            const float scale = settings::g_swapchainTabSettings.dlss_internal_resolution_scale.GetValue();
            if (scale > 0.0f) {
                int base_val = 0;
                const char* param_width = NVSDK_NGX_Parameter_Width;
                const char* param_height = NVSDK_NGX_Parameter_Height;
                auto get_i = NVSDK_NGX_Parameter_GetI_Original;
                if (strcmp(InName, NVSDK_NGX_Parameter_OutWidth) == 0
                    && get_i(InParameter, param_width, &base_val) == NVSDK_NGX_Result_Success) {
                    if (*OutValue < base_val) {
                        *OutValue = (std::max)(1, static_cast<int>(static_cast<float>(base_val) * scale));
                        NVSDK_NGX_Parameter_SetI_Detour(InParameter, InName, *OutValue);
                    }
                } else if (strcmp(InName, NVSDK_NGX_Parameter_OutHeight) == 0
                           && get_i(InParameter, param_height, &base_val) == NVSDK_NGX_Result_Success) {
                    if (*OutValue < base_val) {
                        *OutValue = (std::max)(1, static_cast<int>(static_cast<float>(base_val) * scale));
                        NVSDK_NGX_Parameter_SetI_Detour(InParameter, InName, *OutValue);
                    }
                }
            }*/
            // Override DLSS / Ray Reconstruction render preset GetI when preset override is enabled
            if (settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue()) {
                const std::string name_str(InName);
                if (IsDLSSPresetParameter(name_str, g_dlss_sr_preset_params)) {
                    const int sr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue());
                    if (sr_preset >= 0) {
                        *OutValue = sr_preset;
                        NVSDK_NGX_Parameter_SetI_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                } else if (IsDLSSPresetParameter(name_str, g_dlss_rr_preset_params)) {
                    const int rr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue());
                    if (rr_preset >= 0) {
                        *OutValue = rr_preset;
                        NVSDK_NGX_Parameter_SetI_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                }
            }
            // Override DLSS Quality Preset (PerfQualityValue) when override is not Game Default
            if (strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
                const NVSDK_NGX_PerfQuality_Value quality_preset =
                    GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
                const int quality_preset_int = static_cast<int>(quality_preset);
                if (quality_preset_int >= 0 && static_cast<int>(*OutValue) >= 0) {
                    *OutValue = quality_preset_int;
                    NVSDK_NGX_Parameter_SetI_Detour(InParameter, InName, *OutValue);
                    res = NVSDK_NGX_Result_Success;
                }
            }
        }
        if (res == NVSDK_NGX_Result_Success) {
            g_ngx_parameters.update_int(std::string(InName), *OutValue);
        }
        return res;
    }

    return NVSDK_NGX_Result_Fail;
}

// Hooked NVSDK_NGX_Parameter_GetUI function
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_Parameter_GetUI_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                             unsigned int* OutValue) {
    CALL_GUARD_NO_TS();
    ApplyDLSSPresetParameters(InParameter);
    // Increment NGX counters
    g_ngx_counters.parameter_getui_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Call original function
    if (NVSDK_NGX_Parameter_GetUI_Original != nullptr) {
        auto res = NVSDK_NGX_Parameter_GetUI_Original(InParameter, InName, OutValue);
        /*  if (res == NVSDK_NGX_Result_Success && OutValue != nullptr && InName != nullptr) {
              float scale = settings::g_swapchainTabSettings.dlss_internal_resolution_scale.GetValue();
              if (scale > 0.0f) {
                  unsigned int base_val = 0;
                  const char* param_width = NVSDK_NGX_Parameter_Width;
                  const char* param_height = NVSDK_NGX_Parameter_Height;
                  auto get_ui = NVSDK_NGX_Parameter_GetUI_Original;
                  if (strcmp(InName, NVSDK_NGX_Parameter_OutWidth) == 0
                      && get_ui(InParameter, param_width, &base_val) == NVSDK_NGX_Result_Success) {
                      *OutValue = (std::max)(1u, static_cast<unsigned int>(static_cast<float>(base_val) * scale));
                      NVSDK_NGX_Parameter_SetUI_Detour(InParameter, InName, *OutValue);
                  } else if (strcmp(InName, NVSDK_NGX_Parameter_OutHeight) == 0
                             && get_ui(InParameter, param_height, &base_val) == NVSDK_NGX_Result_Success) {
                      *OutValue = (std::max)(1u, static_cast<unsigned int>(static_cast<float>(base_val) * scale));
                      NVSDK_NGX_Parameter_SetUI_Detour(InParameter, InName, *OutValue);
                  }
              }
          }*/
        {  // Override DLSS / Ray Reconstruction render preset GetUI when preset override is enabled
            if (settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue()) {
                const std::string name_str(InName);
                if (IsDLSSPresetParameter(name_str, g_dlss_sr_preset_params)) {
                    const int sr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue());
                    if (sr_preset >= 0) {
                        *OutValue = static_cast<unsigned int>(sr_preset);
                        NVSDK_NGX_Parameter_SetUI_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                } else if (IsDLSSPresetParameter(name_str, g_dlss_rr_preset_params)) {
                    const int rr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue());
                    if (rr_preset >= 0) {
                        *OutValue = static_cast<unsigned int>(rr_preset);
                        NVSDK_NGX_Parameter_SetUI_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                }
            }
            // Override DLSS Quality Preset (PerfQualityValue) when override is not Game Default
            if (strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
                const NVSDK_NGX_PerfQuality_Value quality_preset =
                    GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
                const int quality_preset_int = static_cast<int>(quality_preset);
                if (quality_preset_int >= 0 && static_cast<int>(*OutValue) >= 0) {
                    *OutValue = static_cast<unsigned int>(quality_preset_int);
                    NVSDK_NGX_Parameter_SetUI_Detour(InParameter, InName, *OutValue);
                    res = NVSDK_NGX_Result_Success;
                }
            }
            if (res == NVSDK_NGX_Result_Success) {
                g_ngx_parameters.update_uint(std::string(InName), *OutValue);
            }
        }

        return res;
    }

    return NVSDK_NGX_Result_Fail;
}

// Hooked NVSDK_NGX_Parameter_GetULL function
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_Parameter_GetULL_Detour(NVSDK_NGX_Parameter* InParameter, const char* InName,
                                                              unsigned long long* OutValue) {
    CALL_GUARD_NO_TS();
    ApplyDLSSPresetParameters(InParameter);
    // Increment NGX counters
    g_ngx_counters.parameter_getull_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Call original function
    if (NVSDK_NGX_Parameter_GetULL_Original != nullptr) {
        auto res = NVSDK_NGX_Parameter_GetULL_Original(InParameter, InName, OutValue);
        /* if (res == NVSDK_NGX_Result_Success && OutValue != nullptr && InName != nullptr) {
             float scale = settings::g_swapchainTabSettings.dlss_internal_resolution_scale.GetValue();
             if (scale > 0.0f) {
                 unsigned long long base_val = 0;
                 const char* param_width = NVSDK_NGX_Parameter_Width;
                 const char* param_height = NVSDK_NGX_Parameter_Height;
                 auto get_ull = NVSDK_NGX_Parameter_GetULL_Original;
                 if (strcmp(InName, NVSDK_NGX_Parameter_OutWidth) == 0
                     && get_ull(InParameter, param_width, &base_val) == NVSDK_NGX_Result_Success) {
                     *OutValue = (std::max)(1ULL, static_cast<unsigned long long>(static_cast<float>(base_val) *
         scale)); NVSDK_NGX_Parameter_SetULL_Detour(InParameter, InName, *OutValue); } else if (strcmp(InName,
         NVSDK_NGX_Parameter_OutHeight) == 0
                            && get_ull(InParameter, param_height, &base_val) == NVSDK_NGX_Result_Success) {
                     *OutValue = (std::max)(1ULL, static_cast<unsigned long long>(static_cast<float>(base_val) *
         scale)); NVSDK_NGX_Parameter_SetULL_Detour(InParameter, InName, *OutValue);
                 }
             }
         }*/
        {
            // Override DLSS / Ray Reconstruction render preset GetULL when preset override is enabled
            if (settings::g_swapchainTabSettings.dlss_preset_override_enabled.GetValue()) {
                const std::string name_str(InName);
                if (IsDLSSPresetParameter(name_str, g_dlss_sr_preset_params)) {
                    const int sr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_sr_preset_override.GetValue());
                    if (sr_preset >= 0) {
                        *OutValue = static_cast<unsigned long long>(sr_preset);
                        NVSDK_NGX_Parameter_SetULL_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                } else if (IsDLSSPresetParameter(name_str, g_dlss_rr_preset_params)) {
                    const int rr_preset =
                        GetDLSSPresetValue(settings::g_swapchainTabSettings.dlss_rr_preset_override.GetValue());
                    if (rr_preset >= 0) {
                        *OutValue = static_cast<unsigned long long>(rr_preset);
                        NVSDK_NGX_Parameter_SetULL_Detour(InParameter, InName, *OutValue);
                        res = NVSDK_NGX_Result_Success;
                    }
                }
            }
            // Override DLSS Quality Preset (PerfQualityValue) when override is not Game Default
            if (strcmp(InName, NVSDK_NGX_Parameter_PerfQualityValue) == 0) {
                const NVSDK_NGX_PerfQuality_Value quality_preset =
                    GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
                const int quality_preset_int = static_cast<int>(quality_preset);
                if (quality_preset_int >= 0 && static_cast<int>(*OutValue) >= 0) {
                    *OutValue = static_cast<unsigned long long>(quality_preset_int);
                    NVSDK_NGX_Parameter_SetULL_Detour(InParameter, InName, *OutValue);
                    res = NVSDK_NGX_Result_Success;
                }
            }
            if (res == NVSDK_NGX_Result_Success) {
                g_ngx_parameters.update_ull(std::string(InName), *OutValue);
            }
        }

        return res;
    }

    return NVSDK_NGX_Result_Fail;
}

// Hooked NVSDK_NGX_Parameter_GetVoidPointer function
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_Parameter_GetVoidPointer_Detour(NVSDK_NGX_Parameter* InParameter,
                                                                      const char* InName, void** OutValue) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.parameter_getvoidpointer_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Log the call (first few times only)
    static int log_count = 0;
    if (log_count < 60) {
        LogInfo("NGX Parameter GetVoidPointer called - Name: %s", InName ? InName : "null");
        log_count++;
    }

    if (NVSDK_NGX_Parameter_GetVoidPointer_Original == nullptr) {
        return NVSDK_NGX_Result_Fail;
    }

    NVSDK_NGX_Result res = NVSDK_NGX_Parameter_GetVoidPointer_Original(InParameter, InName, OutValue);
    if (!NVSDK_NGX_SUCCEED(res) || OutValue == nullptr) {
        return res;
    }

    // Replace DLSSOptimalSettingsCallback with our proxy so we can intercept optimal settings
    // (e.g. Streamline sl.dlss gets this callback and calls it; we wrap it to allow scale overrides)
    if (InName != nullptr && strcmp(InName, NVSDK_NGX_Parameter_DLSSOptimalSettingsCallback) == 0) {
        g_ngx_dlss_optimal_settings_callback_original =
            reinterpret_cast<PFN_NVSDK_NGX_DLSS_GetOptimalSettingsCallback>(*OutValue);
        *OutValue = reinterpret_cast<void*>(DLSSOptimalSettingsCallback_Proxy);
        if (log_count <= 1) {
            LogInfo("NGX DLSSOptimalSettingsCallback replaced with proxy");
        }
    }

    return res;
}

#if defined(DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI) && DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI
// D3D12 Init detour — 4-arg (NGX_SNIPPET_BUILD-style); enable via CMake DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI.
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_Init_Detour(unsigned long long InApplicationId,
                                                        const wchar_t* InApplicationDataPath, ID3D12Device* InDevice,
                                                        NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_init_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D12 Init called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D12_Init_Original != nullptr) {
        const NVSDK_NGX_Result ret =
            NVSDK_NGX_D3D12_Init_Original(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D12_GetParameters_Original),
                "D3D12_Init_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}
#else
// D3D12 Init detour — 5-arg public SDK (#else): InFeatureInfo before InSDKVersion (default build).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_Init_Detour(unsigned long long InApplicationId,
                                                        const wchar_t* InApplicationDataPath, ID3D12Device* InDevice,
                                                        const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                                        NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_init_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D12 Init called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D12_Init_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_D3D12_Init_Original(InApplicationId, InApplicationDataPath, InDevice,
                                                                   InFeatureInfo, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D12_GetParameters_Original),
                "D3D12_Init_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}
#endif

// D3D12 Init_Ext detour — 5 args as in nvsdk_ngx.h NGX_SNIPPET_BUILD; D3D Init_Ext not in SDK #else branch (see ABI
// block above typedefs).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_Init_Ext_Detour(unsigned long long InApplicationId,
                                                            const wchar_t* InApplicationDataPath,
                                                            ID3D12Device* InDevice, NVSDK_NGX_Version InSDKVersion,
                                                            const NVSDK_NGX_Parameter* InParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_init_ext_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D12 Init Ext called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D12_Init_Ext_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_D3D12_Init_Ext_Original(
            InApplicationId, InApplicationDataPath, InDevice, InSDKVersion, InParameters);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D12_GetParameters_Original),
                "D3D12_Init_Ext_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}

// D3D12 Init_with_ProjectID detour — 7 args; nvsdk_ngx.h omits these prototypes when NGX_SNIPPET_BUILD (see ABI block).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_Init_with_ProjectID_Detour(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, ID3D12Device* InDevice, const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
    NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_init_projectid_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D12 Init ProjectID called - ProjectId: %s", InProjectId ? InProjectId : "null");

    if (NVSDK_NGX_D3D12_Init_with_ProjectID_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_D3D12_Init_with_ProjectID_Original(
            InProjectId, InEngineType, InEngineVersion, InApplicationDataPath, InDevice, InFeatureInfo, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D12_GetParameters_Original),
                "D3D12_Init_with_ProjectID_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}

// Log common NGX CreateFeature parameters (Width, Height, OutWidth, OutHeight, PerfQualityValue) when getters are
// available
static void LogNGXCreateFeatureParameters(NVSDK_NGX_Parameter* InParameters) {
    CALL_GUARD_NO_TS();
    if (InParameters == nullptr) {
        return;
    }
    if (NVSDK_NGX_Parameter_GetUI_Original == nullptr && NVSDK_NGX_Parameter_GetI_Original == nullptr) {
        return;
    }
    unsigned int width = 0, height = 0, out_width = 0, out_height = 0;
    int perf_quality = -1;
    bool have_any = false;
    if (NVSDK_NGX_Parameter_GetUI_Original != nullptr) {
        if (NVSDK_NGX_SUCCEED(NVSDK_NGX_Parameter_GetUI_Original(InParameters, NVSDK_NGX_Parameter_Width, &width))) {
            have_any = true;
        }
        if (NVSDK_NGX_SUCCEED(NVSDK_NGX_Parameter_GetUI_Original(InParameters, NVSDK_NGX_Parameter_Height, &height))) {
            have_any = true;
        }
        if (NVSDK_NGX_SUCCEED(
                NVSDK_NGX_Parameter_GetUI_Original(InParameters, NVSDK_NGX_Parameter_OutWidth, &out_width))) {
            have_any = true;
        }
        if (NVSDK_NGX_SUCCEED(
                NVSDK_NGX_Parameter_GetUI_Original(InParameters, NVSDK_NGX_Parameter_OutHeight, &out_height))) {
            have_any = true;
        }
    }
    if (NVSDK_NGX_Parameter_GetI_Original != nullptr) {
        if (NVSDK_NGX_SUCCEED(
                NVSDK_NGX_Parameter_GetI_Original(InParameters, NVSDK_NGX_Parameter_PerfQualityValue, &perf_quality))) {
            have_any = true;
        }
    }
    if (have_any) {
        LogInfo("  NGX params: Width=%u Height=%u OutWidth=%u OutHeight=%u PerfQualityValue=%d", width, height,
                out_width, out_height, perf_quality);
    }
}

// Last time DLSS drew the picture, without and with Ray Reconstruction.
static std::atomic<LONGLONG> g_dlss_last_evaluate_ns{0};
static std::atomic<LONGLONG> g_ray_reconstruction_last_evaluate_ns{0};

// The game has DLSS draw a picture or generate a frame.
static void NoteEvaluate(const NVSDK_NGX_Handle* InFeatureHandle, const NVSDK_NGX_Parameter* InParameters) {
    CALL_GUARD_NO_TS();
    const NVSDK_NGX_Feature feature = GetFeatureFromHandle(const_cast<NVSDK_NGX_Handle*>(InFeatureHandle));
    if (feature == NVSDK_NGX_Feature_SuperSampling) {
        g_dlss_last_evaluate_ns.store(utils::get_now_ns());
    } else if (feature == NVSDK_NGX_Feature_RayReconstruction) {
        g_ray_reconstruction_last_evaluate_ns.store(utils::get_now_ns());
    }
    if (feature != NVSDK_NGX_Feature_FrameGeneration || NVSDK_NGX_Parameter_GetI_Original == nullptr) {
        return;
    }

    int enable_interp = 0;
    if (NVSDK_NGX_SUCCEED(
            NVSDK_NGX_Parameter_GetI_Original(const_cast<NVSDK_NGX_Parameter*>(InParameters), "DLSSG.EnableInterp",
                                              &enable_interp))) {
        g_ngx_parameters.update_int("DLSSG.EnableInterp", enable_interp);
        if (enable_interp == 1) {
            g_dlssg_last_generate_ns.store(utils::get_now_ns());
        }
    }

    // The count the provider really gets: slDLSSGSetOptions reports the game's value, but add-ons (MFG Unlock)
    // override it afterwards, so the last-written DLSSG.MultiFrameCount can be stale.
    unsigned int multi_frame_count = 0;
    if (NVSDK_NGX_Parameter_GetUI_Original != nullptr
        && NVSDK_NGX_SUCCEED(NVSDK_NGX_Parameter_GetUI_Original(const_cast<NVSDK_NGX_Parameter*>(InParameters),
                                                                "DLSSG.MultiFrameCount", &multi_frame_count))) {
        g_ngx_parameters.update_uint("DLSSG.MultiFrameCount.Evaluate", multi_frame_count);
    }
}

// D3D12 CreateFeature detour — 4 param slots; const InParameters matches NGX_SNIPPET_BUILD; #else uses non-const* (same
// count). See ABI block above typedefs.
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_CreateFeature_Detour(ID3D12GraphicsCommandList* InCmdList,
                                                                 NVSDK_NGX_Feature InFeatureID,
                                                                 const NVSDK_NGX_Parameter* InParameters,
                                                                 NVSDK_NGX_Handle** OutHandle) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_createfeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    CALL_GUARD_NO_TS();

    LogInfo("NGX D3D12 CreateFeature called - FeatureID: %d", InFeatureID);

    if (InFeatureID == NVSDK_NGX_Feature_FrameGeneration) {
        g_ngx_counters.framegen_create_attempt_count.fetch_add(1);
    }

    // Hook the parameter vtable if we have parameters (const_cast for our preset override / logging only)
    if (InParameters != nullptr) {
        CALL_GUARD_NO_TS();
        NVSDK_NGX_Parameter* params_mut = const_cast<NVSDK_NGX_Parameter*>(InParameters);
        CALL_GUARD_NO_TS();
        HookNGXParameterVTable(params_mut, "D3D12_CreateFeature");
        CALL_GUARD_NO_TS();
        LogNGXCreateFeatureParameters(params_mut);
        CALL_GUARD_NO_TS();
        // Override PerfQualityValue at CreateFeature for DLSS (FeatureID 1) when user has a non-Game Default preset
        CALL_GUARD_NO_TS();
        if (InFeatureID == NVSDK_NGX_Feature_SuperSampling && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
            CALL_GUARD_NO_TS();
            const NVSDK_NGX_PerfQuality_Value override_preset =
                GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
            const int override_preset_int = static_cast<int>(override_preset);
            CALL_GUARD_NO_TS();
            if (override_preset_int >= 0) {
                NVSDK_NGX_Parameter_SetI_Original(params_mut, NVSDK_NGX_Parameter_PerfQualityValue,
                                                  override_preset_int);
                g_ngx_parameters.update_int(NVSDK_NGX_Parameter_PerfQualityValue, override_preset_int);
                LogInfo("  NGX CreateFeature: overrode PerfQualityValue -> %d", override_preset_int);
            }
            CALL_GUARD_NO_TS();
        }
    }

    if (NVSDK_NGX_D3D12_CreateFeature_Original != nullptr) {
        CALL_GUARD_NO_TS();
        auto res = NVSDK_NGX_D3D12_CreateFeature_Original(InCmdList, InFeatureID, InParameters, OutHandle);
        CALL_GUARD_NO_TS();

        // Track the handle and feature type if creation was successful
        CALL_GUARD_NO_TS();
        if (res == NVSDK_NGX_Result_Success && OutHandle != nullptr && *OutHandle != nullptr) {
            TrackNGXHandle(*OutHandle, InFeatureID);
        }
        CALL_GUARD_NO_TS();
        return res;
    }

    return NVSDK_NGX_Result_Fail;
}

// D3D12 ReleaseFeature detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_ReleaseFeature_Detour(NVSDK_NGX_Handle* InHandle) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_releasefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Get feature type before releasing to log which feature is being released
    NVSDK_NGX_Feature feature = GetFeatureFromHandle(InHandle);
    if (feature != static_cast<NVSDK_NGX_Feature>(-1)) {
        const char* featureName = "Unknown";
        switch (feature) {
            case NVSDK_NGX_Feature_SuperSampling:     featureName = "DLSS Super Resolution"; break;
            case NVSDK_NGX_Feature_FrameGeneration:   featureName = "DLSS Frame Generation"; break;
            case NVSDK_NGX_Feature_RayReconstruction: featureName = "Ray Reconstruction"; break;
        }
        if (feature == NVSDK_NGX_Feature_FrameGeneration) {
            LogInfo("NGX D3D12 ReleaseFeature called - Releasing %s", featureName);
        } else {
            LogInfo("NGX D3D12 ReleaseFeature called - Releasing %s", featureName);
        }
    } else {
        LogInfo("NGX D3D12 ReleaseFeature called - Unknown feature handle");
    }

    if (NVSDK_NGX_D3D12_ReleaseFeature_Original != nullptr) {
        auto result = NVSDK_NGX_D3D12_ReleaseFeature_Original(InHandle);

        // Untrack the handle after successful release
        if (result == NVSDK_NGX_Result_Success) {
            UntrackNGXHandle(InHandle);
        }

        return result;
    }

    return NVSDK_NGX_Result_Fail;
}

namespace {

// Debug NGX tab: push multiplier/max/mode onto the same NVSDK_NGX_Parameter object the game passes to EvaluateFeature.
void ApplyDebugDLSSGParameterOverridesForEvaluate(NVSDK_NGX_Parameter* param,
                                                  const NVSDK_NGX_Handle* feature_handle) {
    CALL_GUARD_NO_TS();
    if (param == nullptr) {
        return;
    }
    NVSDK_NGX_Handle* handle_for_lookup = const_cast<NVSDK_NGX_Handle*>(feature_handle);
    if (GetFeatureFromHandle(handle_for_lookup) != NVSDK_NGX_Feature_FrameGeneration) {
        return;
    }

    bool any_applied = false;

    const int mfc_override = s_debug_dlssg_multiframe_mfc.load(std::memory_order_relaxed);
    if (mfc_override >= 0 && NVSDK_NGX_Parameter_SetUI_Original != nullptr) {
        const unsigned int v = static_cast<unsigned int>(mfc_override);
        NVSDK_NGX_Parameter_SetUI_Original(param, NVSDK_NGX_DLSSG_Parameter_MultiFrameCount, v);
        g_ngx_parameters.update_uint("DLSSG.MultiFrameCount", v);
        any_applied = true;
    }

    const int mfc_max_override = s_debug_dlssg_mfc_max.load(std::memory_order_relaxed);
    if (mfc_max_override >= 0 && NVSDK_NGX_Parameter_SetUI_Original != nullptr) {
        const unsigned int v = static_cast<unsigned int>(mfc_max_override);
        NVSDK_NGX_Parameter_SetUI_Original(param, NVSDK_NGX_DLSSG_Parameter_MultiFrameCountMax, v);
        g_ngx_parameters.update_uint("DLSSG.MultiFrameCountMax", v);
        any_applied = true;
    }

    const int mode_override = s_debug_dlssg_mode.load(std::memory_order_relaxed);
    if (mode_override >= 0 && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
        NVSDK_NGX_Parameter_SetI_Original(param, kNgxDlssgParameterMode, mode_override);
        g_ngx_parameters.update_int("DLSSG.Mode", mode_override);
        any_applied = true;
    }

    const int interp_override = s_debug_dlssg_enable_interp.load(std::memory_order_relaxed);
    if (interp_override >= 0 && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
        NVSDK_NGX_Parameter_SetI_Original(param, kNgxDlssgParameterEnableInterp, interp_override);
        g_ngx_parameters.update_int("DLSSG.EnableInterp", interp_override);
        any_applied = true;
    }

    if (any_applied) {
        s_debug_dlssg_evaluate_override_apply_count.fetch_add(1, std::memory_order_relaxed);
        s_debug_dlssg_evaluate_override_last_ns.store(static_cast<uint64_t>(utils::get_now_ns()),
                                                      std::memory_order_relaxed);
    }
}

}  // namespace

// D3D12 EvaluateFeature detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_EvaluateFeature_Detour(ID3D12GraphicsCommandList* InCmdList,
                                                                   const NVSDK_NGX_Handle* InFeatureHandle,
                                                                   const NVSDK_NGX_Parameter* InParameters,
                                                                   PFN_NVSDK_NGX_ProgressCallback InCallback) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_evaluatefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // LogInfo("NGX D3D12 EvaluateFeature called");

    // Hook the parameter vtable if we have parameters
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "D3D12_EvaluateFeature");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }

    if (NVSDK_NGX_D3D12_EvaluateFeature_Original != nullptr) {
        return NVSDK_NGX_D3D12_EvaluateFeature_Original(InCmdList, InFeatureHandle, InParameters, InCallback);
    }

    return NVSDK_NGX_Result_Fail;
}

// D3D12 Shutdown1 detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_Shutdown1_Detour(ID3D12Device* InDevice) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_shutdown1_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    CleanupNGXHandleTracking();
    if (NVSDK_NGX_D3D12_Shutdown1_Original != nullptr) {
        return NVSDK_NGX_D3D12_Shutdown1_Original(InDevice);
    }
    return NVSDK_NGX_Result_Fail;
}

// D3D11 Shutdown1 detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_Shutdown1_Detour(ID3D11Device* InDevice) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_shutdown1_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    CleanupNGXHandleTracking();
    if (NVSDK_NGX_D3D11_Shutdown1_Original != nullptr) {
        return NVSDK_NGX_D3D11_Shutdown1_Original(InDevice);
    }
    return NVSDK_NGX_Result_Fail;
}

// D3D12 EvaluateFeature_C detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_EvaluateFeature_C_Detour(ID3D12GraphicsCommandList* InCmdList,
                                                                     const NVSDK_NGX_Handle* InFeatureHandle,
                                                                     const NVSDK_NGX_Parameter* InParameters,
                                                                     PFN_NVSDK_NGX_ProgressCallback_C InCallback) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_evaluatefeature_c_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "D3D12_EvaluateFeature_C");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }
    if (NVSDK_NGX_D3D12_EvaluateFeature_C_Original != nullptr) {
        return NVSDK_NGX_D3D12_EvaluateFeature_C_Original(InCmdList, InFeatureHandle, InParameters, InCallback);
    }
    return NVSDK_NGX_Result_Fail;
}

// D3D11 EvaluateFeature_C detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_EvaluateFeature_C_Detour(ID3D11DeviceContext* InDevCtx,
                                                                     const NVSDK_NGX_Handle* InFeatureHandle,
                                                                     const NVSDK_NGX_Parameter* InParameters,
                                                                     PFN_NVSDK_NGX_ProgressCallback_C InCallback) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_evaluatefeature_c_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "D3D11_EvaluateFeature_C");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }
    if (NVSDK_NGX_D3D11_EvaluateFeature_C_Original != nullptr) {
        return NVSDK_NGX_D3D11_EvaluateFeature_C_Original(InDevCtx, InFeatureHandle, InParameters, InCallback);
    }
    return NVSDK_NGX_Result_Fail;
}

// Vulkan Init detour — 9-arg public SDK (nvsdk_ngx_vk.h #else)
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_Init_Detour(unsigned long long InApplicationId,
                                                          const wchar_t* InApplicationDataPath, VkInstance InInstance,
                                                          VkPhysicalDevice InPD, VkDevice InDevice,
                                                          PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
                                                          const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                                          NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_init_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    LogInfo("NGX Vulkan Init called - AppId: %llu", InApplicationId);
    if (NVSDK_NGX_VULKAN_Init_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_VULKAN_Init_Original(
            InApplicationId, InApplicationDataPath, InInstance, InPD, InDevice, InGIPA, InGDPA, InFeatureInfo,
            InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_VULKAN_GetParameters_Original),
                "Vulkan_Init_GetParameters_prime");
        }
        return ret;
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_Init_with_ProjectID_Detour(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, VkInstance InInstance, VkPhysicalDevice InPD, VkDevice InDevice,
    PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
    const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo, NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_init_projectid_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    LogInfo("NGX Vulkan Init ProjectID called - ProjectId: %s", InProjectId ? InProjectId : "null");
    if (NVSDK_NGX_VULKAN_Init_with_ProjectID_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_VULKAN_Init_with_ProjectID_Original(
            InProjectId, InEngineType, InEngineVersion, InApplicationDataPath, InInstance, InPD, InDevice, InGIPA,
            InGDPA, InFeatureInfo, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_VULKAN_GetParameters_Original),
                "Vulkan_Init_with_ProjectID_GetParameters_prime");
        }
        return ret;
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_Shutdown1_Detour(VkDevice InDevice) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_shutdown1_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    CleanupNGXHandleTracking();
    if (NVSDK_NGX_VULKAN_Shutdown1_Original != nullptr) {
        return NVSDK_NGX_VULKAN_Shutdown1_Original(InDevice);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_GetParameters_Detour(NVSDK_NGX_Parameter** OutParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_getparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;
    if (NVSDK_NGX_VULKAN_GetParameters_Original != nullptr) {
        ret = NVSDK_NGX_VULKAN_GetParameters_Original(OutParameters);
    }
    if (ret == NVSDK_NGX_Result_Success && OutParameters != nullptr && *OutParameters != nullptr) {
        OnNGXParameterOutletSuccess(*OutParameters, "Vulkan_GetParameters");
    }
    return ret;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_GetCapabilityParameters_Detour(NVSDK_NGX_Parameter** OutParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_getcapabilityparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;
    if (NVSDK_NGX_VULKAN_GetCapabilityParameters_Original != nullptr) {
        ret = NVSDK_NGX_VULKAN_GetCapabilityParameters_Original(OutParameters);
    }
    if (ret == NVSDK_NGX_Result_Success && OutParameters != nullptr && *OutParameters != nullptr) {
        OnNGXParameterOutletSuccess(*OutParameters, "Vulkan_GetCapabilityParameters");
    }
    return ret;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_AllocateParameters_Detour(NVSDK_NGX_Parameter** OutParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_allocateparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;
    if (NVSDK_NGX_VULKAN_AllocateParameters_Original != nullptr) {
        ret = NVSDK_NGX_VULKAN_AllocateParameters_Original(OutParameters);
    }
    if (ret == NVSDK_NGX_Result_Success && OutParameters != nullptr && *OutParameters != nullptr) {
        OnNGXParameterOutletSuccess(*OutParameters, "Vulkan_AllocateParameters");
    }
    return ret;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_CreateFeature_Detour(VkCommandBuffer InCmdList,
                                                                   NVSDK_NGX_Feature InFeatureID,
                                                                   const NVSDK_NGX_Parameter* InParameters,
                                                                   NVSDK_NGX_Handle** OutHandle) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_createfeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    LogInfo("NGX Vulkan CreateFeature called - FeatureID: %d", InFeatureID);
    if (InFeatureID == NVSDK_NGX_Feature_FrameGeneration) {
        g_ngx_counters.framegen_create_attempt_count.fetch_add(1);
    }
    if (InParameters != nullptr) {
        NVSDK_NGX_Parameter* params_mut = const_cast<NVSDK_NGX_Parameter*>(InParameters);
        HookNGXParameterVTable(params_mut, "Vulkan_CreateFeature");
        LogNGXCreateFeatureParameters(params_mut);
        if (InFeatureID == NVSDK_NGX_Feature_SuperSampling && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
            const NVSDK_NGX_PerfQuality_Value override_preset =
                GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
            const int override_preset_int = static_cast<int>(override_preset);
            if (override_preset_int >= 0) {
                NVSDK_NGX_Parameter_SetI_Original(params_mut, NVSDK_NGX_Parameter_PerfQualityValue,
                                                  override_preset_int);
                g_ngx_parameters.update_int(NVSDK_NGX_Parameter_PerfQualityValue, override_preset_int);
                LogInfo("  NGX Vulkan CreateFeature: overrode PerfQualityValue -> %d", override_preset_int);
            }
        }
    }
    if (NVSDK_NGX_VULKAN_CreateFeature_Original != nullptr) {
        auto res = NVSDK_NGX_VULKAN_CreateFeature_Original(InCmdList, InFeatureID, InParameters, OutHandle);
        if (res == NVSDK_NGX_Result_Success && OutHandle != nullptr && *OutHandle != nullptr) {
            TrackNGXHandle(*OutHandle, InFeatureID);
        }
        return res;
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_CreateFeature1_Detour(VkDevice InDevice, VkCommandBuffer InCmdList,
                                                                     NVSDK_NGX_Feature InFeatureID,
                                                                     const NVSDK_NGX_Parameter* InParameters,
                                                                     NVSDK_NGX_Handle** OutHandle) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_createfeature1_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    LogInfo("NGX Vulkan CreateFeature1 called - FeatureID: %d", InFeatureID);
    if (InFeatureID == NVSDK_NGX_Feature_FrameGeneration) {
        g_ngx_counters.framegen_create_attempt_count.fetch_add(1);
    }
    if (InParameters != nullptr) {
        NVSDK_NGX_Parameter* params_mut = const_cast<NVSDK_NGX_Parameter*>(InParameters);
        HookNGXParameterVTable(params_mut, "Vulkan_CreateFeature1");
        LogNGXCreateFeatureParameters(params_mut);
        if (InFeatureID == NVSDK_NGX_Feature_SuperSampling && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
            const NVSDK_NGX_PerfQuality_Value override_preset =
                GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
            const int override_preset_int = static_cast<int>(override_preset);
            if (override_preset_int >= 0) {
                NVSDK_NGX_Parameter_SetI_Original(params_mut, NVSDK_NGX_Parameter_PerfQualityValue,
                                                  override_preset_int);
                g_ngx_parameters.update_int(NVSDK_NGX_Parameter_PerfQualityValue, override_preset_int);
                LogInfo("  NGX Vulkan CreateFeature1: overrode PerfQualityValue -> %d", override_preset_int);
            }
        }
    }
    if (NVSDK_NGX_VULKAN_CreateFeature1_Original != nullptr) {
        auto res = NVSDK_NGX_VULKAN_CreateFeature1_Original(InDevice, InCmdList, InFeatureID, InParameters, OutHandle);
        if (res == NVSDK_NGX_Result_Success && OutHandle != nullptr && *OutHandle != nullptr) {
            TrackNGXHandle(*OutHandle, InFeatureID);
        }
        return res;
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_ReleaseFeature_Detour(NVSDK_NGX_Handle* InHandle) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_releasefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    NVSDK_NGX_Feature feature = GetFeatureFromHandle(InHandle);
    if (feature != static_cast<NVSDK_NGX_Feature>(-1)) {
        const char* featureName = "Unknown";
        switch (feature) {
            case NVSDK_NGX_Feature_SuperSampling:     featureName = "DLSS Super Resolution"; break;
            case NVSDK_NGX_Feature_FrameGeneration:   featureName = "DLSS Frame Generation"; break;
            case NVSDK_NGX_Feature_RayReconstruction: featureName = "Ray Reconstruction"; break;
        }
        LogInfo("NGX Vulkan ReleaseFeature called - Releasing %s", featureName);
    } else {
        LogInfo("NGX Vulkan ReleaseFeature called - Unknown feature handle");
    }
    if (NVSDK_NGX_VULKAN_ReleaseFeature_Original != nullptr) {
        auto result = NVSDK_NGX_VULKAN_ReleaseFeature_Original(InHandle);
        if (result == NVSDK_NGX_Result_Success) {
            UntrackNGXHandle(InHandle);
        }
        return result;
    }
    return NVSDK_NGX_Result_Fail;
}

// Vulkan EvaluateFeature detour (nvsdk_ngx_vk.h)
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_EvaluateFeature_Detour(VkCommandBuffer InCmdList,
                                                                    const NVSDK_NGX_Handle* InFeatureHandle,
                                                                    const NVSDK_NGX_Parameter* InParameters,
                                                                    PFN_NVSDK_NGX_ProgressCallback InCallback) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_evaluatefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "Vulkan_EvaluateFeature");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }
    if (NVSDK_NGX_VULKAN_EvaluateFeature_Original != nullptr) {
        return NVSDK_NGX_VULKAN_EvaluateFeature_Original(InCmdList, InFeatureHandle, InParameters, InCallback);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_VULKAN_EvaluateFeature_C_Detour(VkCommandBuffer InCmdList,
                                                                      const NVSDK_NGX_Handle* InFeatureHandle,
                                                                      const NVSDK_NGX_Parameter* InParameters,
                                                                      PFN_NVSDK_NGX_ProgressCallback_C InCallback) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.vulkan_evaluatefeature_c_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "Vulkan_EvaluateFeature_C");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }
    if (NVSDK_NGX_VULKAN_EvaluateFeature_C_Original != nullptr) {
        return NVSDK_NGX_VULKAN_EvaluateFeature_C_Original(InCmdList, InFeatureHandle, InParameters, InCallback);
    }
    return NVSDK_NGX_Result_Fail;
}

#if defined(DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI) && DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI
// D3D11 Init detour — 4-arg snippet/Core ABI (CMake DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_Init_Detour(unsigned long long InApplicationId,
                                                        const wchar_t* InApplicationDataPath, ID3D11Device* InDevice,
                                                        NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_init_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D11 Init called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D11_Init_Original != nullptr) {
        const NVSDK_NGX_Result ret =
            NVSDK_NGX_D3D11_Init_Original(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D11_GetParameters_Original),
                "D3D11_Init_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}
#else
// D3D11 Init detour — 5-arg SDK Init (default).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_Init_Detour(unsigned long long InApplicationId,
                                                        const wchar_t* InApplicationDataPath, ID3D11Device* InDevice,
                                                        const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                                        NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_init_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D11 Init called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D11_Init_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_D3D11_Init_Original(InApplicationId, InApplicationDataPath, InDevice,
                                                                   InFeatureInfo, InSDKVersion);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D11_GetParameters_Original),
                "D3D11_Init_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}
#endif

// D3D11 Init_Ext detour — 5 args; D3D Init_Ext only under NGX_SNIPPET_BUILD in nvsdk_ngx.h (see ABI block).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_Init_Ext_Detour(unsigned long long InApplicationId,
                                                            const wchar_t* InApplicationDataPath,
                                                            ID3D11Device* InDevice, NVSDK_NGX_Version InSDKVersion,
                                                            const NVSDK_NGX_Parameter* InParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_init_ext_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D11 Init Ext called - AppId: %llu", InApplicationId);

    if (NVSDK_NGX_D3D11_Init_Ext_Original != nullptr) {
        const NVSDK_NGX_Result ret = NVSDK_NGX_D3D11_Init_Ext_Original(
            InApplicationId, InApplicationDataPath, InDevice, InSDKVersion, InParameters);
        if (ret == NVSDK_NGX_Result_Success) {
            TryPrimeNGXParameterHooksViaGetParameters(
                reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D11_GetParameters_Original),
                "D3D11_Init_Ext_GetParameters_prime");
        }
        return ret;
    }

    return NVSDK_NGX_Result_Fail;
}

// Helper function to safely validate and log string pointer
static bool IsValidStringPtr(const char* str, size_t max_len = 4096) {
    if (str == nullptr) return true;  // nullptr is valid (optional parameter)

    MEMORY_BASIC_INFORMATION mbi = {};
    if (VirtualQuery(str, &mbi, sizeof(mbi)) == 0) {
        return false;  // Invalid pointer
    }

    // Check if memory is readable
    if (!(mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE))) {
        return false;
    }

    // Check for null terminator within reasonable bounds
    for (size_t i = 0; i < max_len; ++i) {
        if (str[i] == '\0') {
            return true;  // Found null terminator
        }
    }
    return false;  // No null terminator found within max_len
}

// Helper function to safely validate and log wide string pointer
static bool IsValidWStringPtr(const wchar_t* str, size_t max_len = 4096) {
    if (str == nullptr) return true;  // nullptr is valid (optional parameter)

    MEMORY_BASIC_INFORMATION mbi = {};
    if (VirtualQuery(str, &mbi, sizeof(mbi)) == 0) {
        return false;  // Invalid pointer
    }

    // Check if memory is readable
    if (!(mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE))) {
        return false;
    }

    // Check for null terminator within reasonable bounds
    for (size_t i = 0; i < max_len; ++i) {
        if (str[i] == L'\0') {
            return true;  // Found null terminator
        }
    }
    return false;  // No null terminator found within max_len
}

// Helper function to safely log string value
static void SafeLogString(const char* name, const char* str) {
    if (str == nullptr) {
        LogInfo("  %s: nullptr", name);
    } else if (IsValidStringPtr(str)) {
        LogInfo("  %s: \"%s\"", name, str);
    } else {
        LogError("  %s: <INVALID POINTER: 0x%p>", name, str);
    }
}

// Helper function to safely log wide string value
static void SafeLogWString(const char* name, const wchar_t* str) {
    if (str == nullptr) {
        LogInfo("  %s: nullptr", name);
    } else if (IsValidWStringPtr(str)) {
        // Convert to char for logging (first 256 chars max)
        char buffer[256] = {};
        size_t i = 0;
        while (i < 255 && str[i] != L'\0') {
            buffer[i] = (char)str[i];
            ++i;
        }
        buffer[i] = '\0';
        LogInfo("  %s: \"%s\"", name, buffer);
    } else {
        LogError("  %s: <INVALID POINTER: 0x%p>", name, str);
    }
}

// D3D11 Init_with_ProjectID detour — 7 args; omitted from nvsdk_ngx.h when NGX_SNIPPET_BUILD (see ABI block).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_Init_with_ProjectID_Detour(
    const char* InProjectId, NVSDK_NGX_EngineType InEngineType, const char* InEngineVersion,
    const wchar_t* InApplicationDataPath, ID3D11Device* InDevice, const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
    NVSDK_NGX_Version InSDKVersion) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_init_projectid_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("=== NGX D3D11 Init ProjectID called ===");

    // Validate and log all arguments
    SafeLogString("InProjectId", InProjectId);
    LogInfo("  InEngineType: %d", InEngineType);
    SafeLogString("InEngineVersion", InEngineVersion);
    SafeLogWString("InApplicationDataPath", InApplicationDataPath);

    // Validate device pointer
    if (InDevice == nullptr) {
        LogError("  InDevice: nullptr (CRITICAL - device cannot be null!)");
    } else {
        MEMORY_BASIC_INFORMATION mbi = {};
        if (VirtualQuery(InDevice, &mbi, sizeof(mbi)) == 0) {
            LogError("  InDevice: <INVALID POINTER: 0x%p>", InDevice);
        } else {
            LogInfo("  InDevice: 0x%p (memory region: 0x%p, size: 0x%llx)", InDevice, mbi.BaseAddress, mbi.RegionSize);
            // Validate it's actually a COM object by checking vtable
            void** vftable = *(void***)InDevice;
            if (vftable != nullptr) {
                MEMORY_BASIC_INFORMATION vftable_mbi = {};
                if (VirtualQuery(vftable, &vftable_mbi, sizeof(vftable_mbi)) != 0) {
                    LogInfo("  InDevice vtable: 0x%p (valid)", vftable);
                } else {
                    LogError("  InDevice vtable: <INVALID POINTER: 0x%p>", vftable);
                }
            } else {
                LogError("  InDevice vtable: nullptr");
            }
        }
    }

    // Validate FeatureCommonInfo pointer
    if (InFeatureInfo == nullptr) {
        LogInfo("  InFeatureInfo: nullptr");
    } else {
        MEMORY_BASIC_INFORMATION mbi = {};
        if (VirtualQuery(InFeatureInfo, &mbi, sizeof(mbi)) == 0) {
            LogError("  InFeatureInfo: <INVALID POINTER: 0x%p>", InFeatureInfo);
        } else {
            LogInfo("  InFeatureInfo: 0x%p (memory region: 0x%p, size: 0x%llx)", InFeatureInfo, mbi.BaseAddress,
                    mbi.RegionSize);
            LogInfo("  InFeatureInfo structure size check passed");
        }
    }

    LogInfo("  InSDKVersion: 0x%08X", InSDKVersion);
    LogInfo("  Original function pointer: 0x%p", NVSDK_NGX_D3D11_Init_with_ProjectID_Original);

    // Validate critical arguments before calling original function
    bool has_errors = false;

    if (InDevice == nullptr) {
        LogError("CRITICAL: InDevice is nullptr - NGX will crash!");
        has_errors = true;
    }

    if (InProjectId != nullptr && !IsValidStringPtr(InProjectId)) {
        LogError("CRITICAL: InProjectId is an invalid pointer - NGX will crash!");
        has_errors = true;
    }

    if (InEngineVersion != nullptr && !IsValidStringPtr(InEngineVersion)) {
        LogError("CRITICAL: InEngineVersion is an invalid pointer - NGX will crash!");
        has_errors = true;
    }

    if (InApplicationDataPath != nullptr && !IsValidWStringPtr(InApplicationDataPath)) {
        LogError("CRITICAL: InApplicationDataPath is an invalid pointer - NGX will crash!");
        has_errors = true;
    }

    if (InFeatureInfo != nullptr) {
        MEMORY_BASIC_INFORMATION mbi = {};
        if (VirtualQuery(InFeatureInfo, &mbi, sizeof(mbi)) == 0) {
            LogError("CRITICAL: InFeatureInfo is an invalid pointer - NGX will crash!");
            has_errors = true;
        }
    }

    if (NVSDK_NGX_D3D11_Init_with_ProjectID_Original == nullptr) {
        LogError("CRITICAL: Original function pointer is nullptr!");
        return NVSDK_NGX_Result_Fail;
    }

    if (has_errors) {
        LogError("ABORTING NGX D3D11 Init ProjectID call due to invalid arguments");
        return NVSDK_NGX_Result_Fail;
    }

    LogInfo("Calling original NVSDK_NGX_D3D11_Init_with_ProjectID function...");

    NVSDK_NGX_Result result = NVSDK_NGX_D3D11_Init_with_ProjectID_Original(
        InProjectId, InEngineType, InEngineVersion, InApplicationDataPath, InDevice, InFeatureInfo, InSDKVersion);
    LogInfo("NVSDK_NGX_D3D11_Init_with_ProjectID returned: 0x%08X", result);
    if (result == NVSDK_NGX_Result_Success) {
        TryPrimeNGXParameterHooksViaGetParameters(
            reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D11_GetParameters_Original),
            "D3D11_Init_with_ProjectID_GetParameters_prime");
    }
    return result;
}

// D3D11 CreateFeature detour — 4 slots; const* InParameters = NGX_SNIPPET_BUILD; #else non-const* (see ABI block).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_CreateFeature_Detour(ID3D11DeviceContext* InDevCtx,
                                                                 NVSDK_NGX_Feature InFeatureID,
                                                                 const NVSDK_NGX_Parameter* InParameters,
                                                                 NVSDK_NGX_Handle** OutHandle) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_createfeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    LogInfo("NGX D3D11 CreateFeature called - FeatureID: %d", InFeatureID);

    if (InFeatureID == NVSDK_NGX_Feature_FrameGeneration) {
        g_ngx_counters.framegen_create_attempt_count.fetch_add(1);
    }

    // Hook the parameter vtable if we have parameters (const_cast for our preset override / logging only)
    if (InParameters != nullptr) {
        NVSDK_NGX_Parameter* params_mut = const_cast<NVSDK_NGX_Parameter*>(InParameters);
        HookNGXParameterVTable(params_mut, "D3D11_CreateFeature");
        LogNGXCreateFeatureParameters(params_mut);
        // Override PerfQualityValue at CreateFeature for DLSS (FeatureID 1) when user has a non-Game Default preset
        if (InFeatureID == NVSDK_NGX_Feature_SuperSampling && NVSDK_NGX_Parameter_SetI_Original != nullptr) {
            const NVSDK_NGX_PerfQuality_Value override_preset =
                GetDLSSQualityPresetValue(settings::g_swapchainTabSettings.dlss_quality_preset_override.GetValue());
            const int override_preset_int = static_cast<int>(override_preset);
            if (override_preset_int >= 0) {
                NVSDK_NGX_Parameter_SetI_Original(params_mut, NVSDK_NGX_Parameter_PerfQualityValue,
                                                  override_preset_int);
                g_ngx_parameters.update_int(NVSDK_NGX_Parameter_PerfQualityValue, override_preset_int);
                LogInfo("  NGX CreateFeature: overrode PerfQualityValue -> %d", override_preset_int);
            }
        }
    }

    if (NVSDK_NGX_D3D11_CreateFeature_Original != nullptr) {
        auto res = NVSDK_NGX_D3D11_CreateFeature_Original(InDevCtx, InFeatureID, InParameters, OutHandle);

        // Track the handle and feature type if creation was successful
        if (res == NVSDK_NGX_Result_Success && OutHandle != nullptr && *OutHandle != nullptr) {
            TrackNGXHandle(*OutHandle, InFeatureID);
        }

        return res;
    }

    return NVSDK_NGX_Result_Fail;
}

// D3D11 ReleaseFeature detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_ReleaseFeature_Detour(NVSDK_NGX_Handle* InHandle) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_releasefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // Get feature type before releasing to log which feature is being released
    NVSDK_NGX_Feature feature = GetFeatureFromHandle(InHandle);
    if (feature != static_cast<NVSDK_NGX_Feature>(-1)) {
        const char* featureName = "Unknown";
        switch (feature) {
            case NVSDK_NGX_Feature_SuperSampling:     featureName = "DLSS Super Resolution"; break;
            case NVSDK_NGX_Feature_FrameGeneration:   featureName = "DLSS Frame Generation"; break;
            case NVSDK_NGX_Feature_RayReconstruction: featureName = "Ray Reconstruction"; break;
        }
        if (feature == NVSDK_NGX_Feature_FrameGeneration) {
            LogInfo("NGX D3D11 ReleaseFeature called - Releasing %s", featureName);
        } else {
            LogInfo("NGX D3D11 ReleaseFeature called - Releasing %s", featureName);
        }
    } else {
        LogInfo("NGX D3D11 ReleaseFeature called - Unknown feature handle");
    }

    if (NVSDK_NGX_D3D11_ReleaseFeature_Original != nullptr) {
        auto result = NVSDK_NGX_D3D11_ReleaseFeature_Original(InHandle);

        // Untrack the handle after successful release
        if (result == NVSDK_NGX_Result_Success) {
            UntrackNGXHandle(InHandle);
        }

        return result;
    }

    return NVSDK_NGX_Result_Fail;
}

// D3D11 EvaluateFeature detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_EvaluateFeature_Detour(ID3D11DeviceContext* InDevCtx,
                                                                   const NVSDK_NGX_Handle* InFeatureHandle,
                                                                   const NVSDK_NGX_Parameter* InParameters,
                                                                   PFN_NVSDK_NGX_ProgressCallback InCallback) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_evaluatefeature_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    // LogInfo("NGX D3D11 EvaluateFeature called");

    // Hook the parameter vtable if we have parameters
    if (InParameters != nullptr) {
        HookNGXParameterVTable((NVSDK_NGX_Parameter*)InParameters, "D3D11_EvaluateFeature");
        NoteEvaluate(InFeatureHandle, InParameters);
        ApplyDebugDLSSGParameterOverridesForEvaluate((NVSDK_NGX_Parameter*)InParameters, InFeatureHandle);
    }

    if (NVSDK_NGX_D3D11_EvaluateFeature_Original != nullptr) {
        return NVSDK_NGX_D3D11_EvaluateFeature_Original(InDevCtx, InFeatureHandle, InParameters, InCallback);
    }

    return NVSDK_NGX_Result_Fail;
}

// UpdateFeature detour — 2 args; nvsdk_ngx.h declares only when NGX_SNIPPET_BUILD is undefined (see ABI block).
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_UpdateFeature_Detour(const NVSDK_NGX_Application_Identifier* ApplicationId,
                                                           const NVSDK_NGX_Feature FeatureID) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.total_count.fetch_add(1);

    // Log the UpdateFeature call with feature details
    const char* featureName = GetNGXFeatureName(FeatureID);
    LogInfo("NGX UpdateFeature called - FeatureID: %d (%s)", FeatureID, featureName);

    // Log application ID if available
    if (ApplicationId != nullptr) {
        if (ApplicationId->IdentifierType == NVSDK_NGX_Application_Identifier_Type_Application_Id) {
            LogInfo("NGX UpdateFeature - ApplicationId: %llu", ApplicationId->v.ApplicationId);
        } else if (ApplicationId->IdentifierType == NVSDK_NGX_Application_Identifier_Type_Project_Id) {
            LogInfo("NGX UpdateFeature - ProjectId: %s", ApplicationId->v.ProjectDesc.ProjectId);
        }
    }

    if (NVSDK_NGX_UpdateFeature_Original != nullptr) {
        return NVSDK_NGX_UpdateFeature_Original(ApplicationId, FeatureID);
    }

    return NVSDK_NGX_Result_Fail;
}

namespace {

// NVSDK_NGX_Parameter vtable slot indices (NGX SDK layout).
enum class NGX_Parameter_VTable_Index : int {
    SetVoidPointer = 0,
    SetD3d12Resource = 1,
    SetD3d11Resource = 2,
    SetI = 3,
    SetUI = 4,
    SetD = 5,
    SetF = 6,
    SetULL = 7,
    GetVoidPointer = 8,
    GetD3d12Resource = 9,
    GetD3d11Resource = 10,
    GetI = 11,
    GetUI = 12,
    GetD = 13,
    GetF = 14,
    GetULL = 15,
    Reset = 16,
};

constexpr std::size_t ngx_param_vtable_idx(NGX_Parameter_VTable_Index i) noexcept {
    return static_cast<std::size_t>(static_cast<int>(i));
}

} // namespace

// Function to hook NGX Parameter vtable
bool HookNGXParameterVTable(NVSDK_NGX_Parameter* Params, const char* context) {
    CALL_GUARD_NO_TS();
    if (Params == nullptr) {
        return false;
    }

    if (g_ngx_vtable_hooks_installed) {
        return true;
    }

    // enable minhook
    SafeInitializeMinHook(display_commanderhooks::HookType::NGX);

    // Extract vtable from parameter object
    void** vftable = *(void***)*&Params;

    // Slot order: NGX_Parameter_VTable_Index (NGX SDK layout).

    LogInfo("Installing NGX Parameter vtable hooks (%s)...", context != nullptr ? context : "unknown");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::SetI)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_SetI_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_SetI_Original), "NVSDK_NGX_Parameter_SetI");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::SetUI)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_SetUI_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_SetUI_Original), "NVSDK_NGX_Parameter_SetUI");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::SetD)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_SetD_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_SetD_Original), "NVSDK_NGX_Parameter_SetD");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::SetF)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_SetF_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_SetF_Original), "NVSDK_NGX_Parameter_SetF");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::SetULL)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_SetULL_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_SetULL_Original), "NVSDK_NGX_Parameter_SetULL");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::GetVoidPointer)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_GetVoidPointer_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_GetVoidPointer_Original),
                        "NVSDK_NGX_Parameter_GetVoidPointer");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::GetI)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_GetI_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_GetI_Original), "NVSDK_NGX_Parameter_GetI");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::GetUI)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_GetUI_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_GetUI_Original), "NVSDK_NGX_Parameter_GetUI");

    CreateAndEnableHook(vftable[ngx_param_vtable_idx(NGX_Parameter_VTable_Index::GetULL)],
                        reinterpret_cast<LPVOID>(NVSDK_NGX_Parameter_GetULL_Detour),
                        reinterpret_cast<LPVOID*>(&NVSDK_NGX_Parameter_GetULL_Original), "NVSDK_NGX_Parameter_GetULL");

    g_ngx_vtable_hooks_installed = true;
    LogInfo("NGX Parameter vtable hooks installed successfully");
    return true;
}

// NGX D3D12 GetParameters detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_GetParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_getparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D12_GetParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D12_GetParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D12_GetParameters");
    }

    return ret;
}

// NGX D3D12 GetCapabilityParameters detour (used for DLSS optimal settings before AllocateParameters)
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_GetCapabilityParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d12_getcapabilityparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D12_GetCapabilityParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D12_GetCapabilityParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D12_GetCapabilityParameters");
    }

    return ret;
}

// NGX D3D12 AllocateParameters detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D12_AllocateParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d12_allocateparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D12_AllocateParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D12_AllocateParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D12_AllocateParameters");
    }

    return ret;
}

// NGX D3D11 GetParameters detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_GetParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_getparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D11_GetParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D11_GetParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D11_GetParameters");
    }

    return ret;
}

// NGX D3D11 GetCapabilityParameters detour (used for DLSS optimal settings before AllocateParameters)
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_GetCapabilityParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    g_ngx_counters.d3d11_getcapabilityparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D11_GetCapabilityParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D11_GetCapabilityParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D11_GetCapabilityParameters");
    }

    return ret;
}

// NGX D3D11 AllocateParameters detour
NVSDK_NGX_Result NVSDK_CONV NVSDK_NGX_D3D11_AllocateParameters_Detour(NVSDK_NGX_Parameter** InParameters) {
    CALL_GUARD_NO_TS();
    // Increment NGX counters
    g_ngx_counters.d3d11_allocateparameters_count.fetch_add(1);
    g_ngx_counters.total_count.fetch_add(1);

    NVSDK_NGX_Result ret = NVSDK_NGX_Result_Fail;

    if (NVSDK_NGX_D3D11_AllocateParameters_Original != nullptr) {
        ret = NVSDK_NGX_D3D11_AllocateParameters_Original(InParameters);
    }

    if (ret == NVSDK_NGX_Result_Success && InParameters != nullptr && *InParameters != nullptr) {
        OnNGXParameterOutletSuccess(*InParameters, "D3D11_AllocateParameters");
    }

    return ret;
}

static constexpr std::size_t kNGXHookCount = 33;
// Detour signatures follow bundled nvsdk_ngx.h; Init and related variants differ by NGX_SNIPPET_BUILD — see ABI block.
static const NGXHookEntry kNGXHooks[kNGXHookCount] = {
    {.name = "NVSDK_NGX_D3D12_Init",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_Init_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_Init_Original)},
    {.name = "NVSDK_NGX_D3D12_Init_Ext",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_Init_Ext_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_Init_Ext_Original)},
    {.name = "NVSDK_NGX_D3D12_Init_with_ProjectID",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_Init_with_ProjectID_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_Init_with_ProjectID_Original)},
    {.name = "NVSDK_NGX_D3D12_Shutdown1",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_Shutdown1_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_Shutdown1_Original)},
    {.name = "NVSDK_NGX_D3D12_CreateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_CreateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_CreateFeature_Original)},
    {.name = "NVSDK_NGX_D3D12_ReleaseFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_ReleaseFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_ReleaseFeature_Original)},
    {.name = "NVSDK_NGX_D3D12_EvaluateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_EvaluateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_EvaluateFeature_Original)},
    {.name = "NVSDK_NGX_D3D12_EvaluateFeature_C",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_EvaluateFeature_C_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_EvaluateFeature_C_Original)},
    {.name = "NVSDK_NGX_D3D11_Init",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_Init_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_Init_Original)},
    {.name = "NVSDK_NGX_D3D11_Init_Ext",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_Init_Ext_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_Init_Ext_Original)},
    {.name = "NVSDK_NGX_D3D11_Init_with_ProjectID",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_Init_with_ProjectID_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_Init_with_ProjectID_Original)},
    {.name = "NVSDK_NGX_D3D11_Shutdown1",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_Shutdown1_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_Shutdown1_Original)},
    {.name = "NVSDK_NGX_D3D11_CreateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_CreateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_CreateFeature_Original)},
    {.name = "NVSDK_NGX_D3D11_ReleaseFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_ReleaseFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_ReleaseFeature_Original)},
    {.name = "NVSDK_NGX_D3D11_EvaluateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_EvaluateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_EvaluateFeature_Original)},
    {.name = "NVSDK_NGX_D3D12_GetParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_GetParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_GetParameters_Original)},
    {.name = "NVSDK_NGX_D3D12_GetCapabilityParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_GetCapabilityParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_GetCapabilityParameters_Original)},
    {.name = "NVSDK_NGX_D3D12_AllocateParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D12_AllocateParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D12_AllocateParameters_Original)},
    {.name = "NVSDK_NGX_D3D11_GetParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_GetParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_GetParameters_Original)},
    {.name = "NVSDK_NGX_D3D11_GetCapabilityParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_GetCapabilityParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_GetCapabilityParameters_Original)},
    {.name = "NVSDK_NGX_D3D11_AllocateParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_D3D11_AllocateParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_D3D11_AllocateParameters_Original)},
    {.name = "NVSDK_NGX_VULKAN_Init",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_Init_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_Init_Original)},
    {.name = "NVSDK_NGX_VULKAN_Init_with_ProjectID",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_Init_with_ProjectID_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_Init_with_ProjectID_Original)},
    {.name = "NVSDK_NGX_VULKAN_Shutdown1",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_Shutdown1_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_Shutdown1_Original)},
    {.name = "NVSDK_NGX_VULKAN_GetParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_GetParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_GetParameters_Original)},
    {.name = "NVSDK_NGX_VULKAN_GetCapabilityParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_GetCapabilityParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_GetCapabilityParameters_Original)},
    {.name = "NVSDK_NGX_VULKAN_AllocateParameters",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_AllocateParameters_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_AllocateParameters_Original)},
    {.name = "NVSDK_NGX_VULKAN_CreateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_CreateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_CreateFeature_Original)},
    {.name = "NVSDK_NGX_VULKAN_CreateFeature1",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_CreateFeature1_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_CreateFeature1_Original)},
    {.name = "NVSDK_NGX_VULKAN_ReleaseFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_ReleaseFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_ReleaseFeature_Original)},
    {.name = "NVSDK_NGX_VULKAN_EvaluateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_EvaluateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_EvaluateFeature_Original)},
    {.name = "NVSDK_NGX_VULKAN_EvaluateFeature_C",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_VULKAN_EvaluateFeature_C_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_VULKAN_EvaluateFeature_C_Original)},
    {.name = "NVSDK_NGX_UpdateFeature",
     .detour = reinterpret_cast<LPVOID>(&NVSDK_NGX_UpdateFeature_Detour),
     .original = reinterpret_cast<LPVOID*>(&NVSDK_NGX_UpdateFeature_Original)},
};
// Install NGX hooks
bool InstallNGXHooks(HMODULE ngx_dll) {
    if (ngx_dll == nullptr) {
        LogInfo("NGX hooks: _nvngx.dll not loaded");
        return false;
    }
    CALL_GUARD_NO_TS();

    // Check if NGX hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::NGX)) {
        LogInfo("NGX hooks installation suppressed by user setting");
        return false;
    }

    if (g_ngx_init_hooks_installed) {
        LogInfo("NGX hooks already installed");
        return true;
    }
    g_ngx_init_hooks_installed = true;

    LogInfo("Installing NGX initialization hooks...");

    // Table-driven install — signatures vs nvsdk_ngx.h NGX_SNIPPET_BUILD / #else (ABI comment block above typedefs)
    for (std::size_t i = 0; i < kNGXHookCount; ++i) {
        const NGXHookEntry& entry = kNGXHooks[i];
        LPVOID target = GetProcAddress(ngx_dll, entry.name);
        if (target != nullptr) {
            CreateAndEnableHook(target, entry.detour, entry.original, entry.name);
        } else {
            LogInfo("NGX: symbol %s not found, skipping", entry.name);
        }
    }

    // If NGX was already initialized before we installed export hooks, GetParameters may succeed now and install
    // parameter vtable hooks early (otherwise Init/GetParameters detours still prime on first use).
    TryPrimeNGXParameterHooksViaGetParameters(
        reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D12_GetParameters_Original),
        "D3D12_Install_GetParameters_prime");
    TryPrimeNGXParameterHooksViaGetParameters(
        reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_D3D11_GetParameters_Original),
        "D3D11_Install_GetParameters_prime");
    TryPrimeNGXParameterHooksViaGetParameters(
        reinterpret_cast<NVSDK_NGX_GetParameters_Outlet_pfn>(NVSDK_NGX_VULKAN_GetParameters_Original),
        "Vulkan_Install_GetParameters_prime");

    LogInfo("NGX initialization hooks installed successfully");
    LogInfo("NGX Parameter vtable hooks will be installed when Parameter objects are created (or immediately if "
            "GetParameters prime after install succeeded)");
    LogInfo("NGX Init, CreateFeature, and EvaluateFeature hooks are now active");
    LogInfo("VTable hooks are called automatically inside detour functions");

    // Mark NGX hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::NGX);

    return true;
}

// Cleanup NGX hooks and reset tracking
void CleanupNGXHooks() {
    CALL_GUARD_NO_TS();
    LogInfo("Cleaning up NGX hooks and handle tracking");
    CleanupNGXHandleTracking();
}

bool AreNGXParameterVTableHooksInstalled() { return g_ngx_vtable_hooks_installed; }

// A feature is on while the game uses it. That it exists says little: Streamline keeps it when the game switches it off.
static bool IsInUse(const std::atomic<LONGLONG>& last_ns, bool exists) {
    const LONGLONG last = last_ns.load();
    return last != 0 ? utils::get_now_ns() - last < utils::SEC_TO_NS : exists;
}

bool IsDLSSEnabled() {
    return IsInUse(g_dlss_last_evaluate_ns, g_dlss_enabled.load() != 0 || g_streamline_dlss_enabled.load());
}

bool IsDLSSGEnabled() {
    return IsInUse(g_dlssg_last_generate_ns, g_dlssg_enabled.load() != 0 || g_streamline_dlssg_fg_enabled.load());
}

bool IsRayReconstructionEnabled() {
    return IsInUse(g_ray_reconstruction_last_evaluate_ns, g_ray_reconstruction_enabled.load() != 0);
}

std::string GetEnabledFeaturesSummary() {
    std::vector<std::string> enabled_features;

    if (IsDLSSEnabled()) {
        enabled_features.push_back("DLSS");
    }
    if (IsDLSSGEnabled()) {
        enabled_features.push_back("DLSS-G");
    }
    if (IsRayReconstructionEnabled()) {
        enabled_features.push_back("Ray Reconstruction");
    }

    if (enabled_features.empty()) {
        return "No NGX features detected";
    }

    std::string result;
    for (size_t i = 0; i < enabled_features.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        result += enabled_features[i];
    }

    return result;
}

// Force apply NGX parameter override via API call
bool ApplyNGXParameterOverride(const char* param_name, const char* param_type) {
    CALL_GUARD_NO_TS();
    if (param_name == nullptr || param_type == nullptr) {
        return false;
    }

    NVSDK_NGX_Parameter* param_obj = g_last_ngx_parameter.load();
    if (param_obj == nullptr) {
        return false;
    }

    ParameterValue current_override;
    if (!g_ngx_parameter_overrides.get(std::string(param_name), current_override)) {
        return false;
    }

    std::string type_str = param_type;
    if (type_str == "float") {
        if (NVSDK_NGX_Parameter_SetF_Original != nullptr) {
            NVSDK_NGX_Parameter_SetF_Original(param_obj, param_name, current_override.get_as_float());
            LogInfo("NGX Parameter Applied via API: %s = %f", param_name, current_override.get_as_float());
            return true;
        }
    } else if (type_str == "double") {
        if (NVSDK_NGX_Parameter_SetD_Original != nullptr) {
            NVSDK_NGX_Parameter_SetD_Original(param_obj, param_name, current_override.get_as_double());
            LogInfo("NGX Parameter Applied via API: %s = %f", param_name, current_override.get_as_double());
            return true;
        }
    } else if (type_str == "int") {
        if (NVSDK_NGX_Parameter_SetI_Original != nullptr) {
            NVSDK_NGX_Parameter_SetI_Original(param_obj, param_name, current_override.get_as_int());
            LogInfo("NGX Parameter Applied via API: %s = %d", param_name, current_override.get_as_int());
            return true;
        }
    } else if (type_str == "uint") {
        if (NVSDK_NGX_Parameter_SetUI_Original != nullptr) {
            NVSDK_NGX_Parameter_SetUI_Original(param_obj, param_name, current_override.get_as_uint());
            LogInfo("NGX Parameter Applied via API: %s = %u", param_name, current_override.get_as_uint());
            return true;
        }
    } else if (type_str == "ull") {
        if (NVSDK_NGX_Parameter_SetULL_Original != nullptr) {
            NVSDK_NGX_Parameter_SetULL_Original(param_obj, param_name, current_override.get_as_ull());
            LogInfo("NGX Parameter Applied via API: %s = %llu", param_name, current_override.get_as_ull());
            return true;
        }
    }

    return false;
}

const char* GetNGXCounterKindLabel(NGXCounterKind kind) {
    switch (kind) {
    case NGXCounterKind::ParameterSetF:
        return "Parameter::SetF";
    case NGXCounterKind::ParameterSetD:
        return "Parameter::SetD";
    case NGXCounterKind::ParameterSetI:
        return "Parameter::SetI";
    case NGXCounterKind::ParameterSetUI:
        return "Parameter::SetUI";
    case NGXCounterKind::ParameterSetULL:
        return "Parameter::SetULL";
    case NGXCounterKind::ParameterGetI:
        return "Parameter::GetI";
    case NGXCounterKind::ParameterGetUI:
        return "Parameter::GetUI";
    case NGXCounterKind::ParameterGetULL:
        return "Parameter::GetULL";
    case NGXCounterKind::ParameterGetVoidPointer:
        return "Parameter::GetVoidPointer";
    case NGXCounterKind::D3D12_Init:
        return "NVSDK_NGX_D3D12_Init";
    case NGXCounterKind::D3D12_InitExt:
        return "NVSDK_NGX_D3D12_Init_Ext";
    case NGXCounterKind::D3D12_InitProjectId:
        return "NVSDK_NGX_D3D12_Init_with_ProjectID";
    case NGXCounterKind::D3D12_Shutdown1:
        return "NVSDK_NGX_D3D12_Shutdown1";
    case NGXCounterKind::D3D12_CreateFeature:
        return "NVSDK_NGX_D3D12_CreateFeature";
    case NGXCounterKind::D3D12_ReleaseFeature:
        return "NVSDK_NGX_D3D12_ReleaseFeature";
    case NGXCounterKind::D3D12_EvaluateFeature:
        return "NVSDK_NGX_D3D12_EvaluateFeature";
    case NGXCounterKind::D3D12_EvaluateFeature_C:
        return "NVSDK_NGX_D3D12_EvaluateFeature_C";
    case NGXCounterKind::D3D11_Init:
        return "NVSDK_NGX_D3D11_Init";
    case NGXCounterKind::D3D11_InitExt:
        return "NVSDK_NGX_D3D11_Init_Ext";
    case NGXCounterKind::D3D11_InitProjectId:
        return "NVSDK_NGX_D3D11_Init_with_ProjectID";
    case NGXCounterKind::D3D11_Shutdown1:
        return "NVSDK_NGX_D3D11_Shutdown1";
    case NGXCounterKind::D3D11_CreateFeature:
        return "NVSDK_NGX_D3D11_CreateFeature";
    case NGXCounterKind::D3D11_ReleaseFeature:
        return "NVSDK_NGX_D3D11_ReleaseFeature";
    case NGXCounterKind::D3D11_EvaluateFeature:
        return "NVSDK_NGX_D3D11_EvaluateFeature";
    case NGXCounterKind::D3D11_EvaluateFeature_C:
        return "NVSDK_NGX_D3D11_EvaluateFeature_C";
    case NGXCounterKind::Vulkan_EvaluateFeature:
        return "NVSDK_NGX_VULKAN_EvaluateFeature";
    case NGXCounterKind::Vulkan_EvaluateFeature_C:
        return "NVSDK_NGX_VULKAN_EvaluateFeature_C";
    case NGXCounterKind::Vulkan_Init:
        return "NVSDK_NGX_VULKAN_Init";
    case NGXCounterKind::Vulkan_InitProjectId:
        return "NVSDK_NGX_VULKAN_Init_with_ProjectID";
    case NGXCounterKind::Vulkan_Shutdown1:
        return "NVSDK_NGX_VULKAN_Shutdown1";
    case NGXCounterKind::Vulkan_CreateFeature:
        return "NVSDK_NGX_VULKAN_CreateFeature";
    case NGXCounterKind::Vulkan_CreateFeature1:
        return "NVSDK_NGX_VULKAN_CreateFeature1";
    case NGXCounterKind::Vulkan_ReleaseFeature:
        return "NVSDK_NGX_VULKAN_ReleaseFeature";
    case NGXCounterKind::Vulkan_GetParameters:
        return "NVSDK_NGX_VULKAN_GetParameters";
    case NGXCounterKind::Vulkan_GetCapabilityParameters:
        return "NVSDK_NGX_VULKAN_GetCapabilityParameters";
    case NGXCounterKind::Vulkan_AllocateParameters:
        return "NVSDK_NGX_VULKAN_AllocateParameters";
    case NGXCounterKind::D3D12_GetParameters:
        return "NVSDK_NGX_D3D12_GetParameters";
    case NGXCounterKind::D3D12_GetCapabilityParameters:
        return "NVSDK_NGX_D3D12_GetCapabilityParameters";
    case NGXCounterKind::D3D12_AllocateParameters:
        return "NVSDK_NGX_D3D12_AllocateParameters";
    case NGXCounterKind::D3D11_GetParameters:
        return "NVSDK_NGX_D3D11_GetParameters";
    case NGXCounterKind::D3D11_GetCapabilityParameters:
        return "NVSDK_NGX_D3D11_GetCapabilityParameters";
    case NGXCounterKind::D3D11_AllocateParameters:
        return "NVSDK_NGX_D3D11_AllocateParameters";
    case NGXCounterKind::FramegenCreateAttempt:
        return "FrameGen create attempt (DLSS-G)";
    case NGXCounterKind::Total:
        return "total (all hooked NGX paths)";
    case NGXCounterKind::Count_:
    default:
        return "?";
    }
}

uint32_t GetNGXCounterValue(NGXCounterKind kind) {
    switch (kind) {
    case NGXCounterKind::ParameterSetF:
        return g_ngx_counters.parameter_setf_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterSetD:
        return g_ngx_counters.parameter_setd_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterSetI:
        return g_ngx_counters.parameter_seti_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterSetUI:
        return g_ngx_counters.parameter_setui_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterSetULL:
        return g_ngx_counters.parameter_setull_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterGetI:
        return g_ngx_counters.parameter_geti_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterGetUI:
        return g_ngx_counters.parameter_getui_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterGetULL:
        return g_ngx_counters.parameter_getull_count.load(std::memory_order_relaxed);
    case NGXCounterKind::ParameterGetVoidPointer:
        return g_ngx_counters.parameter_getvoidpointer_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_Init:
        return g_ngx_counters.d3d12_init_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_InitExt:
        return g_ngx_counters.d3d12_init_ext_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_InitProjectId:
        return g_ngx_counters.d3d12_init_projectid_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_Shutdown1:
        return g_ngx_counters.d3d12_shutdown1_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_CreateFeature:
        return g_ngx_counters.d3d12_createfeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_ReleaseFeature:
        return g_ngx_counters.d3d12_releasefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_EvaluateFeature:
        return g_ngx_counters.d3d12_evaluatefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_EvaluateFeature_C:
        return g_ngx_counters.d3d12_evaluatefeature_c_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_Init:
        return g_ngx_counters.d3d11_init_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_InitExt:
        return g_ngx_counters.d3d11_init_ext_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_InitProjectId:
        return g_ngx_counters.d3d11_init_projectid_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_Shutdown1:
        return g_ngx_counters.d3d11_shutdown1_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_CreateFeature:
        return g_ngx_counters.d3d11_createfeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_ReleaseFeature:
        return g_ngx_counters.d3d11_releasefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_EvaluateFeature:
        return g_ngx_counters.d3d11_evaluatefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_EvaluateFeature_C:
        return g_ngx_counters.d3d11_evaluatefeature_c_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_EvaluateFeature:
        return g_ngx_counters.vulkan_evaluatefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_EvaluateFeature_C:
        return g_ngx_counters.vulkan_evaluatefeature_c_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_Init:
        return g_ngx_counters.vulkan_init_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_InitProjectId:
        return g_ngx_counters.vulkan_init_projectid_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_Shutdown1:
        return g_ngx_counters.vulkan_shutdown1_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_CreateFeature:
        return g_ngx_counters.vulkan_createfeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_CreateFeature1:
        return g_ngx_counters.vulkan_createfeature1_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_ReleaseFeature:
        return g_ngx_counters.vulkan_releasefeature_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_GetParameters:
        return g_ngx_counters.vulkan_getparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_GetCapabilityParameters:
        return g_ngx_counters.vulkan_getcapabilityparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Vulkan_AllocateParameters:
        return g_ngx_counters.vulkan_allocateparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_GetParameters:
        return g_ngx_counters.d3d12_getparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_GetCapabilityParameters:
        return g_ngx_counters.d3d12_getcapabilityparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D12_AllocateParameters:
        return g_ngx_counters.d3d12_allocateparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_GetParameters:
        return g_ngx_counters.d3d11_getparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_GetCapabilityParameters:
        return g_ngx_counters.d3d11_getcapabilityparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::D3D11_AllocateParameters:
        return g_ngx_counters.d3d11_allocateparameters_count.load(std::memory_order_relaxed);
    case NGXCounterKind::FramegenCreateAttempt:
        return g_ngx_counters.framegen_create_attempt_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Total:
        return g_ngx_counters.total_count.load(std::memory_order_relaxed);
    case NGXCounterKind::Count_:
    default:
        return 0;
    }
}

static_assert(static_cast<int>(NGXCounterKind::Count_) == 44,
              "Update GetNGXCounterKindLabel/GetNGXCounterValue and debug tab loop when NGXCounterKind changes");
