#pragma once

#include <cstdint>
#include <string>

namespace display_commander {
namespace dxgi {

// Fills VRAM used and budget (bytes) for the first DXGI adapter via IDXGIAdapter3::QueryVideoMemoryInfo.
// Uses DXGI_MEMORY_SEGMENT_GROUP_LOCAL; used = CurrentUsage, total = Budget.
// Returns true if both values were obtained; otherwise out_* are unchanged.
// Works with any DXGI adapter (NVIDIA, AMD, Intel). Requires Windows 10+ (IDXGIAdapter3).
bool GetVramInfo(uint64_t* out_used_bytes, uint64_t* out_total_bytes);

// Name and driver version of the first DXGI adapter, e.g. "NVIDIA GeForce RTX 4090 (driver 591.74)"; empty if unknown.
std::wstring GetGpuDescription();

}  // namespace dxgi
}  // namespace display_commander
