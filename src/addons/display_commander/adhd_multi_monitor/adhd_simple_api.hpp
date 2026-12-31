#pragma once

// Simple API for black curtain (game display / other displays)
// This replaces the complex integration system with a single class approach

namespace adhd_multi_monitor {

// Simple API functions
namespace api {

// Initialize the black curtain subsystem
bool Initialize();

// Enable/disable black curtain: (game display, other displays)
void SetEnabled(bool enabled_for_game_display, bool enabled_for_other_displays);
bool IsEnabledForGameDisplay();
bool IsEnabledForOtherDisplays();

// Focus disengagement is always enabled (no API needed)

// Check if multiple monitors are available
bool HasMultipleMonitors();

}  // namespace api

}  // namespace adhd_multi_monitor
