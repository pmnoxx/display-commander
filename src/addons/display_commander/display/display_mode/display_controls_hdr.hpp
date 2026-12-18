// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls Windows HDR (advanced color) read / write through DisplayConfig.

// Libraries <standard C++>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {

// Windows HDR for a GDI device name. Returns false when unsupported / query failed.
bool QueryWindowsHdr(const std::wstring& gdi_name, bool& out_supported, bool& out_enabled);
// Logs the request and checks the Settings switch moved.
bool SetWindowsHdr(const std::wstring& gdi_name, bool enable);

// Same, for a DisplayConfig target (FindPathForGdiName). No request logging: OnHostExit uses these.
bool QueryAdvancedColor(const LUID& adapter_id, UINT32 target_id, bool& out_supported, bool& out_enabled);
bool SetAdvancedColor(const LUID& adapter_id, UINT32 target_id, bool enable);

}  // namespace modules::display_controls
