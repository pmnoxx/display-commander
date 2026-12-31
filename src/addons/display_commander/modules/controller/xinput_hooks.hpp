// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <standard C++>
#include <cstdint>
#include <memory>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows> — XInput API
#include <XInput.h>

namespace display_commander {
namespace widgets {
namespace xinput_widget {
struct XInputSharedState;
}  // namespace xinput_widget
}  // namespace widgets
}  // namespace display_commander

namespace display_commanderhooks {

// Function pointer types
using XInputGetState_pfn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
using XInputGetStateEx_pfn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
using XInputSetState_pfn = DWORD(WINAPI*)(DWORD, XINPUT_VIBRATION*);

// Hooked XInput functions
DWORD WINAPI XInputSetState_Detour(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration);

// Hooks the XInput DLLs that are loaded and not hooked yet; true when there were new ones.
bool InstallXInputHooks();

// The Controller module was switched on or off: off leaves only the blocking on the Main tab.
void SetControllerModuleOn(bool on);

// Once a second: the blocking on the Main tab also works without the Controller module.
void InstallXInputHooksForBlocking();

// Ensures XInputSetState_Direct is set (for vibration test). Loads an XInput DLL if the game has not loaded one yet.
void EnsureXInputSetStateForTest();

// True if at least one XInput module has been hooked (e.g. xinput1_3.dll)
bool IsXInputHooksInstalled();

// Number of game calls to XInputGetState(dwUserIndex=0) seen by the detour (0 = game may use WGI/other API)
std::uint64_t GetXInputGetStateUserIndexZeroCallCount();

// Last duration (ns) of XInputGetState_Detour_Impl when dwUserIndex=0; 0 if not yet measured
std::uint64_t GetXInputGetStateUserIndexZeroLastDurationNs();

// Helper: apply stick mapping and center calibration (reads all params from shared_state)
void ApplyThumbstickProcessing(
    XINPUT_STATE* pState,
    const std::shared_ptr<display_commander::widgets::xinput_widget::XInputSharedState>& shared_state);

}  // namespace display_commanderhooks
