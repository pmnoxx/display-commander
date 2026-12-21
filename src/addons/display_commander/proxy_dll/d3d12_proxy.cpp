/*
 * D3D12 Proxy Functions
 * Forwards D3D12 calls to the real system d3d12.dll
 */

#include <d3d12.h>
#include <Windows.h>
#include <string>

// Function pointer types
typedef HRESULT(WINAPI* PFN_D3D12CreateDevice)(IUnknown* pAdapter, D3D_FEATURE_LEVEL MinimumFeatureLevel, REFIID riid,
                                               void** ppDevice);
typedef HRESULT(WINAPI* PFN_D3D12GetDebugInterface)(REFIID riid, void** ppvDebug);
typedef HRESULT(WINAPI* PFN_D3D12CreateRootSignatureDeserializer)(LPCVOID pSrcData, SIZE_T SrcDataSizeInBytes,
                                                                  REFIID pRootSignatureDeserializerInterface,
                                                                  void** ppRootSignatureDeserializer);
typedef HRESULT(WINAPI* PFN_D3D12CreateVersionedRootSignatureDeserializer)(LPCVOID pSrcData, SIZE_T SrcDataSizeInBytes,
                                                                           REFIID pRootSignatureDeserializerInterface,
                                                                           void** ppRootSignatureDeserializer);
typedef HRESULT(WINAPI* PFN_D3D12EnableExperimentalFeatures)(UINT NumFeatures, const IID* pIIDs,
                                                             void* pConfigurationStructs,
                                                             UINT* pConfigurationStructSizes);
typedef HRESULT(WINAPI* PFN_D3D12GetInterface)(REFCLSID rclsid, REFIID riid, void** ppvDebug);
typedef HRESULT(WINAPI* PFN_D3D12SerializeRootSignature)(const D3D12_ROOT_SIGNATURE_DESC* pRootSignature,
                                                         D3D_ROOT_SIGNATURE_VERSION Version, ID3DBlob** ppBlob,
                                                         ID3DBlob** ppErrorBlob);
typedef HRESULT(WINAPI* PFN_D3D12SerializeVersionedRootSignature)(
    const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob);

// Load real D3D12 DLL and get function pointers
static HMODULE g_d3d12_module = nullptr;

static bool LoadRealD3D12() {
    if (g_d3d12_module != nullptr) return true;

    WCHAR system_path[MAX_PATH];
    GetSystemDirectoryW(system_path, MAX_PATH);
    std::wstring d3d12_path = std::wstring(system_path) + L"\\d3d12.dll";

    g_d3d12_module = LoadLibraryW(d3d12_path.c_str());
    return g_d3d12_module != nullptr;
}

extern "C" HRESULT WINAPI D3D12CreateDevice(IUnknown* pAdapter, D3D_FEATURE_LEVEL MinimumFeatureLevel, REFIID riid,
                                            void** ppDevice) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12CreateDevice>(GetProcAddress(g_d3d12_module, "D3D12CreateDevice"));
    if (func == nullptr) return E_FAIL;

    return func(pAdapter, MinimumFeatureLevel, riid, ppDevice);
}

extern "C" HRESULT WINAPI D3D12GetDebugInterface(REFIID riid, void** ppvDebug) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12GetDebugInterface>(GetProcAddress(g_d3d12_module, "D3D12GetDebugInterface"));
    if (func == nullptr) return E_FAIL;

    return func(riid, ppvDebug);
}

extern "C" HRESULT WINAPI D3D12CreateRootSignatureDeserializer(LPCVOID pSrcData, SIZE_T SrcDataSizeInBytes,
                                                               REFIID pRootSignatureDeserializerInterface,
                                                               void** ppRootSignatureDeserializer) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12CreateRootSignatureDeserializer>(
        GetProcAddress(g_d3d12_module, "D3D12CreateRootSignatureDeserializer"));
    if (func == nullptr) return E_FAIL;

    return func(pSrcData, SrcDataSizeInBytes, pRootSignatureDeserializerInterface, ppRootSignatureDeserializer);
}

extern "C" HRESULT WINAPI D3D12CreateVersionedRootSignatureDeserializer(LPCVOID pSrcData, SIZE_T SrcDataSizeInBytes,
                                                                        REFIID pRootSignatureDeserializerInterface,
                                                                        void** ppRootSignatureDeserializer) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12CreateVersionedRootSignatureDeserializer>(
        GetProcAddress(g_d3d12_module, "D3D12CreateVersionedRootSignatureDeserializer"));
    if (func == nullptr) return E_FAIL;

    return func(pSrcData, SrcDataSizeInBytes, pRootSignatureDeserializerInterface, ppRootSignatureDeserializer);
}

extern "C" HRESULT WINAPI D3D12EnableExperimentalFeatures(UINT NumFeatures, const IID* pIIDs,
                                                          void* pConfigurationStructs,
                                                          UINT* pConfigurationStructSizes) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12EnableExperimentalFeatures>(
        GetProcAddress(g_d3d12_module, "D3D12EnableExperimentalFeatures"));
    if (func == nullptr) return E_FAIL;

    return func(NumFeatures, pIIDs, pConfigurationStructs, pConfigurationStructSizes);
}

extern "C" HRESULT WINAPI D3D12GetInterface(REFCLSID rclsid, REFIID riid, void** ppvDebug) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12GetInterface>(GetProcAddress(g_d3d12_module, "D3D12GetInterface"));
    if (func == nullptr) return E_FAIL;

    return func(rclsid, riid, ppvDebug);
}

extern "C" HRESULT WINAPI D3D12SerializeRootSignature(const D3D12_ROOT_SIGNATURE_DESC* pRootSignature,
                                                      D3D_ROOT_SIGNATURE_VERSION Version, ID3DBlob** ppBlob,
                                                      ID3DBlob** ppErrorBlob) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12SerializeRootSignature>(
        GetProcAddress(g_d3d12_module, "D3D12SerializeRootSignature"));
    if (func == nullptr) return E_FAIL;

    return func(pRootSignature, Version, ppBlob, ppErrorBlob);
}

extern "C" HRESULT WINAPI D3D12SerializeVersionedRootSignature(
    const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pRootSignature, ID3DBlob** ppBlob, ID3DBlob** ppErrorBlob) {
    if (!LoadRealD3D12()) return E_FAIL;

    auto func = reinterpret_cast<PFN_D3D12SerializeVersionedRootSignature>(
        GetProcAddress(g_d3d12_module, "D3D12SerializeVersionedRootSignature"));
    if (func == nullptr) return E_FAIL;

    return func(pRootSignature, ppBlob, ppErrorBlob);
}

// ---------------------------------------------------------------------------------------------------------------
// Undocumented d3d12.dll exports. Signatures from the Microsoft public PDB of d3d12.dll (x86 decorated stdcall sizes,
// C++ mangled types) plus x64 argument register usage. Arguments without a known exact type are pointer-sized.
// D3D12PIX* are imported by name by d3d11on12.dll, d3d9on12.dll and DirectML.dll, so they must exist when this
// module is loaded as d3d12.dll. D3D12DeviceRemovedExtendedData (@108) is a data export and is not proxied.
// ---------------------------------------------------------------------------------------------------------------

template <typename T>
static T GetRealD3D12Proc(T& cache, const char* name) {
    if (cache == nullptr && LoadRealD3D12()) {
        cache = reinterpret_cast<T>(GetProcAddress(g_d3d12_module, name));
    }
    return cache;
}

typedef HRESULT(WINAPI* PFN_D3D12CoreCreateLayeredDevice)(const void* p0, UINT_PTR p1, const void* p2, REFIID riid,
                                                          void** device);                    // x86 @20
typedef SIZE_T(WINAPI* PFN_D3D12CoreGetLayeredDeviceSize)(const void* p0, UINT_PTR p1);     // x86 @8
typedef HRESULT(WINAPI* PFN_D3D12CoreRegisterLayers)(const void* p0, UINT_PTR p1);          // x86 @8
typedef UINT64(WINAPI* PFN_D3D12PIXEventsReplaceBlock)(bool get_earliest_time);             // x86 @4, x64 cl
typedef void*(WINAPI* PFN_D3D12PIXGetThreadInfo)();                                         // x86 @0
typedef void(WINAPI* PFN_D3D12PIXNotifyWakeFromFenceSignal)(HANDLE event);                  // x86 @4
typedef void(WINAPI* PFN_D3D12PIXReportCounter)(const WCHAR* name, float value);            // x86 @8, x64 xmm1
typedef BOOL(WINAPI* PFN_GetBehaviorValue)(const char* name, UINT64* value);                // x86 @8

// Ordinal 99 (no name): ?D3D12CreateAdditionalDevice@@YGJPAUIUnknown@@W4D3D_FEATURE_LEVEL@@ABU_GUID@@PAPAX@Z
extern "C" HRESULT WINAPI D3D12CreateAdditionalDevice(IUnknown* pAdapter, D3D_FEATURE_LEVEL MinimumFeatureLevel,
                                                      REFIID riid, void** ppDevice) {
    static PFN_D3D12CreateDevice s_func = nullptr;
    if (s_func == nullptr && LoadRealD3D12()) {
        s_func = reinterpret_cast<PFN_D3D12CreateDevice>(GetProcAddress(g_d3d12_module, MAKEINTRESOURCEA(99)));
    }
    return s_func != nullptr ? s_func(pAdapter, MinimumFeatureLevel, riid, ppDevice) : E_FAIL;
}

extern "C" HRESULT WINAPI D3D12CoreCreateLayeredDevice(const void* p0, UINT_PTR p1, const void* p2, REFIID riid,
                                                       void** device) {
    static PFN_D3D12CoreCreateLayeredDevice s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "D3D12CoreCreateLayeredDevice");
    return func != nullptr ? func(p0, p1, p2, riid, device) : E_FAIL;
}

extern "C" SIZE_T WINAPI D3D12CoreGetLayeredDeviceSize(const void* p0, UINT_PTR p1) {
    static PFN_D3D12CoreGetLayeredDeviceSize s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "D3D12CoreGetLayeredDeviceSize");
    return func != nullptr ? func(p0, p1) : 0;
}

extern "C" HRESULT WINAPI D3D12CoreRegisterLayers(const void* p0, UINT_PTR p1) {
    static PFN_D3D12CoreRegisterLayers s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "D3D12CoreRegisterLayers");
    return func != nullptr ? func(p0, p1) : E_FAIL;
}

extern "C" UINT64 WINAPI D3D12PIXEventsReplaceBlock(bool get_earliest_time) {
    static PFN_D3D12PIXEventsReplaceBlock s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "D3D12PIXEventsReplaceBlock");
    return func != nullptr ? func(get_earliest_time) : 0;
}

extern "C" void* WINAPI D3D12PIXGetThreadInfo() {
    static PFN_D3D12PIXGetThreadInfo s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "D3D12PIXGetThreadInfo");
    return func != nullptr ? func() : nullptr;
}

extern "C" void WINAPI D3D12PIXNotifyWakeFromFenceSignal(HANDLE event) {
    static PFN_D3D12PIXNotifyWakeFromFenceSignal s_func = nullptr;
    if (auto func = GetRealD3D12Proc(s_func, "D3D12PIXNotifyWakeFromFenceSignal")) func(event);
}

extern "C" void WINAPI D3D12PIXReportCounter(const WCHAR* name, float value) {
    static PFN_D3D12PIXReportCounter s_func = nullptr;
    if (auto func = GetRealD3D12Proc(s_func, "D3D12PIXReportCounter")) func(name, value);
}

extern "C" BOOL WINAPI GetBehaviorValue(const char* name, UINT64* value) {
    static PFN_GetBehaviorValue s_func = nullptr;
    auto func = GetRealD3D12Proc(s_func, "GetBehaviorValue");
    return func != nullptr ? func(name, value) : FALSE;
}
