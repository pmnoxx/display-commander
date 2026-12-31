// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "process_exit_hooks.hpp"

// Source Code <Display Commander>
#include "exit_handler.hpp"
#include "globals.hpp"
#include "utils/detour_call_tracker.hpp"
#include "utils/display_commander_logger.hpp"
#include "utils/logging.hpp"
#include "utils/srwlock_registry.hpp"
#include "utils/srwlock_wrapper.hpp"
#include "utils/string_utils.hpp"
#include "version.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <iterator>
#include <string>
#include <unordered_set>

// Libraries <Windows.h>
#include <Windows.h>

namespace {

// "game.exe+0x1234"
std::string ModuleOffset(const void* address) {
    HMODULE module = nullptr;
    wchar_t path[MAX_PATH] = {};
    char offset[32];
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            static_cast<LPCWSTR>(address), &module)
        || GetModuleFileNameW(module, path, MAX_PATH) == 0) {
        snprintf(offset, sizeof(offset), "0x%p", address);
        return offset;
    }
    const wchar_t* slash = wcsrchr(path, L'\\');
    snprintf(offset, sizeof(offset), "+0x%zX",
             reinterpret_cast<uintptr_t>(address) - reinterpret_cast<uintptr_t>(module));
    return display_commander::utils::WideToUtf8(slash != nullptr ? slash + 1 : path) + offset;
}

// Where the exception happened, then the callers.
size_t CaptureStack(const EXCEPTION_POINTERS& ex, void* (&frames)[62]) {
#ifdef _WIN64
    const USHORT count = CaptureStackBackTrace(0, static_cast<ULONG>(std::size(frames)), frames, nullptr);
    // Without this report and the exception handling of Windows
    void** first = std::find(frames, frames + count, ex.ExceptionRecord->ExceptionAddress);
    if (first == frames + count) return count;
    return std::move(first, frames + count, frames) - frames;
#else
    // CaptureStackBackTrace ends at the exception handling of 32-bit Windows: follow the saved frame pointers of the code
    // that failed. Functions compiled without one are missing.
    frames[0] = ex.ExceptionRecord->ExceptionAddress;
    size_t count = 1;
    const auto* stack = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    auto low = reinterpret_cast<uintptr_t>(stack->StackLimit);
    const auto high = reinterpret_cast<uintptr_t>(stack->StackBase);
    for (uintptr_t frame = ex.ContextRecord->Ebp;
         count < std::size(frames) && frame % 4 == 0 && frame >= low && frame + 8 <= high;) {
        const auto* saved = reinterpret_cast<const uintptr_t*>(frame);
        frames[count++] = reinterpret_cast<void*>(saved[1]);
        low = frame + 8;  // callers are further up
        frame = saved[0];
    }
    return count;
#endif
}

// The exception and its callers as module + offset. Without DbgHelp: reading the symbols of all modules stopped the game
// for a tenth of a second, also for exceptions that the game handles itself.
void LogException(const char* title, const EXCEPTION_POINTERS& ex) {
    const EXCEPTION_RECORD& record = *ex.ExceptionRecord;
    char access[48] = {};
    if (record.ExceptionCode == EXCEPTION_ACCESS_VIOLATION && record.NumberParameters >= 2) {
        const ULONG_PTR kind = record.ExceptionInformation[0];
        snprintf(access, sizeof(access), " %s 0x%p", kind == 0 ? "reading" : kind == 1 ? "writing" : "executing",
                 reinterpret_cast<void*>(record.ExceptionInformation[1]));
    }
    LogInfo("%s: exception 0x%08lX%s at %s, thread %lu", title, record.ExceptionCode, access,
            ModuleOffset(record.ExceptionAddress).c_str(), GetCurrentThreadId());
    if (record.ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        return;  // no room left for more
    }

    void* frames[62];
    const size_t count = CaptureStack(ex, frames);
    std::string line;
    for (size_t i = 0; i < count; ++i) {
        line += (line.empty() ? "  stack: " : " < ") + ModuleOffset(frames[i]);
        if (line.size() > 800 || i + 1 == count) {
            LogInfo("%s", line.c_str());
            line.clear();
        }
    }
}

// Set while this thread writes a report: an exception in it, or a crash handler that calls ours again, must not start
// another one.
thread_local bool t_reporting = false;

// Called for every exception, also for those the game handles itself: many games have these all the time. Only errors
// (0xC...; not C++, .NET, Lua, debugger messages), each address once.
LONG WINAPI VectoredExceptionHandler(PEXCEPTION_POINTERS ex) {
    const EXCEPTION_RECORD& record = *ex->ExceptionRecord;
    if ((record.ExceptionCode >> 28) != 0xC || t_reporting || g_shutdown.load()) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    {
        static std::unordered_set<const void*> seen;
        utils::SRWLockExclusive lock(utils::g_seen_exception_addresses_lock);
        if (seen.size() >= 25 || !seen.insert(record.ExceptionAddress).second) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
    }
    t_reporting = true;
    LogException("Harmless if the game goes on", *ex);
    display_commander::logger::FlushLogs();
    t_reporting = false;
    return EXCEPTION_CONTINUE_SEARCH;
}

std::atomic<LPTOP_LEVEL_EXCEPTION_FILTER> g_previous_filter{nullptr};

LONG WINAPI UnhandledExceptionHandler(EXCEPTION_POINTERS* ex) {
    if (g_shutdown.load()) {
        return EXCEPTION_EXECUTE_HANDLER;  // the game is closing: end it without a crash message
    }
    if (t_reporting) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    t_reporting = true;
    LogException("The game crashed", *ex);
    process_exit_hooks::LogSectionContextAndDetourDiagnostics();
    display_commander::logger::FlushLogs();
    // The game's own crash report, and that of Windows.
    const LPTOP_LEVEL_EXCEPTION_FILTER previous = g_previous_filter.load();
    const LONG result = previous != nullptr ? previous(ex) : EXCEPTION_CONTINUE_SEARCH;
    t_reporting = false;
    return result;
}

void AtExitHandler() {
    exit_handler::OnHandleExit(exit_handler::ExitSource::ATEXIT, "Normal process exit via atexit");
}

std::atomic<bool> g_installed{false};
PVOID g_vectored_exception_handler_handle = nullptr;

}  // namespace

namespace process_exit_hooks {

void LogSectionContextAndDetourDiagnostics() {
    const char* monitoring_section = g_continuous_monitoring_section.load(std::memory_order_acquire);
    const char* rendering_section = g_rendering_ui_section.load(std::memory_order_acquire);
    LogInfo("Frame %llu, monitoring section: %s, UI section: %s",
            static_cast<unsigned long long>(g_global_frame_id.load(std::memory_order_acquire)),
            monitoring_section != nullptr ? monitoring_section : "(null)",
            rendering_section != nullptr ? rendering_section : "(null)");
    LogInfo("Display Commander functions that are running: %s", detour_call_tracker::ActiveCallSites().c_str());
}

void InstallUnhandledExceptionFilter() {
    const LPTOP_LEVEL_EXCEPTION_FILTER previous = ::SetUnhandledExceptionFilter(&UnhandledExceptionHandler);
    if (previous != &UnhandledExceptionHandler) {
        g_previous_filter.store(previous);
    }
}

void Initialize() {
    if (g_installed.exchange(true)) {
        return;
    }
    std::atexit(&AtExitHandler);
    InstallUnhandledExceptionFilter();
    g_vectored_exception_handler_handle = ::AddVectoredExceptionHandler(1, &VectoredExceptionHandler);
    LogInfo("Exit handler and crash report installed");
}

void Shutdown() {
    if (!g_installed.exchange(false)) {
        return;
    }
    ::SetUnhandledExceptionFilter(g_previous_filter.load());
    if (g_vectored_exception_handler_handle != nullptr) {
        ::RemoveVectoredExceptionHandler(g_vectored_exception_handler_handle);
        g_vectored_exception_handler_handle = nullptr;
    }
}

}  // namespace process_exit_hooks
