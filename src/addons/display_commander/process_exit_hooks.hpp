// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// What happens when the game ends: display mode restore and settings on a normal exit, a short report in the log for a
// crash. A process that is killed from outside gets neither; the daemon restores the display mode then.
namespace process_exit_hooks {

// Installs the atexit handler and the exception handlers.
void Initialize();

// Removes the exception handlers.
void Shutdown();

// Section context (monitoring / UI + frame id) plus recent detour calls and undestroyed guards — one snapshot
// for crash report, ReShade unload, process exit, and stuck watchdog.
void LogSectionContextAndDetourDiagnostics();

// Our custom unhandled exception handler function
LONG WINAPI UnhandledExceptionHandler(EXCEPTION_POINTERS* exception_info);

// What Display Commander is doing right now, for a crash, a stuck thread and the end of the process.
void LogSectionContextAndDetourDiagnostics();

}  // namespace process_exit_hooks
