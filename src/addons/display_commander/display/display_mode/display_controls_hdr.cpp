// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_hdr.hpp"
#include "display_controls_display_mode.hpp"
#include "utils/logging.hpp"

// Libraries <standard C++>
#include <cstdint>
#include <string>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

// Windows 11 24H2 Settings → System → Display → HDR uses these CCD requests.
// SET_ADVANCED_COLOR_STATE is the older toggle and does not move that switch.
constexpr UINT32 kGetAdvancedColorInfo2 = 15;
constexpr UINT32 kSetHdrState = 16;
constexpr UINT32 kHdrSupportedBit = 1u << 4;     // highDynamicRangeSupported
constexpr UINT32 kHdrUserEnabledBit = 1u << 5;  // highDynamicRangeUserEnabled

struct GetAdvancedColorInfo2 {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    UINT32 value;
    UINT32 color_encoding;
    UINT32 bits_per_color_channel;
    UINT32 active_color_mode;
};

struct SetHdrState {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    UINT32 value;  // bit 0 = enableHdr
};

static_assert(sizeof(DISPLAYCONFIG_DEVICE_INFO_HEADER) == 20);
static_assert(sizeof(GetAdvancedColorInfo2) == 36);
static_assert(sizeof(SetHdrState) == 24);

bool QueryAdvancedColorLegacy(const LUID& adapter_id, UINT32 target_id, bool& out_supported, bool& out_enabled) {
    DISPLAYCONFIG_GET_ADVANCED_COLOR_INFO info{};
    info.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_ADVANCED_COLOR_INFO;
    info.header.size = sizeof(info);
    info.header.adapterId = adapter_id;
    info.header.id = target_id;
    if (DisplayConfigGetDeviceInfo(&info.header) != ERROR_SUCCESS) {
        return false;
    }
    out_supported = info.advancedColorSupported != 0;
    out_enabled = info.advancedColorEnabled != 0;
    return true;
}

bool SetAdvancedColorLegacy(const LUID& adapter_id, UINT32 target_id, bool enable) {
    DISPLAYCONFIG_SET_ADVANCED_COLOR_STATE set_state{};
    set_state.header.type = DISPLAYCONFIG_DEVICE_INFO_SET_ADVANCED_COLOR_STATE;
    set_state.header.size = sizeof(set_state);
    set_state.header.adapterId = adapter_id;
    set_state.header.id = target_id;
    set_state.enableAdvancedColor = enable ? 1u : 0u;
    const LONG rc = DisplayConfigSetDeviceInfo(&set_state.header);
    if (rc != ERROR_SUCCESS) {
        LogWarn("[display_controls] SET_ADVANCED_COLOR_STATE failed rc=%ld", static_cast<long>(rc));
        return false;
    }
    return true;
}

struct HdrReadout {
    bool ok = false;
    bool v2 = false;
    bool supported = false;
    bool user_enabled = false;  // Settings → System → Display → HDR
    uint32_t active_color_mode = 0;
};

bool IsWindows11_24H2OrGreater() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    const HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll == nullptr) {
        return false;
    }
    const auto rtl_get_version = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion"));
    if (rtl_get_version == nullptr) {
        return false;
    }
    OSVERSIONINFOW info{};
    info.dwOSVersionInfoSize = sizeof(info);
    if (rtl_get_version(&info) != 0) {
        return false;
    }
    return info.dwMajorVersion > 10 || (info.dwMajorVersion == 10 && info.dwBuildNumber >= 26100);
}

HdrReadout ReadHdrState(const LUID& adapter_id, UINT32 target_id) {
    HdrReadout readout{};
    GetAdvancedColorInfo2 info{};
    info.header.type = static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(kGetAdvancedColorInfo2);
    info.header.size = sizeof(info);
    info.header.adapterId = adapter_id;
    info.header.id = target_id;
    if (DisplayConfigGetDeviceInfo(&info.header) == ERROR_SUCCESS) {
        readout.ok = true;
        readout.v2 = true;
        readout.supported = (info.value & kHdrSupportedBit) != 0;
        readout.user_enabled = (info.value & kHdrUserEnabledBit) != 0;
        readout.active_color_mode = info.active_color_mode;
        return readout;
    }
    bool supported = false;
    bool enabled = false;
    if (!QueryAdvancedColorLegacy(adapter_id, target_id, supported, enabled)) {
        return readout;
    }
    readout.ok = true;
    readout.supported = supported;
    readout.user_enabled = enabled;
    return readout;
}

}  // namespace

bool SetAdvancedColor(const LUID& adapter_id, UINT32 target_id, bool enable) {
    if (IsWindows11_24H2OrGreater()) {
        SetHdrState set_hdr{};
        set_hdr.header.type = static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(kSetHdrState);
        set_hdr.header.size = sizeof(set_hdr);
        set_hdr.header.adapterId = adapter_id;
        set_hdr.header.id = target_id;
        set_hdr.value = enable ? 1u : 0u;
        const LONG rc = DisplayConfigSetDeviceInfo(&set_hdr.header);
        if (rc != ERROR_SUCCESS) {
            LogWarn("[display_controls] SET_HDR_STATE failed rc=%ld target=%u", static_cast<long>(rc), target_id);
            return false;
        }
        return true;
    }
    return SetAdvancedColorLegacy(adapter_id, target_id, enable);
}

bool QueryAdvancedColor(const LUID& adapter_id, UINT32 target_id, bool& out_supported, bool& out_enabled) {
    const HdrReadout readout = ReadHdrState(adapter_id, target_id);
    if (!readout.ok) {
        return false;
    }
    out_supported = readout.supported;
    out_enabled = readout.user_enabled;
    return true;
}

bool QueryWindowsHdr(const std::wstring& gdi_name, bool& out_supported, bool& out_enabled) {
    LUID adapter_id{};
    UINT32 target_id = 0;
    if (!FindPathForGdiName(gdi_name, adapter_id, target_id)) {
        return false;
    }
    return QueryAdvancedColor(adapter_id, target_id, out_supported, out_enabled);
}

bool SetWindowsHdr(const std::wstring& gdi_name, bool enable) {
    LUID adapter_id{};
    UINT32 target_id = 0;
    if (!FindPathForGdiName(gdi_name, adapter_id, target_id)) {
        LogWarn("[display_controls] HDR path not found for %ls", gdi_name.c_str());
        return false;
    }
    const HdrReadout before = ReadHdrState(adapter_id, target_id);
    if (!before.ok) {
        LogWarn("[display_controls] HDR query failed for %ls", gdi_name.c_str());
        return false;
    }
    LogInfo("[display_controls] HDR request %s on %ls target=%u supported=%d user_enabled=%d mode=%u v2=%d",
            enable ? "on" : "off", gdi_name.c_str(), target_id, before.supported ? 1 : 0, before.user_enabled ? 1 : 0,
            before.active_color_mode, before.v2 ? 1 : 0);
    if (!before.supported) {
        LogWarn("[display_controls] HDR not supported on %ls target=%u", gdi_name.c_str(), target_id);
        return false;
    }
    if (before.user_enabled == enable) {
        LogInfo("[display_controls] HDR already %s on %ls", enable ? "on" : "off", gdi_name.c_str());
        return true;
    }
    if (!SetAdvancedColor(adapter_id, target_id, enable)) {
        LogWarn("[display_controls] HDR set failed for %ls enable=%d", gdi_name.c_str(), enable ? 1 : 0);
        return false;
    }
    const HdrReadout after = ReadHdrState(adapter_id, target_id);
    if (!after.ok || after.user_enabled != enable) {
        LogWarn("[display_controls] SET_HDR_STATE did not change the Settings switch on %ls target=%u user_enabled=%d",
                gdi_name.c_str(), target_id, after.user_enabled ? 1 : 0);
        return false;
    }
    LogInfo("[display_controls] HDR %s on %ls", enable ? "on" : "off", gdi_name.c_str());
    ReapplyOwnedModeIfLost(gdi_name, enable ? "after HDR on" : "after HDR off");
    return true;
}

}  // namespace modules::display_controls
