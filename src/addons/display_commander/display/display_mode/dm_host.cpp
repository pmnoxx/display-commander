// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "dm_host.hpp"
#include "display/display_cache.hpp"
#include "globals.hpp"
#include "hooks/system/display_settings_hooks.hpp"
#include "hooks/windows_hooks/api_hooks.hpp"
#include "utils/srwlock_wrapper.hpp"
#include "utils/string_utils.hpp"

// Libraries <standard C++>
#include <atomic>

namespace modules::displays {
namespace {

SRWLOCK g_lock = SRWLOCK_INIT;
std::shared_ptr<const Snapshot> g_snapshot = std::make_shared<Snapshot>();
ULONGLONG g_read_tick = 0;
std::atomic<bool> g_dirty{true};

constexpr ULONGLONG kMaxAgeMs = 1000;

BOOL CALLBACK EnumMonitorProc(HMONITOR monitor, HDC, LPRECT, LPARAM user) {
    auto& list = *reinterpret_cast<std::vector<Display>*>(user);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info) == FALSE) {
        return TRUE;
    }
    Display d;
    d.monitor = monitor;
    d.gdi_name = info.szDevice;
    d.monitor_rect = info.rcMonitor;
    d.extended_id = display_cache::g_displayCache.GetExtendedDeviceIdFromMonitor(monitor);
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (EnumDisplaySettingsExW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode, 0) != FALSE) {
        d.width = mode.dmPelsWidth;
        d.height = mode.dmPelsHeight;
        d.hz = mode.dmDisplayFrequency;
    }
    list.push_back(std::move(d));
    return TRUE;
}

bool SameDisplays(const std::vector<Display>& a, const std::vector<Display>& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        const Display& x = a[i];
        const Display& y = b[i];
        if (x.monitor != y.monitor || x.gdi_name != y.gdi_name || x.extended_id != y.extended_id
            || !EqualRect(&x.monitor_rect, &y.monitor_rect) || x.width != y.width || x.height != y.height
            || x.hz != y.hz) {
            return false;
        }
    }
    return true;
}

}  // namespace

std::shared_ptr<const Snapshot> Get() {
    const ULONGLONG now = GetTickCount64();
    {
        utils::SRWLockShared lock(g_lock);
        if (!g_dirty.load(std::memory_order_acquire) && g_snapshot->generation != 0 && now - g_read_tick < kMaxAgeMs) {
            return g_snapshot;
        }
    }
    g_dirty.store(false, std::memory_order_release);
    std::vector<Display> list;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorProc, reinterpret_cast<LPARAM>(&list));

    utils::SRWLockExclusive lock(g_lock);
    g_read_tick = now;
    if (g_snapshot->generation != 0 && SameDisplays(g_snapshot->displays, list)) {
        return g_snapshot;
    }
    auto next = std::make_shared<Snapshot>();
    next->generation = g_snapshot->generation + 1;
    next->displays = std::move(list);
    g_snapshot = next;
    return g_snapshot;
}

const Display* FindByMonitor(const Snapshot& snapshot, HMONITOR monitor) {
    for (const Display& d : snapshot.displays) {
        if (d.monitor == monitor) {
            return &d;
        }
    }
    return nullptr;
}

const Display* FindById(const Snapshot& snapshot, std::string_view id) {
    if (id.empty()) {
        return nullptr;
    }
    for (const Display& d : snapshot.displays) {
        if (d.extended_id == id || display_commander::utils::WideToUtf8(d.gdi_name) == id) {
            return &d;
        }
    }
    return nullptr;
}

void RequestRefresh() { g_dirty.store(true, std::memory_order_release); }

}  // namespace modules::displays

namespace modules::game_window {
HWND GetGameWindow() { return display_commanderhooks::GetGameWindow(); }
HWND GetSwapchainWindow() { return g_last_swapchain_hwnd.load(std::memory_order_acquire); }
}  // namespace modules::game_window

namespace modules::win32_direct {
LONG ChangeDisplaySettingsExW(LPCWSTR device_name, DEVMODEW* mode, HWND hwnd, DWORD flags, LPVOID param) {
    return ChangeDisplaySettingsExW_Direct(device_name, mode, hwnd, flags, param);
}
}  // namespace modules::win32_direct
