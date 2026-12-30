#pragma once

#include <dxgi.h>
#include <reshade.hpp>

#include "globals.hpp"
#include "utils/ring_buffer.hpp"

// Frame time graph: when each frame was ready to be displayed. D3D11, D3D12, Vulkan: presented and finished by the GPU.
// Others (also with Smooth Motion): Present has returned.
// DLSS frame generation, when it leaves the spacing of its frames to NVIDIA's driver: on the screen, says the driver.
// Native Vulkan: the driver presents later than the game, from a DXGI swapchain of its own (OnDriverPresented). Without
// that swapchain the game's Present counts; with VSync its frames can come unevenly while the driver shows them evenly.
namespace display_commander::frame_ready {

// Seconds from frame to frame. Empty until something calls Request().
extern utils::LockFreeRingBuffer<PerfSample, 4096> g_ring;

// Keeps the measurement running for another second. True when g_ring has samples.
bool Request();
bool IsWanted();

// Right before the real Present. Its marker only counts when Present returns long after the frame is on the screen: a frame
// rate cap in the driver can wait at the end of Present.
void OnPresent(reshade::api::command_queue* queue, UINT present_flags);

// Right after the real Present, so a frame is never ready before its Present call, even when the GPU finished drawing it
// earlier. A marker queued before Present would also miss delays of the GPU work that Present itself submits, and the wait
// for a free place in the queue with VSync.
// `swapchain`: only DXGI.
void OnPresented(reshade::api::command_queue* queue, IDXGISwapChain* swapchain, UINT present_flags);

// The same for the Vulkan driver's own swapchain, on the driver's thread.
void OnDriverPresented(IDXGISwapChain* swapchain, UINT present_flags);

// Frees the fence; the device is still alive.
void OnDestroyDevice(reshade::api::device* device);
void Stop();

}  // namespace display_commander::frame_ready
