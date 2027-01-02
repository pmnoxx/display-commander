#include "timing.hpp"
#include "../globals.hpp"
#include "../hooks/system/timeslowdown_hooks.hpp"
#include "../hooks/windows_hooks/api_hooks.hpp"
#include "../utils.hpp"
#include "../utils/logging.hpp"
#include "detour_call_tracker.hpp"

#include <windows.h>

#include <intrin.h>


// NTSTATUS constants if not already defined
#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
#endif

namespace utils {

// Ticks per second: 10 million on most PCs, but 14.3 million with the option useplatformclock of Windows, for example.
static LONGLONG qpc_frequency = 10'000'000;

void initialize_qpc_timing_constants() {
    LARGE_INTEGER frequency{};
    if (QueryPerformanceFrequency(&frequency) && frequency.QuadPart > 0) qpc_frequency = frequency.QuadPart;
}

// value * to / from, without the overflow of that product after some hours
static LONGLONG convert(LONGLONG value, LONGLONG from, LONGLONG to) {
    return value / from * to + value % from * to / from;
}

LONGLONG qpc_to_ns(LONGLONG ticks) { return convert(ticks, qpc_frequency, SEC_TO_NS); }

static LONGLONG get_now_qpc() {
    LARGE_INTEGER now_ticks = {};
    if (enabled_experimental_features && display_commanderhooks::QueryPerformanceCounter_Original) {
        display_commanderhooks::QueryPerformanceCounter_Original(&now_ticks);
    } else {
        QueryPerformanceCounter(&now_ticks);
    }
    return now_ticks.QuadPart;
}

// Function pointer types for dynamic loading
typedef NTSTATUS(NTAPI* ZwQueryTimerResolution_t)(PULONG MinimumResolution, PULONG MaximumResolution,
                                                  PULONG CurrentResolution);
typedef NTSTATUS(NTAPI* ZwSetTimerResolution_t)(ULONG DesiredResolution, BOOLEAN SetResolution,
                                                PULONG CurrentResolution);

static LONGLONG timer_resolution_ns = NS_TO_MS;
static ZwQueryTimerResolution_t ZwQueryTimerResolution = nullptr;
static ZwSetTimerResolution_t ZwSetTimerResolution = nullptr;

// Setup high-resolution timer by setting kernel timer resolution to maximum
bool setup_high_resolution_timer() {
    // Load NTDLL functions dynamically
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    if (ntdll == nullptr) {
        LogError("Failed to get ntdll.dll handle");
        return false;
    }

    ZwQueryTimerResolution =
        reinterpret_cast<ZwQueryTimerResolution_t>(GetProcAddress(ntdll, "ZwQueryTimerResolution"));
    ZwSetTimerResolution = reinterpret_cast<ZwSetTimerResolution_t>(GetProcAddress(ntdll, "ZwSetTimerResolution"));

    if (ZwQueryTimerResolution == nullptr || ZwSetTimerResolution == nullptr) {
        LogError("Failed to load ZwQueryTimerResolution or ZwSetTimerResolution");
        return false;
    }

    ULONG min, max, cur;
    if (ZwQueryTimerResolution(&min, &max, &cur) == STATUS_SUCCESS) {
        // In units of 100 ns
        timer_resolution_ns = cur * 100LL;

        // Set timer resolution to maximum for highest precision
        if (ZwSetTimerResolution(max, TRUE, &cur) == STATUS_SUCCESS) {
            timer_resolution_ns = cur * 100LL;
            LogInfo("Timer resolution set to maximum: %lld ns", timer_resolution_ns);
            return true;
        }
    }
    LogError("Failed to set timer resolution to maximum");

    return false;
}

// Kernel waitable timer: ends up to one step of the timer resolution late.
static void sleep_for_ns(LONGLONG duration_ns) {
    // Per thread: two threads must not share one
    // Closed when the thread ends: some games make new threads all the time.
    thread_local struct Timer {
        HANDLE handle = nullptr;
        ~Timer() {
            if (handle != nullptr) CloseHandle(handle);
        }
    } timer;
    HANDLE& timer_handle = timer.handle;
    if (timer_handle == nullptr) {
        // Try to create a high-resolution waitable timer if available
        timer_handle = CreateWaitableTimerEx(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);

        // Fallback to regular waitable timer if high-resolution not available
        if (!timer_handle) {
            timer_handle = CreateWaitableTimer(nullptr, FALSE, nullptr);
        }
    }
    LARGE_INTEGER delay{};
    delay.QuadPart = -duration_ns / 100;  // Windows counts in 100 ns, negative = from now
    if (timer_handle && SetWaitableTimer(timer_handle, &delay, 0, nullptr, nullptr, FALSE)
        && WaitForSingleObject(timer_handle, INFINITE) != WAIT_OBJECT_0) {
        LogError("Timer wait failed");
    }
}

void wait_until_ns(LONGLONG target_ns) {
    const LONGLONG now_ns = get_now_ns();
    CALL_GUARD(now_ns);
    const LONGLONG time_to_wait_ns = target_ns - now_ns;
    if (time_to_wait_ns <= 0) return;

    // Sleep until shortly before the target, or a CPU core would be busy all the time. The rest is busy waiting, which is
    // exact.
    if (time_to_wait_ns >= timer_resolution_ns * 5 / 2) sleep_for_ns(time_to_wait_ns - 2 * timer_resolution_ns);

    const LONGLONG target_qpc = convert(target_ns, SEC_TO_NS, qpc_frequency);
    while (get_now_qpc() < target_qpc) {
        YieldProcessor();
    }
}

// Global timing function
LONGLONG get_now_ns() { return qpc_to_ns(get_now_qpc()); }

// Get real time bypassing any hooks (for comparison with spoofed time)
LONGLONG get_real_time_ns() {
    LARGE_INTEGER now_ticks = {};
    // Always use the original Windows API, never the hooked version
    QueryPerformanceCounter(&now_ticks);
    return qpc_to_ns(now_ticks.QuadPart);
}

}  // namespace utils
