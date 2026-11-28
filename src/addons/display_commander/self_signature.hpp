// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <Windows.h>
#include <Windows.h>

namespace display_commander::dll_main {

bool VerifyOwnSignature(HMODULE module) noexcept;

}  // namespace display_commander::dll_main
