#pragma once

#include <cstdint>

// ============================================================================
// PERFORMANCE MONITORING TYPES
// ============================================================================

/** OSD text: no prefixes, short tokens, or full phrases (Main tab > OSD). */
enum class OverlayLabelMode : std::uint8_t {
    kNone = 0,
    kShort = 1,
    kFull = 2,
};
