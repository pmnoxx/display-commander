// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <Windows.h>
#include <Windows.h>

namespace utils {

// Scan code of a key in the low byte, 0xE000 added for the keys that Windows calls extended (arrows, Home, right Ctrl ...).
// Windows' own table leaves that out for the keys that the number pad has too.
inline UINT KeyScanCode(int vk) {
    switch (vk) {
        case VK_PAUSE:    return 0x45;
        case VK_NUMLOCK:  return 0xE045;
        case VK_SNAPSHOT: return 0xE037;
        default:          break;
    }
    // The A variant: the other one is hooked and answers 0 while the keyboard is blocked.
    const UINT scan = MapVirtualKeyA(static_cast<UINT>(vk), MAPVK_VK_TO_VSC_EX);
    const bool navigation = (vk >= VK_PRIOR && vk <= VK_DOWN) || vk == VK_INSERT || vk == VK_DELETE;
    return navigation ? (scan & 0xFF) | 0xE000 : scan;
}

inline DWORD KeyEventFlags(int vk, bool down) {
    return (down ? 0 : KEYEVENTF_KEYUP) | ((KeyScanCode(vk) & 0xFF00) == 0xE000 ? KEYEVENTF_EXTENDEDKEY : 0);
}

// lParam of WM_KEYDOWN / WM_KEYUP.
inline LPARAM KeyMessageBits(int vk, bool down) {
    const UINT scan = KeyScanCode(vk);
    return static_cast<LPARAM>(1u | ((scan & 0xFF) << 16) | ((scan & 0xFF00) == 0xE000 ? 1u << 24 : 0u) | (down ? 0u : 3u << 30));
}

}  // namespace utils
