/*
 * d3d11.dll proxy: forwards every d3d11.dll export to the real system d3d11.dll (gdi32.dll for D3DKMT* if d3d11
 * does not resolve one).
 *
 * Signatures: documented exports from d3d11.h / d3d11on12.h / d3dkmthk.h / windows.graphics.directx.direct3d11.
 * interop.h; undocumented ones from the Microsoft public PDB of d3d11.dll (x86 decorated stdcall sizes, C++ mangled
 * types) plus x64 argument register usage. Interface / struct pointer types are declared as void* (same ABI).
 * Exports whose exact type is not known are declared pointer-sized (UINT_PTR) so x64 passes the full register.
 */

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <string>

static HMODULE g_d3d11_module = nullptr;
static HMODULE g_gdi32_module = nullptr;

static bool LoadRealD3D11() {
    if (g_d3d11_module != nullptr) return true;
    WCHAR system_path[MAX_PATH];
    if (GetSystemDirectoryW(system_path, MAX_PATH) == 0) return false;
    std::wstring path = std::wstring(system_path) + L"\\d3d11.dll";
    g_d3d11_module = LoadLibraryW(path.c_str());
    return g_d3d11_module != nullptr;
}

static HMODULE LoadRealGdi32() {
    if (g_gdi32_module != nullptr) return g_gdi32_module;
    WCHAR system_path[MAX_PATH];
    if (GetSystemDirectoryW(system_path, MAX_PATH) == 0) return nullptr;
    std::wstring path = std::wstring(system_path) + L"\\gdi32.dll";
    g_gdi32_module = LoadLibraryW(path.c_str());
    return g_gdi32_module;
}

static FARPROC GetD3D11Proc(const char* name) {
    return LoadRealD3D11() ? GetProcAddress(g_d3d11_module, name) : nullptr;
}

static FARPROC GetD3D11OrGdi32Proc(const char* name) {
    FARPROC fn = GetD3D11Proc(name);
    if (fn != nullptr) return fn;
    if (LoadRealGdi32()) return GetProcAddress(g_gdi32_module, name);
    return nullptr;
}

// Resolve once and cache (racing first calls store the same pointer), call with the same arguments.
#define DC_D3D11_FORWARD(ret, fail, resolver, name, params, args)                      \
    extern "C" ret WINAPI name params {                                                \
        static FARPROC s_fn = nullptr;                                                 \
        if (s_fn == nullptr) s_fn = resolver(#name);                                   \
        if (s_fn == nullptr) return fail;                                              \
        return reinterpret_cast<ret(WINAPI*) params>(reinterpret_cast<void*>(s_fn))args; \
    }

constexpr LONG kStatusNotImplemented = static_cast<LONG>(0xC0000002L);  // STATUS_NOT_IMPLEMENTED

// --- D3D11Core* (x86 PDB: CreateDevice@40, CreateLayeredDevice@20, GetLayeredDeviceSize@8, RegisterLayers@8) ---
// D3D11CoreCreateDevice: first 6 as in older Windows (factory, adapter, flags, feature levels, count, device); x64
// reads 10 arguments, the last 4 have no public declaration.
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CoreCreateDevice,
                 (void* factory, void* adapter, UINT flags, const UINT* feature_levels, UINT feature_level_count,
                  void** device, UINT_PTR p6, UINT_PTR p7, UINT_PTR p8, UINT_PTR p9),
                 (factory, adapter, flags, feature_levels, feature_level_count, device, p6, p7, p8, p9))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CoreCreateLayeredDevice,
                 (const void* p0, UINT_PTR p1, const void* p2, const IID* riid, void** device),
                 (p0, p1, p2, riid, device))
DC_D3D11_FORWARD(SIZE_T, 0, GetD3D11Proc, D3D11CoreGetLayeredDeviceSize, (const void* desc, SIZE_T desc_size),
                 (desc, desc_size))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CoreRegisterLayers, (const void* layers, UINT_PTR layer_count),
                 (layers, layer_count))

// --- Documented device creation (d3d11.h / d3d11on12.h) ---
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CreateDevice,
                 (void* adapter, UINT driver_type, HMODULE software, UINT flags, const UINT* feature_levels,
                  UINT feature_level_count, UINT sdk_version, void** device, UINT* feature_level, void** context),
                 (adapter, driver_type, software, flags, feature_levels, feature_level_count, sdk_version, device,
                  feature_level, context))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CreateDeviceAndSwapChain,
                 (void* adapter, UINT driver_type, HMODULE software, UINT flags, const UINT* feature_levels,
                  UINT feature_level_count, UINT sdk_version, const void* swap_chain_desc, void** swap_chain,
                  void** device, UINT* feature_level, void** context),
                 (adapter, driver_type, software, flags, feature_levels, feature_level_count, sdk_version,
                  swap_chain_desc, swap_chain, device, feature_level, context))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11On12CreateDevice,
                 (void* device, UINT flags, const UINT* feature_levels, UINT feature_level_count,
                  void* const* command_queues, UINT command_queue_count, UINT node_mask, void** d3d11_device,
                  void** context, UINT* chosen_feature_level),
                 (device, flags, feature_levels, feature_level_count, command_queues, command_queue_count, node_mask,
                  d3d11_device, context, chosen_feature_level))

// --- Undocumented device creation (PDB: ?D3D11CreateDeviceForD3D12@@YGJPAUIUnknown@@IPBW4D3D_FEATURE_LEVEL@@III
//     PAPAUID3D11Device@@PAPAUID3D11DeviceContext@@PAW42@@Z, ?EnableFeatureLevelUpgrade@@YGHXZ) ---
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, D3D11CreateDeviceForD3D12,
                 (void* device, UINT flags, const UINT* feature_levels, UINT feature_level_count, UINT p4, UINT p5,
                  void** d3d11_device, void** context, UINT* chosen_feature_level),
                 (device, flags, feature_levels, feature_level_count, p4, p5, d3d11_device, context,
                  chosen_feature_level))
DC_D3D11_FORWARD(BOOL, FALSE, GetD3D11Proc, EnableFeatureLevelUpgrade, (), ())

// --- WinRT interop (windows.graphics.directx.direct3d11.interop.h) ---
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, CreateDirect3D11DeviceFromDXGIDevice,
                 (void* dxgi_device, void** graphics_device), (dxgi_device, graphics_device))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, CreateDirect3D11SurfaceFromDXGISurface,
                 (void* dxgi_surface, void** graphics_surface), (dxgi_surface, graphics_surface))

// --- D3DPerformance_* (PDB: BeginEvent@8, EndEvent@4, GetStatus@4, SetMarker@8). First argument is a device
//     context (x64 QueryInterface()s it), second a wide event name. ---
DC_D3D11_FORWARD(INT, -1, GetD3D11Proc, D3DPerformance_BeginEvent, (void* context, const WCHAR* name),
                 (context, name))
DC_D3D11_FORWARD(INT, -1, GetD3D11Proc, D3DPerformance_EndEvent, (void* context), (context))
DC_D3D11_FORWARD(INT, 0, GetD3D11Proc, D3DPerformance_GetStatus, (void* context), (context))
DC_D3D11_FORWARD(INT, 0, GetD3D11Proc, D3DPerformance_SetMarker, (void* context, const WCHAR* name),
                 (context, name))

// --- D3DKMT* (d3dkmthk.h: NTSTATUS APIENTRY D3DKMTxxx(D3DKMT_xxx*), PDB: all @4) ---
#define DC_D3DKMT_FORWARD(name) \
    DC_D3D11_FORWARD(LONG, kStatusNotImplemented, GetD3D11OrGdi32Proc, name, (void* args), (args))

DC_D3DKMT_FORWARD(D3DKMTCheckVidPnExclusiveOwnership)
DC_D3DKMT_FORWARD(D3DKMTCloseAdapter)
DC_D3DKMT_FORWARD(D3DKMTCreateAllocation)
DC_D3DKMT_FORWARD(D3DKMTCreateContext)
DC_D3DKMT_FORWARD(D3DKMTCreateDevice)
DC_D3DKMT_FORWARD(D3DKMTCreateSynchronizationObject)
DC_D3DKMT_FORWARD(D3DKMTDestroyAllocation)
DC_D3DKMT_FORWARD(D3DKMTDestroyContext)
DC_D3DKMT_FORWARD(D3DKMTDestroyDevice)
DC_D3DKMT_FORWARD(D3DKMTDestroySynchronizationObject)
DC_D3DKMT_FORWARD(D3DKMTEscape)
DC_D3DKMT_FORWARD(D3DKMTGetContextSchedulingPriority)
DC_D3DKMT_FORWARD(D3DKMTGetDeviceState)
DC_D3DKMT_FORWARD(D3DKMTGetDisplayModeList)
DC_D3DKMT_FORWARD(D3DKMTGetMultisampleMethodList)
DC_D3DKMT_FORWARD(D3DKMTGetRuntimeData)
DC_D3DKMT_FORWARD(D3DKMTGetSharedPrimaryHandle)
DC_D3DKMT_FORWARD(D3DKMTLock)
DC_D3DKMT_FORWARD(D3DKMTOpenAdapterFromGdiDisplayName)
DC_D3DKMT_FORWARD(D3DKMTOpenAdapterFromHdc)
DC_D3DKMT_FORWARD(D3DKMTOpenResource)
DC_D3DKMT_FORWARD(D3DKMTPresent)
DC_D3DKMT_FORWARD(D3DKMTQueryAdapterInfo)
DC_D3DKMT_FORWARD(D3DKMTQueryAllocationResidency)
DC_D3DKMT_FORWARD(D3DKMTQueryResourceInfo)
DC_D3DKMT_FORWARD(D3DKMTRender)
DC_D3DKMT_FORWARD(D3DKMTSetAllocationPriority)
DC_D3DKMT_FORWARD(D3DKMTSetContextSchedulingPriority)
DC_D3DKMT_FORWARD(D3DKMTSetDisplayMode)
DC_D3DKMT_FORWARD(D3DKMTSetDisplayPrivateDriverFormat)
DC_D3DKMT_FORWARD(D3DKMTSetGammaRamp)
DC_D3DKMT_FORWARD(D3DKMTSetVidPnSourceOwner)
DC_D3DKMT_FORWARD(D3DKMTSignalSynchronizationObject)
DC_D3DKMT_FORWARD(D3DKMTUnlock)
DC_D3DKMT_FORWARD(D3DKMTWaitForSynchronizationObject)
DC_D3DKMT_FORWARD(D3DKMTWaitForVerticalBlankEvent)

// --- WARP / D3D10 UMD entry points (PDB: ?OpenAdapter10@@YGJPAUD3D10DDIARG_OPENADAPTER@@@Z, OpenAdapter10_2 @4) ---
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, OpenAdapter10, (void* open_adapter_args), (open_adapter_args))
DC_D3D11_FORWARD(HRESULT, E_FAIL, GetD3D11Proc, OpenAdapter10_2, (void* open_adapter_args), (open_adapter_args))
