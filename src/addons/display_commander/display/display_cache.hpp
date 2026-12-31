#pragma once

#include <algorithm> // Added for std::max_element
#include <atomic>
#include <cmath>   // Added for std::round
#include <iomanip> // Added for std::setprecision
#include <memory>
#include <optional> // std::nullopt
#include <sstream>  // Added for std::ostringstream
#include <string>
#include <vector>
#include <windows.h>


// Windows DPI awareness headers
#include <shellscalingapi.h>
#pragma comment(lib, "shcore.lib")

namespace display_cache {

// Rational refresh rate structure
struct RationalRefreshRate {
    UINT32 numerator;
    UINT32 denominator;

    RationalRefreshRate() : numerator(0), denominator(1) {}
    RationalRefreshRate(UINT32 num, UINT32 den) : numerator(num), denominator(den) {}

    // Convert to double for display
    double ToHz() const {
        if (denominator == 0)
            return 0.0;
        return static_cast<double>(numerator) / static_cast<double>(denominator);
    }

    // Comparison operators for sorting
    bool operator<(const RationalRefreshRate &other) const { return ToHz() < other.ToHz(); }

    bool operator==(const RationalRefreshRate &other) const {
        return numerator == other.numerator && denominator == other.denominator;
    }
};

// Resolution structure
struct Resolution {
    int width;
    int height;
    std::vector<RationalRefreshRate> refresh_rates;

    Resolution() : width(0), height(0) {}
    Resolution(int w, int h) : width(w), height(h) {}

    // Convert to string representation
    std::string ToString() const {
        std::ostringstream oss;
        oss << width << " x " << height;

        // Calculate and add aspect ratio
        if (height > 0) {
            double aspect_ratio = static_cast<double>(width) / static_cast<double>(height);
            // Round to 2 decimal places and format as "X : 9" where X is the ratio * 9
            double ratio_numerator = aspect_ratio * 9.0;
            if (std::abs(ratio_numerator - std::round(ratio_numerator)) < 0.005) {
                oss << " (" << static_cast<int>(std::round(ratio_numerator)) << ":9)";
            } else {
                oss << " (" << std::fixed << std::setprecision(2) << ratio_numerator << ":9)";
            }
        }

        return oss.str();
    }

    // Comparison operators for sorting
    bool operator<(const Resolution &other) const {
        if (width != other.width)
            return width < other.width;
        return height < other.height;
    }

    bool operator==(const Resolution &other) const { return width == other.width && height == other.height; }
};

// Display information structure
struct DisplayInfo {
    HMONITOR monitor_handle = nullptr;
    std::wstring simple_device_id;   // e.g. \\.\DISPLAY1
    std::string extended_device_id;  // e.g. \\?\DISPLAY#AUS32B4#5&24d3239d&1&UID4353#{e6f07b5f-ee97-4a90-b076-33f57bf4eaa7}
    std::wstring friendly_name;
    std::vector<Resolution> resolutions;

    // Current settings
    int width = 0;
    int height = 0;
    RationalRefreshRate current_refresh_rate;
    int x = 0;
    int y = 0;

    // Monitor properties from MONITORINFOEXW
    bool is_primary = false;
};

// Display information structure for UI consumption
struct DisplayInfoForUI {
    std::string extended_device_id;     // As in DisplayInfo
    std::string display_label;          // Formatted label for UI display
    std::string refresh_rate;           // "59.94 Hz"
    bool is_primary = false;            // Whether this is the primary display
    HMONITOR monitor_handle = nullptr;  // For matching with current window
};

// Main display cache class
class DisplayCache {
  private:
    std::atomic<std::shared_ptr<std::vector<std::unique_ptr<DisplayInfo>>>> displays;
    std::atomic<bool> is_initialized;

  public:
    DisplayCache() : displays(std::make_shared<std::vector<std::unique_ptr<DisplayInfo>>>()), is_initialized(false) {}

    // Initialize the cache by enumerating all displays
    bool Initialize();

    // Refresh the cache (re-enumerate displays)
    bool Refresh();

    // Get all displays
    std::shared_ptr<std::vector<std::unique_ptr<DisplayInfo>>> GetDisplays() const;

    // Get extended device ID from monitor handle
    std::string GetExtendedDeviceIdFromMonitor(HMONITOR monitor) const;

    // Get extended device ID of the display to the left (to_the_left true) or right (to_the_left false).
    // Order is by Windows display number (DISPLAY1 -> DISPLAY2 -> DISPLAY4). current_device_id can be
    // extended or simple ID; matching falls back to display number. Returns empty if no adjacent display.
    std::string GetAdjacentDisplayDeviceId(const std::string& current_device_id, bool to_the_left) const;

    // Get display information for UI consumption (device ID based)
    std::vector<DisplayInfoForUI> GetDisplayInfoForUI() const;

    // Get maximum refresh rate across all monitors
    double GetMaxRefreshRateAcrossAllMonitors() const;

    // Check if cache is initialized
    bool IsInitialized() const { return is_initialized.load(std::memory_order_acquire); }
};

// Global instance
extern DisplayCache g_displayCache;

} // namespace display_cache
