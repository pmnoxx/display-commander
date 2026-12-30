#pragma once

#include <dxgi.h>
#include <reshade.hpp>

#include "utils/ring_buffer.hpp"

// "Frame ready time" graph (D3D11, D3D12): when the GPU has finished each frame, so it can be displayed.
namespace display_commander::frame_ready {

// Seconds between a frame being ready and the previous one. Written by one thread; empty until the graph is turned on.
extern utils::LockFreeRingBuffer<float, 4096> g_ring;

bool IsSupported(reshade::api::device_api api);

// Right after the real Present, so a frame is never ready before its Present call, even when the GPU finished drawing it
// earlier. A marker queued before Present would also miss delays of the GPU work that Present itself submits.
void OnPresented(reshade::api::command_queue* queue, UINT present_flags);

// Frees the fence; the device is still alive.
void OnDestroyDevice(reshade::api::device* device);
void Stop();

}  // namespace display_commander::frame_ready
