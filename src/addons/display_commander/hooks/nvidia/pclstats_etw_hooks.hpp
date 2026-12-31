#pragma once

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

/** Hooks advapi32 EventRegister to see whether another module sends PCLStats (every sender registers the provider). */
bool InstallPCLStatsEtwHooks(HMODULE advapi32_module);

/** True if another module registered PCLStatsTraceLoggingProvider: Display Commander then skips its own PCLSTATS_INIT. */
bool PclStatsForeignInitObserved();
