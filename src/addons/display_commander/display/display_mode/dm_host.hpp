// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Host services the display mode code (ported from dc2 display_controls) calls: display list, game window, hook-free
// ChangeDisplaySettingsExW and the daemon's exit-restore block (host_exit, implemented in mit/deamon/deamon.cpp).
// Same names as dc2's src/common/modules headers so the ported files stay close to dc2.

// Libraries <standard C++>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::displays {

struct Display {
    HMONITOR monitor = nullptr;
    std::wstring gdi_name;    // e.g. "\\.\DISPLAY1"
    std::string extended_id;  // display_cache extended device id (the Target Display setting stores it)
    RECT monitor_rect{};
    DWORD width = 0;  // current mode
    DWORD height = 0;
    DWORD hz = 0;
};

struct Snapshot {
    uint64_t generation = 0;  // increases when any display, its position or its current mode changed
    std::vector<Display> displays;
};

// Re-read at most once a second (or after RequestRefresh). Never null. Query worker / exit path only.
std::shared_ptr<const Snapshot> Get();
const Display* FindByMonitor(const Snapshot& snapshot, HMONITOR monitor);
// `id` is an extended id or a GDI name (UTF-8). nullptr if no display matches.
const Display* FindById(const Snapshot& snapshot, std::string_view id);
void RequestRefresh();

}  // namespace modules::displays

namespace modules::game_window {
HWND GetGameWindow();
HWND GetSwapchainWindow();
}  // namespace modules::game_window

namespace modules::win32_direct {
LONG ChangeDisplaySettingsExW(LPCWSTR device_name, DEVMODEW* mode, HWND hwnd, DWORD flags, LPVOID param);
}  // namespace modules::win32_direct

namespace modules::host_exit {

struct Context {
    const void* data = nullptr;
    size_t size = 0;
    void (*log)(const char* line) = nullptr;
};

// Public has one owner (display mode); `owner` is kept for dc2 source compatibility.
bool Publish(std::string_view owner, const void* data, size_t size);
template <typename T>
bool Publish(std::string_view owner, const T& data) {
    static_assert(std::is_trivially_copyable_v<T>, "host_exit data is copied into shared memory");
    return Publish(owner, &data, sizeof(T));
}
void Clear(std::string_view owner);
using PeerFn = void (*)(uint32_t pid, const void* data, size_t size, void* user);
// Other running games (not this process) that publish a restore block.
void ForEachPeer(std::string_view owner, PeerFn fn, void* user);

}  // namespace modules::host_exit
