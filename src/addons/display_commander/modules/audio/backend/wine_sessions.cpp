// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "wine_sessions.hpp"

// Source Code <Display Commander>
#include "globals.hpp"
#include "utils/general_utils.hpp"

// Libraries <standard C++>
#include <atomic>
#include <cwchar>
#include <string>

// Libraries <Windows>
#include <mmdeviceapi.h>
#include <wrl/client.h>

namespace modules::audio {
namespace {

using Microsoft::WRL::ComPtr;

// Any fixed value: on Windows too, all sounds of a program without an id share one session.
constexpr GUID kDefaultSession = {0x6b0c1f5e, 0x2a47, 0x4d0e, {0x9f, 0x3b, 0x51, 0xd2, 0x7e, 0x84, 0x0a, 0xc6}};

using Initialize_pfn = HRESULT(STDMETHODCALLTYPE*)(IAudioClient*, AUDCLNT_SHAREMODE, DWORD, REFERENCE_TIME, REFERENCE_TIME,
                                                   const WAVEFORMATEX*, LPCGUID);
Initialize_pfn g_initialize_original = nullptr;

// shortcut: IAudioClient3::InitializeSharedAudioStream stays as it is, add it when a game on Proton uses it.
HRESULT STDMETHODCALLTYPE InitializeDetour(IAudioClient* self, AUDCLNT_SHAREMODE mode, DWORD flags, REFERENCE_TIME duration,
                                           REFERENCE_TIME period, const WAVEFORMATEX* format, LPCGUID session) {
    if (session == nullptr || IsEqualGUID(*session, GUID_NULL)) {
        session = &kDefaultSession;
    }
    return g_initialize_original(self, mode, flags, duration, period, format, session);
}

}  // namespace

HRESULT GetSessionVolume(IAudioSessionManager2* manager, IAudioSessionControl* session, ISimpleAudioVolume** volume) {
    const HRESULT result = session->QueryInterface(IID_PPV_ARGS(volume));
    ComPtr<IAudioSessionControl2> session2;
    LPWSTR text = nullptr;
    if (result != E_NOINTERFACE || !IsUsingWine() || FAILED(session->QueryInterface(IID_PPV_ARGS(&session2)))
        || FAILED(session2->GetSessionIdentifier(&text)) || text == nullptr) {
        return result;
    }
    const std::wstring identifier(text);  // ends with %b{id}
    CoTaskMemFree(text);
    const size_t brace = identifier.rfind(L'{');
    GUID id = GUID_NULL;
    if (brace == std::wstring::npos || FAILED(CLSIDFromString(identifier.substr(brace, 38).c_str(), &id))
        || IsEqualGUID(id, GUID_NULL)) {  // Wine would open a new, empty session
        return result;
    }
    return manager->GetSimpleAudioVolume(&id, FALSE, volume);
}

void GiveDefaultSessionAnId() {
    static std::atomic<bool> s_done{false};
    ComPtr<IMMDeviceEnumerator> devices;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioClient> client;
    if (s_done.load(std::memory_order_acquire) || !IsUsingWine()
        || FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices)))
        || FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &device))
        || FAILED(device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &client)) || s_done.exchange(true)) {
        return;
    }
    CreateAndEnableHook((*reinterpret_cast<void***>(client.Get()))[3], reinterpret_cast<LPVOID>(&InitializeDetour),
                        reinterpret_cast<LPVOID*>(&g_initialize_original), "IAudioClient::Initialize");
}

}  // namespace modules::audio
