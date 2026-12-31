// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "pclstats_etw_hooks.hpp"
#include "../../globals.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"

// Libraries <standard C++>
#include <atomic>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

// Libraries <Windows>
#include <evntprov.h>

namespace {

// PCLStats provider GUID (Streamline pclstats.h — PCLStatsTraceLoggingProvider)
constexpr GUID kPCLStatsProviderId = {
    0x0d216f06, 0x82a6, 0x4d49, {0xbc, 0x4f, 0x8f, 0x38, 0xae, 0x56, 0xef, 0xab}};

decltype(&EventRegister) EventRegister_Original = nullptr;
std::atomic<bool> g_foreign_pclstats_registered{false};

ULONG WINAPI EventRegister_Detour(LPCGUID provider, PENABLECALLBACK callback, PVOID context, PREGHANDLE handle) {
    const ULONG result = EventRegister_Original(provider, callback, context, handle);
    if (result == ERROR_SUCCESS && provider != nullptr && IsEqualGUID(*provider, kPCLStatsProviderId)
        && GetCallingDLL() != g_module.load(std::memory_order_relaxed)
        && !g_foreign_pclstats_registered.exchange(true)) {
        LogInfo("[PCLStats] the game sends PCLStats itself");
    }
    return result;
}

}  // namespace

bool InstallPCLStatsEtwHooks(HMODULE advapi32_module) {
    if (EventRegister_Original != nullptr) return true;
    const FARPROC target = GetProcAddress(advapi32_module, "EventRegister");
    return target != nullptr
           && CreateAndEnableHook(reinterpret_cast<LPVOID>(target), reinterpret_cast<LPVOID>(&EventRegister_Detour),
                                  reinterpret_cast<LPVOID*>(&EventRegister_Original), "EventRegister (PCLStats)");
}

bool PclStatsForeignInitObserved() { return g_foreign_pclstats_registered.load(); }
