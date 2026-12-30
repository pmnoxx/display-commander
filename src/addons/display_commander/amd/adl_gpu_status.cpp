// Source Code <Display Commander> // follow this order for includes in all files
#include "adl_gpu_status.hpp"
#include "../utils/logging.hpp"

// Libraries <standard C++>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

// Libraries <Windows>
#include <Windows.h>

namespace amd {
namespace {

// The parts of AMD's driver library that are needed here, names as in its documentation (AMD Display Library, ADL).
using ADL_CONTEXT_HANDLE = void*;

struct AdapterInfo {
    int iSize;
    int iAdapterIndex;
    char strUDID[256];
    int iBusNumber;
    int iDeviceNumber;
    int iFunctionNumber;
    int iVendorID;
    char strAdapterName[256];
    char strDisplayName[256];
    int iPresent;
    int iExist;
    char strDriverPath[256];
    char strDriverPathExt[256];
    char strPNPString[256];
    int iOSDisplayIndex;
};
static_assert(sizeof(AdapterInfo) == 1572);

struct ADLPMLogDataOutput {
    int size;
    struct {
        int supported;
        int value;
    } sensors[256];
};

enum Sensor { kClockGraphics = 1, kTemperatureEdge = 8, kActivityGraphics = 19, kTemperatureGraphics = 28 };

void* __stdcall Allocate(int size) { return std::malloc(static_cast<size_t>(size)); }

struct Adl {
    int(__cdecl* Main_Control_Create)(void*(__stdcall*)(int), int, ADL_CONTEXT_HANDLE*) = nullptr;
    int(__cdecl* Adapter_NumberOfAdapters_Get)(ADL_CONTEXT_HANDLE, int*) = nullptr;
    int(__cdecl* Adapter_AdapterInfo_Get)(ADL_CONTEXT_HANDLE, AdapterInfo*, int) = nullptr;
    int(__cdecl* New_QueryPMLogData_Get)(ADL_CONTEXT_HANDLE, int, ADLPMLogDataOutput*) = nullptr;
    ADL_CONTEXT_HANDLE context = nullptr;

    Adl() {
        // Never unloaded, like nvapi64.dll.
        const HMODULE module = LoadLibraryExW(L"atiadlxx.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (module == nullptr) return;
        const auto get = [module](auto& function, const char* name) {
            function = reinterpret_cast<std::remove_reference_t<decltype(function)>>(GetProcAddress(module, name));
            return function != nullptr;
        };
        if (!get(Main_Control_Create, "ADL2_Main_Control_Create")
            || !get(Adapter_NumberOfAdapters_Get, "ADL2_Adapter_NumberOfAdapters_Get")
            || !get(Adapter_AdapterInfo_Get, "ADL2_Adapter_AdapterInfo_Get")
            || !get(New_QueryPMLogData_Get, "ADL2_New_QueryPMLogData_Get")
            || Main_Control_Create(&Allocate, 1, &context) != 0) {
            context = nullptr;
        }
    }
};

int FindAdapter(const Adl& adl, uint32_t pci_device_id) {
    int count = 0;
    if (adl.Adapter_NumberOfAdapters_Get(adl.context, &count) != 0 || count <= 0) return -1;
    std::vector<AdapterInfo> adapters(static_cast<size_t>(count));
    if (adl.Adapter_AdapterInfo_Get(adl.context, adapters.data(), count * static_cast<int>(sizeof(AdapterInfo))) != 0) {
        return -1;
    }
    char id[32];
    std::snprintf(id, sizeof(id), "VEN_1002&DEV_%04X", pci_device_id);
    for (const auto& adapter : adapters) {
        if (std::strstr(adapter.strPNPString, id) != nullptr) return adapter.iAdapterIndex;
    }
    return -1;
}

}  // namespace

nvapi::GpuStatus QueryGpuStatus(uint32_t pci_device_id) {
    // Only the monitoring thread comes here.
    static const Adl s_adl;
    static uint32_t s_device_id = 0;
    static int s_adapter = -1;
    nvapi::GpuStatus status;
    if (s_adl.context == nullptr) return status;
    if (s_device_id != pci_device_id) {
        s_device_id = pci_device_id;
        s_adapter = FindAdapter(s_adl, pci_device_id);
        LogInfo("[adl] graphics card %04X: adapter %d", pci_device_id, s_adapter);
    }
    ADLPMLogDataOutput data = {};
    if (s_adapter < 0 || s_adl.New_QueryPMLogData_Get(s_adl.context, s_adapter, &data) != 0) return status;
    const auto read = [&data](Sensor sensor) {
        return data.sensors[sensor].supported != 0 ? data.sensors[sensor].value : -1;
    };
    status.temperature = read(kTemperatureEdge);
    if (status.temperature < 0) status.temperature = read(kTemperatureGraphics);  // graphics inside a processor
    status.clock = read(kClockGraphics);
    status.usage = read(kActivityGraphics);
    return status;
}

}  // namespace amd
