// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

namespace display_commanderhooks {

// Hides Windows.Gaming.Input from the game ("Suppress Windows Gaming Input").
bool InstallWindowsGamingInputHooks();
void UninstallWindowsGamingInputHooks();

}  // namespace display_commanderhooks
