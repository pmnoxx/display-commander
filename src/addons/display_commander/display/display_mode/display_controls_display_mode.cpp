// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_display_mode.hpp"
#include "display_controls_settings.hpp"
#include "globals.hpp"
#include "display_controls_restore.hpp"
#include "settings/main_tab_settings.hpp"
#include "dm_host.hpp"
#include "utils/logging.hpp"
#include "utils/srwlock_wrapper.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <DirectX>
#include <dxgi.h>
#include <wrl/client.h>

namespace modules::display_controls {
namespace {

// Spec: Game mode changes. Read from the game's threads (ChangeDisplaySettings* hooks), written from the query worker.
SRWLOCK g_owned_lock = SRWLOCK_INIT;
bool g_owned_valid = false;
OwnedMode g_owned{};
bool g_overridden_outside = false;  // guarded by g_owned_lock

bool QueryActivePaths(UINT32 flags, std::vector<DISPLAYCONFIG_PATH_INFO>& paths,
                      std::vector<DISPLAYCONFIG_MODE_INFO>& modes) {
    UINT32 path_count = 0;
    UINT32 mode_count = 0;
    if (GetDisplayConfigBufferSizes(flags, &path_count, &mode_count) != ERROR_SUCCESS || path_count == 0
        || mode_count == 0) {
        return false;
    }
    paths.assign(path_count, DISPLAYCONFIG_PATH_INFO{});
    modes.assign(mode_count, DISPLAYCONFIG_MODE_INFO{});
    if (QueryDisplayConfig(flags, &path_count, paths.data(), &mode_count, modes.data(), nullptr) != ERROR_SUCCESS) {
        return false;
    }
    paths.resize(path_count);
    modes.resize(mode_count);
    return !paths.empty() && !modes.empty();
}

bool LoadActivePaths(std::vector<DISPLAYCONFIG_PATH_INFO>& paths, std::vector<DISPLAYCONFIG_MODE_INFO>& modes) {
    const UINT32 virtual_flags = QDC_ONLY_ACTIVE_PATHS | QDC_VIRTUAL_MODE_AWARE;
    if (QueryActivePaths(virtual_flags, paths, modes)) {
        return true;
    }
    return QueryActivePaths(QDC_ONLY_ACTIVE_PATHS, paths, modes);
}

void TargetFromPath(const DISPLAYCONFIG_PATH_INFO& path, const std::vector<DISPLAYCONFIG_MODE_INFO>& modes,
                    LUID& adapter_id, UINT32& target_id) {
    adapter_id = path.targetInfo.adapterId;
    target_id = path.targetInfo.id;
    UINT32 mode_idx = path.targetInfo.modeInfoIdx;
    if ((path.flags & DISPLAYCONFIG_PATH_SUPPORT_VIRTUAL_MODE) != 0) {
        mode_idx = path.targetInfo.targetModeInfoIdx;
    }
    if (mode_idx == DISPLAYCONFIG_PATH_MODE_IDX_INVALID || mode_idx == DISPLAYCONFIG_PATH_TARGET_MODE_IDX_INVALID
        || mode_idx >= modes.size()) {
        return;
    }
    const DISPLAYCONFIG_MODE_INFO& mode = modes[mode_idx];
    if (mode.infoType == DISPLAYCONFIG_MODE_INFO_TYPE_TARGET) {
        adapter_id = mode.adapterId;
        target_id = mode.id;
    }
}

bool GetPreferredMode(const std::wstring& gdi_name, UINT32& out_w, UINT32& out_h) {
    LUID adapter_id{};
    UINT32 target_id = 0;
    if (!FindPathForGdiName(gdi_name, adapter_id, target_id)) {
        return false;
    }
    DISPLAYCONFIG_TARGET_PREFERRED_MODE preferred{};
    preferred.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_PREFERRED_MODE;
    preferred.header.size = sizeof(preferred);
    preferred.header.adapterId = adapter_id;
    preferred.header.id = target_id;
    if (DisplayConfigGetDeviceInfo(&preferred.header) != ERROR_SUCCESS) {
        return false;
    }
    out_w = preferred.width;
    out_h = preferred.height;
    return true;
}

// Switches this thread to per-monitor-v2 DPI awareness for its lifetime so display mode queries report physical
// pixels. No-op before Windows 10 1607 (no SetThreadDpiAwarenessContext).
class ScopedPhysicalDpi {
   public:
    ScopedPhysicalDpi() {
        const SetThreadDpiAwarenessContextFn set_fn = GetSetFn();
        if (set_fn != nullptr) {
            previous_ = set_fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        }
    }
    ~ScopedPhysicalDpi() {
        const SetThreadDpiAwarenessContextFn set_fn = GetSetFn();
        if (set_fn != nullptr && previous_ != nullptr) {
            set_fn(previous_);
        }
    }
    ScopedPhysicalDpi(const ScopedPhysicalDpi&) = delete;
    ScopedPhysicalDpi& operator=(const ScopedPhysicalDpi&) = delete;

   private:
    using SetThreadDpiAwarenessContextFn = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    static SetThreadDpiAwarenessContextFn GetSetFn() {
        static const SetThreadDpiAwarenessContextFn fn = [] {
            HMODULE user32 = GetModuleHandleW(L"user32.dll");
            return user32 == nullptr ? nullptr
                                     : reinterpret_cast<SetThreadDpiAwarenessContextFn>(
                                           GetProcAddress(user32, "SetThreadDpiAwarenessContext"));
        }();
        return fn;
    }
    DPI_AWARENESS_CONTEXT previous_ = nullptr;
};

struct DxgiRate {
    UINT width = 0;
    UINT height = 0;
    double hz = 0.0;
};

// Rational refresh rates of every mode DXGI lists for the output on gdi_name. Empty when DXGI is not ready or the
// output is not found; the labels then fall back to whole Hz.
std::vector<DxgiRate> ReadDxgiRates(const std::wstring& gdi_name) {
    std::vector<DxgiRate> rates;
    Microsoft::WRL::ComPtr<IDXGIFactory1> factory = GetSharedDXGIFactory();
    if (factory == nullptr) {
        return rates;
    }
    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;
    for (UINT a = 0; factory->EnumAdapters1(a, adapter.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; ++a) {
        Microsoft::WRL::ComPtr<IDXGIOutput> output;
        for (UINT o = 0; adapter->EnumOutputs(o, output.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; ++o) {
            DXGI_OUTPUT_DESC desc{};
            if (FAILED(output->GetDesc(&desc)) || _wcsicmp(desc.DeviceName, gdi_name.c_str()) != 0) {
                continue;
            }
            UINT count = 0;
            if (FAILED(output->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &count, nullptr)) || count == 0) {
                return rates;
            }
            std::vector<DXGI_MODE_DESC> modes(count);
            if (FAILED(output->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, 0, &count, modes.data()))) {
                return rates;
            }
            modes.resize(count);
            rates.reserve(modes.size());
            for (const DXGI_MODE_DESC& m : modes) {
                if (m.RefreshRate.Denominator == 0 || m.RefreshRate.Numerator == 0) {
                    continue;
                }
                rates.push_back({m.Width, m.Height,
                                 static_cast<double>(m.RefreshRate.Numerator)
                                     / static_cast<double>(m.RefreshRate.Denominator)});
            }
            return rates;
        }
    }
    return rates;
}

// DXGI rate of the DEVMODE mode w x h @ dm_hz: same size, within 1 Hz (DEVMODE floors 59.94 to 59 and rounds 143.997
// to 144), the closest one. 0 when none.
double ExactHzFor(const std::vector<DxgiRate>& rates, UINT w, UINT h, DWORD dm_hz) {
    double best = 0.0;
    double best_diff = 1.0;
    for (const DxgiRate& r : rates) {
        if (r.width != w || r.height != h) {
            continue;
        }
        const double diff = std::fabs(r.hz - static_cast<double>(dm_hz));
        if (diff < best_diff) {
            best_diff = diff;
            best = r.hz;
        }
    }
    return best;
}

}  // namespace

bool ReadCurrentDevModePhysical(const wchar_t* gdi_name, DEVMODEW& out_mode) {
    ScopedPhysicalDpi physical;
    out_mode = {};
    out_mode.dmSize = sizeof(out_mode);
    return EnumDisplaySettingsExW(gdi_name, ENUM_CURRENT_SETTINGS, &out_mode, 0) != 0;
}

std::string FormatHz(double hz) {
    char buf[32];
    const double rounded = std::round(hz * 100.0) / 100.0;
    if (std::fabs(rounded - std::round(rounded)) < 1e-9) {
        std::snprintf(buf, sizeof(buf), "%.0f Hz", rounded);
        return buf;
    }
    std::snprintf(buf, sizeof(buf), "%.2f", rounded);
    std::string text = buf;
    if (text.back() == '0') {
        text.pop_back();  // 59.90 -> 59.9
    }
    return text + " Hz";
}

bool FindPathForGdiName(const std::wstring& gdi_name, LUID& adapter_id, UINT32& target_id) {
    std::vector<DISPLAYCONFIG_PATH_INFO> paths;
    std::vector<DISPLAYCONFIG_MODE_INFO> modes;
    if (!LoadActivePaths(paths, modes)) {
        return false;
    }
    for (const DISPLAYCONFIG_PATH_INFO& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source_name{};
        source_name.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source_name.header.size = sizeof(source_name);
        source_name.header.adapterId = path.sourceInfo.adapterId;
        source_name.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source_name.header) != ERROR_SUCCESS) {
            continue;
        }
        if (_wcsicmp(source_name.viewGdiDeviceName, gdi_name.c_str()) != 0) {
            continue;
        }
        TargetFromPath(path, modes, adapter_id, target_id);
        return true;
    }
    return false;
}

const displays::Display* ResolveActiveDisplay(const displays::Snapshot& snapshot) {
    // The Target Display (Main tab) while it is connected, else the game window's monitor.
    const std::string target = settings::g_mainTabSettings.target_extended_display_device_id.GetValue();
    if (const displays::Display* by_id = displays::FindById(snapshot, target)) {
        return by_id;
    }
    return ResolveWindowDisplay(snapshot);
}

const displays::Display* ResolveWindowDisplay(const displays::Snapshot& snapshot) {
    HWND hwnd = game_window::GetSwapchainWindow();
    if (hwnd == nullptr) {
        hwnd = game_window::GetGameWindow();
    }
    if (hwnd == nullptr) {
        return snapshot.displays.empty() ? nullptr : &snapshot.displays.front();
    }
    const HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (const displays::Display* by_mon = displays::FindByMonitor(snapshot, monitor)) {
        return by_mon;
    }
    return snapshot.displays.empty() ? nullptr : &snapshot.displays.front();
}

// One EnumDisplaySettingsExW pass builds every resolution and its refresh rates (spec: Resolution and refresh list,
// UI draw cost). Runs on the query worker only: hundreds of driver calls, far too slow for the render thread.
std::vector<ModeEntry> BuildModeList(const displays::Display& display) {
    std::vector<ModeEntry> entries;

    ScopedPhysicalDpi physical;
    DEVMODEW current{};
    const bool have_current = ReadCurrentDevModePhysical(display.gdi_name.c_str(), current);

    UINT32 preferred_w = 0;
    UINT32 preferred_h = 0;
    const bool have_preferred = GetPreferredMode(display.gdi_name, preferred_w, preferred_h);
    const std::vector<DxgiRate> dxgi_rates = ReadDxgiRates(display.gdi_name);

    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    for (DWORD i = 0; EnumDisplaySettingsExW(display.gdi_name.c_str(), i, &mode, 0); ++i) {
        if (mode.dmPelsWidth == 0 || mode.dmPelsHeight == 0) {
            continue;
        }
        const int w = static_cast<int>(mode.dmPelsWidth);
        const int h = static_cast<int>(mode.dmPelsHeight);
        auto it = std::find_if(entries.begin(), entries.end(),
                               [w, h](const ModeEntry& e) { return e.res.width == w && e.res.height == h; });
        if (it == entries.end()) {
            ModeEntry entry;
            entry.res.width = w;
            entry.res.height = h;
            entry.res.is_current = have_current && current.dmPelsWidth == mode.dmPelsWidth
                                   && current.dmPelsHeight == mode.dmPelsHeight;
            entry.res.is_preferred =
                have_preferred && preferred_w == mode.dmPelsWidth && preferred_h == mode.dmPelsHeight;
            char buf[64];
            std::snprintf(buf, sizeof(buf), "%s%dx%d", entry.res.is_preferred ? "* " : "", w, h);
            entry.res.label = buf;
            entries.push_back(std::move(entry));
            it = entries.end() - 1;
        }
        if (mode.dmDisplayFrequency == 0) {
            continue;
        }
        const uint32_t num = mode.dmDisplayFrequency;
        const uint32_t den = 1;
        std::vector<RefreshEntry>& refreshes = it->refreshes;
        const bool seen = std::any_of(refreshes.begin(), refreshes.end(), [num, den](const RefreshEntry& e) {
            return e.numerator == num && e.denominator == den;
        });
        if (seen) {
            continue;
        }
        RefreshEntry refresh;
        refresh.numerator = num;
        refresh.denominator = den;
        refresh.is_current = have_current && current.dmDisplayFrequency == mode.dmDisplayFrequency
                             && current.dmPelsWidth == mode.dmPelsWidth && current.dmPelsHeight == mode.dmPelsHeight;
        refresh.exact_hz = ExactHzFor(dxgi_rates, mode.dmPelsWidth, mode.dmPelsHeight, mode.dmDisplayFrequency);
        refresh.label = FormatHz(refresh.exact_hz > 0.0 ? refresh.exact_hz
                                                        : static_cast<double>(num) / static_cast<double>(den));
        refreshes.push_back(std::move(refresh));
    }
    // Highest → lowest (width, then height); refresh rates highest → lowest Hz.
    std::sort(entries.begin(), entries.end(), [](const ModeEntry& a, const ModeEntry& b) {
        if (a.res.width != b.res.width) {
            return a.res.width > b.res.width;
        }
        return a.res.height > b.res.height;
    });
    for (ModeEntry& entry : entries) {
        std::sort(entry.refreshes.begin(), entry.refreshes.end(), [](const RefreshEntry& a, const RefreshEntry& b) {
            const double a_hz = a.exact_hz > 0.0 ? a.exact_hz
                                : a.denominator == 0 ? 0.0
                                                     : static_cast<double>(a.numerator) / static_cast<double>(a.denominator);
            const double b_hz = b.exact_hz > 0.0 ? b.exact_hz
                                : b.denominator == 0 ? 0.0
                                                     : static_cast<double>(b.numerator) / static_cast<double>(b.denominator);
            return a_hz > b_hz;
        });
    }
    return entries;
}

bool ReadCurrentDevMode(const displays::Display& display, DEVMODEW& out_mode) {
    return ReadCurrentDevModePhysical(display.gdi_name.c_str(), out_mode);
}

void SetOwnedMode(const std::wstring& device, DWORD width, DWORD height, DWORD hz) {
    utils::SRWLockExclusive lock(g_owned_lock);
    g_owned_valid = !device.empty() && width > 0 && height > 0;
    g_overridden_outside = false;
    g_owned.device = device;
    g_owned.width = width;
    g_owned.height = height;
    g_owned.hz = hz;
}

void ClearOwnedMode() {
    utils::SRWLockExclusive lock(g_owned_lock);
    g_owned_valid = false;
    g_overridden_outside = false;
    g_owned.device.clear();
}

void DetectOutsideModeChange() {
    OwnedMode owned;
    if (!GetOwnedMode(owned)) {
        return;
    }
    DEVMODEW current{};
    if (!ReadCurrentDevModePhysical(owned.device.c_str(), current)) {
        return;
    }
    if (current.dmPelsWidth == owned.width && current.dmPelsHeight == owned.height
        && (owned.hz == 0 || current.dmDisplayFrequency == owned.hz)) {
        return;
    }
    {
        utils::SRWLockExclusive lock(g_owned_lock);
        // Owned mode changed meanwhile (new combo pick): that one is not overridden.
        if (!g_owned_valid || g_owned.device != owned.device || g_owned.width != owned.width
            || g_owned.height != owned.height || g_owned.hz != owned.hz) {
            return;
        }
        g_owned_valid = false;
        g_owned.device.clear();
        g_overridden_outside = true;
    }
    LogInfo("[display_controls] outside mode change on %ls: now %lux%lu @ %lu Hz, owned %lux%lu @ %lu Hz; no longer "
            "owning the mode this session",
            owned.device.c_str(), current.dmPelsWidth, current.dmPelsHeight, current.dmDisplayFrequency, owned.width,
            owned.height, owned.hz);
}

bool IsModeOverriddenOutside() {
    utils::SRWLockShared lock(g_owned_lock);
    return g_overridden_outside;
}

bool GetOwnedMode(OwnedMode& out_mode) {
    utils::SRWLockShared lock(g_owned_lock);
    if (!g_owned_valid) {
        return false;
    }
    out_mode = g_owned;
    return true;
}

bool ReapplyOwnedModeIfLost(const std::wstring& gdi_name, const char* reason) {
    OwnedMode owned;
    // Closing: the exit restore puts the baseline back; re-applying here only adds a mode flash.
    if (IsGameClosing() || !GetOwnedMode(owned) || _wcsicmp(owned.device.c_str(), gdi_name.c_str()) != 0) {
        return false;
    }
    DEVMODEW current{};
    if (!ReadCurrentDevModePhysical(gdi_name.c_str(), current)) {
        return false;
    }
    const bool same = current.dmPelsWidth == owned.width && current.dmPelsHeight == owned.height
                      && (owned.hz == 0 || current.dmDisplayFrequency == owned.hz);
    if (same) {
        return false;
    }
    LogInfo("[display_controls] %s: display now %lux%lu @ %lu Hz, owned %lux%lu @ %lu Hz; re-applying", reason,
            current.dmPelsWidth, current.dmPelsHeight, current.dmDisplayFrequency, owned.width, owned.height, owned.hz);
    DEVMODEW mode = current;
    mode.dmSize = sizeof(mode);
    mode.dmPelsWidth = owned.width;
    mode.dmPelsHeight = owned.height;
    mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    if (owned.hz > 0) {
        mode.dmDisplayFrequency = owned.hz;
        mode.dmFields |= DM_DISPLAYFREQUENCY;
    }
    const LONG rc = win32_direct::ChangeDisplaySettingsExW(gdi_name.c_str(), &mode, nullptr, 0, nullptr);
    displays::RequestRefresh();
    if (rc != DISP_CHANGE_SUCCESSFUL) {
        LogWarn("[display_controls] %s: owned mode re-apply failed rc=%ld", reason, static_cast<long>(rc));
        return false;
    }
    return true;
}

bool ApplyDisplayMode(const displays::Display& display, int width, int height, uint32_t refresh_num,
                      uint32_t refresh_den) {
    if (width <= 0 || height <= 0) {
        return false;
    }
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (!ReadCurrentDevMode(display, mode)) {
        LogWarn("[display_controls] EnumDisplaySettingsExW current failed for %ls", display.gdi_name.c_str());
        return false;
    }
    mode.dmPelsWidth = static_cast<DWORD>(width);
    mode.dmPelsHeight = static_cast<DWORD>(height);
    mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    if (refresh_num > 0 && refresh_den > 0) {
        const double hz = static_cast<double>(refresh_num) / static_cast<double>(refresh_den);
        mode.dmDisplayFrequency = static_cast<DWORD>(std::lround(hz));
        mode.dmFields |= DM_DISPLAYFREQUENCY;
    }
    // Temporary session change only (daemon / in-process restore undo it). Do not write the registry.
    const LONG rc = win32_direct::ChangeDisplaySettingsExW(display.gdi_name.c_str(), &mode, nullptr, 0, nullptr);
    if (rc != DISP_CHANGE_SUCCESSFUL) {
        LogWarn("[display_controls] ChangeDisplaySettingsExW failed rc=%ld for %dx%d", static_cast<long>(rc), width,
                height);
        return false;
    }
    SetOwnedMode(display.gdi_name, mode.dmPelsWidth, mode.dmPelsHeight,
                 (mode.dmFields & DM_DISPLAYFREQUENCY) != 0 ? mode.dmDisplayFrequency : 0);
    displays::RequestRefresh();
    DEVMODEW after{};
    const bool have_after = ReadCurrentDevMode(display, after);
    LogInfo("[display_controls] display mode applied %dx%d @ %lu Hz (requested %s) on %ls; now %lux%lu @ %lu Hz", width,
            height, (mode.dmFields & DM_DISPLAYFREQUENCY) != 0 ? mode.dmDisplayFrequency : 0UL,
            (mode.dmFields & DM_DISPLAYFREQUENCY) != 0 ? "hz" : "size only", display.gdi_name.c_str(),
            have_after ? after.dmPelsWidth : 0UL, have_after ? after.dmPelsHeight : 0UL,
            have_after ? after.dmDisplayFrequency : 0UL);
    return true;
}

namespace {

std::wstring PrimaryGdiName() {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    HMONITOR monitor = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    if (monitor == nullptr || GetMonitorInfoW(monitor, &info) == FALSE) {
        return {};
    }
    return info.szDevice;
}

}  // namespace

bool GetGameModeOverride(LPCWSTR device, DEVMODEW& out_mode, bool& out_already_current) {
    out_already_current = false;
    if (IsGameClosing()) {
        return false;
    }
    OwnedMode owned;
    if (!GetOwnedMode(owned)) {
        return false;
    }
    const std::wstring target = (device != nullptr && device[0] != L'\0') ? std::wstring(device) : PrimaryGdiName();
    if (target.empty() || _wcsicmp(target.c_str(), owned.device.c_str()) != 0) {
        return false;
    }
    DEVMODEW current{};
    if (!ReadCurrentDevModePhysical(owned.device.c_str(), current)) {
        return false;
    }
    out_already_current = current.dmPelsWidth == owned.width && current.dmPelsHeight == owned.height
                          && (owned.hz == 0 || current.dmDisplayFrequency == owned.hz);
    out_mode = current;
    out_mode.dmSize = sizeof(out_mode);
    out_mode.dmPelsWidth = owned.width;
    out_mode.dmPelsHeight = owned.height;
    out_mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    if (owned.hz > 0) {
        out_mode.dmDisplayFrequency = owned.hz;
        out_mode.dmFields |= DM_DISPLAYFREQUENCY;
    }
    return true;
}

}  // namespace modules::display_controls
