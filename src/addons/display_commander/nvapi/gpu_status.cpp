// Source Code <Display Commander> // follow this order for includes in all files
#include "gpu_status.hpp"
#include "../amd/adl_gpu_status.hpp"
#include "../dxgi/vram_info.hpp"
#include "nvapi_init.hpp"
#include "nvapi_loader.hpp"

// Libraries <standard C++>
#include <atomic>

namespace nvapi {
namespace {

std::atomic<int> s_temperature{-1};
std::atomic<int> s_clock{-1};
std::atomic<int> s_usage{-1};

GpuStatus QueryNvidia() {
    GpuStatus status;
    NvPhysicalGpuHandle gpus[NVAPI_MAX_PHYSICAL_GPUS] = {};
    NvU32 count = 0;
    const auto* api = EnsureNvApiInitialized() ? display_commander::nvapi_loader::Ptrs() : nullptr;
    // shortcut: the first NVIDIA card, find the one the game uses when somebody with two asks
    if (api != nullptr && api->EnumPhysicalGPUs != nullptr && api->EnumPhysicalGPUs(gpus, &count) == NVAPI_OK
        && count > 0) {
        NV_GPU_THERMAL_SETTINGS thermal = {NV_GPU_THERMAL_SETTINGS_VER};
        if (api->GPU_GetThermalSettings != nullptr
            && api->GPU_GetThermalSettings(gpus[0], NVAPI_THERMAL_TARGET_ALL, &thermal) == NVAPI_OK) {
            for (NvU32 i = 0; i < thermal.count && i < NVAPI_MAX_THERMAL_SENSORS_PER_GPU; ++i) {
                if (thermal.sensor[i].target == NVAPI_THERMAL_TARGET_GPU) {
                    status.temperature = thermal.sensor[i].currentTemp;
                    break;
                }
            }
        }
        NV_GPU_CLOCK_FREQUENCIES clocks = {NV_GPU_CLOCK_FREQUENCIES_VER};
        clocks.ClockType = NV_GPU_CLOCK_FREQUENCIES_CURRENT_FREQ;
        if (api->GPU_GetAllClockFrequencies != nullptr
            && api->GPU_GetAllClockFrequencies(gpus[0], &clocks) == NVAPI_OK
            && clocks.domain[NVAPI_GPU_PUBLIC_CLOCK_GRAPHICS].bIsPresent != 0) {
            status.clock = static_cast<int>(clocks.domain[NVAPI_GPU_PUBLIC_CLOCK_GRAPHICS].frequency / 1000);
        }
        NV_GPU_DYNAMIC_PSTATES_INFO_EX usage = {NV_GPU_DYNAMIC_PSTATES_INFO_EX_VER};
        // utilization[0]: the graphics engine, nvapi.h names it NVAPI_GPU_UTILIZATION_DOMAIN_GPU but does not define it
        if (api->GPU_GetDynamicPstatesInfoEx != nullptr
            && api->GPU_GetDynamicPstatesInfoEx(gpus[0], &usage) == NVAPI_OK && usage.utilization[0].bIsPresent != 0) {
            status.usage = static_cast<int>(usage.utilization[0].percentage);
        }
    }
    return status;
}

}  // namespace

void UpdateGpuStatus() {
    const display_commander::dxgi::GpuId gpu = display_commander::dxgi::GetGameGpu();
    GpuStatus status;
    if (gpu.vendor_id == 0x1002) {
        status = amd::QueryGpuStatus(gpu.device_id);
    } else if (display_commander::dxgi::IsGameOnNvidia()) {
        status = QueryNvidia();
    }
    s_temperature.store(status.temperature);
    s_clock.store(status.clock);
    s_usage.store(status.usage);
}

GpuStatus GetGpuStatus() { return {s_temperature.load(), s_clock.load(), s_usage.load()}; }

}  // namespace nvapi
