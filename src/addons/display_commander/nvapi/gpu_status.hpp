#pragma once

namespace nvapi {

/** Temperature (°C), core clock (MHz) and usage (%) of the NVIDIA graphics card. -1 = unknown. */
struct GpuStatus {
    int temperature = -1;
    int clock = -1;
    int usage = -1;
};

/** Asks the driver. Once a second on the monitoring thread, only while the OSD shows it. */
void UpdateGpuStatus();
GpuStatus GetGpuStatus();

}  // namespace nvapi
