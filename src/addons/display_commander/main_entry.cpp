// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "dll_process_attach.hpp"

// Source Code <Display Commander>
#include "globals.hpp"
#include "host/dll_attach_watchdog.hpp"
#if defined(DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX)
#include "self_signature.hpp"
#endif

// Libraries <Windows.h>
#include <Windows.h>

#if !defined(DISPLAY_COMMANDER_BUILD_EXE)
BOOL APIENTRY DllMain(HMODULE h_module, DWORD fdw_reason, LPVOID lpv_reserved) {
    static bool attach_started = false;
    (void)lpv_reserved;
    switch (fdw_reason) {
        case DLL_PROCESS_ATTACH:
#if defined(DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX)
            if (!display_commander::dll_main::VerifyOwnSignature(h_module)) {
                OutputDebugStringW(L"Display Commander refused to load: DLL signature verification failed.\n");
                return FALSE;
            }
#endif
            attach_started = true;
            StartDllProcessAttachWatchdog();
            display_commander::dll_main::OnProcessAttach(h_module);
            // Writer thread can run only after PROCESS_ATTACH returns (loader lock). Until then the logger
            // sync-flushes on the caller; flip the flag here so queued logging resumes.
            NotifyDllMainProcessAttachReturned();
            break;
        case DLL_PROCESS_DETACH:
            if (!attach_started) {
                break;
            }
            CancelDllProcessAttachWatchdog();
            display_commander::dll_main::OnProcessDetach(h_module);
            break;
    }

    return TRUE;
}
#endif  // !DISPLAY_COMMANDER_BUILD_EXE
