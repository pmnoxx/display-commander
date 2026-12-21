/*
 * dbghelp.dll proxy. Types follow dbghelp.h (Windows SDK); SymGetOmapBlockBase is not in the header (from the system DLL).
 * DWORD_PTR: DWORD on x86, but DWORD64 on x64, where the system DLL exports the *64 function under the old name.
 */

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <string>

static HMODULE g_dbghelp_module = nullptr;

static bool LoadRealDbghelp() {
    if (g_dbghelp_module != nullptr) return true;
    WCHAR system_path[MAX_PATH];
    if (GetSystemDirectoryW(system_path, MAX_PATH) == 0) return false;
    std::wstring path = std::wstring(system_path) + L"\\dbghelp.dll";
    g_dbghelp_module = LoadLibraryW(path.c_str());
    return g_dbghelp_module != nullptr;
}

extern "C" BOOL WINAPI DbgHelpCreateUserDump(LPCSTR p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "DbgHelpCreateUserDump") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI DbgHelpCreateUserDumpW(LPCWSTR p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "DbgHelpCreateUserDumpW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI EnumDirTree(HANDLE p0, PCSTR p1, PCSTR p2, PSTR p3, LPVOID p4, PVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumDirTree") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI EnumDirTreeW(HANDLE p0, PCWSTR p1, PCWSTR p2, PWSTR p3, LPVOID p4, PVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumDirTreeW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI EnumerateLoadedModules64(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModules64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI EnumerateLoadedModules(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModules") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesEx(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesW64(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesExW(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesExW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" LPVOID WINAPI ExtensionApiVersion(void) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(void);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ExtensionApiVersion") : nullptr);
    if (!fn) return 0;
    return fn();
}

extern "C" HANDLE WINAPI FindDebugInfoFile(PCSTR p0, PCSTR p1, PSTR p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" HANDLE WINAPI FindDebugInfoFileEx(PCSTR p0, PCSTR p1, PSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFileEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI FindDebugInfoFileExW(PCWSTR p0, PCWSTR p1, PWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFileExW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI FindExecutableImage(PCSTR p0, PCSTR p1, PSTR p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImage") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" HANDLE WINAPI FindExecutableImageEx(PCSTR p0, PCSTR p1, PSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImageEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI FindExecutableImageExW(PCWSTR p0, PCWSTR p1, PWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImageExW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI FindFileInPath(HANDLE p0, PCSTR p1, PCSTR p2, PVOID p3, DWORD p4, DWORD p5, DWORD p6, PSTR p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PVOID, DWORD, DWORD, DWORD, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindFileInPath") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI FindFileInSearchPath(HANDLE p0, PCSTR p1, PCSTR p2, DWORD p3, DWORD p4, DWORD p5, PSTR p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, DWORD, DWORD, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindFileInSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" DWORD WINAPI GetTimestampForLoadedLibrary(HMODULE p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HMODULE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "GetTimestampForLoadedLibrary") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" PVOID WINAPI ImageDirectoryEntryToData(PVOID p0, BOOLEAN p1, USHORT p2, PULONG p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(PVOID, BOOLEAN, USHORT, PULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageDirectoryEntryToData") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" PVOID WINAPI ImageDirectoryEntryToDataEx(PVOID p0, BOOLEAN p1, USHORT p2, PULONG p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(PVOID, BOOLEAN, USHORT, PULONG, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageDirectoryEntryToDataEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" LPVOID WINAPI ImageNtHeader(PVOID p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageNtHeader") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" LPVOID WINAPI ImageRvaToSection(LPVOID p0, PVOID p1, ULONG p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(LPVOID, PVOID, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageRvaToSection") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" PVOID WINAPI ImageRvaToVa(LPVOID p0, PVOID p1, ULONG p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(LPVOID, PVOID, ULONG, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageRvaToVa") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" LPVOID WINAPI ImagehlpApiVersion(void) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(void);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImagehlpApiVersion") : nullptr);
    if (!fn) return 0;
    return fn();
}

extern "C" LPVOID WINAPI ImagehlpApiVersionEx(LPVOID p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImagehlpApiVersionEx") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI MakeSureDirectoryPathExists(PCSTR p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MakeSureDirectoryPathExists") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI MiniDumpReadDumpStream(PVOID p0, ULONG p1, LPVOID p2, LPVOID p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, ULONG, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MiniDumpReadDumpStream") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI MiniDumpWriteDump(HANDLE p0, DWORD p1, HANDLE p2, DWORD p3, LPVOID p4, LPVOID p5, LPVOID p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD, HANDLE, DWORD, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MiniDumpWriteDump") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI SearchTreeForFile(PCSTR p0, PCSTR p1, PSTR p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SearchTreeForFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SearchTreeForFileW(PCWSTR p0, PCWSTR p1, PWSTR p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SearchTreeForFileW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI StackWalk64(DWORD p0, HANDLE p1, HANDLE p2, LPVOID p3, PVOID p4, LPVOID p5, LPVOID p6, LPVOID p7, LPVOID p8) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalk64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

extern "C" BOOL WINAPI StackWalk(DWORD p0, HANDLE p1, HANDLE p2, LPVOID p3, PVOID p4, LPVOID p5, LPVOID p6, LPVOID p7, LPVOID p8) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalk") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

extern "C" BOOL WINAPI StackWalkEx(DWORD p0, HANDLE p1, HANDLE p2, LPVOID p3, PVOID p4, LPVOID p5, LPVOID p6, LPVOID p7, LPVOID p8, DWORD p9) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalkEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

extern "C" BOOL WINAPI SymAddSourceStream(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, size_t p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStream") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymAddSourceStreamA(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, size_t p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStreamA") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymAddSourceStreamW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, size_t p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStreamW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymAddSymbol(HANDLE p0, ULONG64 p1, PCSTR p2, DWORD64 p3, DWORD p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD64, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSymbol") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymAddSymbolW(HANDLE p0, ULONG64 p1, PCWSTR p2, DWORD64 p3, DWORD p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD64, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSymbolW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" DWORD WINAPI SymAddrIncludeInlineTrace(HANDLE p0, DWORD64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddrIncludeInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymCleanup(HANDLE p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymCleanup") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" DWORD WINAPI SymCompareInlineTrace(HANDLE p0, DWORD64 p1, DWORD p2, DWORD64 p3, DWORD64 p4, DWORD64 p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HANDLE, DWORD64, DWORD, DWORD64, DWORD64, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymCompareInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymDeleteSymbol(HANDLE p0, ULONG64 p1, PCSTR p2, DWORD64 p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymDeleteSymbol") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymDeleteSymbolW(HANDLE p0, ULONG64 p1, PCWSTR p2, DWORD64 p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymDeleteSymbolW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumLines(HANDLE p0, ULONG64 p1, PCSTR p2, PCSTR p3, LPVOID p4, PVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumLines") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymEnumLinesW(HANDLE p0, ULONG64 p1, PCWSTR p2, PCWSTR p3, LPVOID p4, PVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumLinesW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymEnumProcesses(LPVOID p0, PVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumProcesses") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymEnumSourceFileTokens(HANDLE p0, ULONG64 p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFileTokens") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymEnumSourceFiles(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFiles") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumSourceFilesW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFilesW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumSourceLines(HANDLE p0, ULONG64 p1, PCSTR p2, PCSTR p3, DWORD p4, DWORD p5, LPVOID p6, PVOID p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, DWORD, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceLines") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI SymEnumSourceLinesW(HANDLE p0, ULONG64 p1, PCWSTR p2, PCWSTR p3, DWORD p4, DWORD p5, LPVOID p6, PVOID p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, DWORD, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceLinesW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI SymEnumSym(HANDLE p0, ULONG64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSym") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumSymbols(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbols") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumSymbolsForAddr(HANDLE p0, DWORD64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsForAddr") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumSymbolsForAddrW(HANDLE p0, DWORD64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsForAddrW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumSymbolsW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumTypes(HANDLE p0, ULONG64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypes") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumTypesByName(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesByName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumTypesByNameW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesByNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymEnumTypesW(HANDLE p0, ULONG64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumerateModules64(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModules64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymEnumerateModules(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModules") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymEnumerateModulesW64(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModulesW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymEnumerateSymbols64(HANDLE p0, ULONG64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbols64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumerateSymbols(HANDLE p0, DWORD_PTR p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbols") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumerateSymbolsW(HANDLE p0, DWORD_PTR p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbolsW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymEnumerateSymbolsW64(HANDLE p0, ULONG64 p1, LPVOID p2, PVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbolsW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" HANDLE WINAPI SymFindDebugInfoFile(HANDLE p0, PCSTR p1, PSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindDebugInfoFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI SymFindDebugInfoFileW(HANDLE p0, PCWSTR p1, PWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindDebugInfoFileW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI SymFindExecutableImage(HANDLE p0, PCSTR p1, PSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindExecutableImage") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" HANDLE WINAPI SymFindExecutableImageW(HANDLE p0, PCWSTR p1, PWSTR p2, LPVOID p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindExecutableImageW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymFindFileInPath(HANDLE p0, PCSTR p1, PCSTR p2, PVOID p3, DWORD p4, DWORD p5, DWORD p6, PSTR p7, LPVOID p8, PVOID p9) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PVOID, DWORD, DWORD, DWORD, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindFileInPath") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

extern "C" BOOL WINAPI SymFindFileInPathW(HANDLE p0, PCWSTR p1, PCWSTR p2, PVOID p3, DWORD p4, DWORD p5, DWORD p6, PWSTR p7, LPVOID p8, PVOID p9) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PVOID, DWORD, DWORD, DWORD, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindFileInPathW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

extern "C" BOOL WINAPI SymFromAddr(HANDLE p0, DWORD64 p1, PDWORD64 p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymFromAddrW(HANDLE p0, DWORD64 p1, PDWORD64 p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromAddrW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymFromIndex(HANDLE p0, ULONG64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromIndex") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymFromIndexW(HANDLE p0, ULONG64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromIndexW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymFromInlineContext(HANDLE p0, DWORD64 p1, ULONG p2, PDWORD64 p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymFromInlineContextW(HANDLE p0, DWORD64 p1, ULONG p2, PDWORD64 p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromInlineContextW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymFromName(HANDLE p0, PCSTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymFromNameW(HANDLE p0, PCWSTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymFromToken(HANDLE p0, DWORD64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromToken") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymFromTokenW(HANDLE p0, DWORD64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" PVOID WINAPI SymFunctionTableAccess64(HANDLE p0, DWORD64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" PVOID WINAPI SymFunctionTableAccess(HANDLE p0, DWORD_PTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" ULONG WINAPI SymGetFileLineOffsets64(HANDLE p0, PCSTR p1, PCSTR p2, PDWORD64 p3, ULONG p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef ULONG (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PDWORD64, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetFileLineOffsets64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" LPVOID WINAPI SymGetHomeDirectory(DWORD p0, PSTR p1, size_t p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(DWORD, PSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetHomeDirectory") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" PWSTR WINAPI SymGetHomeDirectoryW(DWORD p0, PWSTR p1, size_t p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef PWSTR (WINAPI *PFN)(DWORD, PWSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetHomeDirectoryW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetExtendedOption(DWORD p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetExtendedOption") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI SymGetLineFromAddr64(HANDLE p0, DWORD64 p1, PDWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddr64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetLineFromAddr(HANDLE p0, DWORD_PTR p1, PDWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetLineFromAddrW(HANDLE p0, DWORD p1, PDWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddrW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetLineFromAddrW64(HANDLE p0, DWORD64 p1, PDWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddrW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContext(HANDLE p0, DWORD64 p1, ULONG p2, DWORD64 p3, PDWORD p4, LPVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContextW(HANDLE p0, DWORD64 p1, ULONG p2, DWORD64 p3, PDWORD p4, LPVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromInlineContextW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetLineFromName64(HANDLE p0, PCSTR p1, PCSTR p2, DWORD p3, LPVOID p4, LPVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromName64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetLineFromName(HANDLE p0, PCSTR p1, PCSTR p2, DWORD p3, LPVOID p4, LPVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetLineFromNameW64(HANDLE p0, PCWSTR p1, PCWSTR p2, DWORD p3, LPVOID p4, LPVOID p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromNameW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetLineNext64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNext64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetLineNext(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetLineNextW64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNextW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetLinePrev64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrev64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetLinePrev(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrev") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetLinePrevW64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrevW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" DWORD64 WINAPI SymGetModuleBase64(HANDLE p0, DWORD64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleBase64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" DWORD_PTR WINAPI SymGetModuleBase(HANDLE p0, DWORD_PTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD_PTR (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleBase") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetModuleInfo64(HANDLE p0, DWORD64 p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfo64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetModuleInfo(HANDLE p0, DWORD_PTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfo") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetModuleInfoW64(HANDLE p0, DWORD64 p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfoW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetModuleInfoW(HANDLE p0, DWORD_PTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfoW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetOmapBlockBase(HANDLE p0, DWORD64 p1, PDWORD64 p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetOmapBlockBase") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" DWORD WINAPI SymGetOptions(void) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(void);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetOptions") : nullptr);
    if (!fn) return 0;
    return fn();
}

extern "C" BOOL WINAPI SymGetScope(HANDLE p0, ULONG64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetScope") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetScopeW(HANDLE p0, ULONG64 p1, DWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetScopeW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetSearchPath(HANDLE p0, PSTR p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetSearchPathW(HANDLE p0, PWSTR p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSearchPathW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetSourceFile(HANDLE p0, ULONG64 p1, PCSTR p2, PCSTR p3, PSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSourceFileFromToken(HANDLE p0, PVOID p1, PCSTR p2, PSTR p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromToken") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenW(HANDLE p0, PVOID p1, PCWSTR p2, PWSTR p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymGetSourceFileToken(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileToken") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, LPVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymGetSourceFileW(HANDLE p0, ULONG64 p1, PCWSTR p2, PCWSTR p3, PWSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSourceVarFromToken(HANDLE p0, PVOID p1, PCSTR p2, PCSTR p3, PSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceVarFromToken") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSourceVarFromTokenW(HANDLE p0, PVOID p1, PCWSTR p2, PCWSTR p3, PWSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceVarFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSymFromAddr64(HANDLE p0, DWORD64 p1, PDWORD64 p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromAddr64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetSymFromAddr(HANDLE p0, DWORD_PTR p1, PDWORD p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetSymFromName64(HANDLE p0, PCSTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromName64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetSymFromName(HANDLE p0, PCSTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetSymNext64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymNext64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetSymNext(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymNext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetSymPrev64(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymPrev64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetSymPrev(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymPrev") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymGetSymbolFile(HANDLE p0, PCSTR p1, PCSTR p2, DWORD p3, PSTR p4, size_t p5, PSTR p6, size_t p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, PSTR, size_t, PSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymbolFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI SymGetSymbolFileW(HANDLE p0, PCWSTR p1, PCWSTR p2, DWORD p3, PWSTR p4, size_t p5, PWSTR p6, size_t p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD, PWSTR, size_t, PWSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymbolFileW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI SymGetTypeFromName(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeFromName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetTypeFromNameW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeFromNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetTypeInfo(HANDLE p0, DWORD64 p1, ULONG p2, DWORD p3, PVOID p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeInfo") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymGetTypeInfoEx(HANDLE p0, DWORD64 p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeInfoEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymGetUnwindInfo(HANDLE p0, DWORD64 p1, PVOID p2, PULONG p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PVOID, PULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetUnwindInfo") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymInitialize(HANDLE p0, PCSTR p1, BOOL p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymInitialize") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymInitializeW(HANDLE p0, PCWSTR p1, BOOL p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymInitializeW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" DWORD64 WINAPI SymLoadModule64(HANDLE p0, HANDLE p1, PCSTR p2, PCSTR p3, DWORD64 p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModule64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" DWORD_PTR WINAPI SymLoadModule(HANDLE p0, HANDLE p1, PCSTR p2, PCSTR p3, DWORD_PTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD_PTR (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD_PTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModule") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" DWORD64 WINAPI SymLoadModuleEx(HANDLE p0, HANDLE p1, PCSTR p2, PCSTR p3, DWORD64 p4, DWORD p5, LPVOID p6, DWORD p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD64, DWORD, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModuleEx") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" DWORD64 WINAPI SymLoadModuleExW(HANDLE p0, HANDLE p1, PCWSTR p2, PCWSTR p3, DWORD64 p4, DWORD p5, LPVOID p6, DWORD p7) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCWSTR, PCWSTR, DWORD64, DWORD, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModuleExW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7);
}

extern "C" BOOL WINAPI SymMatchFileName(PCSTR p0, PCSTR p1, LPVOID p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchFileName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymMatchFileNameW(PCWSTR p0, PCWSTR p1, LPVOID p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchFileNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymMatchStringA(PCSTR p0, PCSTR p1, BOOL p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchStringA") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymMatchString(PCSTR p0, PCSTR p1, BOOL p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchString") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymMatchStringW(PCWSTR p0, PCWSTR p1, BOOL p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchStringW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymNext(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymNext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymNextW(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymNextW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymPrev(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymPrev") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymPrevW(HANDLE p0, LPVOID p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymPrevW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymQueryInlineTrace(HANDLE p0, DWORD64 p1, DWORD p2, DWORD64 p3, DWORD64 p4, LPDWORD p5, LPDWORD p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, DWORD64, DWORD64, LPDWORD, LPDWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymQueryInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI SymRefreshModuleList(HANDLE p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRefreshModuleList") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI SymRegisterCallback64(HANDLE p0, LPVOID p1, ULONG64 p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallback64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymRegisterCallback(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallback") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymRegisterCallbackW64(HANDLE p0, LPVOID p1, ULONG64 p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallbackW64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymRegisterFunctionEntryCallback64(HANDLE p0, LPVOID p1, ULONG64 p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterFunctionEntryCallback64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymRegisterFunctionEntryCallback(HANDLE p0, LPVOID p1, PVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterFunctionEntryCallback") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSearch(HANDLE p0, ULONG64 p1, DWORD p2, DWORD p3, PCSTR p4, DWORD64 p5, LPVOID p6, PVOID p7, DWORD p8) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, DWORD, PCSTR, DWORD64, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSearch") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

extern "C" BOOL WINAPI SymSearchW(HANDLE p0, ULONG64 p1, DWORD p2, DWORD p3, PCWSTR p4, DWORD64 p5, LPVOID p6, PVOID p7, DWORD p8) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, DWORD, PCWSTR, DWORD64, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSearchW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8);
}

extern "C" BOOL WINAPI SymSetContext(HANDLE p0, LPVOID p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetContext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSetExtendedOption(DWORD p0, BOOL p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetExtendedOption") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" LPVOID WINAPI SymSetHomeDirectory(HANDLE p0, PCSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetHomeDirectory") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" PWSTR WINAPI SymSetHomeDirectoryW(HANDLE p0, PCWSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef PWSTR (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetHomeDirectoryW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" DWORD WINAPI SymSetOptions(DWORD p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetOptions") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI SymSetParentWindow(HWND p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HWND);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetParentWindow") : nullptr);
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI SymSetScopeFromAddr(HANDLE p0, ULONG64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymSetScopeFromIndex(HANDLE p0, ULONG64 p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromIndex") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSetScopeFromInlineContext(HANDLE p0, ULONG64 p1, ULONG p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSetSearchPath(HANDLE p0, PCSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymSetSearchPathW(HANDLE p0, PCWSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetSearchPathW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" PCSTR WINAPI SymSrvDeltaName(HANDLE p0, PCSTR p1, PCSTR p2, PCSTR p3, PCSTR p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvDeltaName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" PCWSTR WINAPI SymSrvDeltaNameW(HANDLE p0, PCWSTR p1, PCWSTR p2, PCWSTR p3, PCWSTR p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvDeltaNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexInfo(PCSTR p0, LPVOID p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexInfo") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexInfoW(PCWSTR p0, LPVOID p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexInfoW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexString(HANDLE p0, PCSTR p1, PCSTR p2, PSTR p3, size_t p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PSTR, size_t, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexString") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexStringW(HANDLE p0, PCWSTR p1, PCWSTR p2, PWSTR p3, size_t p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PWSTR, size_t, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexStringW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexes(PCSTR p0, LPVOID p1, PDWORD p2, PDWORD p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, LPVOID, PDWORD, PDWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexes") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexesW(PCWSTR p0, LPVOID p1, PDWORD p2, PDWORD p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, LPVOID, PDWORD, PDWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexesW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" PCSTR WINAPI SymSrvGetSupplement(HANDLE p0, PCSTR p1, PCSTR p2, PCSTR p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetSupplement") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" PCWSTR WINAPI SymSrvGetSupplementW(HANDLE p0, PCWSTR p1, PCWSTR p2, PCWSTR p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetSupplementW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymSrvIsStore(HANDLE p0, PCSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvIsStore") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymSrvIsStoreW(HANDLE p0, PCWSTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvIsStoreW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" PCSTR WINAPI SymSrvStoreFile(HANDLE p0, PCSTR p1, PCSTR p2, DWORD p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreFile") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" PCWSTR WINAPI SymSrvStoreFileW(HANDLE p0, PCWSTR p1, PCWSTR p2, DWORD p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreFileW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" PCSTR WINAPI SymSrvStoreSupplement(HANDLE p0, PCSTR p1, PCSTR p2, PCSTR p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreSupplement") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" PCWSTR WINAPI SymSrvStoreSupplementW(HANDLE p0, PCWSTR p1, PCWSTR p2, PCWSTR p3, DWORD p4) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreSupplementW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4);
}

extern "C" BOOL WINAPI SymSetSymWithAddr64(void) {
    return 0;
}

extern "C" BOOL WINAPI SymUnDName64(LPVOID p0, PSTR p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnDName64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymUnDName(LPVOID p0, PSTR p1, DWORD p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnDName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" BOOL WINAPI SymUnloadModule64(HANDLE p0, DWORD64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnloadModule64") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI SymUnloadModule(HANDLE p0, DWORD_PTR p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnloadModule") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" DWORD WINAPI UnDecorateSymbolName(PCSTR p0, PSTR p1, DWORD p2, DWORD p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(PCSTR, PSTR, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "UnDecorateSymbolName") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" DWORD WINAPI UnDecorateSymbolNameW(PCWSTR p0, PWSTR p1, DWORD p2, DWORD p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(PCWSTR, PWSTR, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "UnDecorateSymbolNameW") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" LONG WINAPI WinDbgExtensionDllInit(LPVOID p0, LONG p1, LONG p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef LONG (WINAPI *PFN)(LPVOID, LONG, LONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "WinDbgExtensionDllInit") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" LONG WINAPI wine_get_module_information(LONG p0, DWORD64 p1, LPVOID p2, LONG p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef LONG (WINAPI *PFN)(LONG, DWORD64, LPVOID, LONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "wine_get_module_information") : nullptr);
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" DWORD WINAPI GetSymLoadError() {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)();
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "GetSymLoadError");
    if (!fn) return 0;
    return fn();
}

extern "C" PVOID WINAPI MapDebugInformation(HANDLE p0, PCSTR p1, PCSTR p2, ULONG p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, ULONG);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "MapDebugInformation");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI RangeMapAddPeImageSections(PVOID p0, PCWSTR p1, PVOID p2, DWORD p3, DWORD64 p4, DWORD64 p5, DWORD p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, PCWSTR, PVOID, DWORD, DWORD64, DWORD64, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapAddPeImageSections");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" PVOID WINAPI RangeMapCreate() {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)();
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapCreate");
    if (!fn) return 0;
    return fn();
}

extern "C" void WINAPI RangeMapFree(PVOID p0) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapFree");
    if (!fn) return;
    fn(p0);
}

extern "C" BOOL WINAPI RangeMapRead(PVOID p0, DWORD64 p1, PVOID p2, DWORD p3, DWORD p4, PDWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64, PVOID, DWORD, DWORD, PDWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapRead");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI RangeMapRemove(PVOID p0, DWORD64 p1) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapRemove");
    if (!fn) return 0;
    return fn(p0, p1);
}

extern "C" BOOL WINAPI RangeMapWrite(PVOID p0, DWORD64 p1, PVOID p2, DWORD p3, DWORD p4, PDWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64, PVOID, DWORD, DWORD, PDWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapWrite");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" void WINAPI RemoveInvalidModuleList(HANDLE p0) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RemoveInvalidModuleList");
    if (!fn) return;
    fn(p0);
}

extern "C" BOOL WINAPI ReportSymbolLoadSummary(HANDLE p0, PCWSTR p1, LPVOID p2) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "ReportSymbolLoadSummary");
    if (!fn) return 0;
    return fn(p0, p1, p2);
}

extern "C" void WINAPI SetCheckUserInterruptShared(LPVOID p0) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SetCheckUserInterruptShared");
    if (!fn) return;
    fn(p0);
}

extern "C" void WINAPI SetSymLoadError(DWORD p0) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SetSymLoadError");
    if (!fn) return;
    fn(p0);
}

extern "C" BOOL WINAPI StackWalk2(DWORD p0, HANDLE p1, HANDLE p2, LPVOID p3, PVOID p4, LPVOID p5, LPVOID p6, LPVOID p7, LPVOID p8, LPVOID p9, DWORD p10) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID, LPVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "StackWalk2");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

extern "C" BOOL WINAPI SymEnumSymbolsEx(HANDLE p0, ULONG64 p1, PCSTR p2, LPVOID p3, PVOID p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymEnumSymbolsEx");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymEnumSymbolsExW(HANDLE p0, ULONG64 p1, PCWSTR p2, LPVOID p3, PVOID p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymEnumSymbolsExW");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" PVOID WINAPI SymFunctionTableAccess64AccessRoutines(HANDLE p0, DWORD64 p1, LPVOID p2, LPVOID p3) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess64AccessRoutines");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3);
}

extern "C" BOOL WINAPI SymGetOmaps(HANDLE p0, DWORD64 p1, PVOID* p2, PDWORD64 p3, PVOID* p4, PDWORD64 p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PVOID*, PDWORD64, PVOID*, PDWORD64);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetOmaps");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetParentWindow(HWND* p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HWND*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetParentWindow");
    if (!fn) return 0;
    return fn(p0);
}

extern "C" BOOL WINAPI SymGetSourceFileChecksum(HANDLE p0, ULONG64 p1, PCSTR p2, DWORD* p3, BYTE* p4, DWORD p5, DWORD* p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD*, BYTE*, DWORD, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileChecksum");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI SymGetSourceFileChecksumW(HANDLE p0, ULONG64 p1, PCWSTR p2, DWORD* p3, BYTE* p4, DWORD p5, DWORD* p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD*, BYTE*, DWORD, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileChecksumW");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenByTokenName(HANDLE p0, PVOID p1, PCSTR p2, PCSTR p3, PSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenByTokenName");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenByTokenNameW(HANDLE p0, PVOID p1, PCWSTR p2, PCWSTR p3, PWSTR p4, DWORD p5) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenByTokenNameW");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenByTokenName(HANDLE p0, ULONG64 p1, PCSTR p2, PCSTR p3, PCSTR p4, PVOID* p5, DWORD* p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, PCSTR, PVOID*, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenByTokenName");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenByTokenNameW(HANDLE p0, ULONG64 p1, PCWSTR p2, PCWSTR p3, PCWSTR p4, PVOID* p5, DWORD* p6) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, PCWSTR, PVOID*, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenByTokenNameW");
    if (!fn) return 0;
    return fn(p0, p1, p2, p3, p4, p5, p6);
}

extern "C" BOOL WINAPI UnmapDebugInformation(PVOID p0) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "UnmapDebugInformation");
    if (!fn) return 0;
    return fn(p0);
}
