#pragma once

#include "../nvapi/gpu_status.hpp"

#include <cstdint>

namespace amd {

/** Temperature, clock and usage of the AMD graphics card with this PCI device ID, from AMD's driver library (ADL). */
nvapi::GpuStatus QueryGpuStatus(uint32_t pci_device_id);

}  // namespace amd
