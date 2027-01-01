#include "vram_info.hpp"
#include "../globals.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include <atomic>
#include <cwchar>
#include <dxgi1_4.h>
#include <wrl/client.h>

namespace display_commander {
namespace dxgi {

namespace {

SRWLOCK g_vram_adapter_srwlock = SRWLOCK_INIT;
// Never destroyed: released while the process ends, DXGI raises an exception and the game counts as crashed.
Microsoft::WRL::ComPtr<IDXGIAdapter3>& g_vram_adapter = *new Microsoft::WRL::ComPtr<IDXGIAdapter3>;
std::atomic<uint64_t> g_game_gpu{0};  // vendor ID in the upper half

// Returns true if adapter was obtained (cached or newly created). Uses shared factory and caches the game's adapter.
bool GetOrCreateVramAdapter(IDXGIAdapter3** out_adapter) {
    if (out_adapter == nullptr) {
        return false;
    }
    // Fast path: use cached adapter under shared lock
    {
        utils::SRWLockShared lock(g_vram_adapter_srwlock);
        if (g_vram_adapter != nullptr) {
            *out_adapter = g_vram_adapter.Get();
            (*out_adapter)->AddRef();
            return true;
        }
    }
    // Slow path: create adapter once under exclusive lock
    utils::SRWLockExclusive lock(g_vram_adapter_srwlock);
    if (g_vram_adapter != nullptr) {
        *out_adapter = g_vram_adapter.Get();
        (*out_adapter)->AddRef();
        return true;
    }
    Microsoft::WRL::ComPtr<IDXGIFactory1> factory = GetSharedDXGIFactory();
    if (factory == nullptr) {
        return false;
    }
    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter1;
    HRESULT hr = factory->EnumAdapters1(0, &adapter1);
    const GpuId game = GetGameGpu();
    // shortcut: two cards of the same model look the same here, compare LUIDs when somebody has that
    Microsoft::WRL::ComPtr<IDXGIAdapter1> candidate;
    for (UINT i = 0; game.vendor_id != 0 && factory->EnumAdapters1(i, &candidate) == S_OK; ++i) {
        DXGI_ADAPTER_DESC1 desc = {};
        if (SUCCEEDED(candidate->GetDesc1(&desc)) && desc.VendorId == game.vendor_id
            && desc.DeviceId == game.device_id) {
            adapter1 = candidate;
            break;
        }
    }
    if (FAILED(hr) || adapter1 == nullptr) {
        return false;
    }
    Microsoft::WRL::ComPtr<IDXGIAdapter3> adapter3;
    hr = adapter1->QueryInterface(IID_PPV_ARGS(&adapter3));
    if (FAILED(hr) || adapter3 == nullptr) {
        return false;
    }
    g_vram_adapter = adapter3;
    *out_adapter = g_vram_adapter.Get();
    (*out_adapter)->AddRef();
    return true;
}

void ClearVramAdapterCache() {
    utils::SRWLockExclusive lock(g_vram_adapter_srwlock);
    g_vram_adapter.Reset();
}

}  // namespace

void SetGameGpu(GpuId gpu) {
    const uint64_t value = static_cast<uint64_t>(gpu.vendor_id) << 32 | gpu.device_id;
    if (g_game_gpu.exchange(value) != value) ClearVramAdapterCache();
}

GpuId GetGameGpu() {
    const uint64_t value = g_game_gpu.load();
    return {static_cast<uint32_t>(value >> 32), static_cast<uint32_t>(value)};
}

bool IsGameOnNvidia() {
    const uint32_t vendor_id = GetGameGpu().vendor_id;
    return vendor_id == 0x10DE || vendor_id == 0;
}

bool GetVramInfo(uint64_t* out_used_bytes, uint64_t* out_total_bytes) {
    if (out_used_bytes == nullptr || out_total_bytes == nullptr) {
        return false;
    }

    Microsoft::WRL::ComPtr<IDXGIAdapter3> adapter;
    if (!GetOrCreateVramAdapter(adapter.GetAddressOf())) {
        return false;
    }

    DXGI_QUERY_VIDEO_MEMORY_INFO info = {};
    HRESULT hr = adapter->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &info);
    if (FAILED(hr)) {
        ClearVramAdapterCache();
        return false;
    }

    *out_used_bytes = info.CurrentUsage;
    *out_total_bytes = info.Budget;
    return true;
}

std::wstring GetGpuDescription() {
    Microsoft::WRL::ComPtr<IDXGIAdapter3> adapter;
    if (!GetOrCreateVramAdapter(adapter.GetAddressOf())) {
        return {};
    }
    DXGI_ADAPTER_DESC1 desc = {};
    if (FAILED(adapter->GetDesc1(&desc))) {
        return {};
    }
    std::wstring text = desc.Description;
    LARGE_INTEGER umd = {};
    if (SUCCEEDED(adapter->CheckInterfaceSupport(__uuidof(IDXGIDevice), &umd))) {
        const unsigned a = HIWORD(umd.HighPart), b = LOWORD(umd.HighPart), c = HIWORD(umd.LowPart),
                       d = LOWORD(umd.LowPart);
        wchar_t buf[64];
        if (desc.VendorId == 0x10DE) {  // NVIDIA: 32.0.15.9174 is driver 591.74
            const unsigned nv = (c % 10) * 10000 + d;
            swprintf_s(buf, L" (driver %u.%02u)", nv / 100, nv % 100);
        } else {
            swprintf_s(buf, L" (driver %u.%u.%u.%u)", a, b, c, d);
        }
        text += buf;
    }
    return text;
}

}  // namespace dxgi
}  // namespace display_commander
