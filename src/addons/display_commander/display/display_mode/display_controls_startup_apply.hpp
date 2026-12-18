// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Display Controls saved startup apply (spec: When each selector applies). The query worker retries both every 250 ms
// until they run once. No 30-second dialog.

namespace modules::display_controls {

// Applies the stored resolution and refresh when the user has changed display, resolution, or refresh at least once.
// Retries until a display mode can be read.
void TryApplySavedModeOnStartup();
// Applies a saved Force On / Force Off when the active display's start state is the other way, and marks the display
// applied so exit restores it. Retries until HDR can be read.
void TryApplySavedHdrOnStartup();
void ResetSavedModeStartupApply();
// True while the saved mode or saved HDR startup apply has not run yet.
bool IsSavedStartupApplyPending();

}  // namespace modules::display_controls
