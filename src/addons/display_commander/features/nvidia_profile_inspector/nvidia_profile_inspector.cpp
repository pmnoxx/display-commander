// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "nvidia_profile_inspector.hpp"

#include "../../nvapi/nvapi_init.hpp"
#include "../../nvapi/nvapi_loader.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/string_utils.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

namespace display_commander::features::nvidia_profile_inspector {

namespace {

SRWLOCK g_refresh_lock = SRWLOCK_INIT;
std::atomic<unsigned long long> g_last_refresh_ms{0};
std::atomic<std::shared_ptr<const DriverDlssRenderPresetSnapshot>> g_snapshot{};

inline const nvapi_loader::NvApiPtrs* NvPtrs() { return nvapi_loader::Ptrs(); }

std::wstring NormalizePath(const std::wstring& s) {
    std::wstring r = s;
    for (wchar_t& c : r) {
        if (c == L'\\') {
            c = L'/';
        }
        if (c >= L'A' && c <= L'Z') {
            c = static_cast<wchar_t>(c - L'A' + L'a');
        }
    }
    return r;
}

void WideToNvApiUnicode(const std::wstring& src, NvAPI_UnicodeString& dest) {
    memset(&dest, 0, sizeof(dest));
    const size_t toCopy = (std::min)(src.size(), static_cast<size_t>(NVAPI_UNICODE_STRING_MAX - 1));
    if (toCopy > 0) {
        memcpy(dest, src.c_str(), toCopy * sizeof(NvU16));
    }
}

std::string FormatNvapiError(const nvapi_loader::NvApiPtrs* p, const char* step, NvAPI_Status st) {
    char hx[16];
    (void)snprintf(hx, sizeof(hx), "%x", static_cast<unsigned>(st));
    NvAPI_ShortString buf = {};
    if (p != nullptr && p->GetErrorMessage != nullptr && p->GetErrorMessage(st, buf) == NVAPI_OK && buf[0] != '\0') {
        return std::string(step) + ": " + std::string(reinterpret_cast<const char*>(buf)) + " (0x" + hx + ")";
    }
    return std::string(step) + ": NVAPI 0x" + hx;
}

const char* LabelRenderPresetValue(NvU32 v) {
    switch (v) {
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_OFF:
            return "Off";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_A:
            return "Preset A";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_B:
            return "Preset B";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_C:
            return "Preset C";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_D:
            return "Preset D";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_E:
            return "Preset E";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_F:
            return "Preset F";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_G:
            return "Preset G";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_H:
            return "Preset H";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_I:
            return "Preset I";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_J:
            return "Preset J";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_K:
            return "Preset K";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_L:
            return "Preset L";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_M:
            return "Preset M";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_N:
            return "Preset N";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_O:
            return "Preset O";
        case NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_RENDER_PRESET_Latest:
            return "Latest";
        default:
            return nullptr;
    }
}

std::string FormatPresetOrHex(NvU32 v) {
    const char* lab = LabelRenderPresetValue(v);
    if (lab != nullptr) {
        return std::string(lab);
    }
    char buf[48];
    snprintf(buf, sizeof(buf), "0x%08x (%u)", static_cast<unsigned>(v), static_cast<unsigned>(v));
    return std::string(buf);
}

bool FindApplicationByPathForCurrentExe(NvDRSSessionHandle hSession, NvDRSProfileHandle* phProfile,
                                        NVDRS_APPLICATION* pApp, const nvapi_loader::NvApiPtrs* p) {
    if (!phProfile || !pApp || p == nullptr || p->DRS_FindApplicationByName == nullptr) {
        return false;
    }
    *phProfile = nullptr;
    memset(pApp, 0, sizeof(*pApp));
    pApp->version = NVDRS_APPLICATION_VER;

    std::wstring exePath = GetCurrentProcessPathW();
    if (exePath.empty()) {
        return false;
    }
    NvAPI_UnicodeString fullPathBuf{};
    WideToNvApiUnicode(NormalizePath(exePath), fullPathBuf);
    NvAPI_Status st = p->DRS_FindApplicationByName(hSession, fullPathBuf, phProfile, pApp);
    return (st == NVAPI_OK && *phProfile != nullptr);
}

std::shared_ptr<const DriverDlssRenderPresetSnapshot> BuildSnapshot() {
    auto out = std::make_shared<DriverDlssRenderPresetSnapshot>();
    std::wstring exePath = GetCurrentProcessPathW();
    if (exePath.empty()) {
        out->error_message = "GetModuleFileName failed";
        out->query_succeeded = false;
        return out;
    }
    out->current_exe_path_utf8 = display_commander::utils::WideToUtf8(exePath);

    if (!nvapi::EnsureNvApiInitialized()) {
        out->error_message = "NVAPI not initialized";
        out->query_succeeded = false;
        return out;
    }
    const nvapi_loader::NvApiPtrs* p = NvPtrs();
    if (p == nullptr || !nvapi_loader::IsLoaded()) {
        out->error_message = "NVAPI not loaded";
        out->query_succeeded = false;
        return out;
    }
    if (p->DRS_CreateSession == nullptr || p->DRS_DestroySession == nullptr || p->DRS_LoadSettings == nullptr
        || p->DRS_FindApplicationByName == nullptr) {
        out->error_message = "NVAPI DRS entry points missing";
        out->query_succeeded = false;
        return out;
    }

    NvDRSSessionHandle hSession = nullptr;
    NvAPI_Status st = p->DRS_CreateSession(&hSession);
    if (st != NVAPI_OK) {
        out->error_message = FormatNvapiError(p, "DRS_CreateSession", st);
        out->query_succeeded = false;
        return out;
    }
    st = p->DRS_LoadSettings(hSession);
    if (st != NVAPI_OK) {
        p->DRS_DestroySession(hSession);
        out->error_message = FormatNvapiError(p, "DRS_LoadSettings", st);
        out->query_succeeded = false;
        return out;
    }

    NvDRSProfileHandle hProfile = nullptr;
    NVDRS_APPLICATION app{};
    out->has_profile = FindApplicationByPathForCurrentExe(hSession, &hProfile, &app, p);
    // A game without a profile of its own gets the global settings of the NVIDIA app.
    if (!out->has_profile
        && (p->DRS_GetCurrentGlobalProfile == nullptr
            || p->DRS_GetCurrentGlobalProfile(hSession, &hProfile) != NVAPI_OK)) {
        p->DRS_DestroySession(hSession);
        out->query_succeeded = true;
        out->sr_display = "Global default (Off)";
        out->rr_display = "Global default (Off)";
        out->sr_value_u32 = static_cast<std::uint32_t>(NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_DEFAULT);
        out->rr_value_u32 = static_cast<std::uint32_t>(NGX_DLSS_RR_OVERRIDE_RENDER_PRESET_SELECTION_DEFAULT);
        return out;
    }

    NVDRS_PROFILE profileInfo{};
    profileInfo.version = NVDRS_PROFILE_VER;
    if (p->DRS_GetProfileInfo != nullptr
        && p->DRS_GetProfileInfo(hSession, hProfile, &profileInfo) == NVAPI_OK) {
        const wchar_t* wname = reinterpret_cast<const wchar_t*>(profileInfo.profileName);
        if (wname != nullptr && wname[0] != L'\0') {
            out->profile_name = display_commander::utils::WideToUtf8(wname);
        }
    }

    auto readOne = [&](NvU32 settingId, NvU32 defaultVal, bool* defined_in_profile, std::uint32_t* value_out,
                       std::string* display_out, bool* is_override_out) {
        NVDRS_SETTING s{};
        s.version = NVDRS_SETTING_VER;
        NvAPI_Status gst = nvapi_loader::DRS_GetSetting(p, hSession, hProfile, settingId, &s);
        if (gst != NVAPI_OK || s.settingType != NVDRS_DWORD_TYPE) {
            *defined_in_profile = false;
            *value_out = static_cast<std::uint32_t>(defaultVal);
            *display_out = std::string("Global default (") + FormatPresetOrHex(defaultVal) + ")";
            *is_override_out = false;
            return;
        }
        *defined_in_profile = out->has_profile && s.settingLocation == NVDRS_CURRENT_PROFILE_LOCATION;
        *value_out = static_cast<std::uint32_t>(s.u32CurrentValue);
        *display_out = FormatPresetOrHex(s.u32CurrentValue);
        *is_override_out = (static_cast<NvU32>(s.u32CurrentValue) != defaultVal);
    };

    readOne(NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_ID, NGX_DLSS_SR_OVERRIDE_RENDER_PRESET_SELECTION_DEFAULT,
            &out->sr_defined_in_profile, &out->sr_value_u32, &out->sr_display, &out->sr_is_non_default_override);
    readOne(NGX_DLSS_RR_OVERRIDE_RENDER_PRESET_SELECTION_ID, NGX_DLSS_RR_OVERRIDE_RENDER_PRESET_SELECTION_DEFAULT,
            &out->rr_defined_in_profile, &out->rr_value_u32, &out->rr_display, &out->rr_is_non_default_override);

    p->DRS_DestroySession(hSession);
    out->query_succeeded = true;
    return out;
}

// Sticky cache: serve until InvalidateDriverDlssRenderPresetCache() or force_refresh (no time-based expiry).
bool ShouldServeCached(bool force, const std::shared_ptr<const DriverDlssRenderPresetSnapshot>& cur) {
    if (force) {
        return false;
    }
    if (!cur) {
        return false;
    }
    const unsigned long long last = g_last_refresh_ms.load(std::memory_order_relaxed);
    return last != 0ULL;
}

}  // namespace

std::shared_ptr<const DriverDlssRenderPresetSnapshot> GetDriverDlssRenderPresetSnapshot(bool force_refresh) {
    std::shared_ptr<const DriverDlssRenderPresetSnapshot> cur = g_snapshot.load(std::memory_order_acquire);
    if (ShouldServeCached(force_refresh, cur)) {
        return cur;
    }

    ::utils::SRWLockExclusive lock(g_refresh_lock);
    cur = g_snapshot.load(std::memory_order_acquire);
    if (ShouldServeCached(force_refresh, cur)) {
        return cur;
    }

    std::shared_ptr<const DriverDlssRenderPresetSnapshot> fresh = BuildSnapshot();
    if (fresh && fresh->query_succeeded && fresh->has_profile) {
        LogInfo("[DRS] Profile found [Path] %s [Profile] %s",
                fresh->current_exe_path_utf8.empty() ? "(unknown)" : fresh->current_exe_path_utf8.c_str(),
                fresh->profile_name.empty() ? "(unnamed)" : fresh->profile_name.c_str());
    }
    g_snapshot.store(fresh, std::memory_order_release);
    g_last_refresh_ms.store(GetTickCount64(), std::memory_order_relaxed);
    return fresh;
}

void InvalidateDriverDlssRenderPresetCache() { g_last_refresh_ms.store(0ULL, std::memory_order_relaxed); }

}  // namespace display_commander::features::nvidia_profile_inspector
