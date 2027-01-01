#pragma once

#include <windows.h>

// Window management functions
// False: nothing was calculated, g_window_state is still the one from before.
bool CalculateWindowState(HWND hwnd, const char *reason);
