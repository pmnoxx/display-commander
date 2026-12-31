#pragma once

#include <windows.h>

namespace utils {
const LONGLONG SEC_TO_NS = 1000000000;
const LONGLONG NS_TO_MS = 1000000;

// Reads how fast QueryPerformanceCounter counts. Called at the start.
void initialize_qpc_timing_constants();
// Ticks of QueryPerformanceCounter in nanoseconds
LONGLONG qpc_to_ns(LONGLONG ticks);

// Setup high-resolution timer by setting kernel timer resolution to maximum
bool setup_high_resolution_timer();

// Uses a combination of kernel waitable timers and busy waiting for precision.
void wait_until_ns(LONGLONG target_ns);
LONGLONG get_now_ns();
// Monotonic time in nanoseconds (same as get_now_ns; uses QPC original when time-slowdown hooks are active).
inline LONGLONG get_time_ns() { return get_now_ns(); }

// Get real time bypassing any hooks (for comparison with spoofed time)
LONGLONG get_real_time_ns();

} // namespace utils
