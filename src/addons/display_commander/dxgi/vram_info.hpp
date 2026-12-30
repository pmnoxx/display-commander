#pragma once

#include <cstdint>
#include <string>

namespace display_commander {
namespace dxgi {

// PCI IDs of the graphics card that the game uses, from the device of its swapchain. 0 = not known yet.
struct GpuId {
    uint32_t vendor_id = 0;
    uint32_t device_id = 0;
};
void SetGameGpu(GpuId gpu);
GpuId GetGameGpu();
// Also true while the card is not known yet.
bool IsGameOnNvidia();

// Fills VRAM used and budget (bytes) for the graphics card of the game (the first one while unknown) via IDXGIAdapter3::QueryVideoMemoryInfo.
// Uses DXGI_MEMORY_SEGMENT_GROUP_LOCAL; used = CurrentUsage, total = Budget.
// Returns true if both values were obtained; otherwise out_* are unchanged.
// Works with any DXGI adapter (NVIDIA, AMD, Intel). Requires Windows 10+ (IDXGIAdapter3).
bool GetVramInfo(uint64_t* out_used_bytes, uint64_t* out_total_bytes);

// Name and driver version of the same graphics card, e.g. "NVIDIA GeForce RTX 4090 (driver 591.74)"; empty if unknown.
std::wstring GetGpuDescription();

}  // namespace dxgi
}  // namespace display_commander
