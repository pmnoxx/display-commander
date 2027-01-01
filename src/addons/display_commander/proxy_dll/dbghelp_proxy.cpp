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

extern "C" BOOL WINAPI DbgHelpCreateUserDump(LPCSTR FileName, LPVOID Callback, PVOID UserData) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "DbgHelpCreateUserDump") : nullptr);
    if (!fn) return 0;
    return fn(FileName, Callback, UserData);
}

extern "C" BOOL WINAPI DbgHelpCreateUserDumpW(LPCWSTR FileName, LPVOID Callback, PVOID UserData) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "DbgHelpCreateUserDumpW") : nullptr);
    if (!fn) return 0;
    return fn(FileName, Callback, UserData);
}

extern "C" BOOL WINAPI EnumDirTree(HANDLE hProcess, PCSTR RootPath, PCSTR InputPathName, PSTR OutputPathBuffer, LPVOID cb, PVOID data) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumDirTree") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, RootPath, InputPathName, OutputPathBuffer, cb, data);
}

extern "C" BOOL WINAPI EnumDirTreeW(HANDLE hProcess, PCWSTR RootPath, PCWSTR InputPathName, PWSTR OutputPathBuffer, LPVOID cb, PVOID data) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumDirTreeW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, RootPath, InputPathName, OutputPathBuffer, cb, data);
}

extern "C" BOOL WINAPI EnumerateLoadedModules64(HANDLE hProcess, LPVOID EnumLoadedModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModules64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumLoadedModulesCallback, UserContext);
}

extern "C" BOOL WINAPI EnumerateLoadedModules(HANDLE hProcess, LPVOID EnumLoadedModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModules") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumLoadedModulesCallback, UserContext);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesEx(HANDLE hProcess, LPVOID EnumLoadedModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesEx") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumLoadedModulesCallback, UserContext);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesW64(HANDLE hProcess, LPVOID EnumLoadedModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumLoadedModulesCallback, UserContext);
}

extern "C" BOOL WINAPI EnumerateLoadedModulesExW(HANDLE hProcess, LPVOID EnumLoadedModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "EnumerateLoadedModulesExW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumLoadedModulesCallback, UserContext);
}

extern "C" LPVOID WINAPI ExtensionApiVersion(void) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(void);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ExtensionApiVersion") : nullptr);
    if (!fn) return 0;
    return fn();
}

extern "C" HANDLE WINAPI FindDebugInfoFile(PCSTR FileName, PCSTR SymbolPath, PSTR DebugFilePath) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFile") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, DebugFilePath);
}

extern "C" HANDLE WINAPI FindDebugInfoFileEx(PCSTR FileName, PCSTR SymbolPath, PSTR DebugFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFileEx") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, DebugFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI FindDebugInfoFileExW(PCWSTR FileName, PCWSTR SymbolPath, PWSTR DebugFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindDebugInfoFileExW") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, DebugFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI FindExecutableImage(PCSTR FileName, PCSTR SymbolPath, PSTR ImageFilePath) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImage") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, ImageFilePath);
}

extern "C" HANDLE WINAPI FindExecutableImageEx(PCSTR FileName, PCSTR SymbolPath, PSTR ImageFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCSTR, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImageEx") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, ImageFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI FindExecutableImageExW(PCWSTR FileName, PCWSTR SymbolPath, PWSTR ImageFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindExecutableImageExW") : nullptr);
    if (!fn) return 0;
    return fn(FileName, SymbolPath, ImageFilePath, Callback, CallerData);
}

extern "C" BOOL WINAPI FindFileInPath(HANDLE hprocess, PCSTR SearchPath, PCSTR FileName, PVOID id, DWORD two, DWORD three, DWORD flags, PSTR FilePath) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PVOID, DWORD, DWORD, DWORD, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindFileInPath") : nullptr);
    if (!fn) return 0;
    return fn(hprocess, SearchPath, FileName, id, two, three, flags, FilePath);
}

extern "C" BOOL WINAPI FindFileInSearchPath(HANDLE hprocess, PCSTR SearchPath, PCSTR FileName, DWORD one, DWORD two, DWORD three, PSTR FilePath) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, DWORD, DWORD, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "FindFileInSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(hprocess, SearchPath, FileName, one, two, three, FilePath);
}

extern "C" DWORD WINAPI GetTimestampForLoadedLibrary(HMODULE Module) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HMODULE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "GetTimestampForLoadedLibrary") : nullptr);
    if (!fn) return 0;
    return fn(Module);
}

extern "C" PVOID WINAPI ImageDirectoryEntryToData(PVOID Base, BOOLEAN MappedAsImage, USHORT DirectoryEntry, PULONG Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(PVOID, BOOLEAN, USHORT, PULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageDirectoryEntryToData") : nullptr);
    if (!fn) return 0;
    return fn(Base, MappedAsImage, DirectoryEntry, Size);
}

extern "C" PVOID WINAPI ImageDirectoryEntryToDataEx(PVOID Base, BOOLEAN MappedAsImage, USHORT DirectoryEntry, PULONG Size, LPVOID FoundHeader) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(PVOID, BOOLEAN, USHORT, PULONG, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageDirectoryEntryToDataEx") : nullptr);
    if (!fn) return 0;
    return fn(Base, MappedAsImage, DirectoryEntry, Size, FoundHeader);
}

extern "C" LPVOID WINAPI ImageNtHeader(PVOID Base) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageNtHeader") : nullptr);
    if (!fn) return 0;
    return fn(Base);
}

extern "C" LPVOID WINAPI ImageRvaToSection(LPVOID NtHeaders, PVOID Base, ULONG Rva) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(LPVOID, PVOID, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageRvaToSection") : nullptr);
    if (!fn) return 0;
    return fn(NtHeaders, Base, Rva);
}

extern "C" PVOID WINAPI ImageRvaToVa(LPVOID NtHeaders, PVOID Base, ULONG Rva, LPVOID LastRvaSection) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(LPVOID, PVOID, ULONG, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImageRvaToVa") : nullptr);
    if (!fn) return 0;
    return fn(NtHeaders, Base, Rva, LastRvaSection);
}

extern "C" LPVOID WINAPI ImagehlpApiVersion(void) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(void);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImagehlpApiVersion") : nullptr);
    if (!fn) return 0;
    return fn();
}

extern "C" LPVOID WINAPI ImagehlpApiVersionEx(LPVOID AppVersion) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "ImagehlpApiVersionEx") : nullptr);
    if (!fn) return 0;
    return fn(AppVersion);
}

extern "C" BOOL WINAPI MakeSureDirectoryPathExists(PCSTR DirPath) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MakeSureDirectoryPathExists") : nullptr);
    if (!fn) return 0;
    return fn(DirPath);
}

extern "C" BOOL WINAPI MiniDumpReadDumpStream(PVOID BaseOfDump, ULONG StreamNumber, LPVOID Dir, LPVOID StreamPointer, LPVOID StreamSize) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, ULONG, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MiniDumpReadDumpStream") : nullptr);
    if (!fn) return 0;
    return fn(BaseOfDump, StreamNumber, Dir, StreamPointer, StreamSize);
}

extern "C" BOOL WINAPI MiniDumpWriteDump(HANDLE hProcess, DWORD ProcessId, HANDLE hFile, DWORD DumpType, LPVOID ExceptionParam, LPVOID UserStreamParam, LPVOID CallbackParam) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD, HANDLE, DWORD, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "MiniDumpWriteDump") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ProcessId, hFile, DumpType, ExceptionParam, UserStreamParam, CallbackParam);
}

extern "C" BOOL WINAPI SearchTreeForFile(PCSTR RootPath, PCSTR InputPathName, PSTR OutputPathBuffer) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, PSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SearchTreeForFile") : nullptr);
    if (!fn) return 0;
    return fn(RootPath, InputPathName, OutputPathBuffer);
}

extern "C" BOOL WINAPI SearchTreeForFileW(PCWSTR RootPath, PCWSTR InputPathName, PWSTR OutputPathBuffer) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, PWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SearchTreeForFileW") : nullptr);
    if (!fn) return 0;
    return fn(RootPath, InputPathName, OutputPathBuffer);
}

extern "C" BOOL WINAPI StackWalk64(DWORD MachineType, HANDLE hProcess, HANDLE hThread, LPVOID StackFrame, PVOID ContextRecord, LPVOID ReadMemoryRoutine, LPVOID FunctionTableAccessRoutine, LPVOID GetModuleBaseRoutine, LPVOID TranslateAddress) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalk64") : nullptr);
    if (!fn) return 0;
    return fn(MachineType, hProcess, hThread, StackFrame, ContextRecord, ReadMemoryRoutine, FunctionTableAccessRoutine, GetModuleBaseRoutine, TranslateAddress);
}

extern "C" BOOL WINAPI StackWalk(DWORD MachineType, HANDLE hProcess, HANDLE hThread, LPVOID StackFrame, PVOID ContextRecord, LPVOID ReadMemoryRoutine, LPVOID FunctionTableAccessRoutine, LPVOID GetModuleBaseRoutine, LPVOID TranslateAddress) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalk") : nullptr);
    if (!fn) return 0;
    return fn(MachineType, hProcess, hThread, StackFrame, ContextRecord, ReadMemoryRoutine, FunctionTableAccessRoutine, GetModuleBaseRoutine, TranslateAddress);
}

extern "C" BOOL WINAPI StackWalkEx(DWORD MachineType, HANDLE hProcess, HANDLE hThread, LPVOID StackFrame, PVOID ContextRecord, LPVOID ReadMemoryRoutine, LPVOID FunctionTableAccessRoutine, LPVOID GetModuleBaseRoutine, LPVOID TranslateAddress, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "StackWalkEx") : nullptr);
    if (!fn) return 0;
    return fn(MachineType, hProcess, hThread, StackFrame, ContextRecord, ReadMemoryRoutine, FunctionTableAccessRoutine, GetModuleBaseRoutine, TranslateAddress, Flags);
}

extern "C" BOOL WINAPI SymAddSourceStream(HANDLE hProcess, ULONG64 Base, PCSTR StreamFile, LPVOID Buffer, size_t Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStream") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, StreamFile, Buffer, Size);
}

extern "C" BOOL WINAPI SymAddSourceStreamA(HANDLE hProcess, ULONG64 Base, PCSTR StreamFile, LPVOID Buffer, size_t Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStreamA") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, StreamFile, Buffer, Size);
}

extern "C" BOOL WINAPI SymAddSourceStreamW(HANDLE hProcess, ULONG64 Base, PCWSTR FileSpec, LPVOID Buffer, size_t Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSourceStreamW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, Buffer, Size);
}

extern "C" BOOL WINAPI SymAddSymbol(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR Name, DWORD64 Address, DWORD Size, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD64, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSymbol") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Address, Size, Flags);
}

extern "C" BOOL WINAPI SymAddSymbolW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR Name, DWORD64 Address, DWORD Size, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD64, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddSymbolW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Address, Size, Flags);
}

extern "C" DWORD WINAPI SymAddrIncludeInlineTrace(HANDLE hProcess, DWORD64 Address) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymAddrIncludeInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address);
}

extern "C" BOOL WINAPI SymCleanup(HANDLE hProcess) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymCleanup") : nullptr);
    if (!fn) return 0;
    return fn(hProcess);
}

extern "C" DWORD WINAPI SymCompareInlineTrace(HANDLE hProcess, DWORD64 Address1, DWORD InlineContext1, DWORD64 RetAddress1, DWORD64 Address2, DWORD64 RetAddress2) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HANDLE, DWORD64, DWORD, DWORD64, DWORD64, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymCompareInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address1, InlineContext1, RetAddress1, Address2, RetAddress2);
}

extern "C" BOOL WINAPI SymDeleteSymbol(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR Name, DWORD64 Address, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymDeleteSymbol") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Address, Flags);
}

extern "C" BOOL WINAPI SymDeleteSymbolW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR Name, DWORD64 Address, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymDeleteSymbolW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Address, Flags);
}

extern "C" BOOL WINAPI SymEnumLines(HANDLE hProcess, ULONG64 Base, PCSTR Obj, PCSTR File, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumLines") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumLinesW(HANDLE hProcess, ULONG64 Base, PCWSTR Obj, PCWSTR File, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumLinesW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumProcesses(LPVOID EnumProcessesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumProcesses") : nullptr);
    if (!fn) return 0;
    return fn(EnumProcessesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceFileTokens(HANDLE hProcess, ULONG64 Base, LPVOID Callback) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFileTokens") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Callback);
}

extern "C" BOOL WINAPI SymEnumSourceFiles(HANDLE hProcess, ULONG64 ModBase, PCSTR Mask, LPVOID cbSrcFiles, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFiles") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModBase, Mask, cbSrcFiles, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceFilesW(HANDLE hProcess, ULONG64 ModBase, PCWSTR Mask, LPVOID cbSrcFiles, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceFilesW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModBase, Mask, cbSrcFiles, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceLines(HANDLE hProcess, ULONG64 Base, PCSTR Obj, PCSTR File, DWORD Line, DWORD Flags, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, DWORD, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceLines") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, Line, Flags, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceLinesW(HANDLE hProcess, ULONG64 Base, PCWSTR Obj, PCWSTR File, DWORD Line, DWORD Flags, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, DWORD, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSourceLinesW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, Line, Flags, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSym(HANDLE hProcess, ULONG64 BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSym") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSymbols(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR Mask, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbols") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Mask, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSymbolsForAddr(HANDLE hProcess, DWORD64 Address, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsForAddr") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSymbolsForAddrW(HANDLE hProcess, DWORD64 Address, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsForAddrW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSymbolsW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR Mask, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumSymbolsW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Mask, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumTypes(HANDLE hProcess, ULONG64 BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypes") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumTypesByName(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR mask, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesByName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, mask, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumTypesByNameW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR mask, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesByNameW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, mask, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumTypesW(HANDLE hProcess, ULONG64 BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumTypesW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateModules64(HANDLE hProcess, LPVOID EnumModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModules64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumModulesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateModules(HANDLE hProcess, LPVOID EnumModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModules") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumModulesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateModulesW64(HANDLE hProcess, LPVOID EnumModulesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateModulesW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, EnumModulesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateSymbols64(HANDLE hProcess, ULONG64 BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbols64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateSymbols(HANDLE hProcess, DWORD_PTR BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbols") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateSymbolsW(HANDLE hProcess, DWORD_PTR BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbolsW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumerateSymbolsW64(HANDLE hProcess, ULONG64 BaseOfDll, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymEnumerateSymbolsW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, EnumSymbolsCallback, UserContext);
}

extern "C" HANDLE WINAPI SymFindDebugInfoFile(HANDLE hProcess, PCSTR FileName, PSTR DebugFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindDebugInfoFile") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, FileName, DebugFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI SymFindDebugInfoFileW(HANDLE hProcess, PCWSTR FileName, PWSTR DebugFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindDebugInfoFileW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, FileName, DebugFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI SymFindExecutableImage(HANDLE hProcess, PCSTR FileName, PSTR ImageFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCSTR, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindExecutableImage") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, FileName, ImageFilePath, Callback, CallerData);
}

extern "C" HANDLE WINAPI SymFindExecutableImageW(HANDLE hProcess, PCWSTR FileName, PWSTR ImageFilePath, LPVOID Callback, PVOID CallerData) {
    if (!LoadRealDbghelp()) return 0;
    typedef HANDLE (WINAPI *PFN)(HANDLE, PCWSTR, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindExecutableImageW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, FileName, ImageFilePath, Callback, CallerData);
}

extern "C" BOOL WINAPI SymFindFileInPath(HANDLE hprocess, PCSTR SearchPath, PCSTR FileName, PVOID id, DWORD two, DWORD three, DWORD flags, PSTR FoundFile, LPVOID callback, PVOID context) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PVOID, DWORD, DWORD, DWORD, PSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindFileInPath") : nullptr);
    if (!fn) return 0;
    return fn(hprocess, SearchPath, FileName, id, two, three, flags, FoundFile, callback, context);
}

extern "C" BOOL WINAPI SymFindFileInPathW(HANDLE hprocess, PCWSTR SearchPath, PCWSTR FileName, PVOID id, DWORD two, DWORD three, DWORD flags, PWSTR FoundFile, LPVOID callback, PVOID context) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PVOID, DWORD, DWORD, DWORD, PWSTR, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFindFileInPathW") : nullptr);
    if (!fn) return 0;
    return fn(hprocess, SearchPath, FileName, id, two, three, flags, FoundFile, callback, context);
}

extern "C" BOOL WINAPI SymFromAddr(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, Displacement, Symbol);
}

extern "C" BOOL WINAPI SymFromAddrW(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromAddrW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, Displacement, Symbol);
}

extern "C" BOOL WINAPI SymFromIndex(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromIndex") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, Symbol);
}

extern "C" BOOL WINAPI SymFromIndexW(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromIndexW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, Symbol);
}

extern "C" BOOL WINAPI SymFromInlineContext(HANDLE hProcess, DWORD64 Address, ULONG InlineContext, PDWORD64 Displacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, InlineContext, Displacement, Symbol);
}

extern "C" BOOL WINAPI SymFromInlineContextW(HANDLE hProcess, DWORD64 Address, ULONG InlineContext, PDWORD64 Displacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromInlineContextW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, InlineContext, Displacement, Symbol);
}

extern "C" BOOL WINAPI SymFromName(HANDLE hProcess, PCSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Name, Symbol);
}

extern "C" BOOL WINAPI SymFromNameW(HANDLE hProcess, PCWSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromNameW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Name, Symbol);
}

extern "C" BOOL WINAPI SymFromToken(HANDLE hProcess, DWORD64 Base, DWORD Token, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromToken") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Token, Symbol);
}

extern "C" BOOL WINAPI SymFromTokenW(HANDLE hProcess, DWORD64 Base, DWORD Token, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Token, Symbol);
}

extern "C" PVOID WINAPI SymFunctionTableAccess64(HANDLE hProcess, DWORD64 AddrBase) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, AddrBase);
}

extern "C" PVOID WINAPI SymFunctionTableAccess(HANDLE hProcess, DWORD_PTR AddrBase) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, AddrBase);
}

extern "C" ULONG WINAPI SymGetFileLineOffsets64(HANDLE hProcess, PCSTR ModuleName, PCSTR FileName, PDWORD64 Buffer, ULONG BufferLines) {
    if (!LoadRealDbghelp()) return 0;
    typedef ULONG (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PDWORD64, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetFileLineOffsets64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, Buffer, BufferLines);
}

extern "C" LPVOID WINAPI SymGetHomeDirectory(DWORD type, PSTR dir, size_t size) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(DWORD, PSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetHomeDirectory") : nullptr);
    if (!fn) return 0;
    return fn(type, dir, size);
}

extern "C" PWSTR WINAPI SymGetHomeDirectoryW(DWORD type, PWSTR dir, size_t size) {
    if (!LoadRealDbghelp()) return 0;
    typedef PWSTR (WINAPI *PFN)(DWORD, PWSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetHomeDirectoryW") : nullptr);
    if (!fn) return 0;
    return fn(type, dir, size);
}

extern "C" BOOL WINAPI SymGetExtendedOption(DWORD option) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetExtendedOption") : nullptr);
    if (!fn) return 0;
    return fn(option);
}

extern "C" BOOL WINAPI SymGetLineFromAddr64(HANDLE hProcess, DWORD64 qwAddr, PDWORD pdwDisplacement, LPVOID Line64) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddr64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr, pdwDisplacement, Line64);
}

extern "C" BOOL WINAPI SymGetLineFromAddr(HANDLE hProcess, DWORD_PTR dwAddr, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromAddrW(HANDLE hProcess, DWORD_PTR dwAddr, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddrW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromAddrW64(HANDLE hProcess, DWORD64 dwAddr, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromAddrW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContext(HANDLE hProcess, DWORD64 qwAddr, ULONG InlineContext, DWORD64 qwModuleBaseAddress, PDWORD pdwDisplacement, LPVOID Line64) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr, InlineContext, qwModuleBaseAddress, pdwDisplacement, Line64);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContextW(HANDLE hProcess, DWORD64 dwAddr, ULONG InlineContext, DWORD64 qwModuleBaseAddress, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromInlineContextW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, InlineContext, qwModuleBaseAddress, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromName64(HANDLE hProcess, PCSTR ModuleName, PCSTR FileName, DWORD dwLineNumber, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromName64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromName(HANDLE hProcess, PCSTR ModuleName, PCSTR FileName, DWORD dwLineNumber, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromNameW64(HANDLE hProcess, PCWSTR ModuleName, PCWSTR FileName, DWORD dwLineNumber, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineFromNameW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineNext64(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNext64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" BOOL WINAPI SymGetLineNext(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" BOOL WINAPI SymGetLineNextW64(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLineNextW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" BOOL WINAPI SymGetLinePrev64(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrev64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" BOOL WINAPI SymGetLinePrev(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrev") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" BOOL WINAPI SymGetLinePrevW64(HANDLE hProcess, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetLinePrevW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Line);
}

extern "C" DWORD64 WINAPI SymGetModuleBase64(HANDLE hProcess, DWORD64 qwAddr) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleBase64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr);
}

extern "C" DWORD_PTR WINAPI SymGetModuleBase(HANDLE hProcess, DWORD_PTR dwAddr) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD_PTR (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleBase") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr);
}

extern "C" BOOL WINAPI SymGetModuleInfo64(HANDLE hProcess, DWORD64 qwAddr, LPVOID ModuleInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfo64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr, ModuleInfo);
}

extern "C" BOOL WINAPI SymGetModuleInfo(HANDLE hProcess, DWORD_PTR dwAddr, LPVOID ModuleInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfo") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, ModuleInfo);
}

extern "C" BOOL WINAPI SymGetModuleInfoW64(HANDLE hProcess, DWORD64 qwAddr, LPVOID ModuleInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfoW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr, ModuleInfo);
}

extern "C" BOOL WINAPI SymGetModuleInfoW(HANDLE hProcess, DWORD_PTR dwAddr, LPVOID ModuleInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetModuleInfoW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, ModuleInfo);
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

extern "C" BOOL WINAPI SymGetScope(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetScope") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, Symbol);
}

extern "C" BOOL WINAPI SymGetScopeW(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetScopeW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, Symbol);
}

extern "C" BOOL WINAPI SymGetSearchPath(HANDLE hProcess, PSTR SearchPath, DWORD SearchPathLength) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SearchPath, SearchPathLength);
}

extern "C" BOOL WINAPI SymGetSearchPathW(HANDLE hProcess, PWSTR SearchPath, DWORD SearchPathLength) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSearchPathW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SearchPath, SearchPathLength);
}

extern "C" BOOL WINAPI SymGetSourceFile(HANDLE hProcess, ULONG64 Base, PCSTR Params, PCSTR FileSpec, PSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFile") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Params, FileSpec, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileFromToken(HANDLE hProcess, PVOID Token, PCSTR Params, PSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromToken") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Token, Params, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenW(HANDLE hProcess, PVOID Token, PCWSTR Params, PWSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Token, Params, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileToken(HANDLE hProcess, ULONG64 Base, PCSTR FileSpec, LPVOID Token, LPVOID Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileToken") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, Token, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenW(HANDLE hProcess, ULONG64 Base, PCWSTR FileSpec, LPVOID Token, LPVOID Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, Token, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileW(HANDLE hProcess, ULONG64 Base, PCWSTR Params, PCWSTR FileSpec, PWSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceFileW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Base, Params, FileSpec, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceVarFromToken(HANDLE hProcess, PVOID Token, PCSTR Params, PCSTR VarName, PSTR Value, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceVarFromToken") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Token, Params, VarName, Value, Size);
}

extern "C" BOOL WINAPI SymGetSourceVarFromTokenW(HANDLE hProcess, PVOID Token, PCWSTR Params, PCWSTR VarName, PWSTR Value, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSourceVarFromTokenW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Token, Params, VarName, Value, Size);
}

extern "C" BOOL WINAPI SymGetSymFromAddr64(HANDLE hProcess, DWORD64 qwAddr, PDWORD64 pdwDisplacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PDWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromAddr64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, qwAddr, pdwDisplacement, Symbol);
}

extern "C" BOOL WINAPI SymGetSymFromAddr(HANDLE hProcess, DWORD_PTR dwAddr, PDWORD pdwDisplacement, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, PDWORD, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dwAddr, pdwDisplacement, Symbol);
}

extern "C" BOOL WINAPI SymGetSymFromName64(HANDLE hProcess, PCSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromName64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Name, Symbol);
}

extern "C" BOOL WINAPI SymGetSymFromName(HANDLE hProcess, PCSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymFromName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Name, Symbol);
}

extern "C" BOOL WINAPI SymGetSymNext64(HANDLE hProcess, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymNext64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Symbol);
}

extern "C" BOOL WINAPI SymGetSymNext(HANDLE hProcess, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymNext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Symbol);
}

extern "C" BOOL WINAPI SymGetSymPrev64(HANDLE hProcess, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymPrev64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Symbol);
}

extern "C" BOOL WINAPI SymGetSymPrev(HANDLE hProcess, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymPrev") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Symbol);
}

extern "C" BOOL WINAPI SymGetSymbolFile(HANDLE hProcess, PCSTR SymPath, PCSTR ImageFile, DWORD Type, PSTR SymbolFile, size_t cSymbolFile, PSTR DbgFile, size_t cDbgFile) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, PSTR, size_t, PSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymbolFile") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, ImageFile, Type, SymbolFile, cSymbolFile, DbgFile, cDbgFile);
}

extern "C" BOOL WINAPI SymGetSymbolFileW(HANDLE hProcess, PCWSTR SymPath, PCWSTR ImageFile, DWORD Type, PWSTR SymbolFile, size_t cSymbolFile, PWSTR DbgFile, size_t cDbgFile) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD, PWSTR, size_t, PWSTR, size_t);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetSymbolFileW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, ImageFile, Type, SymbolFile, cSymbolFile, DbgFile, cDbgFile);
}

extern "C" BOOL WINAPI SymGetTypeFromName(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeFromName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Symbol);
}

extern "C" BOOL WINAPI SymGetTypeFromNameW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR Name, LPVOID Symbol) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeFromNameW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Name, Symbol);
}

extern "C" BOOL WINAPI SymGetTypeInfo(HANDLE hProcess, DWORD64 ModBase, ULONG TypeId, DWORD GetType, PVOID pInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, DWORD, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeInfo") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModBase, TypeId, GetType, pInfo);
}

extern "C" BOOL WINAPI SymGetTypeInfoEx(HANDLE hProcess, DWORD64 ModBase, LPVOID Params) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetTypeInfoEx") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, ModBase, Params);
}

extern "C" BOOL WINAPI SymGetUnwindInfo(HANDLE hProcess, DWORD64 Address, PVOID Buffer, PULONG Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PVOID, PULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymGetUnwindInfo") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, Buffer, Size);
}

extern "C" BOOL WINAPI SymInitialize(HANDLE hProcess, PCSTR UserSearchPath, BOOL fInvadeProcess) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymInitialize") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, UserSearchPath, fInvadeProcess);
}

extern "C" BOOL WINAPI SymInitializeW(HANDLE hProcess, PCWSTR UserSearchPath, BOOL fInvadeProcess) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymInitializeW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, UserSearchPath, fInvadeProcess);
}

extern "C" DWORD64 WINAPI SymLoadModule64(HANDLE hProcess, HANDLE hFile, PCSTR ImageName, PCSTR ModuleName, DWORD64 BaseOfDll, DWORD SizeOfDll) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModule64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, hFile, ImageName, ModuleName, BaseOfDll, SizeOfDll);
}

extern "C" DWORD_PTR WINAPI SymLoadModule(HANDLE hProcess, HANDLE hFile, PCSTR ImageName, PCSTR ModuleName, DWORD_PTR BaseOfDll, DWORD SizeOfDll) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD_PTR (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD_PTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModule") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, hFile, ImageName, ModuleName, BaseOfDll, SizeOfDll);
}

extern "C" DWORD64 WINAPI SymLoadModuleEx(HANDLE hProcess, HANDLE hFile, PCSTR ImageName, PCSTR ModuleName, DWORD64 BaseOfDll, DWORD DllSize, LPVOID Data, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCSTR, PCSTR, DWORD64, DWORD, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModuleEx") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, hFile, ImageName, ModuleName, BaseOfDll, DllSize, Data, Flags);
}

extern "C" DWORD64 WINAPI SymLoadModuleExW(HANDLE hProcess, HANDLE hFile, PCWSTR ImageName, PCWSTR ModuleName, DWORD64 BaseOfDll, DWORD DllSize, LPVOID Data, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD64 (WINAPI *PFN)(HANDLE, HANDLE, PCWSTR, PCWSTR, DWORD64, DWORD, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymLoadModuleExW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, hFile, ImageName, ModuleName, BaseOfDll, DllSize, Data, Flags);
}

extern "C" BOOL WINAPI SymMatchFileName(PCSTR FileName, PCSTR Match, LPVOID FileNameStop, LPVOID MatchStop) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchFileName") : nullptr);
    if (!fn) return 0;
    return fn(FileName, Match, FileNameStop, MatchStop);
}

extern "C" BOOL WINAPI SymMatchFileNameW(PCWSTR FileName, PCWSTR Match, LPVOID FileNameStop, LPVOID MatchStop) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchFileNameW") : nullptr);
    if (!fn) return 0;
    return fn(FileName, Match, FileNameStop, MatchStop);
}

extern "C" BOOL WINAPI SymMatchStringA(PCSTR string, PCSTR expression, BOOL fCase) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchStringA") : nullptr);
    if (!fn) return 0;
    return fn(string, expression, fCase);
}

extern "C" BOOL WINAPI SymMatchString(PCSTR string, PCSTR expression, BOOL fCase) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, PCSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchString") : nullptr);
    if (!fn) return 0;
    return fn(string, expression, fCase);
}

extern "C" BOOL WINAPI SymMatchStringW(PCWSTR string, PCWSTR expression, BOOL fCase) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, PCWSTR, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymMatchStringW") : nullptr);
    if (!fn) return 0;
    return fn(string, expression, fCase);
}

extern "C" BOOL WINAPI SymNext(HANDLE hProcess, LPVOID si) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymNext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, si);
}

extern "C" BOOL WINAPI SymNextW(HANDLE hProcess, LPVOID siw) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymNextW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, siw);
}

extern "C" BOOL WINAPI SymPrev(HANDLE hProcess, LPVOID si) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymPrev") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, si);
}

extern "C" BOOL WINAPI SymPrevW(HANDLE hProcess, LPVOID siw) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymPrevW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, siw);
}

extern "C" BOOL WINAPI SymQueryInlineTrace(HANDLE hProcess, DWORD64 StartAddress, DWORD StartContext, DWORD64 StartRetAddress, DWORD64 CurAddress, LPDWORD CurContext, LPDWORD CurFrameIndex) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, DWORD, DWORD64, DWORD64, LPDWORD, LPDWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymQueryInlineTrace") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, StartAddress, StartContext, StartRetAddress, CurAddress, CurContext, CurFrameIndex);
}

extern "C" BOOL WINAPI SymRefreshModuleList(HANDLE hProcess) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRefreshModuleList") : nullptr);
    if (!fn) return 0;
    return fn(hProcess);
}

extern "C" BOOL WINAPI SymRegisterCallback64(HANDLE hProcess, LPVOID CallbackFunction, ULONG64 UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallback64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, CallbackFunction, UserContext);
}

extern "C" BOOL WINAPI SymRegisterCallback(HANDLE hProcess, LPVOID CallbackFunction, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallback") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, CallbackFunction, UserContext);
}

extern "C" BOOL WINAPI SymRegisterCallbackW64(HANDLE hProcess, LPVOID CallbackFunction, ULONG64 UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterCallbackW64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, CallbackFunction, UserContext);
}

extern "C" BOOL WINAPI SymRegisterFunctionEntryCallback64(HANDLE hProcess, LPVOID CallbackFunction, ULONG64 UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterFunctionEntryCallback64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, CallbackFunction, UserContext);
}

extern "C" BOOL WINAPI SymRegisterFunctionEntryCallback(HANDLE hProcess, LPVOID CallbackFunction, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, PVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymRegisterFunctionEntryCallback") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, CallbackFunction, UserContext);
}

extern "C" BOOL WINAPI SymSearch(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, DWORD SymTag, PCSTR Mask, DWORD64 Address, LPVOID EnumSymbolsCallback, PVOID UserContext, DWORD Options) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, DWORD, PCSTR, DWORD64, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSearch") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, SymTag, Mask, Address, EnumSymbolsCallback, UserContext, Options);
}

extern "C" BOOL WINAPI SymSearchW(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index, DWORD SymTag, PCWSTR Mask, DWORD64 Address, LPVOID EnumSymbolsCallback, PVOID UserContext, DWORD Options) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD, DWORD, PCWSTR, DWORD64, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSearchW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index, SymTag, Mask, Address, EnumSymbolsCallback, UserContext, Options);
}

extern "C" BOOL WINAPI SymSetContext(HANDLE hProcess, LPVOID StackFrame, LPVOID Context) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetContext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, StackFrame, Context);
}

extern "C" BOOL WINAPI SymSetExtendedOption(DWORD option, BOOL value) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, BOOL);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetExtendedOption") : nullptr);
    if (!fn) return 0;
    return fn(option, value);
}

extern "C" LPVOID WINAPI SymSetHomeDirectory(HANDLE hProcess, PCSTR dir) {
    if (!LoadRealDbghelp()) return 0;
    typedef LPVOID (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetHomeDirectory") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dir);
}

extern "C" PWSTR WINAPI SymSetHomeDirectoryW(HANDLE hProcess, PCWSTR dir) {
    if (!LoadRealDbghelp()) return 0;
    typedef PWSTR (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetHomeDirectoryW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, dir);
}

extern "C" DWORD WINAPI SymSetOptions(DWORD SymOptions) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetOptions") : nullptr);
    if (!fn) return 0;
    return fn(SymOptions);
}

extern "C" BOOL WINAPI SymSetParentWindow(HWND hwnd) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HWND);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetParentWindow") : nullptr);
    if (!fn) return 0;
    return fn(hwnd);
}

extern "C" BOOL WINAPI SymSetScopeFromAddr(HANDLE hProcess, ULONG64 Address) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromAddr") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address);
}

extern "C" BOOL WINAPI SymSetScopeFromIndex(HANDLE hProcess, ULONG64 BaseOfDll, DWORD Index) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromIndex") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Index);
}

extern "C" BOOL WINAPI SymSetScopeFromInlineContext(HANDLE hProcess, ULONG64 Address, ULONG InlineContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, ULONG);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetScopeFromInlineContext") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, Address, InlineContext);
}

extern "C" BOOL WINAPI SymSetSearchPath(HANDLE hProcess, PCSTR SearchPath) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetSearchPath") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SearchPath);
}

extern "C" BOOL WINAPI SymSetSearchPathW(HANDLE hProcess, PCWSTR SearchPath) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSetSearchPathW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SearchPath);
}

extern "C" PCSTR WINAPI SymSrvDeltaName(HANDLE hProcess, PCSTR SymPath, PCSTR Type, PCSTR File1, PCSTR File2) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvDeltaName") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, Type, File1, File2);
}

extern "C" PCWSTR WINAPI SymSrvDeltaNameW(HANDLE hProcess, PCWSTR SymPath, PCWSTR Type, PCWSTR File1, PCWSTR File2) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvDeltaNameW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, Type, File1, File2);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexInfo(PCSTR File, LPVOID Info, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexInfo") : nullptr);
    if (!fn) return 0;
    return fn(File, Info, Flags);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexInfoW(PCWSTR File, LPVOID Info, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, LPVOID, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexInfoW") : nullptr);
    if (!fn) return 0;
    return fn(File, Info, Flags);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexString(HANDLE hProcess, PCSTR SrvPath, PCSTR File, PSTR Index, size_t Size, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PSTR, size_t, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexString") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SrvPath, File, Index, Size, Flags);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexStringW(HANDLE hProcess, PCWSTR SrvPath, PCWSTR File, PWSTR Index, size_t Size, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PWSTR, size_t, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexStringW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SrvPath, File, Index, Size, Flags);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexes(PCSTR File, LPVOID Id, PDWORD Val1, PDWORD Val2, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCSTR, LPVOID, PDWORD, PDWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexes") : nullptr);
    if (!fn) return 0;
    return fn(File, Id, Val1, Val2, Flags);
}

extern "C" BOOL WINAPI SymSrvGetFileIndexesW(PCWSTR File, LPVOID Id, PDWORD Val1, PDWORD Val2, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PCWSTR, LPVOID, PDWORD, PDWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetFileIndexesW") : nullptr);
    if (!fn) return 0;
    return fn(File, Id, Val1, Val2, Flags);
}

extern "C" PCSTR WINAPI SymSrvGetSupplement(HANDLE hProcess, PCSTR SymPath, PCSTR Node, PCSTR File) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetSupplement") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, Node, File);
}

extern "C" PCWSTR WINAPI SymSrvGetSupplementW(HANDLE hProcess, PCWSTR SymPath, PCWSTR Node, PCWSTR File) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvGetSupplementW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, Node, File);
}

extern "C" BOOL WINAPI SymSrvIsStore(HANDLE hProcess, PCSTR path) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvIsStore") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, path);
}

extern "C" BOOL WINAPI SymSrvIsStoreW(HANDLE hProcess, PCWSTR path) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvIsStoreW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, path);
}

extern "C" PCSTR WINAPI SymSrvStoreFile(HANDLE hProcess, PCSTR SrvPath, PCSTR File, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreFile") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SrvPath, File, Flags);
}

extern "C" PCWSTR WINAPI SymSrvStoreFileW(HANDLE hProcess, PCWSTR SrvPath, PCWSTR File, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreFileW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SrvPath, File, Flags);
}

extern "C" PCSTR WINAPI SymSrvStoreSupplement(HANDLE hProcess, PCSTR SrvPath, PCSTR Node, PCSTR File, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCSTR (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, PCSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreSupplement") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SrvPath, Node, File, Flags);
}

extern "C" PCWSTR WINAPI SymSrvStoreSupplementW(HANDLE hProcess, PCWSTR SymPath, PCWSTR Node, PCWSTR File, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef PCWSTR (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, PCWSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymSrvStoreSupplementW") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, SymPath, Node, File, Flags);
}

extern "C" BOOL WINAPI SymSetSymWithAddr64(void) {
    return 0;
}

extern "C" BOOL WINAPI SymUnDName64(LPVOID sym, PSTR UnDecName, DWORD UnDecNameLength) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnDName64") : nullptr);
    if (!fn) return 0;
    return fn(sym, UnDecName, UnDecNameLength);
}

extern "C" BOOL WINAPI SymUnDName(LPVOID sym, PSTR UnDecName, DWORD UnDecNameLength) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(LPVOID, PSTR, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnDName") : nullptr);
    if (!fn) return 0;
    return fn(sym, UnDecName, UnDecNameLength);
}

extern "C" BOOL WINAPI SymUnloadModule64(HANDLE hProcess, DWORD64 BaseOfDll) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnloadModule64") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll);
}

extern "C" BOOL WINAPI SymUnloadModule(HANDLE hProcess, DWORD_PTR BaseOfDll) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "SymUnloadModule") : nullptr);
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll);
}

extern "C" DWORD WINAPI UnDecorateSymbolName(PCSTR name, PSTR outputString, DWORD maxStringLength, DWORD flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(PCSTR, PSTR, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "UnDecorateSymbolName") : nullptr);
    if (!fn) return 0;
    return fn(name, outputString, maxStringLength, flags);
}

extern "C" DWORD WINAPI UnDecorateSymbolNameW(PCWSTR name, PWSTR outputString, DWORD maxStringLength, DWORD flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(PCWSTR, PWSTR, DWORD, DWORD);
    PFN fn = (PFN)(LoadRealDbghelp() ? GetProcAddress(g_dbghelp_module, "UnDecorateSymbolNameW") : nullptr);
    if (!fn) return 0;
    return fn(name, outputString, maxStringLength, flags);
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

extern "C" PVOID WINAPI MapDebugInformation(HANDLE FileHandle, PCSTR FileName, PCSTR SymbolPath, ULONG ImageBase) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, ULONG);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "MapDebugInformation");
    if (!fn) return 0;
    return fn(FileHandle, FileName, SymbolPath, ImageBase);
}

extern "C" BOOL WINAPI RangeMapAddPeImageSections(PVOID RmapHandle, PCWSTR ImageName, PVOID MappedImage, DWORD MappingBytes, DWORD64 ImageBase, DWORD64 UserTag, DWORD MappingFlags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, PCWSTR, PVOID, DWORD, DWORD64, DWORD64, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapAddPeImageSections");
    if (!fn) return 0;
    return fn(RmapHandle, ImageName, MappedImage, MappingBytes, ImageBase, UserTag, MappingFlags);
}

extern "C" PVOID WINAPI RangeMapCreate() {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)();
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapCreate");
    if (!fn) return 0;
    return fn();
}

extern "C" void WINAPI RangeMapFree(PVOID RmapHandle) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapFree");
    if (!fn) return;
    fn(RmapHandle);
}

extern "C" BOOL WINAPI RangeMapRead(PVOID RmapHandle, DWORD64 Offset, PVOID Buffer, DWORD RequestBytes, DWORD Flags, PDWORD DoneBytes) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64, PVOID, DWORD, DWORD, PDWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapRead");
    if (!fn) return 0;
    return fn(RmapHandle, Offset, Buffer, RequestBytes, Flags, DoneBytes);
}

extern "C" BOOL WINAPI RangeMapRemove(PVOID RmapHandle, DWORD64 UserTag) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapRemove");
    if (!fn) return 0;
    return fn(RmapHandle, UserTag);
}

extern "C" BOOL WINAPI RangeMapWrite(PVOID RmapHandle, DWORD64 Offset, PVOID Buffer, DWORD RequestBytes, DWORD Flags, PDWORD DoneBytes) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID, DWORD64, PVOID, DWORD, DWORD, PDWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RangeMapWrite");
    if (!fn) return 0;
    return fn(RmapHandle, Offset, Buffer, RequestBytes, Flags, DoneBytes);
}

extern "C" void WINAPI RemoveInvalidModuleList(HANDLE hProcess) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "RemoveInvalidModuleList");
    if (!fn) return;
    fn(hProcess);
}

extern "C" BOOL WINAPI ReportSymbolLoadSummary(HANDLE hProcess, PCWSTR pLoadModule, LPVOID pSymbolData) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "ReportSymbolLoadSummary");
    if (!fn) return 0;
    return fn(hProcess, pLoadModule, pSymbolData);
}

extern "C" void WINAPI SetCheckUserInterruptShared(LPVOID lpStartAddress) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SetCheckUserInterruptShared");
    if (!fn) return;
    fn(lpStartAddress);
}

extern "C" void WINAPI SetSymLoadError(DWORD error) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SetSymLoadError");
    if (!fn) return;
    fn(error);
}

extern "C" BOOL WINAPI StackWalk2(DWORD MachineType, HANDLE hProcess, HANDLE hThread, LPVOID StackFrame, PVOID ContextRecord, LPVOID ReadMemoryRoutine, LPVOID FunctionTableAccessRoutine, LPVOID GetModuleBaseRoutine, LPVOID TranslateAddress, LPVOID GetTargetAttributeValue, DWORD Flags) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, HANDLE, LPVOID, PVOID, LPVOID, LPVOID, LPVOID, LPVOID, LPVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "StackWalk2");
    if (!fn) return 0;
    return fn(MachineType, hProcess, hThread, StackFrame, ContextRecord, ReadMemoryRoutine, FunctionTableAccessRoutine, GetModuleBaseRoutine, TranslateAddress, GetTargetAttributeValue, Flags);
}

extern "C" BOOL WINAPI SymEnumSymbolsEx(HANDLE hProcess, ULONG64 BaseOfDll, PCSTR Mask, LPVOID EnumSymbolsCallback, PVOID UserContext, DWORD Options) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymEnumSymbolsEx");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Mask, EnumSymbolsCallback, UserContext, Options);
}

extern "C" BOOL WINAPI SymEnumSymbolsExW(HANDLE hProcess, ULONG64 BaseOfDll, PCWSTR Mask, LPVOID EnumSymbolsCallback, PVOID UserContext, DWORD Options) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, PVOID, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymEnumSymbolsExW");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, Mask, EnumSymbolsCallback, UserContext, Options);
}

extern "C" PVOID WINAPI SymFunctionTableAccess64AccessRoutines(HANDLE hProcess, DWORD64 AddrBase, LPVOID ReadMemoryRoutine, LPVOID GetModuleBaseRoutine) {
    if (!LoadRealDbghelp()) return 0;
    typedef PVOID (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymFunctionTableAccess64AccessRoutines");
    if (!fn) return 0;
    return fn(hProcess, AddrBase, ReadMemoryRoutine, GetModuleBaseRoutine);
}

extern "C" BOOL WINAPI SymGetOmaps(HANDLE hProcess, DWORD64 BaseOfDll, PVOID* OmapTo, PDWORD64 cOmapTo, PVOID* OmapFrom, PDWORD64 cOmapFrom) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, PVOID*, PDWORD64, PVOID*, PDWORD64);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetOmaps");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, OmapTo, cOmapTo, OmapFrom, cOmapFrom);
}

extern "C" BOOL WINAPI SymGetParentWindow(HWND* pHwnd) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HWND*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetParentWindow");
    if (!fn) return 0;
    return fn(pHwnd);
}

extern "C" BOOL WINAPI SymGetSourceFileChecksum(HANDLE hProcess, ULONG64 Base, PCSTR FileSpec, DWORD* pCheckSumType, BYTE* pChecksum, DWORD checksumSize, DWORD* pActualBytesWritten) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, DWORD*, BYTE*, DWORD, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileChecksum");
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, pCheckSumType, pChecksum, checksumSize, pActualBytesWritten);
}

extern "C" BOOL WINAPI SymGetSourceFileChecksumW(HANDLE hProcess, ULONG64 Base, PCWSTR FileSpec, DWORD* pCheckSumType, BYTE* pChecksum, DWORD checksumSize, DWORD* pActualBytesWritten) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, DWORD*, BYTE*, DWORD, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileChecksumW");
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, pCheckSumType, pChecksum, checksumSize, pActualBytesWritten);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenByTokenName(HANDLE hProcess, PVOID Token, PCSTR TokenName, PCSTR Params, PSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCSTR, PCSTR, PSTR, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenByTokenName");
    if (!fn) return 0;
    return fn(hProcess, Token, TokenName, Params, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileFromTokenByTokenNameW(HANDLE hProcess, PVOID Token, PCWSTR TokenName, PCWSTR Params, PWSTR FilePath, DWORD Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PVOID, PCWSTR, PCWSTR, PWSTR, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileFromTokenByTokenNameW");
    if (!fn) return 0;
    return fn(hProcess, Token, TokenName, Params, FilePath, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenByTokenName(HANDLE hProcess, ULONG64 Base, PCSTR FileSpec, PCSTR TokenName, PCSTR TokenParameters, PVOID* Token, DWORD* Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, PCSTR, PVOID*, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenByTokenName");
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, TokenName, TokenParameters, Token, Size);
}

extern "C" BOOL WINAPI SymGetSourceFileTokenByTokenNameW(HANDLE hProcess, ULONG64 Base, PCWSTR FileSpec, PCWSTR TokenName, PCWSTR TokenParameters, PVOID* Token, DWORD* Size) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, PCWSTR, PVOID*, DWORD*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetSourceFileTokenByTokenNameW");
    if (!fn) return 0;
    return fn(hProcess, Base, FileSpec, TokenName, TokenParameters, Token, Size);
}

extern "C" BOOL WINAPI UnmapDebugInformation(PVOID DebugInfo) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "UnmapDebugInformation");
    if (!fn) return 0;
    return fn(DebugInfo);
}

/*
 * Not in dbghelp.h: types from the public symbols of the system DLL (parameter names are ours). Used by dbgeng.dll and imagehlp.dll.
 * 1101-1120 have no name in the system DLL, except that x64 exports SymGetLine*Ex by name (x86: 1111-1114).
 */

extern "C" BOOL WINAPI SymEnumSourceLinesEx(HANDLE hProcess, ULONG64 Base, PCSTR Obj, PCSTR File, DWORD Line, LPVOID ToolPrefs, DWORD Flags, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, PCSTR, DWORD, LPVOID, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1101));
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, Line, ToolPrefs, Flags, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceLinesExW(HANDLE hProcess, ULONG64 Base, PCWSTR Obj, PCWSTR File, DWORD Line, LPVOID ToolPrefs, DWORD Flags, LPVOID EnumLinesCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, PCWSTR, DWORD, LPVOID, DWORD, LPVOID, PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1102));
    if (!fn) return 0;
    return fn(hProcess, Base, Obj, File, Line, ToolPrefs, Flags, EnumLinesCallback, UserContext);
}

extern "C" BOOL WINAPI SymGetLineFromAddrExW64(HANDLE hProcess, DWORD64 dwAddr, LPVOID ToolPrefs, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PDWORD, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1103));
    if (!fn) return 0;
    return fn(hProcess, dwAddr, ToolPrefs, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromNameExW64(HANDLE hProcess, PCWSTR ModuleName, PCWSTR FileName, DWORD dwLineNumber, LPVOID ToolPrefs, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCWSTR, PCWSTR, DWORD, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1104));
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, ToolPrefs, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineNextExW64(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1105));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLinePrevExW64(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1106));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLineFromAddrEx64(HANDLE hProcess, DWORD64 dwAddr, LPVOID ToolPrefs, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID, PDWORD, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1107));
    if (!fn) return 0;
    return fn(hProcess, dwAddr, ToolPrefs, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromNameEx64(HANDLE hProcess, PCSTR ModuleName, PCSTR FileName, DWORD dwLineNumber, LPVOID ToolPrefs, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1108));
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, ToolPrefs, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineNextEx64(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1109));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLinePrevEx64(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1110));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLineFromAddrEx(HANDLE hProcess, DWORD_PTR dwAddr, LPVOID ToolPrefs, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD_PTR, LPVOID, PDWORD, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, sizeof(void*) == 8 ? "SymGetLineFromAddrEx" : MAKEINTRESOURCEA(1111));
    if (!fn) return 0;
    return fn(hProcess, dwAddr, ToolPrefs, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromNameEx(HANDLE hProcess, PCSTR ModuleName, PCSTR FileName, DWORD dwLineNumber, LPVOID ToolPrefs, LPVOID plDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, PCSTR, PCSTR, DWORD, LPVOID, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, sizeof(void*) == 8 ? "SymGetLineFromNameEx" : MAKEINTRESOURCEA(1112));
    if (!fn) return 0;
    return fn(hProcess, ModuleName, FileName, dwLineNumber, ToolPrefs, plDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineNextEx(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, sizeof(void*) == 8 ? "SymGetLineNextEx" : MAKEINTRESOURCEA(1113));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLinePrevEx(HANDLE hProcess, LPVOID ToolPrefs, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, sizeof(void*) == 8 ? "SymGetLinePrevEx" : MAKEINTRESOURCEA(1114));
    if (!fn) return 0;
    return fn(hProcess, ToolPrefs, Line);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContextEx(HANDLE hProcess, DWORD64 qwAddr, ULONG InlineContext, LPVOID ToolPrefs, DWORD64 qwModuleBaseAddress, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, LPVOID, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1115));
    if (!fn) return 0;
    return fn(hProcess, qwAddr, InlineContext, ToolPrefs, qwModuleBaseAddress, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymGetLineFromInlineContextExW(HANDLE hProcess, DWORD64 qwAddr, ULONG InlineContext, LPVOID ToolPrefs, DWORD64 qwModuleBaseAddress, PDWORD pdwDisplacement, LPVOID Line) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, ULONG, LPVOID, DWORD64, PDWORD, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1116));
    if (!fn) return 0;
    return fn(hProcess, qwAddr, InlineContext, ToolPrefs, qwModuleBaseAddress, pdwDisplacement, Line);
}

extern "C" BOOL WINAPI SymEnumSourceFilesEx(HANDLE hProcess, ULONG64 ModBase, PCSTR Mask, LPVOID ToolPrefs, LPVOID cbSrcFiles, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCSTR, LPVOID, LPVOID, PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1117));
    if (!fn) return 0;
    return fn(hProcess, ModBase, Mask, ToolPrefs, cbSrcFiles, UserContext);
}

extern "C" BOOL WINAPI SymEnumSourceFilesExW(HANDLE hProcess, ULONG64 ModBase, PCWSTR Mask, LPVOID ToolPrefs, LPVOID cbSrcFiles, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, PCWSTR, LPVOID, LPVOID, PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1118));
    if (!fn) return 0;
    return fn(hProcess, ModBase, Mask, ToolPrefs, cbSrcFiles, UserContext);
}

extern "C" DWORD WINAPI SymFindNextMatchingInlineFrame(HANDLE hProcess, DWORD64 Address, DWORD InlineContext, LPINT pFrame) {
    if (!LoadRealDbghelp()) return 0;
    typedef DWORD (WINAPI *PFN)(HANDLE, DWORD64, DWORD, LPINT);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1119));
    if (!fn) return 0;
    return fn(hProcess, Address, InlineContext, pFrame);
}

extern "C" BOOL WINAPI SymEnumSymbolsForXfgHashW(HANDLE hProcess, ULONG64 BaseOfDll, ULONG64 XfgHash, LPVOID EnumSymbolsCallback, PVOID UserContext) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, ULONG64, ULONG64, LPVOID, PVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, MAKEINTRESOURCEA(1120));
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, XfgHash, EnumSymbolsCallback, UserContext);
}

extern "C" PWSTR WINAPI SymAllocDiaString(PCWSTR String) {
    if (!LoadRealDbghelp()) return 0;
    typedef PWSTR (WINAPI *PFN)(PCWSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymAllocDiaString");
    if (!fn) return 0;
    return fn(String);
}

extern "C" void WINAPI SymFreeDiaString(PWSTR String) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(PWSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymFreeDiaString");
    if (!fn) return;
    fn(String);
}

extern "C" BOOL WINAPI SymGetDiaSession(HANDLE hProcess, DWORD64 BaseOfDll, LPVOID* ppDiaSession) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetDiaSession");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, ppDiaSession);
}

extern "C" BOOL WINAPI SymGetDiaSource(HANDLE hProcess, DWORD64 BaseOfDll, LPVOID* ppDiaDataSource) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymGetDiaSource");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, ppDiaDataSource);
}

extern "C" BOOL WINAPI SymSetDiaSession(HANDLE hProcess, DWORD64 BaseOfDll, LPVOID pDiaSession) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, DWORD64, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymSetDiaSession");
    if (!fn) return 0;
    return fn(hProcess, BaseOfDll, pDiaSession);
}

extern "C" void WINAPI SymRegisterGetSourcePathPartCallback(LPVOID Callback, LPVOID* pPreviousCallback) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(LPVOID, LPVOID*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymRegisterGetSourcePathPartCallback");
    if (!fn) return;
    fn(Callback, pPreviousCallback);
}

extern "C" void WINAPI SymRegisterSourceFileUrlListCallback(LPVOID Callback, LPVOID* pPreviousCallback) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(LPVOID, LPVOID*);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymRegisterSourceFileUrlListCallback");
    if (!fn) return;
    fn(Callback, pPreviousCallback);
}

extern "C" BOOL WINAPI SymSetServiceManager(HANDLE hProcess, LPVOID pServiceManager) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "SymSetServiceManager");
    if (!fn) return 0;
    return fn(hProcess, pServiceManager);
}

extern "C" BOOL WINAPI dbghelp(HANDLE hProcess, LPVOID Request) {
    if (!LoadRealDbghelp()) return 0;
    typedef BOOL (WINAPI *PFN)(HANDLE, LPVOID);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "dbghelp");
    if (!fn) return 0;
    return fn(hProcess, Request);
}

/* Debugger extension commands: PWINDBG_EXTENSION_ROUTINE64 of wdbgexts.h. */

extern "C" void WINAPI block(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "block");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI chksym(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "chksym");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI dh(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "dh");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI fptr(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "fptr");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI homedir(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "homedir");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI inlinedbg(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "inlinedbg");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI itoldyouso(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "itoldyouso");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI lmi(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "lmi");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI lminfo(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "lminfo");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI lmsourcesinfo(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "lmsourcesinfo");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI omap(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "omap");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI optdbgdump(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "optdbgdump");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI optdbgdumpaddr(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "optdbgdumpaddr");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI srcfiles(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "srcfiles");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI stack_force_ebp(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "stack_force_ebp");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI stackdbg(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "stackdbg");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI sym(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "sym");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI vc7fpo(HANDLE hCurrentProcess, HANDLE hCurrentThread, ULONG64 dwCurrentPc, ULONG dwProcessor, PCSTR lpArgumentString) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(HANDLE, HANDLE, ULONG64, ULONG, PCSTR);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "vc7fpo");
    if (!fn) return;
    fn(hCurrentProcess, hCurrentThread, dwCurrentPc, dwProcessor, lpArgumentString);
}

extern "C" void WINAPI _EFN_DumpImage(ULONG64 ImageBase, DWORD Flags) {
    if (!LoadRealDbghelp()) return;
    typedef void (WINAPI *PFN)(ULONG64, DWORD);
    PFN fn = (PFN)GetProcAddress(g_dbghelp_module, "_EFN_DumpImage");
    if (!fn) return;
    fn(ImageBase, Flags);
}
