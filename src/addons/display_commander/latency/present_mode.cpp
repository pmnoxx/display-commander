// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "present_mode.hpp"
#include "../utils/srwlock_wrapper.hpp"
#include "../utils/timing.hpp"
#include "frame_ready.hpp"

// Libraries <Standard C++>
#include <array>
#include <atomic>
#include <cstdlib>

// Libraries <Windows>
#include <dxgi1_3.h>
#include <wrl/client.h>

namespace display_commander::present_mode {

namespace {

// Undocumented, declared as in ReShade's dxgi_swapchain.cpp. The official IDXGISwapChainMedia gives the same, but Direct3D
// 12 swapchains do not have it, and their GetFrameStatistics stops while the desktop composes the frames.
struct DECLSPEC_UUID("8C803E30-9E41-4DDF-B206-46F28E90E405") IDXGISwapChainTest : IUnknown {
    virtual bool STDMETHODCALLTYPE HasProxyFrontBufferSurface() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFrameStatisticsTest(void* stats) = 0;
};

struct FrameStatisticsTest {
    DXGI_FRAME_STATISTICS stats;
    UINT composition_mode;  // DXGI_FRAME_PRESENTATION_MODE
    UINT unknown[55];       // 3 are used in Windows 11 26300; room for more
};

SRWLOCK g_lock = SRWLOCK_INIT;
IDXGISwapChain* g_swapchain = nullptr;  // only compared
bool g_flip_model = false;
LONGLONG g_last_present_ns = 0;

// By present count.
std::array<LONGLONG, 64> g_start_ns{};  // end of the previous Present, when the game started the frame
std::array<std::atomic<LONGLONG>, 64> g_ready_ns{};

// A frame on the screen and the last refresh before that, as Windows reports it.
struct Shown {
    UINT count;
    UINT refresh;
    LONGLONG refresh_ns;
};

Shown g_reported{};  // until it is known when it was ready
Shown g_last{};
LONGLONG g_last_start_ns = 0;
LONGLONG g_last_shown_ns = 0;  // 0 = none yet
bool g_last_waited = false;
LONGLONG g_refresh_time_ns = 0;
int g_even_refreshes = 0;

std::atomic<LONGLONG> g_wanted_until_ns{0};
std::atomic<LONGLONG> g_updated_ns{0};
std::atomic<LONGLONG> g_error_updated_ns{0};
std::atomic<UINT> g_mode{0};
std::atomic<float> g_error_ms{-1.0f};

bool GetStatistics(IDXGISwapChain* swapchain, FrameStatisticsTest* statistics) {
    Microsoft::WRL::ComPtr<IDXGISwapChainTest> test;
    return SUCCEEDED(swapchain->QueryInterface(IID_PPV_ARGS(&test)))
           && SUCCEEDED(test->GetFrameStatisticsTest(statistics));
}

bool Request(const std::atomic<LONGLONG>& updated_ns) {
    const LONGLONG now_ns = utils::get_now_ns();
    g_wanted_until_ns.store(now_ns + utils::SEC_TO_NS);
    return now_ns - updated_ns.load() < utils::SEC_TO_NS;
}

// With g_lock held.
void OnFrameShown(const Shown& frame, LONGLONG start_ns, LONGLONG ready_ns) {
    const UINT frames = frame.count - g_last.count;
    if (frames == 0) return;
    const LONGLONG refresh_time_ns = frame.refresh_ns - g_last.refresh_ns;
    const bool even = frames == 1 && frame.refresh - g_last.refresh == 1
                      && std::abs(refresh_time_ns - g_refresh_time_ns) < refresh_time_ns / 50;
    g_even_refreshes = even ? g_even_refreshes + 1 : 0;
    g_refresh_time_ns = refresh_time_ns;
    // Ready before the refresh: it waited for it. Later: it was shown at once (VRR, tearing), but at the full refresh rate
    // it waits for the next refresh, and they all come evenly.
    const bool waited = ready_ns <= frame.refresh_ns || g_even_refreshes >= 16;
    const LONGLONG shown_ns = waited ? frame.refresh_ns : ready_ns;
    if (g_last_shown_ns != 0 && waited == g_last_waited && frames < g_start_ns.size() / 2) {
        const LONGLONG game_ns = start_ns - g_last_start_ns;
        const float error_ms =
            static_cast<float>(std::abs(shown_ns - g_last_shown_ns - game_ns)) / static_cast<float>(utils::NS_TO_MS);
        const float average_ms = g_error_ms.load();
        if (error_ms < 1000.0f) {
            g_error_ms.store(average_ms < 0.0f ? error_ms : 0.98f * average_ms + 0.02f * error_ms);
            g_error_updated_ns.store(utils::get_now_ns());
        }
    }
    g_last = frame;
    g_last_start_ns = start_ns;
    g_last_shown_ns = shown_ns;
    g_last_waited = waited;
}

}  // namespace

void OnPresented(IDXGISwapChain* swapchain, UINT present_flags) {
    if (swapchain == nullptr || (present_flags & DXGI_PRESENT_TEST) != 0) return;
    const LONGLONG now_ns = utils::get_now_ns();
    utils::SRWLockExclusive lock(g_lock);
    const bool idle = now_ns - g_last_present_ns > utils::SEC_TO_NS;
    if (g_swapchain != nullptr && swapchain != g_swapchain && !idle) return;  // another window of the game
    LONGLONG start_ns = g_last_present_ns;
    g_last_present_ns = now_ns;
    if (now_ns > g_wanted_until_ns.load()) {
        g_swapchain = nullptr;
        return;
    }
    if (swapchain != g_swapchain || idle) {
        DXGI_SWAP_CHAIN_DESC desc{};
        g_flip_model = SUCCEEDED(swapchain->GetDesc(&desc)) && desc.SwapEffect >= DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        g_swapchain = swapchain;
        g_last_shown_ns = 0;
        g_start_ns.fill(0);
        start_ns = 0;  // not known: that was long ago or another window
        g_error_ms.store(-1.0f);
    }
    if (!g_flip_model) return;
    UINT count = 0;
    if (SUCCEEDED(swapchain->GetLastPresentCount(&count))) g_start_ns[count % g_start_ns.size()] = start_ns;
    FrameStatisticsTest shown{};
    if (!GetStatistics(swapchain, &shown)) return;
    // One Present later: a frame can be on the screen before frame_ready's thread has noted that it was ready.
    const LONGLONG reported_start_ns = g_start_ns[g_reported.count % g_start_ns.size()];
    const LONGLONG ready_ns = g_ready_ns[g_reported.count % g_ready_ns.size()].load();
    // Windows can report a frame so late that its place in the arrays belongs to a newer one.
    const bool known = count - g_reported.count < g_start_ns.size();
    if (known && reported_start_ns != 0 && ready_ns > reported_start_ns) {
        OnFrameShown(g_reported, reported_start_ns, ready_ns);
    }
    g_reported = {.count = shown.stats.PresentCount,
                  .refresh = shown.stats.PresentRefreshCount,
                  .refresh_ns = utils::qpc_to_ns(shown.stats.SyncQPCTime.QuadPart)};
    g_mode.store(shown.composition_mode);
    g_updated_ns.store(now_ns);
}

bool IsShown(IDXGISwapChain* swapchain, UINT present_count) {
    FrameStatisticsTest shown{};
    return swapchain != nullptr && present_count != 0 && GetStatistics(swapchain, &shown)
           && shown.stats.PresentCount == present_count;
}

void OnFrameReady(UINT present_count, LONGLONG ready_ns) {
    g_ready_ns[present_count % g_ready_ns.size()].store(ready_ns);
}

bool IsWanted() { return utils::get_now_ns() <= g_wanted_until_ns.load(); }

const char* Label() {
    if (!Request(g_updated_ns)) return nullptr;
    switch (g_mode.load()) {
        case DXGI_FRAME_PRESENTATION_MODE_COMPOSED: return "Composed: Flip";
        case DXGI_FRAME_PRESENTATION_MODE_OVERLAY:  // PresentMon calls both this
        case DXGI_FRAME_PRESENTATION_MODE_NONE:     return "HW: Independent Flip";
        default:                                    return nullptr;
    }
}

// Windows can stop giving display times while it composes a Direct3D 12 game; the mode stays right.
float AnimationErrorMs() {
    frame_ready::Request();
    return Request(g_error_updated_ns) ? g_error_ms.load() : -1.0f;
}

}  // namespace display_commander::present_mode
