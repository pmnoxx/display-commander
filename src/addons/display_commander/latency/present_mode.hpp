#pragma once

#include <dxgi.h>

// How and when Windows shows the DXGI swapchain's frames, like PresentMon but without ETW or admin rights.
// Nothing for bitblt swapchains and other APIs: Windows does not tell.
namespace display_commander::present_mode {

// After the real Present, on the same thread. Does nothing while neither function below is used (IsWanted).
void OnPresented(IDXGISwapChain* swapchain, UINT present_flags);

// Is the swapchain's frame `present_count` on the screen? Also false when Windows does not tell.
bool IsShown(IDXGISwapChain* swapchain, UINT present_count);

// The GPU has finished the swapchain's frame `present_count`. From any thread.
void OnFrameReady(UINT present_count, LONGLONG ready_ns);

bool IsWanted();

// CapFrameX's name for the present mode, nullptr without data.
const char* Label();

// Average difference between the time from frame to frame in the game and on the screen (PresentMon's animation error).
// Meaningless with frame generation; negative without data.
float AnimationErrorMs();

}  // namespace display_commander::present_mode
