#include "ui_display_tab.hpp"
#include "../display/display_cache.hpp"
#include "../display/query_display.hpp"

namespace ui {

// Function to find monitor index by device ID (either form), -1 = not connected
int FindMonitorIndexByDeviceId(const std::string &device_id) {
    const auto displays = display_cache::g_displayCache.GetDisplays();
    for (size_t i = 0; i < displays->size(); ++i) {
        const auto &display = *(*displays)[i];
        if (device_id == display.extended_device_id || device_id == WideCharToUTF8(display.simple_device_id)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

} // namespace ui
