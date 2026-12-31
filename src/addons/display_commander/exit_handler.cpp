#include "exit_handler.hpp"
#include "process_exit_hooks.hpp"
#include <windows.h>
#include <atomic>
#include <reshade.hpp>
#include <sstream>
#include <vector>
#include "config/display_commander_config.hpp"
#include "display/display_mode/display_controls_restore.hpp"
#include "settings/main_tab_settings.hpp"
#include "utils/general_utils.hpp"
#include "hooks/loadlibrary_hooks.hpp"
#if defined(DC_EXTERNAL_MODULES)
#include "presentmon/presentmon_module.hpp"
#endif
#include "utils.hpp"
#include "utils/display_commander_logger.hpp"
#include "utils/logging.hpp"

namespace exit_handler {

// Atomic flag to prevent multiple exit calls
static std::atomic<bool> g_exit_handled{false};

void WriteMultiLineToDebugLog(const std::string& text, const char* empty_fallback) {
    if (text.empty()) {
        return;
    }
    std::istringstream iss(text);
    std::string line;
    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            LogInfo("%s", line.c_str());
        }
    }
}

void OnHandleExit(ExitSource source, const std::string& message) {
    // Ensure only one thread performs exit logging and cleanup (avoids duplicate "[Exit Handler] Detected exit..."
    // lines)
    bool expected = false;
    if (!g_exit_handled.compare_exchange_strong(expected, true)) {
        return;
    }
    LogInfo("[exit_handler] OnHandleExit: Detected exit from %s: %s", GetExitSourceString(source), message.c_str());

    std::ostringstream exit_message;
    exit_message << "[exit_handler] Detected exit from " << GetExitSourceString(source) << ": " << message;
    LogInfo("%s", exit_message.str().c_str());

    // Put back the display mode / HDR the user picked in Display Commander (the daemon covers a kill or crash).
    modules::display_controls::NotifyGameClosing();

    // Section context + detour diagnostics (same snapshot as crash / unload)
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
