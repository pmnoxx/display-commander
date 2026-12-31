#pragma once

#include <cstdint>
#include <string>

namespace exit_handler {

// What told us that the process ends
enum class ExitSource : std::uint8_t {
    DLL_PROCESS_DETACH_EVENT,  // DLL_PROCESS_DETACH in DllMain
    ATEXIT,                    // std::atexit() handler
    PROCESS_EXIT_HOOK,         // ExitProcess hook
    PROCESS_TERMINATE_HOOK,    // TerminateProcess hook
};

// Restores the display mode and saves the settings and the log, once per process. Only for a real end of the process: the
// settings are not saved any more after this.
void OnHandleExit(ExitSource source, const std::string& message);

}  // namespace exit_handler
