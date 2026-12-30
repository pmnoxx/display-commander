// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "frame_ready.hpp"
#include "../features/smooth_motion/smooth_motion.hpp"
#include "../settings/main_tab_settings.hpp"
#include "../utils/logging.hpp"
#include "../utils/perf_measurement.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include "../utils/timing.hpp"

// Standard C++
#include <atomic>
#include <deque>

namespace display_commander::frame_ready {

utils::LockFreeRingBuffer<float, 4096> g_ring;

namespace {

struct Frame {
    uint64_t value;
    bool restart;  // frames before it were not measured
};

constexpr size_t kMaxQueuedFrames = 64;
constexpr uint64_t kWaitSliceNs = 100'000'000;
constexpr int kMaxWaitSlices = 20;

SRWLOCK g_state_lock = SRWLOCK_INIT;  // everything below up to g_wait_lock; held only briefly
std::deque<Frame> g_frames;
reshade::api::device* g_device = nullptr;
reshade::api::fence g_fence = {0};
uint64_t g_value = 0;
LONGLONG g_last_present_ns = 0;  // of g_device
bool g_restart = true;
HANDLE g_thread = nullptr;

SRWLOCK g_wait_lock = SRWLOCK_INIT;  // held by the thread while it uses the fence; taken before g_state_lock
std::atomic<bool> g_cancel_wait{false};
std::atomic<bool> g_stop{false};
HANDLE g_work_event = nullptr;

// Waits for the oldest queued frame. False when the queue is empty.
bool ProcessFrame(LONGLONG* previous_ready_ns) {
    utils::SRWLockExclusive wait_lock(g_wait_lock);
    Frame frame{};
    reshade::api::device* device = nullptr;
    reshade::api::fence fence{0};
    {
        utils::SRWLockExclusive lock(g_state_lock);
        if (g_frames.empty()) return false;
        frame = g_frames.front();
        g_frames.pop_front();
        device = g_device;
        fence = g_fence;
    }
    int slices = 0;
    while (!device->wait(fence, frame.value, kWaitSliceNs)) {
        if (g_cancel_wait.load() || g_stop.load() || ++slices >= kMaxWaitSlices) {
            *previous_ready_ns = 0;
            return true;
        }
    }
    const LONGLONG ready_ns = utils::get_now_ns();
    if (frame.restart) {
        g_ring.Reset();
        *previous_ready_ns = 0;
    }
    if (*previous_ready_ns != 0) {
        g_ring.Record(static_cast<float>(static_cast<double>(ready_ns - *previous_ready_ns) / utils::SEC_TO_NS));
    }
    *previous_ready_ns = ready_ns;
    return true;
}

DWORD WINAPI WaitThread(LPVOID) {
    // Its wake-up is the measurement; it sleeps the rest of the time.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    LONGLONG previous_ready_ns = 0;
    while (!g_stop.load()) {
        WaitForSingleObject(g_work_event, INFINITE);
        while (!g_stop.load() && ProcessFrame(&previous_ready_ns)) {
        }
    }
    return 0;
}

void ReleaseFence() {
    g_cancel_wait.store(true);
    reshade::api::device* device = nullptr;
    reshade::api::fence fence{0};
    {
        utils::SRWLockExclusive lock(g_state_lock);
        g_frames.clear();
        device = g_device;
        fence = g_fence;
        g_device = nullptr;
        g_fence = {0};
        g_restart = true;
    }
    utils::SRWLockExclusive wait_lock(g_wait_lock);  // the thread is done with the fence
    if (fence != 0) device->destroy_fence(fence);
    g_cancel_wait.store(false);
}

// With g_state_lock held.
bool EnsureFenceAndThread(reshade::api::device* device) {
    if (g_device == nullptr) {
        g_last_present_ns = utils::get_now_ns();
        g_device = device;  // also when the fence fails: not tried again for this device
        if (!device->create_fence(0, reshade::api::fence_flags::none, &g_fence)) g_fence = {0};
        // ReShade's stand-in for D3D11 without fences (odd handle) uses the immediate context: not from our thread.
        if (device->get_api() == reshade::api::device_api::d3d11 && (g_fence.handle & 1) != 0) {
            device->destroy_fence(g_fence);
            g_fence = {0};
        }
        g_value = 0;
        LogInfo("[frame_ready] device %p: %s", device, g_fence != 0 ? "measuring" : "no GPU fence support");
    }
    if (g_device != device || g_fence == 0) return false;
    if (g_thread == nullptr && !g_stop.load()) {
        if (g_work_event == nullptr) g_work_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (g_work_event != nullptr) g_thread = CreateThread(nullptr, 0, &WaitThread, nullptr, 0, nullptr);
    }
    return g_thread != nullptr;
}

}  // namespace

bool IsSupported(reshade::api::device_api api) {
    // Smooth Motion presents frames of its own that DC does not see.
    return (api == reshade::api::device_api::d3d11 || api == reshade::api::device_api::d3d12)
           && !features::smooth_motion::IsSmoothMotionLoaded();
}

void OnPresented(reshade::api::command_queue* queue, UINT present_flags) {
    if (queue == nullptr || (present_flags & DXGI_PRESENT_TEST) != 0) return;
    if (perf_measurement::IsSuppressionEnabled()
        && perf_measurement::IsMetricSuppressed(perf_measurement::Metric::EnqueueGPUCompletion)) {
        return;
    }
    perf_measurement::ScopedTimer perf_timer(perf_measurement::Metric::EnqueueGPUCompletion);

    const LONGLONG now_ns = utils::get_now_ns();
    bool other_device_idle = false;
    {
        utils::SRWLockShared lock(g_state_lock);
        other_device_idle = g_device != nullptr && g_device != queue->get_device()
                            && now_ns - g_last_present_ns > utils::SEC_TO_NS;
    }
    if (other_device_idle) ReleaseFence();  // e.g. the device of a launcher window that is still alive

    utils::SRWLockExclusive lock(g_state_lock);
    if (!settings::g_mainTabSettings.show_performance_overlay.GetValue()
        || !settings::g_mainTabSettings.show_frame_ready_time_graph.GetValue()) {
        g_restart = true;
        return;
    }
    reshade::api::device* const device = queue->get_device();
    if (!IsSupported(device->get_api()) || !EnsureFenceAndThread(device)) return;
    g_last_present_ns = now_ns;
    if (g_frames.size() >= kMaxQueuedFrames || !queue->signal(g_fence, g_value + 1)) {
        g_restart = true;
        return;
    }
    g_frames.push_back({.value = ++g_value, .restart = g_restart});
    g_restart = false;
    // D3D11 only records the signal; it would reach the GPU with the next frame.
    if (device->get_api() == reshade::api::device_api::d3d11) queue->flush_immediate_command_list();
    SetEvent(g_work_event);
}

void OnDestroyDevice(reshade::api::device* device) {
    {
        utils::SRWLockShared lock(g_state_lock);
        if (g_device != device) return;
    }
    ReleaseFence();
}

void Stop() {
    g_stop.store(true);
    if (g_thread == nullptr) return;
    SetEvent(g_work_event);
    // Bounded: during DLL_PROCESS_DETACH the thread leaves our code but cannot end before we return.
    WaitForSingleObject(g_thread, 500);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

}  // namespace display_commander::frame_ready
