#pragma once

#include <atomic>
#include <cstdint>
#include <string>

// Which of our functions are running right now, for the crash report.
namespace detour_call_tracker {

// One per CALL_GUARD; a cache line each, because hooks run on different threads.
struct alignas(64) Entry {
    const char* key{nullptr};
    std::atomic<uint32_t> active{0};
};

// Called once per CALL_GUARD (static in the macro).
Entry& AllocateEntry(const char* key);

class DetourCallGuard {
   public:
    explicit DetourCallGuard(Entry& entry) : entry_(entry) { entry_.active.fetch_add(1, std::memory_order_relaxed); }
    ~DetourCallGuard() { entry_.active.fetch_sub(1, std::memory_order_release); }

    DetourCallGuard(const DetourCallGuard&) = delete;
    DetourCallGuard& operator=(const DetourCallGuard&) = delete;

   private:
    Entry& entry_;
};

// "Present_Detour:123, ContinuousMonitoringThread:586", or "none".
std::string ActiveCallSites();

}  // namespace detour_call_tracker

#define STRINGIFY_IMPL(x)  #x
#define TOSTRING(x)       STRINGIFY_IMPL(x)
#define DETOUR_CALL_SITE_KEY (__FUNCTION__ ":" TOSTRING(__LINE__))
#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b)      CONCAT_IMPL(a, b)
// The time is not used (left in the calls).
#define CALL_GUARD(timestamp_ns)                                                                                      \
    static detour_call_tracker::Entry& CONCAT(_detour_entry_, __LINE__) =                                             \
        detour_call_tracker::AllocateEntry(DETOUR_CALL_SITE_KEY);                                                     \
    detour_call_tracker::DetourCallGuard CONCAT(_detour_guard_, __LINE__)(CONCAT(_detour_entry_, __LINE__))

#define CALL_GUARD_NO_TS(); CALL_GUARD(0)
