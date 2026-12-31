#include "display_cache.hpp"
#include "display_mode/display_controls_display_mode.hpp"
#include "query_display.hpp"
#include "../globals.hpp"
#include "../hooks/windows_hooks/api_hooks.hpp"
#include "../settings/main_tab_settings.hpp"
#include "../utils.hpp"
#include "../utils/logging.hpp"

#include <windows.h>
#include <wingdi.h>

#include <dxgi1_6.h>
#include <immintrin.h>
#include <wrl/client.h>

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>

using Microsoft::WRL::ComPtr;

namespace display_cache {

// Global instance
DisplayCache g_displayCache;

// Helper function to get monitor friendly name using multiple methods
std::wstring GetMonitorFriendlyName(MONITORINFOEXW& mi) {
    // Method 1: Try to get the monitor name using QueryDisplayConfig (most reliable)
    // This should give us the actual monitor model name like "PG32UQX"
    auto timing_info_list = QueryDisplayTimingInfo();
    for (const auto& timing_info : timing_info_list) {
        // Match by GDI device name (this should match mi.szDevice)
        if (timing_info.gdi_device_name == mi.szDevice) {
            if (!timing_info.display_name.empty() && timing_info.display_name != L"UNKNOWN") {
                return timing_info.display_name;
            }
        }
    }

    // Method 2: Try to get the monitor name from registry using EnumDisplayDevices
    DISPLAY_DEVICEW dd;
    dd.cb = sizeof(dd);
    if (EnumDisplayDevicesW(mi.szDevice, 0, &dd, 0)) {
        if (dd.DeviceString[0] != '\0') {
            return std::wstring(dd.DeviceString);
        }
    }

    // Method 3: Fallback to device name
    return std::wstring(mi.szDevice);
}

// Helper function to enumerate resolutions and refresh rates using DXGI
void EnumerateDisplayModes(HMONITOR monitor, std::vector<Resolution>& resolutions) {
    LogInfo("[EnumerateDisplayModes] entry monitor=%p", static_cast<void*>(monitor));
    ComPtr<IDXGIFactory1> factory = GetSharedDXGIFactory();
    LogInfo("[EnumerateDisplayModes] after GetSharedDXGIFactory factory=%p", static_cast<void*>(factory.Get()));
    if (!factory) {
        return;
    }

    // Use a set to avoid duplicate resolutions
    std::set<std::pair<int, int>> resolution_set;

    for (UINT a = 0;; ++a) {
        ComPtr<IDXGIAdapter1> adapter;
        if (factory->EnumAdapters1(a, &adapter) == DXGI_ERROR_NOT_FOUND) break;

        for (UINT o = 0;; ++o) {
            ComPtr<IDXGIOutput> output;
            if (adapter->EnumOutputs(o, &output) == DXGI_ERROR_NOT_FOUND) break;

            DXGI_OUTPUT_DESC desc{};
            if (FAILED(output->GetDesc(&desc))) continue;
            if (desc.Monitor != monitor) continue;

            ComPtr<IDXGIOutput1> output1;
            if (FAILED(output.As(&output1)) || !output1) continue;

            UINT num_modes = 0;
            if (FAILED(output1->GetDisplayModeList1(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &num_modes, nullptr))) {
                continue;
            }

            std::vector<DXGI_MODE_DESC1> modes(num_modes);
            if (FAILED(output1->GetDisplayModeList1(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &num_modes, modes.data()))) {
                continue;
            }

            // Group modes by resolution
            std::map<std::pair<int, int>, std::vector<DXGI_RATIONAL>> resolution_modes;

            for (const auto& mode : modes) {
                if (mode.Width > 0 && mode.Height > 0 && mode.RefreshRate.Denominator > 0) {
                    auto key = std::make_pair(static_cast<int>(mode.Width), static_cast<int>(mode.Height));
                    resolution_modes[key].push_back(mode.RefreshRate);
                }
            }

            // Convert to our Resolution structures
            for (const auto& [res_pair, refresh_rates] : resolution_modes) {
                if (resolution_set.insert(res_pair).second) {  // Only add if new
                    Resolution res(res_pair.first, res_pair.second);

                    // Convert refresh rates and deduplicate
                    std::set<RationalRefreshRate> unique_rates;
                    for (const auto& rate : refresh_rates) {
                        RationalRefreshRate rational_rate(rate.Numerator, rate.Denominator);
                        unique_rates.insert(rational_rate);
                    }

                    // Sort refresh rates
                    res.refresh_rates.assign(unique_rates.begin(), unique_rates.end());
                    std::sort(res.refresh_rates.begin(), res.refresh_rates.end());

                    resolutions.push_back(std::move(res));
                }
            }

            break;  // Found our monitor
        }
        break;  // Found our adapter
    }
}

bool DisplayCache::Initialize() { return Refresh(); }

bool DisplayCache::Refresh() {
    // Build a fresh cache snapshot locally (no locking, allows system calls)
    std::vector<std::unique_ptr<DisplayInfo>> new_displays;

    // Query display configuration once for all monitors to avoid duplication
    UINT32 path_count = 0, mode_count = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &path_count, &mode_count) != ERROR_SUCCESS) {
        LogError("DisplayCache: Failed to get display config buffer sizes");
        return false;
    }

    if (path_count == 0 || mode_count == 0) {
        LogError("DisplayCache: No active display paths or modes found");
        return false;
    }

    std::vector<DISPLAYCONFIG_PATH_INFO> paths(path_count);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(mode_count);

    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &path_count, paths.data(), &mode_count, modes.data(), nullptr)
        != ERROR_SUCCESS) {
        LogError("DisplayCache: Failed to query display configuration");
        return false;
    }

    // Enumerate all monitors
    std::vector<HMONITOR> monitors;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hmon, HDC, LPRECT, LPARAM lparam) -> BOOL {
            auto* monitors_ptr = reinterpret_cast<std::vector<HMONITOR>*>(lparam);
            monitors_ptr->push_back(hmon);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&monitors));
    if (monitors.empty()) {
        LogError("DisplayCache: No monitors found");
        return false;
    }

    static bool first_time_log = true;

    auto old_displays = displays.load(std::memory_order_acquire);

    // Process each monitor
    for (HMONITOR monitor : monitors) {
        auto display_info = std::make_unique<DisplayInfo>();
        display_info->monitor_handle = monitor;

        // Get monitor information
        MONITORINFOEXW mi;
        mi.cbSize = sizeof(mi);
        if (!GetMonitorInfoW(monitor, &mi)) {
            continue;
        }

        display_info->simple_device_id = mi.szDevice;
        display_info->extended_device_id = GetExtendedDeviceIdFromMonitor(monitor);
        display_info->friendly_name = GetMonitorFriendlyName(mi);

        // Store monitor properties from MONITORINFOEXW
        display_info->is_primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;

        // Get current settings
        if (!GetCurrentDisplaySettingsQueryConfig(monitor, display_info->width, display_info->height,
                                                  display_info->current_refresh_rate.numerator,
                                                  display_info->current_refresh_rate.denominator, display_info->x,
                                                  display_info->y, first_time_log, paths, modes)) {
            continue;
        }

        for (const auto& old_display_info : *old_displays) {
            if (old_display_info->simple_device_id == display_info->simple_device_id) {
                display_info->resolutions = old_display_info->resolutions;
            }
        }

        if (display_info->resolutions.empty()) {  // only update resolutions if they are not already set
            // Enumerate resolutions and refresh rates (uses DXGI - may block on D3D9 process)
            EnumerateDisplayModes(monitor, display_info->resolutions);

            // Sort resolutions
            std::sort(display_info->resolutions.begin(), display_info->resolutions.end());
        }

        // Add to snapshot
        new_displays.push_back(std::move(display_info));
    }
    first_time_log = false;

    // Atomically swap the new displays data
    displays.store(std::make_shared<std::vector<std::unique_ptr<DisplayInfo>>>(std::move(new_displays)),
                   std::memory_order_release);
    is_initialized.store(true, std::memory_order_release);

    auto displays_ptr = displays.load(std::memory_order_acquire);
    // Nothing chosen yet: the display the game's window is on, once there is one. A chosen display stays, also while it is
    // switched off. Up to version 1.25 texts like "No Window" were saved too.
    auto& selected = settings::g_mainTabSettings.selected_extended_display_device_id;
    auto& target = settings::g_mainTabSettings.target_extended_display_device_id;
    if (!selected.GetValue().starts_with(R"(\\)")) {
        std::string id = target.GetValue();
        if (!id.starts_with(R"(\\)")) {
            id = settings::GetExtendedDisplayDeviceIdFromWindow(display_commanderhooks::GetGameWindow());
        }
        if (!id.empty()) {
            selected.SetValue(id);
            target.SetValue(id);
            LogInfo("Target display of the game: \"%s\"", id.c_str());
        }
    }

    // Update FPS limit maximums based on monitor refresh rates
    settings::UpdateFpsLimitMaximums();

    return displays_ptr && !displays_ptr->empty();
}

std::vector<DisplayInfoForUI> DisplayCache::GetDisplayInfoForUI() const {
    std::vector<DisplayInfoForUI> ui_info;
    const auto displays_ptr = displays.load(std::memory_order_acquire);
    for (const auto& display : *displays_ptr) {
        DisplayInfoForUI info;
        info.extended_device_id = display->extended_device_id;
        info.is_primary = display->is_primary;
        info.monitor_handle = display->monitor_handle;
        info.refresh_rate = modules::display_controls::FormatHz(display->current_refresh_rate.ToHz());
        info.display_label = WideCharToUTF8(display->friendly_name);
        const auto same_model = [&](const auto& other) { return other->friendly_name == display->friendly_name; };
        if (std::ranges::count_if(*displays_ptr, same_model) > 1) {
            const size_t name = display->simple_device_id.find(L"DISPLAY");  // "\\\\.\\DISPLAY2"
            if (name != std::wstring::npos) {
                info.display_label += " (" + WideCharToUTF8(display->simple_device_id.substr(name)) + ")";
            }
        }
        info.display_label += " - " + std::to_string(display->width) + "x" + std::to_string(display->height) + " @ "
                              + info.refresh_rate;
        ui_info.push_back(std::move(info));
    }
    return ui_info;
}

std::shared_ptr<std::vector<std::unique_ptr<DisplayInfo>>> DisplayCache::GetDisplays() const {
    return displays.load(std::memory_order_acquire);
}

double DisplayCache::GetMaxRefreshRateAcrossAllMonitors() const {
    auto displays_ptr = displays.load(std::memory_order_acquire);
    if (!displays_ptr || displays_ptr->empty()) {
        return 60.0;  // Default fallback
    }

    // Ensure we have a reasonable minimum
    double max_refresh_rate = 60.0;

    for (const auto& display : *displays_ptr) {
        if (!display) continue;

        // Check current refresh rate
        double current_rate = display->current_refresh_rate.ToHz();
        if (current_rate > max_refresh_rate) {
            max_refresh_rate = current_rate;
        }

        // Check all supported refresh rates for all resolutions
        for (const auto& resolution : display->resolutions) {
            for (const auto& refresh_rate : resolution.refresh_rates) {
                double rate_hz = refresh_rate.ToHz();
                if (rate_hz > max_refresh_rate) {
                    max_refresh_rate = rate_hz;
                }
            }
        }
    }

    return max_refresh_rate;
}

std::string DisplayCache::GetExtendedDeviceIdFromMonitor(HMONITOR monitor) const {
    // Get monitor information
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(monitor, &mi)) {
        return {};
    }

    // Get the full device ID using EnumDisplayDevices with EDD_GET_DEVICE_INTERFACE_NAME
    DISPLAY_DEVICEW displayDevice;
    ZeroMemory(&displayDevice, sizeof(displayDevice));
    displayDevice.cb = sizeof(displayDevice);

    DWORD deviceIndex = 0;
    while (EnumDisplayDevicesW(NULL, deviceIndex, &displayDevice, 0)) {
        // Check if this is the device we're looking for
        if (wcscmp(displayDevice.DeviceName, mi.szDevice) == 0) {
            // Found the matching device, now get the full device ID
            DISPLAY_DEVICEW monitorDevice;
            ZeroMemory(&monitorDevice, sizeof(monitorDevice));
            monitorDevice.cb = sizeof(monitorDevice);

            DWORD monitorIndex = 0;
            while (EnumDisplayDevicesW(displayDevice.DeviceName, monitorIndex, &monitorDevice,
                                       EDD_GET_DEVICE_INTERFACE_NAME)) {
                // Return the full device ID (DeviceID contains the full path like DISPLAY\AUS32B4\5&24D3239D&1&UID4353)
                if (wcslen(monitorDevice.DeviceID) > 0) {
                    // Convert wide string to UTF-8 string
                    int size =
                        WideCharToMultiByte(CP_UTF8, 0, monitorDevice.DeviceID, -1, nullptr, 0, nullptr, nullptr);
                    if (size > 0) {
                        std::string result(size - 1, '\0');
                        WideCharToMultiByte(CP_UTF8, 0, monitorDevice.DeviceID, -1, &result[0], size, nullptr, nullptr);
                        return result;
                    }
                }
                monitorIndex++;
            }
            break;
        }
        deviceIndex++;
    }

    // Fallback: use simple device name (e.g. \\.\DISPLAY3) when device interface is not available.
    // Ensures every monitor gets an entry in GetAdjacentDisplayDeviceId so Win+Left/Right can match.
    return WideCharToUTF8(mi.szDevice);
}

// Parse display number from device name (e.g. \\.\DISPLAY1 -> 1, \\.\DISPLAY4 -> 4).
// Used to order displays by Windows display number (DISPLAY1, DISPLAY2, DISPLAY4) for Win+Left/Right.
static int ParseDisplayNumberFromDeviceName(const std::wstring& device_name) {
    const std::wstring prefix = L"DISPLAY";
    size_t pos = device_name.find(prefix);
    if (pos == std::wstring::npos) {
        return 9999;
    }
    pos += prefix.size();
    if (pos >= device_name.size()) {
        return 9999;
    }
    int num = 0;
    while (pos < device_name.size() && device_name[pos] >= L'0' && device_name[pos] <= L'9') {
        num = num * 10 + static_cast<int>(device_name[pos] - L'0');
        ++pos;
    }
    return num > 0 ? num : 9999;
}

std::string DisplayCache::GetAdjacentDisplayDeviceId(const std::string& current_device_id, bool to_the_left) const {
    auto displays_ptr = displays.load(std::memory_order_acquire);
    if (!displays_ptr || displays_ptr->empty()) {
        return {};
    }

    struct DisplayEntry {
        std::string extended_id;
        std::string simple_id_utf8;
        int display_number = 0;
    };
    std::vector<DisplayEntry> entries;
    entries.reserve(displays_ptr->size());
    for (const auto& uptr : *displays_ptr) {
        const DisplayInfo* d = uptr.get();
        if (!d) {
            continue;
        }
        std::string eid = GetExtendedDeviceIdFromMonitor(d->monitor_handle);
        // Use simple device name as fallback so every monitor gets an entry (Win+Left/Right can then match).
        if (eid.empty() || eid == "No Monitor" || eid == "Monitor Info Failed" || eid == "Conversion Failed") {
            eid = WideCharToUTF8(d->simple_device_id);
        }
        std::string simple_utf8 = WideCharToUTF8(d->simple_device_id);
        int display_num = ParseDisplayNumberFromDeviceName(d->simple_device_id);
        entries.push_back({eid, simple_utf8, display_num});
    }
    if (entries.size() < 2) {
        LogError("GetAdjacentDisplayDeviceId: Not enough displays to get adjacent display");
        return {};
    }

    // Order by Windows display number (DISPLAY1 -> DISPLAY2 -> DISPLAY4) so Win+Right = next display, Win+Left =
    // previous.
    std::sort(entries.begin(), entries.end(),
              [](const DisplayEntry& a, const DisplayEntry& b) { return a.display_number < b.display_number; });

    size_t idx = 0;
    for (; idx < entries.size(); ++idx) {
        if (entries[idx].extended_id == current_device_id || entries[idx].simple_id_utf8 == current_device_id) {
            break;
            LogError("GetAdjacentDisplayDeviceId: Failed to match current_device_id: %s", current_device_id.c_str());
            for (size_t i = 0; i < entries.size(); ++i) {
                LogInfo("GetAdjacentDisplayDeviceId: entry[%zu]: %s", i, entries[i].extended_id.c_str());
            }
        }
    }
    if (idx >= entries.size()) {
        // in case current_device_id is not found, return first entry
        // Workaround when config data is invalid
        LogError("GetAdjacentDisplayDeviceId: Failed to match current_device_id: %s", current_device_id.c_str());
        for (size_t i = 0; i < entries.size(); ++i) {
            LogInfo("GetAdjacentDisplayDeviceId: entry[%zu]: %s", i, entries[i].extended_id.c_str());
        }
        // fallback to first entry
        return entries[0].extended_id;
    }
    if (to_the_left) {
        if (idx == 0) {
            return {};
        }
        return entries[idx - 1].extended_id;
    }
    if (idx + 1 >= entries.size()) {
        return {};
    }
    return entries[idx + 1].extended_id;
}

}  // namespace display_cache
