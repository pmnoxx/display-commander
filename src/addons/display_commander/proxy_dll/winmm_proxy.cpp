/*
 * winmm.dll proxy. Forwards all WinMM API calls to the system winmm.dll (or winmmHooked.dll).
 * Signatures from winmm_proxy.hpp (official Windows Multimedia API).
 * Reference: https://learn.microsoft.com/en-us/windows/win32/api/_multimedia/
 */

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

// Source Code <Display Commander>
#include "winmm_proxy.hpp"
#include "winmm_proxy_init.hpp"

// Libraries <standard C++>
#include <string>

static HMODULE g_winmm_module = nullptr;

static bool LoadRealWinMM() {
    if (g_winmm_module != nullptr) return true;
    HMODULE hSelf = GetModuleHandleW(L"winmm.dll");
    if (hSelf) {
        WCHAR self_path[MAX_PATH];
        if (GetModuleFileNameW(hSelf, self_path, MAX_PATH) != 0) {
            std::wstring dir(self_path);
            size_t last = dir.find_last_of(L"\\/");
            if (last != std::wstring::npos) dir.resize(last + 1);
            std::wstring hooked = dir + L"winmmHooked.dll";
            if (GetFileAttributesW(hooked.c_str()) != INVALID_FILE_ATTRIBUTES) {
                g_winmm_module = LoadLibraryW(hooked.c_str());
            }
        }
    }
    if (g_winmm_module == nullptr) {
        WCHAR system_path[MAX_PATH];
        if (GetSystemDirectoryW(system_path, MAX_PATH) != 0) {
            std::wstring path = std::wstring(system_path) + L"\\winmm.dll";
            g_winmm_module = LoadLibraryW(path.c_str());
        }
    }
    return g_winmm_module != nullptr;
}

void LoadRealWinMMFromDllMain() { (void)LoadRealWinMM(); }

extern "C" BOOL WINAPI PlaySoundA(LPCSTR pszSound, HMODULE hmod, DWORD fdwSound) {
    auto fn = (PFN_PlaySoundA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "PlaySoundA") : nullptr);
    return fn ? fn(pszSound, hmod, fdwSound) : FALSE;
}

extern "C" UINT WINAPI WINMM_3(void) {
    return 0;
}

extern "C" UINT WINAPI WINMM_4(void) {
    return 0;
}

/* 1-20 */
extern "C" LRESULT WINAPI CloseDriver(void* hDriver, LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_CloseDriver)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "CloseDriver") : nullptr);
    return fn ? fn(hDriver, lParam1, lParam2) : 0;
}
extern "C" LRESULT WINAPI DefDriverProc(DWORD_PTR dwDriverIdentifier, void* hdrvr, UINT uMsg,
                                        LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_DefDriverProc)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DefDriverProc") : nullptr);
    return fn ? fn(dwDriverIdentifier, hdrvr, uMsg, lParam1, lParam2) : 0;
}
extern "C" BOOL WINAPI DriverCallback(DWORD_PTR dwCallback, DWORD dwFlags, void* hDevice,
                                     DWORD dwMsg, DWORD_PTR dwUser, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    auto fn = (PFN_DriverCallback)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DriverCallback") : nullptr);
    return fn ? fn(dwCallback, dwFlags, hDevice, dwMsg, dwUser, dwParam1, dwParam2) : FALSE;
}
extern "C" LRESULT WINAPI DrvClose(void* hdrvr, LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_DrvClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvClose") : nullptr);
    return fn ? fn(hdrvr, lParam1, lParam2) : 0;
}
extern "C" LRESULT WINAPI DrvDefDriverProc(DWORD_PTR dwDriverIdentifier, void* hdrvr, UINT uMsg,
                                           LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_DrvDefDriverProc)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvDefDriverProc") : nullptr);
    return fn ? fn(dwDriverIdentifier, hdrvr, uMsg, lParam1, lParam2) : 0;
}
extern "C" HMODULE WINAPI DrvGetModuleHandle(void* hDriver) {
    auto fn = (PFN_DrvGetModuleHandle)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvGetModuleHandle") : nullptr);
    return fn ? fn(hDriver) : nullptr;
}
extern "C" LRESULT WINAPI DrvOpen(LPCWSTR szDriverName, LPCWSTR szSectionName, LPARAM lParam2) {
    auto fn = (PFN_DrvOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvOpen") : nullptr);
    return fn ? fn(szDriverName, szSectionName, lParam2) : 0;
}
extern "C" LRESULT WINAPI DrvOpenA(LPCSTR szDriverName, LPCSTR szSectionName, LPARAM lParam) {
    auto fn = (PFN_DrvOpenA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvOpenA") : nullptr);
    return fn ? fn(szDriverName, szSectionName, lParam) : 0;
}
extern "C" LRESULT WINAPI DrvSendMessage(void* hdrvr, UINT uMsg, LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_DrvSendMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "DrvSendMessage") : nullptr);
    return fn ? fn(hdrvr, uMsg, lParam1, lParam2) : 0;
}
extern "C" UINT WINAPI GetDriverFlags(void* hDriver) {
    auto fn = (PFN_GetDriverFlags)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "GetDriverFlags") : nullptr);
    return fn ? fn(hDriver) : 0;
}
extern "C" HMODULE WINAPI GetDriverModuleHandle(void* hDriver) {
    auto fn = (PFN_GetDriverModuleHandle)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "GetDriverModuleHandle") : nullptr);
    return fn ? fn(hDriver) : nullptr;
}
extern "C" void* WINAPI OpenDriver(LPCWSTR szDriverName, LPCWSTR szSectionName, LPARAM lParam2) {
    auto fn = (PFN_OpenDriver)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "OpenDriver") : nullptr);
    return fn ? fn(szDriverName, szSectionName, lParam2) : nullptr;
}
extern "C" void* WINAPI OpenDriverA(LPCSTR szDriverName, LPCSTR szSectionName, LPARAM lParam) {
    auto fn = (PFN_OpenDriverA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "OpenDriverA") : nullptr);
    return fn ? fn(szDriverName, szSectionName, lParam) : nullptr;
}
extern "C" BOOL WINAPI PlaySound(LPCWSTR pszSound, HMODULE hmod, DWORD fdwSound) {
    auto fn = (PFN_PlaySound)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "PlaySound") : nullptr);
    return fn ? fn(pszSound, hmod, fdwSound) : FALSE;
}
extern "C" BOOL WINAPI PlaySoundW(LPCWSTR pszSound, HMODULE hmod, DWORD fdwSound) {
    auto fn = (PFN_PlaySoundW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "PlaySoundW") : nullptr);
    return fn ? fn(pszSound, hmod, fdwSound) : FALSE;
}
extern "C" LRESULT WINAPI SendDriverMessage(void* hDriver, UINT message, LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_SendDriverMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "SendDriverMessage") : nullptr);
    return fn ? fn(hDriver, message, lParam1, lParam2) : 0;
}
extern "C" UINT WINAPI auxGetDevCapsA(UINT_PTR uDeviceID, LPVOID pac, UINT cbac) {
    auto fn = (PFN_auxGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxGetDevCapsA") : nullptr);
    return fn ? fn(uDeviceID, pac, cbac) : 0;
}
extern "C" UINT WINAPI auxGetDevCapsW(UINT_PTR uDeviceID, LPVOID pac, UINT cbac) {
    auto fn = (PFN_auxGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxGetDevCapsW") : nullptr);
    return fn ? fn(uDeviceID, pac, cbac) : 0;
}
extern "C" UINT WINAPI auxGetNumDevs(void) {
    auto fn = (PFN_auxGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}

/* 21-40 */
extern "C" UINT WINAPI auxGetVolume(UINT uDeviceID, LPDWORD pdwVolume) {
    auto fn = (PFN_auxGetVolume)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxGetVolume") : nullptr);
    return fn ? fn(uDeviceID, pdwVolume) : 0;
}
extern "C" DWORD WINAPI auxOutMessage(UINT uDeviceID, UINT uMsg, DWORD_PTR dw1, DWORD_PTR dw2) {
    auto fn = (PFN_auxOutMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxOutMessage") : nullptr);
    return fn ? fn(uDeviceID, uMsg, dw1, dw2) : 0;
}
extern "C" UINT WINAPI auxSetVolume(UINT uDeviceID, DWORD dwVolume) {
    auto fn = (PFN_auxSetVolume)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "auxSetVolume") : nullptr);
    return fn ? fn(uDeviceID, dwVolume) : 0;
}
extern "C" UINT WINAPI joyConfigChanged(DWORD dwFlags) {
    auto fn = (PFN_joyConfigChanged)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyConfigChanged") : nullptr);
    return fn ? fn(dwFlags) : 0;
}
extern "C" UINT WINAPI joyGetDevCapsA(UINT_PTR uJoyID, LPVOID pjc, UINT cbjc) {
    auto fn = (PFN_joyGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetDevCapsA") : nullptr);
    return fn ? fn(uJoyID, pjc, cbjc) : 0;
}
extern "C" UINT WINAPI joyGetDevCapsW(UINT_PTR uJoyID, LPVOID pjc, UINT cbjc) {
    auto fn = (PFN_joyGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetDevCapsW") : nullptr);
    return fn ? fn(uJoyID, pjc, cbjc) : 0;
}
extern "C" UINT WINAPI joyGetNumDevs(void) {
    auto fn = (PFN_joyGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" UINT WINAPI joyGetPos(UINT uJoyID, LPVOID pji) {
    auto fn = (PFN_joyGetPos)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetPos") : nullptr);
    return fn ? fn(uJoyID, pji) : 0;
}
extern "C" UINT WINAPI joyGetPosEx(UINT uJoyID, LPVOID pji) {
    auto fn = (PFN_joyGetPosEx)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetPosEx") : nullptr);
    return fn ? fn(uJoyID, pji) : 0;
}
extern "C" UINT WINAPI joyGetThreshold(UINT uJoyID, LPUINT puThreshold) {
    auto fn = (PFN_joyGetThreshold)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyGetThreshold") : nullptr);
    return fn ? fn(uJoyID, puThreshold) : 0;
}
extern "C" UINT WINAPI joyReleaseCapture(UINT uJoyID) {
    auto fn = (PFN_joyReleaseCapture)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joyReleaseCapture") : nullptr);
    return fn ? fn(uJoyID) : 0;
}
extern "C" UINT WINAPI joySetCapture(HWND hwnd, UINT uJoyID, UINT uPeriod, BOOL fChanged) {
    auto fn = (PFN_joySetCapture)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joySetCapture") : nullptr);
    return fn ? fn(hwnd, uJoyID, uPeriod, fChanged) : 0;
}
extern "C" UINT WINAPI joySetThreshold(UINT uJoyID, UINT uThreshold) {
    auto fn = (PFN_joySetThreshold)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "joySetThreshold") : nullptr);
    return fn ? fn(uJoyID, uThreshold) : 0;
}
extern "C" BOOL WINAPI mciDriverNotify(HWND hwndCallback, UINT wDeviceID, UINT uStatus) {
    auto fn = (PFN_mciDriverNotify)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciDriverNotify") : nullptr);
    return fn ? fn(hwndCallback, wDeviceID, uStatus) : 0;
}
extern "C" BOOL WINAPI mciDriverYield(UINT wDeviceID) {
    auto fn = (PFN_mciDriverYield)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciDriverYield") : nullptr);
    return fn ? fn(wDeviceID) : FALSE;
}
extern "C" BOOL WINAPI mciExecute(LPCSTR pszCommand) {
    auto fn = (PFN_mciExecute)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciExecute") : nullptr);
    return fn ? fn(pszCommand) : FALSE;
}
extern "C" UINT WINAPI mciFreeCommandResource(UINT wTable) {
    auto fn = (PFN_mciFreeCommandResource)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciFreeCommandResource") : nullptr);
    return fn ? fn(wTable) : 0;
}
extern "C" HTASK WINAPI mciGetCreatorTask(UINT mciId) {
    auto fn = (PFN_mciGetCreatorTask)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetCreatorTask") : nullptr);
    return fn ? fn(mciId) : nullptr;
}
extern "C" UINT WINAPI mciGetDeviceIDA(LPCSTR pszDevice) {
    auto fn = (PFN_mciGetDeviceIDA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetDeviceIDA") : nullptr);
    return fn ? fn(pszDevice) : 0;
}
extern "C" UINT WINAPI mciGetDeviceIDFromElementIDA(DWORD dwElementID, LPCSTR lpstrType) {
    auto fn = (PFN_mciGetDeviceIDFromElementIDA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetDeviceIDFromElementIDA") : nullptr);
    return fn ? fn(dwElementID, lpstrType) : 0;
}

/* 41-60 */
extern "C" UINT WINAPI mciGetDeviceIDFromElementIDW(DWORD dwElementID, LPCWSTR lpstrType) {
    auto fn = (PFN_mciGetDeviceIDFromElementIDW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetDeviceIDFromElementIDW") : nullptr);
    return fn ? fn(dwElementID, lpstrType) : 0;
}
extern "C" UINT WINAPI mciGetDeviceIDW(LPCWSTR pszDevice) {
    auto fn = (PFN_mciGetDeviceIDW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetDeviceIDW") : nullptr);
    return fn ? fn(pszDevice) : 0;
}
extern "C" DWORD_PTR WINAPI mciGetDriverData(UINT wDeviceID) {
    auto fn = (PFN_mciGetDriverData)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetDriverData") : nullptr);
    return fn ? fn(wDeviceID) : 0;
}
extern "C" BOOL WINAPI mciGetErrorStringA(DWORD mcierr, LPSTR pszText, UINT cchText) {
    auto fn = (PFN_mciGetErrorStringA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetErrorStringA") : nullptr);
    return fn ? fn(mcierr, pszText, cchText) : FALSE;
}
extern "C" BOOL WINAPI mciGetErrorStringW(DWORD mcierr, LPWSTR pszText, UINT cchText) {
    auto fn = (PFN_mciGetErrorStringW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetErrorStringW") : nullptr);
    return fn ? fn(mcierr, pszText, cchText) : FALSE;
}
extern "C" LPVOID WINAPI mciGetYieldProc(UINT mciId, LPDWORD pdwYieldData) {
    auto fn = (PFN_mciGetYieldProc)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciGetYieldProc") : nullptr);
    return fn ? fn(mciId, pdwYieldData) : nullptr;
}
extern "C" UINT WINAPI mciLoadCommandResource(HINSTANCE hInstance, LPCWSTR lpResName, UINT wType) {
    auto fn = (PFN_mciLoadCommandResource)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciLoadCommandResource") : nullptr);
    return fn ? fn(hInstance, lpResName, wType) : 0;
}
extern "C" UINT WINAPI mciSendCommandA(UINT mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    auto fn = (PFN_mciSendCommandA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSendCommandA") : nullptr);
    return fn ? fn(mciId, uMsg, dwParam1, dwParam2) : 0;
}
extern "C" UINT WINAPI mciSendCommandW(UINT mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    auto fn = (PFN_mciSendCommandW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSendCommandW") : nullptr);
    return fn ? fn(mciId, uMsg, dwParam1, dwParam2) : 0;
}
extern "C" UINT WINAPI mciSendStringA(LPCSTR lpstrCommand, LPSTR lpstrReturnString, UINT uReturnLength,
                                      HANDLE hwndCallback) {
    auto fn = (PFN_mciSendStringA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSendStringA") : nullptr);
    return fn ? fn(lpstrCommand, lpstrReturnString, uReturnLength, hwndCallback) : 0;
}
extern "C" UINT WINAPI mciSendStringW(LPCWSTR lpstrCommand, LPWSTR lpstrReturnString, UINT uReturnLength,
                                      HANDLE hwndCallback) {
    auto fn = (PFN_mciSendStringW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSendStringW") : nullptr);
    return fn ? fn(lpstrCommand, lpstrReturnString, uReturnLength, hwndCallback) : 0;
}
extern "C" UINT WINAPI mciSetDriverData(UINT wDeviceID, DWORD_PTR dwData) {
    auto fn = (PFN_mciSetDriverData)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSetDriverData") : nullptr);
    return fn ? fn(wDeviceID, dwData) : 0;
}
extern "C" UINT WINAPI mciSetYieldProc(UINT mciId, LPVOID fpYieldProc, DWORD dwYieldData) {
    auto fn = (PFN_mciSetYieldProc)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mciSetYieldProc") : nullptr);
    return fn ? fn(mciId, fpYieldProc, dwYieldData) : 0;
}
extern "C" UINT WINAPI midiConnect(void* hmi, void* hmo, LPVOID pReserved) {
    auto fn = (PFN_midiConnect)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiConnect") : nullptr);
    return fn ? fn(hmi, hmo, pReserved) : 0;
}
extern "C" UINT WINAPI midiDisconnect(void* hmi, void* hmo, LPVOID pReserved) {
    auto fn = (PFN_midiDisconnect)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiDisconnect") : nullptr);
    return fn ? fn(hmi, hmo, pReserved) : 0;
}
extern "C" UINT WINAPI midiInAddBuffer(void* hmi, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiInAddBuffer)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInAddBuffer") : nullptr);
    return fn ? fn(hmi, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiInClose(void* hmi) {
    auto fn = (PFN_midiInClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInClose") : nullptr);
    return fn ? fn(hmi) : 0;
}
extern "C" UINT WINAPI midiInGetDevCapsA(UINT_PTR uDeviceID, LPVOID pmic, UINT cbmic) {
    auto fn = (PFN_midiInGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetDevCapsA") : nullptr);
    return fn ? fn(uDeviceID, pmic, cbmic) : 0;
}
extern "C" UINT WINAPI midiInGetDevCapsW(UINT_PTR uDeviceID, LPVOID pmic, UINT cbmic) {
    auto fn = (PFN_midiInGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetDevCapsW") : nullptr);
    return fn ? fn(uDeviceID, pmic, cbmic) : 0;
}
extern "C" BOOL WINAPI midiInGetErrorTextA(UINT mmrError, LPSTR pszText, UINT cchText) {
    auto fn = (PFN_midiInGetErrorTextA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetErrorTextA") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}

/* 61-80 */
extern "C" BOOL WINAPI midiInGetErrorTextW(UINT mmrError, LPWSTR pszText, UINT cchText) {
    auto fn = (PFN_midiInGetErrorTextW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetErrorTextW") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" UINT WINAPI midiInGetID(void* hmi, LPUINT puDeviceID) {
    auto fn = (PFN_midiInGetID)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetID") : nullptr);
    return fn ? fn(hmi, puDeviceID) : 0;
}
extern "C" UINT WINAPI midiInGetNumDevs(void) {
    auto fn = (PFN_midiInGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" DWORD WINAPI midiInMessage(void* hmi, UINT uMsg, DWORD_PTR dw1, DWORD_PTR dw2) {
    auto fn = (PFN_midiInMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInMessage") : nullptr);
    return fn ? fn(hmi, uMsg, dw1, dw2) : 0;
}
extern "C" UINT WINAPI midiInOpen(void* phmi, UINT uDeviceID, DWORD_PTR dwCallback,
                                  DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_midiInOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInOpen") : nullptr);
    return fn ? fn(phmi, uDeviceID, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI midiInPrepareHeader(void* hmi, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiInPrepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInPrepareHeader") : nullptr);
    return fn ? fn(hmi, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiInReset(void* hmi) {
    auto fn = (PFN_midiInReset)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInReset") : nullptr);
    return fn ? fn(hmi) : 0;
}
extern "C" UINT WINAPI midiInStart(void* hmi) {
    auto fn = (PFN_midiInStart)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInStart") : nullptr);
    return fn ? fn(hmi) : 0;
}
extern "C" UINT WINAPI midiInStop(void* hmi) {
    auto fn = (PFN_midiInStop)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInStop") : nullptr);
    return fn ? fn(hmi) : 0;
}
extern "C" UINT WINAPI midiInUnprepareHeader(void* hmi, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiInUnprepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiInUnprepareHeader") : nullptr);
    return fn ? fn(hmi, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiOutCacheDrumPatches(void* hmo, UINT uPatch, LPVOID pwkya, UINT fuCache) {
    auto fn = (PFN_midiOutCacheDrumPatches)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutCacheDrumPatches") : nullptr);
    return fn ? fn(hmo, uPatch, pwkya, fuCache) : 0;
}
extern "C" UINT WINAPI midiOutCachePatches(void* hmo, UINT uBank, LPVOID pwpa, UINT fuCache) {
    auto fn = (PFN_midiOutCachePatches)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutCachePatches") : nullptr);
    return fn ? fn(hmo, uBank, pwpa, fuCache) : 0;
}
extern "C" UINT WINAPI midiOutClose(void* hmo) {
    auto fn = (PFN_midiOutClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutClose") : nullptr);
    return fn ? fn(hmo) : 0;
}
extern "C" UINT WINAPI midiOutGetDevCapsA(UINT_PTR uDeviceID, LPVOID pmoc, UINT cbmoc) {
    auto fn = (PFN_midiOutGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetDevCapsA") : nullptr);
    return fn ? fn(uDeviceID, pmoc, cbmoc) : 0;
}
extern "C" UINT WINAPI midiOutGetDevCapsW(UINT_PTR uDeviceID, LPVOID pmoc, UINT cbmoc) {
    auto fn = (PFN_midiOutGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetDevCapsW") : nullptr);
    return fn ? fn(uDeviceID, pmoc, cbmoc) : 0;
}
extern "C" BOOL WINAPI midiOutGetErrorTextA(UINT mmrError, LPSTR pszText, UINT cchText) {
    auto fn = (PFN_midiOutGetErrorTextA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetErrorTextA") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" BOOL WINAPI midiOutGetErrorTextW(UINT mmrError, LPWSTR pszText, UINT cchText) {
    auto fn = (PFN_midiOutGetErrorTextW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetErrorTextW") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" UINT WINAPI midiOutGetID(void* hmo, LPUINT puDeviceID) {
    auto fn = (PFN_midiOutGetID)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetID") : nullptr);
    return fn ? fn(hmo, puDeviceID) : 0;
}
extern "C" UINT WINAPI midiOutGetNumDevs(void) {
    auto fn = (PFN_midiOutGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" UINT WINAPI midiOutGetVolume(void* hmo, LPDWORD pdwVolume) {
    auto fn = (PFN_midiOutGetVolume)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutGetVolume") : nullptr);
    return fn ? fn(hmo, pdwVolume) : 0;
}

/* 81-100 */
extern "C" UINT WINAPI midiOutLongMsg(void* hmo, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiOutLongMsg)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutLongMsg") : nullptr);
    return fn ? fn(hmo, pmh, cbmh) : 0;
}
extern "C" DWORD WINAPI midiOutMessage(void* hmo, UINT uMsg, DWORD_PTR dw1, DWORD_PTR dw2) {
    auto fn = (PFN_midiOutMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutMessage") : nullptr);
    return fn ? fn(hmo, uMsg, dw1, dw2) : 0;
}
extern "C" UINT WINAPI midiOutOpen(void* phmo, UINT uDeviceID, DWORD_PTR dwCallback,
                                   DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_midiOutOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutOpen") : nullptr);
    return fn ? fn(phmo, uDeviceID, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI midiOutPrepareHeader(void* hmo, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiOutPrepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutPrepareHeader") : nullptr);
    return fn ? fn(hmo, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiOutReset(void* hmo) {
    auto fn = (PFN_midiOutReset)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutReset") : nullptr);
    return fn ? fn(hmo) : 0;
}
extern "C" UINT WINAPI midiOutSetVolume(void* hmo, DWORD dwVolume) {
    auto fn = (PFN_midiOutSetVolume)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutSetVolume") : nullptr);
    return fn ? fn(hmo, dwVolume) : 0;
}
extern "C" UINT WINAPI midiOutShortMsg(void* hmo, DWORD dwMsg) {
    auto fn = (PFN_midiOutShortMsg)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutShortMsg") : nullptr);
    return fn ? fn(hmo, dwMsg) : 0;
}
extern "C" UINT WINAPI midiOutUnprepareHeader(void* hmo, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiOutUnprepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiOutUnprepareHeader") : nullptr);
    return fn ? fn(hmo, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiStreamClose(void* hms) {
    auto fn = (PFN_midiStreamClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamClose") : nullptr);
    return fn ? fn(hms) : 0;
}
extern "C" UINT WINAPI midiStreamOpen(void* phms, PUINT puDeviceID, UINT cMidi,
                                      DWORD_PTR dwCallback, DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_midiStreamOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamOpen") : nullptr);
    return fn ? fn(phms, puDeviceID, cMidi, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI midiStreamOut(void* hms, LPVOID pmh, UINT cbmh) {
    auto fn = (PFN_midiStreamOut)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamOut") : nullptr);
    return fn ? fn(hms, pmh, cbmh) : 0;
}
extern "C" UINT WINAPI midiStreamPause(void* hms) {
    auto fn = (PFN_midiStreamPause)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamPause") : nullptr);
    return fn ? fn(hms) : 0;
}
extern "C" UINT WINAPI midiStreamPosition(void* hms, LPVOID lpmmt, UINT cbmmt) {
    auto fn = (PFN_midiStreamPosition)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamPosition") : nullptr);
    return fn ? fn(hms, lpmmt, cbmmt) : 0;
}
extern "C" UINT WINAPI midiStreamProperty(void* hms, LPVOID lppropdata, DWORD dwProperty) {
    auto fn = (PFN_midiStreamProperty)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamProperty") : nullptr);
    return fn ? fn(hms, lppropdata, dwProperty) : 0;
}
extern "C" UINT WINAPI midiStreamRestart(void* hms) {
    auto fn = (PFN_midiStreamRestart)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamRestart") : nullptr);
    return fn ? fn(hms) : 0;
}
extern "C" UINT WINAPI midiStreamStop(void* hms) {
    auto fn = (PFN_midiStreamStop)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "midiStreamStop") : nullptr);
    return fn ? fn(hms) : 0;
}
extern "C" UINT WINAPI mixerClose(void* hmx) {
    auto fn = (PFN_mixerClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerClose") : nullptr);
    return fn ? fn(hmx) : 0;
}
extern "C" UINT WINAPI mixerGetControlDetailsA(void* hmxobj, LPVOID pmxcd, DWORD fdwDetails) {
    auto fn = (PFN_mixerGetControlDetailsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetControlDetailsA") : nullptr);
    return fn ? fn(hmxobj, pmxcd, fdwDetails) : 0;
}
extern "C" UINT WINAPI mixerGetControlDetailsW(void* hmxobj, LPVOID pmxcd, DWORD fdwDetails) {
    auto fn = (PFN_mixerGetControlDetailsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetControlDetailsW") : nullptr);
    return fn ? fn(hmxobj, pmxcd, fdwDetails) : 0;
}
extern "C" UINT WINAPI mixerGetDevCapsA(UINT_PTR uMxId, LPVOID pmxcaps, UINT cbmxcaps) {
    auto fn = (PFN_mixerGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetDevCapsA") : nullptr);
    return fn ? fn(uMxId, pmxcaps, cbmxcaps) : 0;
}

/* 101-120 */
extern "C" UINT WINAPI mixerGetDevCapsW(UINT_PTR uMxId, LPVOID pmxcaps, UINT cbmxcaps) {
    auto fn = (PFN_mixerGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetDevCapsW") : nullptr);
    return fn ? fn(uMxId, pmxcaps, cbmxcaps) : 0;
}
extern "C" UINT WINAPI mixerGetID(void* hmxobj, PUINT puMxId, DWORD fdwId) {
    auto fn = (PFN_mixerGetID)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetID") : nullptr);
    return fn ? fn(hmxobj, puMxId, fdwId) : 0;
}
extern "C" UINT WINAPI mixerGetLineControlsA(void* hmxobj, LPVOID pmxlc, DWORD fdwControls) {
    auto fn = (PFN_mixerGetLineControlsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetLineControlsA") : nullptr);
    return fn ? fn(hmxobj, pmxlc, fdwControls) : 0;
}
extern "C" UINT WINAPI mixerGetLineControlsW(void* hmxobj, LPVOID pmxlc, DWORD fdwControls) {
    auto fn = (PFN_mixerGetLineControlsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetLineControlsW") : nullptr);
    return fn ? fn(hmxobj, pmxlc, fdwControls) : 0;
}
extern "C" UINT WINAPI mixerGetLineInfoA(void* hmxobj, LPVOID pmxl, DWORD fdwInfo) {
    auto fn = (PFN_mixerGetLineInfoA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetLineInfoA") : nullptr);
    return fn ? fn(hmxobj, pmxl, fdwInfo) : 0;
}
extern "C" UINT WINAPI mixerGetLineInfoW(void* hmxobj, LPVOID pmxl, DWORD fdwInfo) {
    auto fn = (PFN_mixerGetLineInfoW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetLineInfoW") : nullptr);
    return fn ? fn(hmxobj, pmxl, fdwInfo) : 0;
}
extern "C" UINT WINAPI mixerGetNumDevs(void) {
    auto fn = (PFN_mixerGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" DWORD WINAPI mixerMessage(void* hmx, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    auto fn = (PFN_mixerMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerMessage") : nullptr);
    return fn ? fn(hmx, uMsg, dwParam1, dwParam2) : 0;
}
extern "C" UINT WINAPI mixerOpen(void* phmx, UINT uMxId, DWORD_PTR dwCallback,
                                 DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_mixerOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerOpen") : nullptr);
    return fn ? fn(phmx, uMxId, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI mixerSetControlDetails(void* hmxobj, LPVOID pmxcd, DWORD fdwDetails) {
    auto fn = (PFN_mixerSetControlDetails)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mixerSetControlDetails") : nullptr);
    return fn ? fn(hmxobj, pmxcd, fdwDetails) : 0;
}
extern "C" DWORD WINAPI mmGetCurrentTask(void) {
    auto fn = (PFN_mmGetCurrentTask)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmGetCurrentTask") : nullptr);
    return fn ? fn() : 0;
}
extern "C" void WINAPI mmTaskBlock(DWORD h) {
    auto fn = (PFN_mmTaskBlock)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmTaskBlock") : nullptr);
    if (fn) fn(h);
}
extern "C" UINT WINAPI mmTaskCreate(LPVOID lpfn, HANDLE* lph, DWORD_PTR dwInst) {
    auto fn = (PFN_mmTaskCreate)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmTaskCreate") : nullptr);
    return fn ? fn(lpfn, lph, dwInst) : 0;
}
extern "C" BOOL WINAPI mmTaskSignal(DWORD h) {
    auto fn = (PFN_mmTaskSignal)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmTaskSignal") : nullptr);
    return fn ? fn(h) : 0;
}
extern "C" void WINAPI mmTaskYield(void) {
    auto fn = (PFN_mmTaskYield)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmTaskYield") : nullptr);
    if (fn) fn();
}
extern "C" UINT WINAPI mmioAdvance(void* hmmio, LPVOID pmmioinfo, UINT fuAdvance) {
    auto fn = (PFN_mmioAdvance)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioAdvance") : nullptr);
    return fn ? fn(hmmio, pmmioinfo, fuAdvance) : 0;
}
extern "C" UINT WINAPI mmioAscend(void* hmmio, LPVOID pmmcki, UINT fuAscend) {
    auto fn = (PFN_mmioAscend)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioAscend") : nullptr);
    return fn ? fn(hmmio, pmmcki, fuAscend) : 0;
}
extern "C" UINT WINAPI mmioClose(void* hmmio, UINT fuClose) {
    auto fn = (PFN_mmioClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioClose") : nullptr);
    return fn ? fn(hmmio, fuClose) : 0;
}
extern "C" UINT WINAPI mmioCreateChunk(void* hmmio, LPVOID pmmcki, UINT fuCreate) {
    auto fn = (PFN_mmioCreateChunk)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioCreateChunk") : nullptr);
    return fn ? fn(hmmio, pmmcki, fuCreate) : 0;
}
extern "C" UINT WINAPI mmioDescend(void* hmmio, LPVOID pmmcki, LPVOID pmmckiParent, UINT fuDescend) {
    auto fn = (PFN_mmioDescend)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioDescend") : nullptr);
    return fn ? fn(hmmio, pmmcki, pmmckiParent, fuDescend) : 0;
}

/* 121-140 */
extern "C" UINT WINAPI mmioFlush(void* hmmio, UINT fuFlush) {
    auto fn = (PFN_mmioFlush)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioFlush") : nullptr);
    return fn ? fn(hmmio, fuFlush) : 0;
}
extern "C" UINT WINAPI mmioGetInfo(void* hmmio, LPVOID pmmioinfo, UINT fuInfo) {
    auto fn = (PFN_mmioGetInfo)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioGetInfo") : nullptr);
    return fn ? fn(hmmio, pmmioinfo, fuInfo) : 0;
}
extern "C" LPVOID WINAPI mmioInstallIOProc16(DWORD fccIOProc, LPVOID pIOProc, DWORD dwData) {
    auto fn = (PFN_mmioInstallIOProc16)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioInstallIOProc16") : nullptr);
    return fn ? fn(fccIOProc, pIOProc, dwData) : nullptr;
}
extern "C" LPVOID WINAPI mmioInstallIOProcA(DWORD fccIOProc, LPVOID pIOProc, DWORD dwFlags) {
    auto fn = (PFN_mmioInstallIOProcA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioInstallIOProcA") : nullptr);
    return fn ? fn(fccIOProc, pIOProc, dwFlags) : nullptr;
}
extern "C" LPVOID WINAPI mmioInstallIOProcW(DWORD fccIOProc, LPVOID pIOProc, DWORD dwFlags) {
    auto fn = (PFN_mmioInstallIOProcW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioInstallIOProcW") : nullptr);
    return fn ? fn(fccIOProc, pIOProc, dwFlags) : nullptr;
}
extern "C" void* WINAPI mmioOpenA(LPCSTR pszFileName, LPVOID pmmioinfo, DWORD fdwOpen) {
    auto fn = (PFN_mmioOpenA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioOpenA") : nullptr);
    return fn ? fn(pszFileName, pmmioinfo, fdwOpen) : nullptr;
}
extern "C" void* WINAPI mmioOpenW(LPCWSTR pszFileName, LPVOID pmmioinfo, DWORD fdwOpen) {
    auto fn = (PFN_mmioOpenW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioOpenW") : nullptr);
    return fn ? fn(pszFileName, pmmioinfo, fdwOpen) : nullptr;
}
extern "C" LONG WINAPI mmioRead(void* hmmio, LPSTR pch, LONG cch) {
    auto fn = (PFN_mmioRead)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioRead") : nullptr);
    return fn ? fn(hmmio, pch, cch) : 0;
}
extern "C" UINT WINAPI mmioRenameA(LPCSTR pszFileName, LPCSTR pszNewFileName, LPVOID pmmioinfo, DWORD fdwRename) {
    auto fn = (PFN_mmioRenameA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioRenameA") : nullptr);
    return fn ? fn(pszFileName, pszNewFileName, pmmioinfo, fdwRename) : 0;
}
extern "C" UINT WINAPI mmioRenameW(LPCWSTR pszFileName, LPCWSTR pszNewFileName, LPVOID pmmioinfo, DWORD fdwRename) {
    auto fn = (PFN_mmioRenameW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioRenameW") : nullptr);
    return fn ? fn(pszFileName, pszNewFileName, pmmioinfo, fdwRename) : 0;
}
extern "C" LONG WINAPI mmioSeek(void* hmmio, LONG lOffset, int iOrigin) {
    auto fn = (PFN_mmioSeek)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioSeek") : nullptr);
    return fn ? fn(hmmio, lOffset, iOrigin) : 0;
}
extern "C" LRESULT WINAPI mmioSendMessage(void* hmmio, UINT uMsg, LPARAM lParam1, LPARAM lParam2) {
    auto fn = (PFN_mmioSendMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioSendMessage") : nullptr);
    return fn ? fn(hmmio, uMsg, lParam1, lParam2) : 0;
}
extern "C" UINT WINAPI mmioSetBuffer(void* hmmio, LPSTR pchBuffer, LONG cchBuffer, UINT fuBuffer) {
    auto fn = (PFN_mmioSetBuffer)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioSetBuffer") : nullptr);
    return fn ? fn(hmmio, pchBuffer, cchBuffer, fuBuffer) : 0;
}
extern "C" UINT WINAPI mmioSetInfo(void* hmmio, LPVOID pmmioinfo, UINT fuInfo) {
    auto fn = (PFN_mmioSetInfo)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioSetInfo") : nullptr);
    return fn ? fn(hmmio, pmmioinfo, fuInfo) : 0;
}
extern "C" DWORD WINAPI mmioStringToFOURCCA(LPCSTR sz, UINT uFlags) {
    auto fn = (PFN_mmioStringToFOURCCA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioStringToFOURCCA") : nullptr);
    return fn ? fn(sz, uFlags) : 0;
}
extern "C" DWORD WINAPI mmioStringToFOURCCW(LPCWSTR sz, UINT uFlags) {
    auto fn = (PFN_mmioStringToFOURCCW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioStringToFOURCCW") : nullptr);
    return fn ? fn(sz, uFlags) : 0;
}
extern "C" LONG WINAPI mmioWrite(void* hmmio, LPCSTR pch, LONG cch) {
    auto fn = (PFN_mmioWrite)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmioWrite") : nullptr);
    return fn ? fn(hmmio, pch, cch) : 0;
}
extern "C" UINT WINAPI mmsystemGetVersion(void) {
    auto fn = (PFN_mmsystemGetVersion)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "mmsystemGetVersion") : nullptr);
    return fn ? fn() : 0;
}
extern "C" BOOL WINAPI sndPlaySoundA(LPCSTR pszSound, UINT fuSound) {
    auto fn = (PFN_sndPlaySoundA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "sndPlaySoundA") : nullptr);
    return fn ? fn(pszSound, fuSound) : FALSE;
}
extern "C" BOOL WINAPI sndPlaySoundW(LPCWSTR pszSound, UINT fuSound) {
    auto fn = (PFN_sndPlaySoundW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "sndPlaySoundW") : nullptr);
    return fn ? fn(pszSound, fuSound) : FALSE;
}

/* 141-160 */
extern "C" UINT WINAPI timeBeginPeriod(UINT uPeriod) {
    auto fn = (PFN_timeBeginPeriod)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeBeginPeriod") : nullptr);
    return fn ? fn(uPeriod) : 0;
}
extern "C" UINT WINAPI timeEndPeriod(UINT uPeriod) {
    auto fn = (PFN_timeEndPeriod)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeEndPeriod") : nullptr);
    return fn ? fn(uPeriod) : 0;
}
extern "C" UINT WINAPI timeGetDevCaps(LPVOID ptc, UINT cbtc) {
    auto fn = (PFN_timeGetDevCaps)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeGetDevCaps") : nullptr);
    return fn ? fn(ptc, cbtc) : 0;
}
extern "C" UINT WINAPI timeGetSystemTime(LPVOID pmmt, UINT cbmmt) {
    auto fn = (PFN_timeGetSystemTime)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeGetSystemTime") : nullptr);
    return fn ? fn(pmmt, cbmmt) : 0;
}
extern "C" DWORD WINAPI timeGetTime(void) {
    auto fn = (PFN_timeGetTime)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeGetTime") : nullptr);
    return fn ? fn() : 0;
}
extern "C" UINT WINAPI timeKillEvent(UINT uTimerID) {
    auto fn = (PFN_timeKillEvent)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeKillEvent") : nullptr);
    return fn ? fn(uTimerID) : 0;
}
extern "C" UINT WINAPI timeSetEvent(UINT uDelay, UINT uResolution, LPVOID fptc,
                                    UINT_PTR dwUser, UINT fuEvent) {
    auto fn = (PFN_timeSetEvent)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "timeSetEvent") : nullptr);
    return fn ? fn(uDelay, uResolution, fptc, dwUser, fuEvent) : 0;
}
extern "C" UINT WINAPI waveInAddBuffer(void* hwi, LPVOID pwh, UINT cbwh) {
    auto fn = (PFN_waveInAddBuffer)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInAddBuffer") : nullptr);
    return fn ? fn(hwi, pwh, cbwh) : 0;
}
extern "C" UINT WINAPI waveInClose(void* hwi) {
    auto fn = (PFN_waveInClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInClose") : nullptr);
    return fn ? fn(hwi) : 0;
}
extern "C" UINT WINAPI waveInGetDevCapsA(UINT_PTR uDeviceID, LPVOID pwic, UINT cbwic) {
    auto fn = (PFN_waveInGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetDevCapsA") : nullptr);
    return fn ? fn(uDeviceID, pwic, cbwic) : 0;
}
extern "C" UINT WINAPI waveInGetDevCapsW(UINT_PTR uDeviceID, LPVOID pwic, UINT cbwic) {
    auto fn = (PFN_waveInGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetDevCapsW") : nullptr);
    return fn ? fn(uDeviceID, pwic, cbwic) : 0;
}
extern "C" BOOL WINAPI waveInGetErrorTextA(UINT mmrError, LPSTR pszText, UINT cchText) {
    auto fn = (PFN_waveInGetErrorTextA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetErrorTextA") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" BOOL WINAPI waveInGetErrorTextW(UINT mmrError, LPWSTR pszText, UINT cchText) {
    auto fn = (PFN_waveInGetErrorTextW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetErrorTextW") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" UINT WINAPI waveInGetID(void* hwi, LPUINT puDeviceID) {
    auto fn = (PFN_waveInGetID)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetID") : nullptr);
    return fn ? fn(hwi, puDeviceID) : 0;
}
extern "C" UINT WINAPI waveInGetNumDevs(void) {
    auto fn = (PFN_waveInGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" UINT WINAPI waveInGetPosition(void* hwi, LPVOID pmmt, UINT cbmmt) {
    auto fn = (PFN_waveInGetPosition)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInGetPosition") : nullptr);
    return fn ? fn(hwi, pmmt, cbmmt) : 0;
}
extern "C" DWORD WINAPI waveInMessage(void* hwi, UINT uMsg, DWORD_PTR dw1, DWORD_PTR dw2) {
    auto fn = (PFN_waveInMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInMessage") : nullptr);
    return fn ? fn(hwi, uMsg, dw1, dw2) : 0;
}
extern "C" UINT WINAPI waveInOpen(void* phwi, UINT uDeviceID, LPVOID pwfx,
                                  DWORD_PTR dwCallback, DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_waveInOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInOpen") : nullptr);
    return fn ? fn(phwi, uDeviceID, pwfx, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI waveInPrepareHeader(void* hwi, LPVOID pwh, UINT cbwh) {
    auto fn = (PFN_waveInPrepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInPrepareHeader") : nullptr);
    return fn ? fn(hwi, pwh, cbwh) : 0;
}
extern "C" UINT WINAPI waveInReset(void* hwi) {
    auto fn = (PFN_waveInReset)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInReset") : nullptr);
    return fn ? fn(hwi) : 0;
}

/* 161-180 */
extern "C" UINT WINAPI waveInStart(void* hwi) {
    auto fn = (PFN_waveInStart)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInStart") : nullptr);
    return fn ? fn(hwi) : 0;
}
extern "C" UINT WINAPI waveInStop(void* hwi) {
    auto fn = (PFN_waveInStop)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInStop") : nullptr);
    return fn ? fn(hwi) : 0;
}
extern "C" UINT WINAPI waveInUnprepareHeader(void* hwi, LPVOID pwh, UINT cbwh) {
    auto fn = (PFN_waveInUnprepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveInUnprepareHeader") : nullptr);
    return fn ? fn(hwi, pwh, cbwh) : 0;
}
extern "C" UINT WINAPI waveOutBreakLoop(void* hwo) {
    auto fn = (PFN_waveOutBreakLoop)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutBreakLoop") : nullptr);
    return fn ? fn(hwo) : 0;
}
extern "C" UINT WINAPI waveOutClose(void* hwo) {
    auto fn = (PFN_waveOutClose)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutClose") : nullptr);
    return fn ? fn(hwo) : 0;
}
extern "C" UINT WINAPI waveOutGetDevCapsA(UINT_PTR uDeviceID, LPVOID pwoc, UINT cbwoc) {
    auto fn = (PFN_waveOutGetDevCapsA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetDevCapsA") : nullptr);
    return fn ? fn(uDeviceID, pwoc, cbwoc) : 0;
}
extern "C" UINT WINAPI waveOutGetDevCapsW(UINT_PTR uDeviceID, LPVOID pwoc, UINT cbwoc) {
    auto fn = (PFN_waveOutGetDevCapsW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetDevCapsW") : nullptr);
    return fn ? fn(uDeviceID, pwoc, cbwoc) : 0;
}
extern "C" BOOL WINAPI waveOutGetErrorTextA(UINT mmrError, LPSTR pszText, UINT cchText) {
    auto fn = (PFN_waveOutGetErrorTextA)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetErrorTextA") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" BOOL WINAPI waveOutGetErrorTextW(UINT mmrError, LPWSTR pszText, UINT cchText) {
    auto fn = (PFN_waveOutGetErrorTextW)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetErrorTextW") : nullptr);
    return fn ? fn(mmrError, pszText, cchText) : FALSE;
}
extern "C" UINT WINAPI waveOutGetID(void* hwo, LPUINT puDeviceID) {
    auto fn = (PFN_waveOutGetID)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetID") : nullptr);
    return fn ? fn(hwo, puDeviceID) : 0;
}
extern "C" UINT WINAPI waveOutGetNumDevs(void) {
    auto fn = (PFN_waveOutGetNumDevs)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetNumDevs") : nullptr);
    return fn ? fn() : 0;
}
extern "C" UINT WINAPI waveOutGetPitch(void* hwo, LPDWORD pdwPitch) {
    auto fn = (PFN_waveOutGetPitch)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetPitch") : nullptr);
    return fn ? fn(hwo, pdwPitch) : 0;
}
extern "C" UINT WINAPI waveOutGetPlaybackRate(void* hwo, LPDWORD pdwRate) {
    auto fn = (PFN_waveOutGetPlaybackRate)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetPlaybackRate") : nullptr);
    return fn ? fn(hwo, pdwRate) : 0;
}
extern "C" UINT WINAPI waveOutGetPosition(void* hwo, LPVOID pmmt, UINT cbmmt) {
    auto fn = (PFN_waveOutGetPosition)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetPosition") : nullptr);
    return fn ? fn(hwo, pmmt, cbmmt) : 0;
}
extern "C" UINT WINAPI waveOutGetVolume(void* hwo, LPDWORD pdwVolume) {
    auto fn = (PFN_waveOutGetVolume)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutGetVolume") : nullptr);
    return fn ? fn(hwo, pdwVolume) : 0;
}
extern "C" DWORD WINAPI waveOutMessage(void* hwo, UINT uMsg, DWORD_PTR dw1, DWORD_PTR dw2) {
    auto fn = (PFN_waveOutMessage)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutMessage") : nullptr);
    return fn ? fn(hwo, uMsg, dw1, dw2) : 0;
}
extern "C" UINT WINAPI waveOutOpen(void* phwo, UINT uDeviceID, LPVOID pwfx,
                                   DWORD_PTR dwCallback, DWORD_PTR dwInstance, DWORD fdwOpen) {
    auto fn = (PFN_waveOutOpen)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutOpen") : nullptr);
    return fn ? fn(phwo, uDeviceID, pwfx, dwCallback, dwInstance, fdwOpen) : 0;
}
extern "C" UINT WINAPI waveOutPause(void* hwo) {
    auto fn = (PFN_waveOutPause)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutPause") : nullptr);
    return fn ? fn(hwo) : 0;
}
extern "C" UINT WINAPI waveOutPrepareHeader(void* hwo, LPVOID pwh, UINT cbwh) {
    auto fn = (PFN_waveOutPrepareHeader)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutPrepareHeader") : nullptr);
    return fn ? fn(hwo, pwh, cbwh) : 0;
}
extern "C" UINT WINAPI waveOutReset(void* hwo) {
    auto fn = (PFN_waveOutReset)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutReset") : nullptr);
    return fn ? fn(hwo) : 0;
}

extern "C" UINT WINAPI waveOutRestart(LPVOID hwo) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutRestart") : nullptr);
    if (!fn) return 0;
    return fn(hwo);
}

extern "C" UINT WINAPI waveOutSetPitch(LPVOID hwo, LONG dwPitch) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID, LONG);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutSetPitch") : nullptr);
    if (!fn) return 0;
    return fn(hwo, dwPitch);
}

extern "C" UINT WINAPI waveOutSetPlaybackRate(LPVOID hwo, LONG dwRate) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID, LONG);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutSetPlaybackRate") : nullptr);
    if (!fn) return 0;
    return fn(hwo, dwRate);
}

extern "C" UINT WINAPI waveOutSetVolume(LPVOID hwo, LONG dwVolume) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID, LONG);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutSetVolume") : nullptr);
    if (!fn) return 0;
    return fn(hwo, dwVolume);
}

extern "C" UINT WINAPI waveOutUnprepareHeader(LPVOID hwo, LPVOID pwh, LONG cbwh) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID, LPVOID, LONG);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutUnprepareHeader") : nullptr);
    if (!fn) return 0;
    return fn(hwo, pwh, cbwh);
}

extern "C" UINT WINAPI waveOutWrite(LPVOID hwo, LPVOID pwh, LONG cbwh) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(LPVOID, LPVOID, LONG);
    PFN fn = (PFN)(LoadRealWinMM() ? GetProcAddress(g_winmm_module, "waveOutWrite") : nullptr);
    if (!fn) return 0;
    return fn(hwo, pwh, cbwh);
}

extern "C" UINT WINAPI mmDrvInstall(HANDLE hDriver, LPCWSTR wszDrvEntry, LPVOID drvMessage, UINT wFlags) {
    if (!LoadRealWinMM()) return 0;
    typedef UINT (WINAPI *PFN)(HANDLE, LPCWSTR, LPVOID, UINT);
    PFN fn = (PFN)GetProcAddress(g_winmm_module, "mmDrvInstall");
    if (!fn) return 0;
    return fn(hDriver, wszDrvEntry, drvMessage, wFlags);
}
