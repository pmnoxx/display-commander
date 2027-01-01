// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
// MinHook's hook.c, without the long wait for threads with a low priority and without a list of all threads of the PC.
#include <windows.h>
#include <tlhelp32.h>

// MinHook asks for the context of every thread it has suspended. Windows lets the thread itself answer, so one with a low priority
// has to wait for a free core first: on a busy PC about 2.4 s for each of the 32 threads that the graphics driver has just created.
static BOOL DcGetThreadContext(HANDLE thread, LPCONTEXT context) {
    const int priority = GetThreadPriority(thread);
    HANDLE raised = NULL;
    if (priority < THREAD_PRIORITY_NORMAL) {  // not THREAD_PRIORITY_ERROR_RETURN, which is large
        raised = OpenThread(THREAD_SET_INFORMATION, FALSE, GetThreadId(thread));
        if (raised != NULL) SetThreadPriority(raised, THREAD_PRIORITY_TIME_CRITICAL);
    }
    const BOOL result = GetThreadContext(thread, context);
    const DWORD error = GetLastError();
    if (raised != NULL) {
        SetThreadPriority(raised, priority);
        CloseHandle(raised);
    }
    SetLastError(error);
    return result;
}
#define GetThreadContext DcGetThreadContext

// MinHook lists the threads before it changes a function, and Toolhelp makes a list of every thread of the whole PC for that: 20 ms
// for each hook with 5000 threads. NtGetNextThread walks only the game's own. MinHook's lock is held while these run.
typedef LONG(NTAPI* DcNtGetNextThread_pfn)(HANDLE, HANDLE, ACCESS_MASK, ULONG, ULONG, PHANDLE);
static DcNtGetNextThread_pfn g_dcNextThread;  // NULL: Toolhelp, the function is missing or fails
static HANDLE g_dcThread;

static LONG DcNextThread(void) {
    HANDLE next = NULL;
    const LONG status = g_dcNextThread(GetCurrentProcess(), g_dcThread, THREAD_QUERY_LIMITED_INFORMATION, 0, 0, &next);
    if (g_dcThread != NULL) CloseHandle(g_dcThread);
    g_dcThread = status >= 0 ? next : NULL;
    return status;
}

static BOOL DcThreadEntry(LPTHREADENTRY32 entry) {
    entry->th32OwnerProcessID = GetCurrentProcessId();
    entry->th32ThreadID = GetThreadId(g_dcThread);
    return TRUE;
}

static HANDLE WINAPI DcCreateThreadSnapshot(DWORD flags, DWORD pid) {
    g_dcThread = NULL;
    g_dcNextThread = (DcNtGetNextThread_pfn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtGetNextThread");
    if (g_dcNextThread != NULL && DcNextThread() >= 0) {
        const HANDLE token = CreateEventW(NULL, TRUE, FALSE, NULL);  // only something for MinHook to close
        if (token != NULL) return token;
        CloseHandle(g_dcThread);
    }
    g_dcNextThread = NULL;
    return CreateToolhelp32Snapshot(flags, pid);
}

static BOOL WINAPI DcThread32First(HANDLE snapshot, LPTHREADENTRY32 entry) {
    return g_dcNextThread != NULL ? DcThreadEntry(entry) : Thread32First(snapshot, entry);
}

static BOOL WINAPI DcThread32Next(HANDLE snapshot, LPTHREADENTRY32 entry) {
    if (g_dcNextThread == NULL) return Thread32Next(snapshot, entry);
    const LONG status = DcNextThread();
    if (status >= 0) return DcThreadEntry(entry);
    SetLastError(status == (LONG)0x8000001A /* STATUS_NO_MORE_ENTRIES */ ? ERROR_NO_MORE_FILES : ERROR_GEN_FAILURE);
    return FALSE;
}
#define CreateToolhelp32Snapshot DcCreateThreadSnapshot
#define Thread32First DcThread32First
#define Thread32Next DcThread32Next

#include "hook.c"
