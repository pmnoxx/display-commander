// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "kernel_exit_hooks.hpp"
#include "../../exit_handler.hpp"
#include "../../globals.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/string_utils.hpp"
#include "../../utils/timing.hpp"
#include "../hook_suppression_manager.hpp"

// Libraries <standard C++>
#include <string>

#include <MinHook.h>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>
namespace display_commanderhooks {

// Function pointer types for process exit functions
using ExitProcess_pfn = void(WINAPI*)(UINT uExitCode);
using TerminateProcess_pfn = BOOL(WINAPI*)(HANDLE hProcess, UINT uExitCode);

// Original function pointers
ExitProcess_pfn ExitProcess_Original = nullptr;
TerminateProcess_pfn TerminateProcess_Original = nullptr;

// Hook state
static std::atomic<bool> g_process_exit_hooks_installed{false};

// Who ended the process and how long after the last frame.
static void LogExitCaller(const char* exit_api_name, HMODULE caller_mod) {
    wchar_t module_path[MAX_PATH] = {};
    if (caller_mod != nullptr) {
        GetModuleFileNameW(caller_mod, module_path, MAX_PATH);
    }
    const LONGLONG last_frame_ns = g_global_frame_id_last_updated_ns.load(std::memory_order_acquire);
    LogInfo("%s caller module: %s, last frame: %s", exit_api_name,
            module_path[0] != L'\0' ? display_commander::utils::WideToUtf8(module_path).c_str() : "(unknown)",
            last_frame_ns == 0
                ? "never"
                : (std::to_string((utils::get_real_time_ns() - last_frame_ns) / utils::NS_TO_MS) + " ms ago").c_str());
}

// Best-effort process image path for logging (uses hProcess if provided, else opens by pid)
static void GetProcessImagePathForLog(HANDLE hProcess, DWORD pid, wchar_t* out_buf, size_t out_buf_chars) {
    out_buf[0] = L'\0';
    DWORD size = static_cast<DWORD>(out_buf_chars);
    if (QueryFullProcessImageNameW(hProcess, 0, out_buf, &size)) return;
    if (hProcess == GetCurrentProcess()) return;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return;
    size = static_cast<DWORD>(out_buf_chars);
    if (QueryFullProcessImageNameW(h, 0, out_buf, &size)) {
        CloseHandle(h);
        return;
    }
    CloseHandle(h);
}

// Hooked ExitProcess function
void WINAPI ExitProcess_Detour(UINT uExitCode) {
    HMODULE caller_mod = GetCallingDLL();  // capture as early as possible (before any other calls)
    LogExitCaller("ExitProcess", caller_mod);

    exit_handler::OnHandleExit(exit_handler::ExitSource::PROCESS_EXIT_HOOK,
                               "ExitProcess called with exit code: " + std::to_string(uExitCode));

    // Call original function
    if (ExitProcess_Original) {
        ExitProcess_Original(uExitCode);
    } else {
        ExitProcess(uExitCode);
    }
}

// Hooked TerminateProcess function
BOOL WINAPI TerminateProcess_Detour(HANDLE hProcess, UINT uExitCode) {
    DWORD current_pid = GetProcessId(GetCurrentProcess());
    DWORD target_pid = GetProcessId(hProcess);
    wchar_t image_path[MAX_PATH] = {};

    if (current_pid != 0 && target_pid != 0 && current_pid == target_pid) {
        HMODULE caller_mod = GetCallingDLL();  // capture as early as possible (before any other calls)
        GetProcessImagePathForLog(GetCurrentProcess(), current_pid, image_path, MAX_PATH);
        LogInfo(
            "TerminateProcess: target is current process (current_pid == target_pid == %lu), triggering exit handler; "
            "image: %ls",
            static_cast<unsigned long>(current_pid), image_path[0] ? image_path : L"(unknown)");
        LogExitCaller("TerminateProcess", caller_mod);
        exit_handler::OnHandleExit(exit_handler::ExitSource::PROCESS_TERMINATE_HOOK,
                                   "TerminateProcess called with exit code: " + std::to_string(uExitCode));
    } else {
        GetProcessImagePathForLog(hProcess, target_pid, image_path, MAX_PATH);
        LogInfo(
            "TerminateProcess: app is terminating another process (target pid %lu, current pid %lu); target image: %ls",
            static_cast<unsigned long>(target_pid), static_cast<unsigned long>(current_pid),
            image_path[0] ? image_path : L"(could not query)");
    }

    if (TerminateProcess_Original) {
        return TerminateProcess_Original(hProcess, uExitCode);
    }
    return TerminateProcess(hProcess, uExitCode);
}

bool InstallProcessExitHooks() {
    if (g_process_exit_hooks_installed.load()) {
        LogInfo("Process exit hooks already installed");
        return true;
    }

    // Check if process exit hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::PROCESS_EXIT)) {
        LogInfo("Process exit hooks installation suppressed by user setting");
        return false;
    }

    // Initialize MinHook (only if not already initialized)
    MH_STATUS init_status = SafeInitializeMinHook(display_commanderhooks::HookType::PROCESS_EXIT);
    if (init_status != MH_OK && init_status != MH_ERROR_ALREADY_INITIALIZED) {
        LogError("Failed to initialize MinHook for process exit hooks - Status: %d", init_status);
        return false;
    }

    if (init_status == MH_ERROR_ALREADY_INITIALIZED) {
        LogInfo("MinHook already initialized, proceeding with process exit hooks");
    } else {
        LogInfo("MinHook initialized successfully for process exit hooks");
    }

    // Hook ExitProcess
    if (!CreateAndEnableHook(ExitProcess, ExitProcess_Detour, (LPVOID*)&ExitProcess_Original, "ExitProcess")) {
        LogError("Failed to create and enable ExitProcess hook");
        return false;
    }

    // Hook TerminateProcess
    if (!CreateAndEnableHook(TerminateProcess, TerminateProcess_Detour, (LPVOID*)&TerminateProcess_Original,
                             "TerminateProcess")) {
        LogError("Failed to create and enable TerminateProcess hook");
        return false;
    }

    g_process_exit_hooks_installed.store(true);
    LogInfo("Process exit hooks installed successfully");

    // Mark process exit hooks as installed
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::PROCESS_EXIT);

    return true;
}

void UninstallProcessExitHooks() {
    if (!g_process_exit_hooks_installed.load()) {
        LogInfo("Process exit hooks not installed");
        return;
    }

    MH_DisableHook(ExitProcess);
    MH_DisableHook(TerminateProcess);

    MH_RemoveHook(ExitProcess);
    MH_RemoveHook(TerminateProcess);

    // Clean up
    ExitProcess_Original = nullptr;
    TerminateProcess_Original = nullptr;

    g_process_exit_hooks_installed.store(false);
    LogInfo("Process exit hooks uninstalled successfully");
}

}  // namespace display_commanderhooks
