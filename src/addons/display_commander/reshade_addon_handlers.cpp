// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "reshade_addon_handlers.hpp"

#include "config/display_commander_config.hpp"
#include "config/override_reshade_settings.hpp"
#include "globals.hpp"
#include "hooks/dxgi/dxgi_present_hooks.hpp"
#include "hooks/windows_hooks/windows_message_hooks.hpp"
#include "latency/frame_ready.hpp"
#include "latency/present_mode.hpp"
#include "settings/main_tab_settings.hpp"
#include "swapchain_events.hpp"
#include "utils/detour_call_tracker.hpp"
#include "utils/logging.hpp"
#include "utils/string_utils.hpp"
#include "utils/timing.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows>
#include <shlobj.h>

namespace {
void OnInitEffectRuntime_InitWithHwndOnce(reshade::api::effect_runtime* runtime) {
    static bool initialized_with_hwnd = false;
    if (initialized_with_hwnd) {
        return;
    }
    HWND game_window = static_cast<HWND>(runtime->get_hwnd());
    if (game_window == nullptr) {
        return;
    }
    initialized_with_hwnd = true;
    if (IsWindow(game_window) != 0) {
        LogInfo("[OnInitEffectRuntime] Game window detected - HWND: 0x%p", game_window);
        DoInitializationWithHwnd(game_window);
        LogInfo("[OnInitEffectRuntime] DoInitializationWithHwnd returned");
    } else {
        LogWarn("[OnInitEffectRuntime] ReShade runtime window is not valid - HWND: 0x%p", game_window);
    }
}

bool IsAddonEnabledForLoading(const std::string& addon_name, const std::string& addon_file) {
    if (g_reshade_module == nullptr) {
        return false;
    }
    std::vector<std::string> enabled_addons;
    display_commander::config::get_config_value("ADDONS", "EnabledAddons", enabled_addons);

    std::string identifier = addon_name + "@" + addon_file;

    for (const auto& enabled_entry : enabled_addons) {
        if (enabled_entry == identifier) {
            return true;
        }
    }

    return false;
}

bool LoadAddonsFromPluginsDirectory_EnsureAddonsDir(std::filesystem::path& out_addons_dir) {
    wchar_t localappdata_path[MAX_PATH];
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, localappdata_path))) {
        LogWarn("Failed to get LocalAppData folder path, skipping addon loading from Addons directory");
        return false;
    }
    out_addons_dir =
        std::filesystem::path(localappdata_path) / L"Programs" / L"Display_Commander" / L"Reshade" / L"Addons";
    try {
        std::error_code ec;
        std::filesystem::create_directories(out_addons_dir, ec);
        if (ec) {
            LogWarn("Failed to create Addons directory: %ls (error: %s)", out_addons_dir.c_str(), ec.message().c_str());
            return false;
        }
        LogInfo("Created/verified Addons directory: %ls", out_addons_dir.c_str());
        return true;
    } catch (const std::exception& e) {
        LogWarn("Exception while creating Addons directory: %s", e.what());
        return false;
    }
}

void LoadAddonsFromPluginsDirectory_IterateAndLoad(const std::filesystem::path& addons_dir) {
    try {
        std::error_code ec;
        int loaded_count = 0;
        int failed_count = 0;
        int skipped_count = 0;

        for (const auto& entry : std::filesystem::directory_iterator(
                 addons_dir, std::filesystem::directory_options::skip_permission_denied, ec)) {
            if (ec) {
                LogWarn("Error accessing Addons directory: %s", ec.message().c_str());
                continue;
            }
            if (!entry.is_regular_file()) continue;

            const auto& path = entry.path();
            const auto extension = path.extension();
            if (extension != L".addon64" && extension != L".addon32") continue;
#ifdef _WIN64
            if (extension != L".addon64") continue;
#else
            if (extension != L".addon32") continue;
#endif
            std::string addon_name = display_commander::utils::FilesystemPathToUtf8(path.stem());
            std::string addon_file = display_commander::utils::FilesystemPathToUtf8(path.filename());
            if (!IsAddonEnabledForLoading(addon_name, addon_file)) {
                LogInfo("Skipping disabled addon: %ls", path.c_str());
                skipped_count++;
                continue;
            }
            LogInfo("Loading enabled addon from Addons directory: %ls", path.c_str());
            HMODULE module = LoadLibraryExW(path.c_str(), nullptr,
                                            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
            if (module == nullptr) {
                LogError("Failed to load addon from '%ls' (error: %lu)", path.c_str(), GetLastError());
                failed_count++;
            } else {
                LogInfo("Successfully loaded addon from '%ls'", path.c_str());
                loaded_count++;
                std::string lower = addon_file;
                std::transform(lower.begin(), lower.end(), lower.begin(),
                               [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (lower.find("renodx") != std::string::npos && lower.find("renodx-devkit") == std::string::npos) {
                    g_is_renodx_loaded.store(true, std::memory_order_relaxed);
                }
            }
        }
        if (loaded_count > 0 || failed_count > 0 || skipped_count > 0) {
            LogInfo("Addon loading from Addons directory completed: %d loaded, %d failed, %d skipped (disabled)",
                    loaded_count, failed_count, skipped_count);
        }
    } catch (const std::exception& e) {
        LogWarn("Exception while loading addons from Addons directory: %s", e.what());
    }
}
}  // namespace

void OnInitCommandList(reshade::api::command_list* cmd_list) {
    CALL_GUARD_NO_TS();
    if (cmd_list == nullptr) {
        return;
    }
}

void OnDestroyCommandList(reshade::api::command_list* cmd_list) {
    CALL_GUARD_NO_TS();
    if (cmd_list == nullptr) {
        return;
    }
}

void OnInitCommandQueue(reshade::api::command_queue* queue) {
    CALL_GUARD_NO_TS();
    if (queue == nullptr) {
        return;
    }
}

void OnDestroyCommandQueue(reshade::api::command_queue* queue) {
    CALL_GUARD_NO_TS();
    if (queue == nullptr) {
        return;
    }
}

void OnExecuteCommandList(reshade::api::command_queue* queue, reshade::api::command_list* cmd_list) {
    CALL_GUARD_NO_TS();
    if (queue == nullptr || cmd_list == nullptr) {
        return;
    }
}

void OnFinishPresent(reshade::api::command_queue* queue, reshade::api::swapchain* swapchain) {
    CALL_GUARD_NO_TS();
    if (queue == nullptr || swapchain == nullptr) {
        return;
    }
    // Vulkan: ReShade still holds the queue's lock here. DXGI games report from the Present detours, which also see
    // presents ReShade does not.
    const auto api = queue->get_device()->get_api();
    if (api == reshade::api::device_api::d3d9 || api == reshade::api::device_api::opengl
        || api == reshade::api::device_api::vulkan) {
        display_commander::frame_ready::OnPresented(queue, nullptr, 0);
    }
    if (api == reshade::api::device_api::vulkan
        && (display_commander::frame_ready::IsWanted() || display_commander::present_mode::IsWanted())) {
        [[maybe_unused]] static const bool hooked = display_commanderhooks::dxgi::HookVulkanDriverPresent();
    }
}

void OnReShadeBeginEffects(reshade::api::effect_runtime* runtime, reshade::api::command_list* cmd_list,
                           reshade::api::resource_view rtv, reshade::api::resource_view rtv_srgb) {
    CALL_GUARD_NO_TS();
    if (runtime == nullptr || cmd_list == nullptr) {
        return;
    }
    (void)rtv;
    (void)rtv_srgb;
}

void OnReShadeFinishEffects(reshade::api::effect_runtime* runtime, reshade::api::command_list* cmd_list,
                            reshade::api::resource_view rtv, reshade::api::resource_view rtv_srgb) {
    CALL_GUARD_NO_TS();
    if (runtime == nullptr || cmd_list == nullptr) {
        return;
    }
    (void)rtv;
    (void)rtv_srgb;
}

void OnReShadePresent(reshade::api::effect_runtime* runtime) {
    CALL_GUARD_NO_TS();
    if (runtime == nullptr) {
        return;
    }
    const HWND hwnd = static_cast<HWND>(runtime->get_hwnd());
    if (hwnd == g_proxy_hwnd) {
        return;
    }
    // While the ReShade overlay or the DC window (hotkey) is open, ReShade keeps the cursor free (ClipCursor(nullptr)),
    // so a Cursor lock change made there, or a lock we applied before, is undone. Apply the current mode one frame
    // after the first frame in which ReShade did not block. ReShade recomputes its global "blocking cursor warping"
    // flag in input::next_frame(), after reshade_present; until then its ClipCursor hook turns our rectangle into
    // nullptr. One frame later that flag is clear.
    static bool s_ui_was_open = false;
    static bool s_apply_cursor_lock_next_frame = false;
    const bool ui_open = display_commanderhooks::ConsumeReShadeBlockedThisFrame();
    if (ui_open) {
        display_commanderhooks::NoteReShadeInputBlockRequested();
        s_apply_cursor_lock_next_frame = false;  // reopened before we applied: wait for the next close
    } else if (s_apply_cursor_lock_next_frame) {
        s_apply_cursor_lock_next_frame = false;
        display_commanderhooks::ApplyCursorLock(g_app_in_background.load());
    } else if (s_ui_was_open) {
        s_apply_cursor_lock_next_frame = true;  // closed this frame: apply on the next one
    }
    s_ui_was_open = ui_open;
    // Never while in the background. ReShade's input blocking calls ClipCursor(nullptr) every frame
    // (block_mouse_cursor_warping), and the clip is system-wide: a background game would clear the foreground game's
    // clip on every frame. Our own message / input hooks already block input in the background.
    // When we stop asking ReShade to block, its draw_gui (which runs before reshade_present) puts the game's clip back
    // one frame later, past our ClipCursor detour. Release it here: the game may not call ClipCursor again for a while.
    static int s_release_frames_after_block = 0;
    if (g_app_in_background.load()) {
        if (s_release_frames_after_block > 0) {
            --s_release_frames_after_block;
            display_commanderhooks::ReleaseOwnedClipCursor();
        }
        return;
    }
    if (!ui_open && !display_commanderhooks::ShouldBlockMouseInput() && display_commanderhooks::MoveGameClipWithWindow(hwnd)) {
        display_commanderhooks::ApplyCursorLock(false);
    }
    // Lock to window follows the client area when the window moves or resizes (Win+arrow, the window layout), and comes
    // back when another program freed the cursor (twice a second; not while ReShade itself frees it to block input).
    static RECT s_locked_client{};
    static LONGLONG s_clip_checked_ns = 0;
    const LONGLONG now_ns = utils::get_now_ns();
    const bool check_clip = now_ns - s_clip_checked_ns > utils::SEC_TO_NS / 2;
    if (check_clip) s_clip_checked_ns = now_ns;
    WINDOWINFO info{sizeof(info)};
    if (!ui_open && settings::g_mainTabSettings.clip_cursor_enabled.GetValue() && GetWindowInfo(hwnd, &info)
        && (!EqualRect(&info.rcClient, &s_locked_client)
            || (check_clip && !display_commanderhooks::ShouldBlockMouseInput()
                && !display_commanderhooks::ShouldBlockKeyboardInput()
                && display_commanderhooks::IsWindowClipLost(info.rcClient)))) {
        s_locked_client = info.rcClient;
        display_commanderhooks::ApplyCursorLock(false);
    }
    // ReShade invokes this after the overlay for this runtime; block_input_next_frame() targets the next frame.
    // ReShade always blocks both. Only one of them is left to our own hooks.
    const bool should_block_mouse_and_keyboard = display_commanderhooks::ShouldBlockMouseInput()
                                                 && display_commanderhooks::ShouldBlockKeyboardInput();
    if (should_block_mouse_and_keyboard) {
        display_commanderhooks::NoteReShadeInputBlockRequested();
        s_release_frames_after_block = 2;
        runtime->block_input_next_frame();
    }
}

void OnInitEffectRuntime(reshade::api::effect_runtime* runtime) {
    LogInfo("[OnInitEffectRuntime] entry");
    CALL_GUARD_NO_TS();
    if (runtime == nullptr) {
        LogInfo("[OnInitEffectRuntime] runtime is null, returning");
        return;
    }
    AddReShadeRuntime(runtime);
    LogInfo("[OnInitEffectRuntime] after AddReShadeRuntime");

    LogInfo("[OnInitEffectRuntime] ReShade effect runtime initialized - Input blocking now available");

    OnInitEffectRuntime_InitWithHwndOnce(runtime);

    OverrideReShadeSettings(runtime);

    LogInfo("[OnInitEffectRuntime] exit");
}

bool OnReShadeOverlayOpen(reshade::api::effect_runtime* runtime, bool open, reshade::api::input_source source) {
    CALL_GUARD_NO_TS();
    (void)source;

    display_commanderhooks::SetReShadeOverlayOpen(open);
    if (open) {
        LogInfo("ReShade overlay opened - Input blocking active");
        if (runtime != nullptr) {
            AddReShadeRuntime(runtime);
        }
    } else {
        LogInfo("ReShade overlay closed - Input blocking inactive");
        display_commander::config::flush_config_on_overlay_close();
    }

    return false;
}

void LoadAddonsFromPluginsDirectory() {
    OutputDebugStringA("Loading addons from Addons directory");
    std::filesystem::path addons_dir;
    if (!LoadAddonsFromPluginsDirectory_EnsureAddonsDir(addons_dir)) {
        return;
    }
    if (g_reshade_module == nullptr) {
        LogInfo("ReShade not loaded yet, skipping addon loading from Addons directory");
        return;
    }
    OutputDebugStringA("ReShade loaded, attempting to load addons from Addons directory");
    LoadAddonsFromPluginsDirectory_IterateAndLoad(addons_dir);
}
