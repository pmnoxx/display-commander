#pragma once

// Debug pipe (\\.\pipe\display_commander_<pid>, same protocol as scripts/dc_debug.py in the DC2 repo) for local QA
// builds. The implementation lives in the private repo, checked out at
// external-private/display-commander-private/src/debug_pipe_public; without it debug_pipe_stub.cpp is linked and
// release builds have no pipe.
namespace debug_pipe {
// Call after the addon's ReShade events are registered.
void Start();
// Call on DLL_PROCESS_DETACH.
void Stop();
}  // namespace debug_pipe
