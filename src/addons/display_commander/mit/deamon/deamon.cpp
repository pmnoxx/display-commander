// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "deamon.hpp"
#include "daemon_shared.hpp"
#include "laa_patch.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/string_utils.hpp"
#include "../../display/display_mode/display_controls_restore.hpp"
#include "../../display/display_mode/dm_host.hpp"

// Libraries <standard C++>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>
#include <TlHelp32.h>

namespace display_commander::mit::deamon {
namespace {

#if defined(_WIN64)
constexpr wchar_t kDestDllName[] = L"dc_64.dll";
#else
constexpr wchar_t kDestDllName[] = L"dc_32.dll";
#endif

constexpr wchar_t kDaemonFolderName[] = L"daemon";
constexpr wchar_t kLogFileName[] = L"daemon.txt";
constexpr char kRundllEntry[] = "Daemon";

SRWLOCK g_status_lock = SRWLOCK_INIT;
DaemonStatus g_status;
std::atomic<bool> g_started{false};
HANDLE g_shared_mapping = nullptr;
void* g_shared_view = nullptr;

bool AppendLogLine(const std::wstring& log_path, const char* line);
bool WriteLogReset(const std::wstring& log_path, const char* line);

std::wstring QueryCurrentExeFullPath() {
    wchar_t buf[4096] = {};
    DWORD n = static_cast<DWORD>(sizeof(buf) / sizeof(buf[0]));
    if (QueryFullProcessImageNameW(GetCurrentProcess(), 0, buf, &n) != 0) {
        return std::wstring(buf);
    }
    const DWORD err = GetLastError();
    if (err == ERROR_INSUFFICIENT_BUFFER && n > 1) {
        std::wstring grow(static_cast<size_t>(n), L'\0');
        DWORD n2 = n;
        if (QueryFullProcessImageNameW(GetCurrentProcess(), 0, grow.data(), &n2) != 0) {
            grow.resize(n2);
            return grow;
        }
    }
    wchar_t fallback[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, fallback, MAX_PATH) != 0) {
        return fallback;
    }
    return {};
}

std::wstring GetModuleFullPath(HMODULE module) {
    DWORD cap = 1024;
    std::wstring buf(cap, L'\0');
    for (;;) {
        const DWORD n = GetModuleFileNameW(module, buf.data(), cap);
        if (n == 0) {
            return {};
        }
        if (n < cap - 1) {
            buf.resize(n);
            return buf;
        }
        cap *= 2;
        buf.assign(cap, L'\0');
    }
}

std::wstring GetRundll32Path() {
    wchar_t sysdir[MAX_PATH] = {};
    const UINT n = GetSystemDirectoryW(sysdir, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) {
        return L"rundll32.exe";
    }
    std::wstring path(sysdir);
    path += L"\\rundll32.exe";
    return path;
}

std::uint64_t Fnv1a64Bytes(const void* data, size_t size) {
    constexpr std::uint64_t kOffset = 14695981039346656037ull;
    constexpr std::uint64_t kPrime = 1099511628211ull;
    std::uint64_t hash = kOffset;
    const auto* bytes = static_cast<const unsigned char*>(data);
    for (size_t i = 0; i < size; ++i) {
        hash ^= bytes[i];
        hash *= kPrime;
    }
    return hash;
}

std::wstring HashToHex16(std::uint64_t hash) {
    wchar_t out[17] = {};
    swprintf_s(out, L"%016llx", static_cast<unsigned long long>(hash));
    return out;
}

bool IsInvalidPathChar(wchar_t c) {
    return c == L'<' || c == L'>' || c == L':' || c == L'"' || c == L'/' || c == L'\\' || c == L'|' || c == L'?'
           || c == L'*';
}

std::wstring SanitizeFileName(std::wstring name) {
    if (name.empty()) {
        return L"unknown.exe";
    }
    for (wchar_t& c : name) {
        if (IsInvalidPathChar(c) || c < 32) {
            c = L'_';
        }
    }
    return name;
}

std::wstring ExeFileNameFromPath(const std::wstring& exe_path) {
    const size_t slash = exe_path.find_last_of(L"\\/");
    if (slash == std::wstring::npos) {
        return SanitizeFileName(exe_path);
    }
    return SanitizeFileName(exe_path.substr(slash + 1));
}

std::wstring MakeDaemonFolderName(const std::wstring& exe_path) {
    const std::uint64_t hash = Fnv1a64Bytes(exe_path.data(), exe_path.size() * sizeof(wchar_t));
    return HashToHex16(hash) + L"_" + ExeFileNameFromPath(exe_path);
}

void FormatDaemonMappingName(DWORD pid, wchar_t* out, size_t out_count) {
    swprintf_s(out, out_count, L"%s%lu", kDaemonMappingNamePrefix, pid);
}

static_assert(sizeof(modules::display_controls::DisplayControlsRestoreState) <= kRestoreBlockCapacity,
              "restore block must fit the shared buffer");

SRWLOCK g_publish_lock = SRWLOCK_INIT;
std::wstring g_daemon_log_path;  // daemon process only

void PopulateDaemonSharedState(DaemonSharedState& state) {
    memset(&state, 0, sizeof(state));
    state.magic = kDaemonSharedMagic;
    state.version = kDaemonSharedVersion;
    state.size = static_cast<std::uint32_t>(sizeof(DaemonSharedState));
}

// Copies the latest published block of a mapping view. False when the view is not a v2 block or holds nothing.
bool ReadPublished(const void* view, unsigned char (&out)[kRestoreBlockCapacity], std::uint32_t& out_size) {
    const auto* state = static_cast<const DaemonSharedState*>(view);
    if (state->magic != kDaemonSharedMagic || state->version != kDaemonSharedVersion
        || state->size != sizeof(DaemonSharedState)) {
        return false;
    }
    const long active = state->active & 1;
    out_size = state->buffer_size[active];
    if (out_size == 0 || out_size > kRestoreBlockCapacity) {
        return false;
    }
    memcpy(out, state->buffer[active], out_size);
    return true;
}

bool CreateAndPopulateSharedMemory(DWORD pid, DWORD& error_out) {
    error_out = 0;
    wchar_t name[160] = {};
    FormatDaemonMappingName(pid, name, sizeof(name) / sizeof(name[0]));

    HANDLE mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                        static_cast<DWORD>(sizeof(DaemonSharedState)), name);
    if (mapping == nullptr) {
        error_out = GetLastError();
        return false;
    }
    void* view = MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(DaemonSharedState));
    if (view == nullptr) {
        error_out = GetLastError();
        CloseHandle(mapping);
        return false;
    }

    auto* state = static_cast<DaemonSharedState*>(view);
    PopulateDaemonSharedState(*state);
    g_shared_mapping = mapping;
    g_shared_view = view;

    LogInfo("[Daemon] shared mapping created [Path] %s", display_commander::utils::WideToUtf8(name).c_str());
    return true;
}

void StoreStatus(DaemonStatus status) {
    ::utils::SRWLockExclusive lock(g_status_lock);
    g_status = std::move(status);
}

bool AppendLogLine(const std::wstring& log_path, const char* line) {
    LogInfo("[Daemon] %s", line);
    HANDLE file = CreateFileW(log_path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        LogWarn("[Daemon] failed to append daemon.txt, error=%lu [Path] %s", GetLastError(),
                display_commander::utils::WideToUtf8(log_path).c_str());
        return false;
    }
    DWORD written = 0;
    const DWORD len = static_cast<DWORD>(strlen(line));
    WriteFile(file, line, len, &written, nullptr);
    WriteFile(file, "\n", 1, &written, nullptr);
    CloseHandle(file);
    return true;
}

bool WriteLogReset(const std::wstring& log_path, const char* line) {
    LogInfo("[Daemon] %s", line);
    HANDLE file = CreateFileW(log_path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        LogWarn("[Daemon] failed to create daemon.txt, error=%lu [Path] %s", GetLastError(),
                display_commander::utils::WideToUtf8(log_path).c_str());
        return false;
    }
    DWORD written = 0;
    const DWORD len = static_cast<DWORD>(strlen(line));
    WriteFile(file, line, len, &written, nullptr);
    WriteFile(file, "\n", 1, &written, nullptr);
    CloseHandle(file);
    return true;
}

std::wstring ResolveDaemonTxtPath() {
    HMODULE mod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(reinterpret_cast<const void*>(&ResolveDaemonTxtPath)), &mod)
            == 0
        || mod == nullptr) {
        return {};
    }
    const std::wstring dll_path = GetModuleFullPath(mod);
    if (dll_path.empty()) {
        return {};
    }
    return (std::filesystem::path(dll_path).parent_path() / kLogFileName).wstring();
}

bool IsPidAlive(DWORD pid) {
    if (pid == 0) {
        return false;
    }
    HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (process == nullptr) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    const DWORD wait = WaitForSingleObject(process, 0);
    CloseHandle(process);
    return wait == WAIT_TIMEOUT;
}

bool CopyDllToDemonFolder(const std::wstring& source, const std::wstring& dest, DWORD& error_out, bool& copied) {
    copied = false;
    error_out = 0;
    if (source.empty() || dest.empty()) {
        error_out = ERROR_PATH_NOT_FOUND;
        return false;
    }
    if (_wcsicmp(source.c_str(), dest.c_str()) == 0) {
        copied = true;
        return true;
    }
    if (CopyFileW(source.c_str(), dest.c_str(), FALSE) != 0) {
        copied = true;
        return true;
    }
    error_out = GetLastError();
    if (error_out == ERROR_SHARING_VIOLATION && GetFileAttributesW(dest.c_str()) != INVALID_FILE_ATTRIBUTES) {
        copied = false;
        return true;
    }
    return false;
}

bool StartRundll32Daemon(const std::wstring& dest_dll, DWORD target_pid, DWORD& out_daemon_pid, DWORD& error_out) {
    out_daemon_pid = 0;
    error_out = 0;
    const std::filesystem::path dest_path(dest_dll);
    const std::wstring folder = dest_path.parent_path().wstring();
    const std::wstring dll_name = dest_path.filename().wstring();
    const std::wstring rundll = GetRundll32Path();
    // Relative DLL name + working directory avoids rundll32 mis-parsing folder names that contain ".exe".
    std::wstring cmd;
    cmd += L'"';
    cmd += rundll;
    cmd += L"\" .\\";
    cmd += dll_name;
    cmd += L',';
    for (const char* p = kRundllEntry; *p != '\0'; ++p) {
        cmd += static_cast<wchar_t>(*p);
    }
    cmd += L' ';
    cmd += std::to_wstring(target_pid);

    std::vector<wchar_t> cmd_buf(cmd.begin(), cmd.end());
    cmd_buf.push_back(L'\0');

    LogInfo("[Daemon] rundll32 cmdline: %s [Path] %s", display_commander::utils::WideToUtf8(cmd).c_str(),
            display_commander::utils::WideToUtf8(folder).c_str());

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};
    const BOOL ok = CreateProcessW(rundll.c_str(), cmd_buf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
                                   folder.empty() ? nullptr : folder.c_str(), &si, &pi);
    if (ok == 0) {
        error_out = GetLastError();
        return false;
    }
    out_daemon_pid = pi.dwProcessId;
    if (pi.hThread != nullptr) {
        CloseHandle(pi.hThread);
    }
    if (pi.hProcess != nullptr) {
        CloseHandle(pi.hProcess);
    }
    return true;
}

}  // namespace

void EnsureBackgroundDaemonStarted(void* h_module) {
    bool expected = false;
    if (!g_started.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        return;
    }

    DaemonStatus status;
    status.attempted = true;
    status.target_pid = GetCurrentProcessId();

    HMODULE module = static_cast<HMODULE>(h_module);
    if (module == nullptr) {
        module = reinterpret_cast<HMODULE>(&EnsureBackgroundDaemonStarted);
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(module), &module);
    }

    status.source_dll_path = GetModuleFullPath(module);
    const std::wstring exe_path = QueryCurrentExeFullPath();
    if (status.source_dll_path.empty() || exe_path.empty()) {
        status.last_error = GetLastError();
        if (status.last_error == ERROR_SUCCESS) {
            status.last_error = ERROR_PATH_NOT_FOUND;
        }
        status.message = "Could not resolve current DLL or exe path";
        LogWarn("[Daemon] %s, error=%lu", status.message.c_str(), status.last_error);
        StoreStatus(status);
        return;
    }

    const std::filesystem::path dc_root = GetDisplayCommanderAppDataFolder();
    if (dc_root.empty()) {
        status.last_error = ERROR_PATH_NOT_FOUND;
        status.message = "Could not resolve Display Commander AppData folder";
        LogWarn("[Daemon] %s", status.message.c_str());
        StoreStatus(status);
        return;
    }

    const std::filesystem::path folder = dc_root / kDaemonFolderName / MakeDaemonFolderName(exe_path);
    std::error_code ec;
    std::filesystem::create_directories(folder, ec);
    if (ec) {
        status.last_error = static_cast<std::uint32_t>(ec.value());
        status.message = "Could not create daemon folder";
        LogWarn("[Daemon] %s, error=%lu [Path] %s", status.message.c_str(), status.last_error,
                display_commander::utils::WideToUtf8(folder.wstring()).c_str());
        StoreStatus(status);
        return;
    }

    status.folder = folder.wstring();
    status.dll_path = (folder / kDestDllName).wstring();

    DWORD copy_error = 0;
    bool copied = false;
    if (!CopyDllToDemonFolder(status.source_dll_path, status.dll_path, copy_error, copied)) {
        status.last_error = copy_error;
        status.message = "Failed to copy DLL into daemon folder";
        LogWarn("[Daemon] %s, error=%lu [Path] %s", status.message.c_str(), status.last_error,
                display_commander::utils::WideToUtf8(status.dll_path).c_str());
        StoreStatus(status);
        return;
    }
    status.copy_ok = copied;
    if (!copied) {
        LogInfo("[Daemon] DLL copy skipped (file in use), using existing copy [Path] %s",
                display_commander::utils::WideToUtf8(status.dll_path).c_str());
    }

    DWORD shared_error = 0;
    if (!CreateAndPopulateSharedMemory(status.target_pid, shared_error)) {
        LogWarn("[Daemon] shared mapping create failed, error=%lu pid=%lu", shared_error, status.target_pid);
    }

    DWORD daemon_pid = 0;
    DWORD start_error = 0;
    if (!StartRundll32Daemon(status.dll_path, status.target_pid, daemon_pid, start_error)) {
        status.last_error = start_error;
        status.message = "Failed to start rundll32 daemon";
        LogWarn("[Daemon] %s, error=%lu pid=%lu [Path] %s", status.message.c_str(), status.last_error,
                status.target_pid, display_commander::utils::WideToUtf8(status.dll_path).c_str());
        StoreStatus(status);
        return;
    }

    status.process_started = true;
    status.daemon_pid = daemon_pid;
    status.message = "Daemon started";
    LogInfo("[Daemon] started rundll32 pid=%lu watching pid=%lu [Path] %s", status.daemon_pid, status.target_pid,
            display_commander::utils::WideToUtf8(status.dll_path).c_str());
    StoreStatus(status);
}

DaemonStatus GetDaemonStatus() {
    ::utils::SRWLockShared lock(g_status_lock);
    return g_status;
}

bool IsDaemonProcessAlive() {
    const DaemonStatus status = GetDaemonStatus();
    return IsPidAlive(status.daemon_pid);
}

std::string ReadDaemonLogUtf8() {
    const DaemonStatus status = GetDaemonStatus();
    if (status.folder.empty()) {
        return {};
    }
    const std::wstring log_path = (std::filesystem::path(status.folder) / kLogFileName).wstring();
    HANDLE file = CreateFileW(log_path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return {};
    }
    LARGE_INTEGER size = {};
    if (GetFileSizeEx(file, &size) == 0 || size.QuadPart <= 0) {
        CloseHandle(file);
        return {};
    }
    constexpr DWORD kMaxBytes = 16384;
    const DWORD to_read = size.QuadPart > kMaxBytes ? kMaxBytes : static_cast<DWORD>(size.QuadPart);
    std::string out(to_read, '\0');
    DWORD read = 0;
    const BOOL ok = ReadFile(file, out.data(), to_read, &read, nullptr);
    CloseHandle(file);
    if (ok == 0) {
        return {};
    }
    out.resize(read);
    return out;
}

namespace {

void DaemonLog(const char* line) {
    if (line != nullptr && !g_daemon_log_path.empty()) {
        std::string text = "display_mode: ";
        text += line;
        AppendLogLine(g_daemon_log_path, text.c_str());
    }
}

// The game is gone: undo its display mode / HDR change from the last block it published (empty after a normal exit,
// which restores in-process and clears the block).
void RestoreAfterGameExit(const void* view) {
    if (view == nullptr) {
        return;
    }
    alignas(8) unsigned char data[kRestoreBlockCapacity];
    std::uint32_t size = 0;
    if (!ReadPublished(view, data, size)) {
        DaemonLog("nothing to restore");
        return;
    }
    modules::host_exit::Context ctx{};
    ctx.data = data;
    ctx.size = size;
    ctx.log = &DaemonLog;
    DaemonLog("restoring");
    modules::display_controls::OnHostExit(ctx);
    DaemonLog("done");
}

// Exit codes 0xC..., 0xE... (NTSTATUS errors, unhandled C++ / .NET exceptions; 0xF... is exit(-1),
// 0xCFFFFFFF a frozen game closed by Windows): a 32-bit game without the large address aware flag gets 2 GB and may have run out of it (ReShade texture uploads at 4K): offer to set the flag.
void OfferLargeAddressAwarePatch(const std::wstring& image, DWORD exit_code) {
    if (exit_code < 0xC0000000 || exit_code >= 0xF0000000 || exit_code == 0xCFFFFFFF
        || image.empty() || !IsLargeAddressAwareCandidate(image)) return;
    const wchar_t* slash = wcsrchr(image.c_str(), L'\\');
    const std::wstring exe = slash != nullptr ? slash + 1 : image;
    wchar_t code[16];
    swprintf_s(code, L"0x%08lX", exit_code);
    const std::wstring title = L"Display Commander - " + exe + L" crashed";
    const std::wstring question =
        exe + L" crashed (exit code " + code + L").\n\nThis 32-bit game can use only 2 GB of memory and may have run "
        L"out of it. Mark " + exe + L" as large address aware so it can use 4 GB?\n\nThe original is saved next to it "
        L"as " + exe + L".dc_backup. A game update or a Steam file check undoes the change. Games with anti-cheat or a "
        L"signature check may refuse to start: restore the backup then.";
    if (MessageBoxW(nullptr, question.c_str(), title.c_str(),
                    MB_YESNO | MB_DEFBUTTON2 | MB_ICONERROR | MB_TOPMOST | MB_SETFOREGROUND) != IDYES) {
        DaemonLog("large address aware patch declined");
        return;
    }
    const std::wstring error = PatchLargeAddressAware(image);
    DaemonLog(error.empty() ? "large address aware patch applied"
                            : ("large address aware patch failed: " + display_commander::utils::WideToUtf8(error)).c_str());
    MessageBoxW(nullptr, error.empty() ? (exe + L" can now use 4 GB of memory.").c_str() : error.c_str(), title.c_str(),
                MB_OK | (error.empty() ? MB_ICONINFORMATION : MB_ICONERROR) | MB_TOPMOST | MB_SETFOREGROUND);
}

}  // namespace

static void RunDaemonWatch(HINSTANCE hinst, LPSTR lpszCmdLine) {
    (void)hinst;
    const LPSTR full_cmd = GetCommandLineA();
    LogInfo("[Daemon] rundll32 entry GetCommandLine: %s", full_cmd != nullptr ? full_cmd : "(null)");
    LogInfo("[Daemon] rundll32 lpszCmdLine: %s", lpszCmdLine != nullptr ? lpszCmdLine : "(null)");

    std::wstring log_path = ResolveDaemonTxtPath();
    if (log_path.empty()) {
        LogWarn("[Daemon] could not resolve daemon.txt path from this DLL");
    }

    const DWORD self_pid = GetCurrentProcessId();
    char line[256];
    snprintf(line, sizeof(line), "pid=%lu", self_pid);
    if (!log_path.empty()) {
        WriteLogReset(log_path, line);
    }

    DWORD target_pid = 0;
    if (lpszCmdLine != nullptr && lpszCmdLine[0] != '\0') {
        target_pid = static_cast<DWORD>(strtoul(lpszCmdLine, nullptr, 10));
    }
    snprintf(line, sizeof(line), "target_pid=%lu", target_pid);
    if (!log_path.empty()) {
        AppendLogLine(log_path, line);
    } else {
        LogInfo("[Daemon] %s", line);
    }

    g_daemon_log_path = log_path;
    // Kept open while waiting: the mapping must outlive the game so the restore block can be read after it dies.
    HANDLE mapping = nullptr;
    const void* view = nullptr;
    if (target_pid != 0) {
        wchar_t name[160] = {};
        FormatDaemonMappingName(target_pid, name, sizeof(name) / sizeof(name[0]));
        mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, name);
        view = mapping != nullptr ? MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(DaemonSharedState)) : nullptr;
        snprintf(line, sizeof(line), "shared mapping %s (error=%lu)", view != nullptr ? "open" : "open failed",
                 view != nullptr ? 0ul : GetLastError());
        if (!log_path.empty()) {
            AppendLogLine(log_path, line);
        }
    }

    if (target_pid == 0) {
        if (!log_path.empty()) {
            AppendLogLine(log_path, "invalid target pid, exiting");
        }
        return;
    }

    HANDLE process = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, target_pid);
    std::wstring image;
    if (process != nullptr) {
        wchar_t buf[MAX_PATH];
        DWORD len = MAX_PATH;
        if (QueryFullProcessImageNameW(process, 0, buf, &len)) image = buf;
    }
    if (process == nullptr) {
        snprintf(line, sizeof(line), "pid %lu terminated", target_pid);
        if (!log_path.empty()) {
            AppendLogLine(log_path, line);
        }
        return;
    }

    for (;;) {
        const DWORD wait = WaitForSingleObject(process, 1000);
        if (wait == WAIT_OBJECT_0) {
            DWORD exit_code = 0;
            GetExitCodeProcess(process, &exit_code);
            snprintf(line, sizeof(line), "pid %lu terminated exit_code=0x%08lX", target_pid, exit_code);
            if (!log_path.empty()) {
                AppendLogLine(log_path, line);
            }
            RestoreAfterGameExit(view);
            OfferLargeAddressAwarePatch(image, exit_code);
            break;
        }
        if (wait != WAIT_TIMEOUT) {
            snprintf(line, sizeof(line), "wait failed error=%lu", GetLastError());
            if (!log_path.empty()) {
                AppendLogLine(log_path, line);
            }
            break;
        }
    }
    CloseHandle(process);
    if (view != nullptr) {
        UnmapViewOfFile(view);
    }
    if (mapping != nullptr) {
        CloseHandle(mapping);
    }
}

}  // namespace display_commander::mit::deamon

namespace modules::host_exit {

using namespace display_commander::mit::deamon;

bool Publish(std::string_view owner, const void* data, size_t size) {
    (void)owner;
    if (g_shared_view == nullptr || data == nullptr || size == 0 || size > kRestoreBlockCapacity) {
        return false;
    }
    ::utils::SRWLockExclusive lock(g_publish_lock);
    auto* state = static_cast<DaemonSharedState*>(g_shared_view);
    const long next = (state->active & 1) ^ 1;
    memcpy(state->buffer[next], data, size);
    state->buffer_size[next] = static_cast<std::uint32_t>(size);
    InterlockedExchange(&state->active, next);
    return true;
}

void Clear(std::string_view owner) {
    (void)owner;
    if (g_shared_view == nullptr) {
        return;
    }
    ::utils::SRWLockExclusive lock(g_publish_lock);
    auto* state = static_cast<DaemonSharedState*>(g_shared_view);
    const long next = (state->active & 1) ^ 1;
    state->buffer_size[next] = 0;
    InterlockedExchange(&state->active, next);
}

void ForEachPeer(std::string_view owner, PeerFn fn, void* user) {
    (void)owner;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return;
    }
    const DWORD self = GetCurrentProcessId();
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL ok = Process32FirstW(snap, &entry); ok != FALSE; ok = Process32NextW(snap, &entry)) {
        if (entry.th32ProcessID == self || entry.th32ProcessID == 0) {
            continue;
        }
        wchar_t name[160] = {};
        FormatDaemonMappingName(entry.th32ProcessID, name, sizeof(name) / sizeof(name[0]));
        HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, name);
        if (mapping == nullptr) {
            continue;
        }
        const void* view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(DaemonSharedState));
        alignas(8) unsigned char data[kRestoreBlockCapacity];
        std::uint32_t size = 0;
        const bool has = view != nullptr && ReadPublished(view, data, size);
        if (view != nullptr) {
            UnmapViewOfFile(view);
        }
        CloseHandle(mapping);
        if (has) {
            fn(entry.th32ProcessID, data, size, user);
        }
    }
    CloseHandle(snap);
}

}  // namespace modules::host_exit

extern "C" __declspec(dllexport) void CALLBACK Daemon(HWND hwnd, HINSTANCE hinst, LPSTR lpszCmdLine, int nCmdShow) {
    (void)hwnd;
    (void)nCmdShow;
    display_commander::mit::deamon::RunDaemonWatch(hinst, lpszCmdLine);
}

extern "C" __declspec(dllexport) void CALLBACK DaemonW(HWND hwnd, HINSTANCE hinst, LPWSTR lpszCmdLine, int nCmdShow) {
    (void)hwnd;
    (void)nCmdShow;
    char cmd_a[256] = {};
    if (lpszCmdLine != nullptr && lpszCmdLine[0] != L'\0') {
        WideCharToMultiByte(CP_ACP, 0, lpszCmdLine, -1, cmd_a, static_cast<int>(sizeof(cmd_a)), nullptr, nullptr);
    }
    display_commander::mit::deamon::RunDaemonWatch(hinst, cmd_a);
}
