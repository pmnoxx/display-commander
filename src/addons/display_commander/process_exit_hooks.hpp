// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// What happens when the game ends: display mode restore and settings on a normal exit, a short report in the log for a
// crash. A process that is killed from outside gets neither; the daemon restores the display mode then.
namespace process_exit_hooks {

// Installs the atexit handler and the exception handlers.
void Initialize();

// Removes the exception handlers.
void Shutdown();

// Makes our filter for unhandled exceptions the first one; the one before it is called after ours. Once more when the game
// has started: the start code of every program sets its own filter after our DllMain.
void InstallUnhandledExceptionFilter();

// What Display Commander is doing right now, for a crash, a stuck thread and the end of the process.
void LogSectionContextAndDetourDiagnostics();

}  // namespace process_exit_hooks
