// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <standard C++>
#include <cstddef>
#include <cstdint>

namespace display_commander::mit::deamon {

inline constexpr std::uint32_t kDaemonSharedMagic = 0x44434D4E;  // 'DCMN'
inline constexpr std::uint32_t kDaemonSharedVersion = 2;
inline constexpr std::uint32_t kRestoreBlockCapacity = 1024;

// Shared by 32-bit and 64-bit builds (games read each other's block): fixed-size fields only.
// The game writes the inactive buffer, then flips `active`, so the daemon never reads a half-written block.
struct DaemonSharedState {
    std::uint32_t magic;
    std::uint32_t version;
    std::uint32_t size;
    volatile long active;               // 0 or 1: the buffer with the latest publish
    std::uint32_t buffer_size[2];       // bytes published in each buffer (0 = nothing to restore)
    unsigned char buffer[2][kRestoreBlockCapacity];
};

static_assert(sizeof(DaemonSharedState) == 24 + 2 * kRestoreBlockCapacity,
              "DaemonSharedState size must stay stable for shared memory");

inline constexpr wchar_t kDaemonMappingNamePrefix[] = L"Local\\DisplayCommander_Daemon_v2_";

}  // namespace display_commander::mit::deamon
