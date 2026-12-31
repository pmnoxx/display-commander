#include "exit_handler.hpp"
#include "process_exit_hooks.hpp"
#include <windows.h>
#include <atomic>
#include <reshade.hpp>
#include <vector>
#include "config/display_commander_config.hpp"
#include "display/display_mode/display_controls_restore.hpp"
#include "settings/main_tab_settings.hpp"
#include "utils/general_utils.hpp"
#include "hooks/loadlibrary_hooks.hpp"
#include "modules/audio/backend/audio_backend.hpp"
#if defined(DC_EXTERNAL_MODULES)
#include "presentmon/presentmon_module.hpp"
#endif
#include "utils.hpp"
#include "utils/display_commander_logger.hpp"
#include "utils/logging.hpp"

namespace exit_handler {

// Atomic flag to prevent multiple exit calls
static std::atomic<bool> g_exit_handled{false};

static const char* GetExitSourceString(ExitSource source) {
    switch (source) {
        case ExitSource::DLL_PROCESS_DETACH_EVENT: return "DLL_PROCESS_DETACH";
        case ExitSource::ATEXIT:                   return "ATEXIT";
        case ExitSource::PROCESS_EXIT_HOOK:        return "PROCESS_EXIT_HOOK";
        case ExitSource::PROCESS_TERMINATE_HOOK:   return "PROCESS_TERMINATE_HOOK";
    }
    return "UNKNOWN";
}

void OnHandleExit(ExitSource source, const std::string& message) {
    // Ensure only one thread performs exit logging and cleanup (avoids duplicate "[Exit Handler] Detected exit..."
    // lines)
    bool expected = false;
    if (!g_exit_handled.compare_exchange_strong(expected, true)) {
        return;
    }
    LogInfo("[exit_handler] Detected exit from %s: %s", GetExitSourceString(source), message.c_str());

    // Put back the display mode / HDR the user picked in Display Commander (the daemon covers a kill or crash).
    modules::display_controls::NotifyGameClosing();

    // Too late for the audio service of Windows in the other cases: the threads are gone and the DLLs are being unloaded.
    if (source == ExitSource::PROCESS_EXIT_HOOK || source == ExitSource::PROCESS_TERMINATE_HOOK) {
        EndBackgroundMute();
    }

    process_exit_hooks::LogSectionContextAndDetourDiagnostics();

    // Enumerate loaded modules and report any hookable module we never saw (e.g. LdrLoadDll or load before hooks)
    std::vector<std::string> missed_modules = display_commanderhooks::ReportMissedModulesOnExit();
    if (!missed_modules.empty()) {
        LogInfo("=== MISSED MODULES (loaded but we never received OnModuleLoaded) ===");
        for (const std::string& name : missed_modules) {
            LogInfo("Missed: %s", name.c_str());
        }
        LogInfo("=== END MISSED MODULES ===");
    }

    // ReShade config backup on exit when enabled (per-game Main tab setting)
    if (settings::g_mainTabSettings.auto_reshade_config_backup.GetValue()) {
        CopyGameIniFilesToReshadeConfigBackupFolder();
    }

    display_commander::config::flush_config_on_exit();
#if defined(DC_EXTERNAL_MODULES)
    modules::presentmon_module::ShutdownPresentMonForProcessExit();
#endif
    display_commander::logger::FlushLogs();
}

}  // namespace exit_handler
