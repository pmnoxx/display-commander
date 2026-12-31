// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "xinput_hooks.hpp"

// Source Code <Display Commander>
#include "../../globals.hpp"
#include "../../hooks/hook_suppression_manager.hpp"
#include "../../hooks/windows_hooks/windows_message_hooks.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../swapchain_events.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/general_utils.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../../utils/timing.hpp"
#include "input_remapping.hpp"
#include "xinput_widget.hpp"

// Libraries <MinHook>
#include <MinHook.h>

// Libraries <standard C++>
#include <array>
#include <cmath>
#include <cstring>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// Guide button constant (not defined in standard XInput headers)
#ifndef XINPUT_GAMEPAD_GUIDE
#define XINPUT_GAMEPAD_GUIDE 0x0400
#endif

namespace display_commanderhooks {

// For the vibration test when the game uses no XInput
static XInputSetState_pfn XInputSetState_Direct = nullptr;

// Hook state
static std::atomic<bool> g_xinput_hooks_installed{false};

// Without the Controller module the hooks only serve the blocking on the Main tab.
static std::atomic<bool> g_controller_module_on{false};

// Track which modules have been hooked
static std::array<std::atomic<bool>, 5> hooked_modules = {};
const std::array<const char*, 5> xinput_modules = {
    "xinput1_4.dll", "xinput1_3.dll", "xinput1_2.dll", "xinput1_1.dll", "xinput9_1_0.dll",
};

std::array<XInputGetStateEx_pfn, 5> original_xinput_get_state_ex_procs = {};
std::array<XInputGetState_pfn, 5> original_xinput_get_state_procs = {};
std::array<XInputSetState_pfn, 5> original_xinput_set_state_procs = {};

// What the game got last from each controller; the packet number counts the changes
static SRWLOCK g_last_states_lock = SRWLOCK_INIT;
static std::array<XINPUT_STATE, XUSER_MAX_COUNT> g_last_states = {};

// The function that has set a controller vibrating, nullptr while it is still
static std::array<std::atomic<XInputSetState_pfn>, XUSER_MAX_COUNT> g_vibrating = {};

// Number of XInputGetState_Detour_Impl calls with dwUserIndex == 0 (game polling controller 0)
static std::atomic<std::uint64_t> g_getstate_userindex0_calls{0};

// Last XInputGetState_Detour_Impl duration (ns) when dwUserIndex == 0; 0 if not yet measured
static std::atomic<std::uint64_t> g_getstate_userindex0_last_duration_ns{0};

// xinput9_1_0.dll of Windows asks xinput1_4.dll: only the game's own call counts, or everything would be done twice
// (A and B swapped back, for example).
struct XInputCall {
    static thread_local bool s_running;
    const bool from_game = !std::exchange(s_running, true);
    XInputCall() = default;
    ~XInputCall() {
        if (from_game) s_running = false;
    }
    XInputCall(const XInputCall&) = delete;
    XInputCall& operator=(const XInputCall&) = delete;
};
thread_local bool XInputCall::s_running = false;

// RAII: on destruction calls lambda with elapsed time in nanoseconds
struct ScopedDurationReporter {
    std::uint64_t start_ns;
    std::function<void(std::uint64_t)> on_exit;
    explicit ScopedDurationReporter(std::function<void(std::uint64_t)> fn)
        : start_ns(static_cast<std::uint64_t>(utils::get_now_ns())), on_exit(std::move(fn)) {}
    ~ScopedDurationReporter() {
        if (on_exit) {
            on_exit(static_cast<std::uint64_t>(utils::get_now_ns()) - start_ns);
        }
    }
    ScopedDurationReporter(const ScopedDurationReporter&) = delete;
    ScopedDurationReporter& operator=(const ScopedDurationReporter&) = delete;
};

// Forward declarations for per-module detour helpers
static DWORD WINAPI XInputGetState_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_STATE* pState);
static DWORD WINAPI XInputGetStateEx_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_STATE* pState);
static DWORD WINAPI XInputSetState_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_VIBRATION* pVibration);

// Per-module detour entry points (these are what MinHook will install for each DLL)
static DWORD WINAPI XInputGetState_Detour_Module0(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetState_Detour_Impl(0, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetState_Detour_Module1(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetState_Detour_Impl(1, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetState_Detour_Module2(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetState_Detour_Impl(2, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetState_Detour_Module3(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetState_Detour_Impl(3, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetState_Detour_Module4(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetState_Detour_Impl(4, dwUserIndex, pState);
}

static DWORD WINAPI XInputGetStateEx_Detour_Module0(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetStateEx_Detour_Impl(0, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetStateEx_Detour_Module1(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetStateEx_Detour_Impl(1, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetStateEx_Detour_Module2(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetStateEx_Detour_Impl(2, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetStateEx_Detour_Module3(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetStateEx_Detour_Impl(3, dwUserIndex, pState);
}
static DWORD WINAPI XInputGetStateEx_Detour_Module4(DWORD dwUserIndex, XINPUT_STATE* pState) {
    return XInputGetStateEx_Detour_Impl(4, dwUserIndex, pState);
}

static DWORD WINAPI XInputSetState_Detour_Module0(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(0, dwUserIndex, pVibration);
}
static DWORD WINAPI XInputSetState_Detour_Module1(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(1, dwUserIndex, pVibration);
}
static DWORD WINAPI XInputSetState_Detour_Module2(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(2, dwUserIndex, pVibration);
}
static DWORD WINAPI XInputSetState_Detour_Module3(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(3, dwUserIndex, pVibration);
}
static DWORD WINAPI XInputSetState_Detour_Module4(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(4, dwUserIndex, pVibration);
}

static const std::array<decltype(&XInputGetState_Detour_Module0), 5> xinput_get_state_detours = {
    XInputGetState_Detour_Module0, XInputGetState_Detour_Module1, XInputGetState_Detour_Module2,
    XInputGetState_Detour_Module3, XInputGetState_Detour_Module4,
};

static const std::array<decltype(&XInputGetStateEx_Detour_Module0), 5> xinput_get_state_ex_detours = {
    XInputGetStateEx_Detour_Module0, XInputGetStateEx_Detour_Module1, XInputGetStateEx_Detour_Module2,
    XInputGetStateEx_Detour_Module3, XInputGetStateEx_Detour_Module4,
};

static const std::array<decltype(&XInputSetState_Detour_Module0), 5> xinput_set_state_detours = {
    XInputSetState_Detour_Module0, XInputSetState_Detour_Module1, XInputSetState_Detour_Module2,
    XInputSetState_Detour_Module3, XInputSetState_Detour_Module4,
};

// Module we may load for vibration test when game has not loaded XInput (never FreeLibrary'd)
static HMODULE g_xinput_module_for_test = nullptr;

void EnsureXInputSetStateForTest() {
    if (XInputSetState_Direct != nullptr) {
        return;
    }
    for (const char* module_name : xinput_modules) {
        HMODULE mod = GetModuleHandleA(module_name);
        if (mod != nullptr) {
            FARPROC proc = GetProcAddress(mod, "XInputSetState");
            if (proc != nullptr) {
                XInputSetState_Direct = reinterpret_cast<XInputSetState_pfn>(proc);
                return;
            }
        }
    }
    for (const char* module_name : xinput_modules) {
        HMODULE mod = LoadLibraryA(module_name);
        if (mod != nullptr) {
            FARPROC proc = GetProcAddress(mod, "XInputSetState");
            if (proc != nullptr) {
                g_xinput_module_for_test = mod;
                XInputSetState_Direct = reinterpret_cast<XInputSetState_pfn>(proc);
                LogInfo("XInputSetStateForTest: loaded %s for vibration test", module_name);
                return;
            }
            FreeLibrary(mod);
        }
    }
}

float recenter(float value, float center) {
    auto new_value = value - center;

    return new_value / (1 + abs(center));
}

// Helper function to apply stick mapping and center calibration (reads params from shared_state)
void ApplyThumbstickProcessing(
    XINPUT_STATE* pState,
    const std::shared_ptr<display_commander::widgets::xinput_widget::XInputSharedState>& shared_state) {
    if (!pState || !shared_state) return;

    float left_center_x = shared_state->left_stick_center_x.load();
    float left_center_y = shared_state->left_stick_center_y.load();
    float right_center_x = shared_state->right_stick_center_x.load();
    float right_center_y = shared_state->right_stick_center_y.load();
    bool left_circular = shared_state->left_stick_circular.load();
    bool right_circular = shared_state->right_stick_circular.load();
    bool left_same_axes = shared_state->left_stick_same_axes.load();
    bool right_same_axes = shared_state->right_stick_same_axes.load();

    float lmin_in_x = shared_state->left_stick_x_min_input.load();
    float lmax_in_x = shared_state->left_stick_x_max_input.load();
    float lmin_out_x = shared_state->left_stick_x_min_output.load();
    float lmax_out_x = shared_state->left_stick_x_max_output.load();
    float lmin_in_y = shared_state->left_stick_y_min_input.load();
    float lmax_in_y = shared_state->left_stick_y_max_input.load();
    float lmin_out_y = shared_state->left_stick_y_min_output.load();
    float lmax_out_y = shared_state->left_stick_y_max_output.load();
    if (left_same_axes) {
        lmin_in_y = lmin_in_x;
        lmax_in_y = lmax_in_x;
        lmin_out_y = lmin_out_x;
        lmax_out_y = lmax_out_x;
    }

    float rmin_in_x = shared_state->right_stick_x_min_input.load();
    float rmax_in_x = shared_state->right_stick_x_max_input.load();
    float rmin_out_x = shared_state->right_stick_x_min_output.load();
    float rmax_out_x = shared_state->right_stick_x_max_output.load();
    float rmin_in_y = shared_state->right_stick_y_min_input.load();
    float rmax_in_y = shared_state->right_stick_y_max_input.load();
    float rmin_out_y = shared_state->right_stick_y_min_output.load();
    float rmax_out_y = shared_state->right_stick_y_max_output.load();
    if (right_same_axes) {
        rmin_in_y = rmin_in_x;
        rmax_in_y = rmax_in_x;
        rmin_out_y = rmin_out_x;
        rmax_out_y = rmax_out_x;
    }

    float lx = ShortToFloat(pState->Gamepad.sThumbLX);
    float ly = ShortToFloat(pState->Gamepad.sThumbLY);
    lx = recenter(lx, left_center_x);
    ly = recenter(ly, left_center_y);
    if (left_circular) {
        ProcessStickInputRadial(lx, ly, lmin_in_x, lmax_in_x, lmin_out_x, lmax_out_x);
    } else {
        ProcessStickInputSquare(lx, ly, lmin_in_x, lmax_in_x, lmin_out_x, lmax_out_x, lmin_in_y, lmax_in_y, lmin_out_y,
                                lmax_out_y);
    }
    pState->Gamepad.sThumbLX = FloatToShort(lx);
    pState->Gamepad.sThumbLY = FloatToShort(ly);

    float rx = ShortToFloat(pState->Gamepad.sThumbRX);
    float ry = ShortToFloat(pState->Gamepad.sThumbRY);
    rx = recenter(rx, right_center_x);
    ry = recenter(ry, right_center_y);
    if (right_circular) {
        ProcessStickInputRadial(rx, ry, rmin_in_x, rmax_in_x, rmin_out_x, rmax_out_x);
    } else {
        ProcessStickInputSquare(rx, ry, rmin_in_x, rmax_in_x, rmin_out_x, rmax_out_x, rmin_in_y, rmax_in_y, rmin_out_y,
                                rmax_out_y);
    }
    pState->Gamepad.sThumbRX = FloatToShort(rx);
    pState->Gamepad.sThumbRY = FloatToShort(ry);
}

// Helper function containing shared logic for XInputGetState and XInputGetStateEx
static DWORD ProcessXInputGetState(DWORD dwUserIndex, XINPUT_STATE* pState, std::atomic<uint64_t>& update_ns_field,
                                   const char* error_function_name,
                                   const std::function<DWORD(DWORD, XINPUT_STATE*)>& call_original_func) {
    // Note pState may be null if caller wants to check if device is connected
    // Measure timing for smooth call rate calculation
    auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();
    if (shared_state && dwUserIndex == 0) {
        uint64_t current_time_ns = utils::get_now_ns();
        uint64_t last_call_time = shared_state->last_xinput_call_time_ns.load();

        if (last_call_time > 0) {
            uint64_t time_since_last_call_ns = current_time_ns - last_call_time;
            // Only update if time since last call is reasonable (ignore if > 1000ms)
            if (time_since_last_call_ns < 1 * utils::SEC_TO_NS) {  // 1 second in nanoseconds
                uint64_t old_update_ns = update_ns_field.load();
                uint64_t new_update_ns = UpdateRollingAverage(time_since_last_call_ns, old_update_ns);
                update_ns_field.store(new_update_ns);
            }
        }
        shared_state->last_xinput_call_time_ns.store(current_time_ns);
    }

    DWORD result = call_original_func(dwUserIndex, pState);
    // Note pState may be null if caller wants to check if device is connected
    if (pState == nullptr) {
        return result;
    }
    // Injected input (debug pipe `host pad`) on pad 0 with no real pad: report a connected idle pad.
    if (result != ERROR_SUCCESS && dwUserIndex == 0 && shared_state
        && (shared_state->override_state.buttons_pressed_mask.load() != 0
            || !std::isinf(shared_state->override_state.left_stick_x.load()))) {
        *pState = {};
        result = ERROR_SUCCESS;
    }

    const bool module_on = g_controller_module_on.load();
    if (result == ERROR_SUCCESS) {
        // Mark controller as connected in shared state
        if (shared_state && dwUserIndex < XUSER_MAX_COUNT) {
            shared_state->controller_connected[dwUserIndex] =
                display_commander::widgets::xinput_widget::ControllerState::Connected;
        }
        // Store the frame ID when XInput is successfully detected
        uint64_t current_frame_id = g_global_frame_id.load();
        g_last_xinput_detected_frame_id.store(current_frame_id);

        auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();

        // Store original state for UI tracking (before any modifications)
        XINPUT_STATE original_state = *pState;

        // Apply override state if set (check before suppression)
        if (shared_state) {
            float override_lx = shared_state->override_state.left_stick_x.load();
            float override_ly = shared_state->override_state.left_stick_y.load();
            float override_rx = shared_state->override_state.right_stick_x.load();
            float override_ry = shared_state->override_state.right_stick_y.load();
            WORD override_buttons = shared_state->override_state.buttons_pressed_mask.load();

            // Apply stick overrides (INFINITY means not overridden)
            if (!std::isinf(override_lx)) {
                pState->Gamepad.sThumbLX = FloatToShort(override_lx);
            }
            if (!std::isinf(override_ly)) {
                pState->Gamepad.sThumbLY = FloatToShort(override_ly);
            }
            if (!std::isinf(override_rx)) {
                pState->Gamepad.sThumbRX = FloatToShort(override_rx);
            }
            if (!std::isinf(override_ry)) {
                pState->Gamepad.sThumbRY = FloatToShort(override_ry);
            }

            // Apply button override (mask 0 means no override)
            if (override_buttons != 0) {
                pState->Gamepad.wButtons |= override_buttons;
            }
        }

        const bool blocked = display_commanderhooks::ShouldBlockGamepadInput();
        if (module_on) {
            // While another program is in front the shortcuts and mapped keys rest too (keys that are down get released).
            if (blocked && IsAppInBackground()) pState->Gamepad = {};

            // Process input normally
            if (shared_state && shared_state->swap_a_b_buttons.load()) {
                const WORD buttons = pState->Gamepad.wButtons;
                WORD swapped = buttons & ~(XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B);
                if (buttons & XINPUT_GAMEPAD_A) swapped |= XINPUT_GAMEPAD_B;
                if (buttons & XINPUT_GAMEPAD_B) swapped |= XINPUT_GAMEPAD_A;
                pState->Gamepad.wButtons = swapped;
            }

            // Apply stick mapping and center calibration
            if (shared_state) {
                ApplyThumbstickProcessing(pState, shared_state);
            }

            // Button remapping, Home chords and "Block Gamepad Input When Home Button Pressed"
            display_commander::input_remapping::process_gamepad_input_for_remapping(dwUserIndex, pState);

            // Process autofire
            display_commander::widgets::xinput_widget::ProcessAutofire(dwUserIndex, pState);
        }

        if (blocked || (shared_state && shared_state->test_gamepad_suppression.load())) {
            pState->Gamepad = {};
        }
        if (blocked && dwUserIndex < XUSER_MAX_COUNT) {
            // Many games set the vibration only when it changes: the one from before would go on.
            if (const XInputSetState_pfn set_state = g_vibrating[dwUserIndex].exchange(nullptr); set_state != nullptr) {
                XINPUT_VIBRATION still{};
                set_state(dwUserIndex, &still);
            }
        }

        if (dwUserIndex < XUSER_MAX_COUNT) {
            utils::SRWLockExclusive lock(g_last_states_lock);
            XINPUT_STATE& last = g_last_states[dwUserIndex];
            if (memcmp(&last.Gamepad, &pState->Gamepad, sizeof(last.Gamepad)) != 0) {
                last.Gamepad = pState->Gamepad;
                ++last.dwPacketNumber;
            }
            pState->dwPacketNumber = last.dwPacketNumber;
        }

        // Always update the UI state with the original state (before suppression/modifications)
        // This ensures the UI shows the actual controller state regardless of suppression
        display_commander::widgets::xinput_widget::UpdateXInputState(dwUserIndex, &original_state);
    } else {
        if (module_on) display_commander::input_remapping::release_disconnected_gamepad_for_remapping(dwUserIndex);
        // Mark controller as disconnected in shared state
        if (dwUserIndex < XUSER_MAX_COUNT) {
            auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();
            if (shared_state) {
                shared_state->controller_connected[dwUserIndex] =
                    display_commander::widgets::xinput_widget::ControllerState::Unconnected;
            }
        }
        if (dwUserIndex == 0 && result != ERROR_DEVICE_NOT_CONNECTED) {
            LogErrorThrottled(10, "XXX XInput Controller %lu: %s failed with error %lu (Perhaps disable steam input?)",
                              dwUserIndex, error_function_name, result);
        }
    }

    return result;
}

// Per-module implementation helpers used by the per-DLL detours.
// These route calls to the correct original function for the specific xinput DLL.
static DWORD WINAPI XInputGetState_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_STATE* pState) {
    std::optional<ScopedDurationReporter> getstate0_timer;
    if (dwUserIndex == 0) {
        g_getstate_userindex0_calls.fetch_add(1, std::memory_order_relaxed);
        getstate0_timer.emplace([](std::uint64_t elapsed_ns) {
            g_getstate_userindex0_last_duration_ns.store(elapsed_ns, std::memory_order_relaxed);
        });
    }
    CALL_GUARD(utils::get_now_ns());
    if (pState == nullptr) {
        return ERROR_INVALID_PARAMETER;
    }

    // Get shared state for timing field access
    auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();
    if (!shared_state) {
        return ERROR_DEVICE_NOT_CONNECTED;
    }

    // Lambda to call original function for the specific module, with sensible fallbacks
    auto call_original = [module_index](DWORD user_index, XINPUT_STATE* state) -> DWORD {
        XInputGetStateEx_pfn get_state_ex = nullptr;
        XInputGetState_pfn get_state = nullptr;

        if (module_index < original_xinput_get_state_ex_procs.size()) {
            get_state_ex = original_xinput_get_state_ex_procs[module_index];
        }
        if (module_index < original_xinput_get_state_procs.size()) {
            get_state = original_xinput_get_state_procs[module_index];
        }

        // XInputGetStateEx also has the Home button, for the shortcuts
        if (get_state_ex != nullptr && (get_state == nullptr || g_controller_module_on.load())) {
            return get_state_ex(user_index, state);
        }

        // Fallback to the module-specific XInputGetState if available
        if (get_state != nullptr) {
            return get_state(user_index, state);
        }

        return ERROR_DEVICE_NOT_CONNECTED;
    };

    const XInputCall call;
    if (!call.from_game) return call_original(dwUserIndex, pState);
    return ProcessXInputGetState(dwUserIndex, pState, shared_state->xinput_getstate_update_ns, "GetState",
                                 call_original);
}

static DWORD WINAPI XInputGetStateEx_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_STATE* pState) {
    CALL_GUARD(utils::get_now_ns());
    if (pState == nullptr) {
        return ERROR_INVALID_PARAMETER;
    }

    // Get shared state for timing field access
    auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();
    if (!shared_state) {
        return ERROR_DEVICE_NOT_CONNECTED;
    }

    // Lambda to call original function for the specific module, with sensible fallbacks
    auto call_original = [module_index](DWORD user_index, XINPUT_STATE* state) -> DWORD {
        XInputGetStateEx_pfn get_state_ex = nullptr;

        if (module_index < original_xinput_get_state_ex_procs.size()) {
            get_state_ex = original_xinput_get_state_ex_procs[module_index];
        }

        // Prefer the module-specific XInputGetStateEx if available
        if (get_state_ex != nullptr) {
            return get_state_ex(user_index, state);
        }

        return ERROR_DEVICE_NOT_CONNECTED;
    };

    const XInputCall call;
    if (!call.from_game) return call_original(dwUserIndex, pState);
    return ProcessXInputGetState(dwUserIndex, pState, shared_state->xinput_getstateex_update_ns, "GetStateEx",
                                 call_original);
}

static DWORD WINAPI XInputSetState_Detour_Impl(size_t module_index, DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    CALL_GUARD(utils::get_now_ns());
    if (pVibration == nullptr) {
        return ERROR_INVALID_PARAMETER;
    }

    // Get vibration amplification setting
    auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState();
    float amplification = 1.0f;
    const XInputCall call;
    if (!call.from_game) {
        // changed already
    } else if (display_commanderhooks::ShouldBlockGamepadInput()) {
        amplification = 0.0f;  // not left out: it may be the call that ends the vibration
    } else if (shared_state && g_controller_module_on.load()) {
        amplification = shared_state->vibration_amplification.load();
    }

    // Apply amplification if enabled (amplification != 1.0)
    XINPUT_VIBRATION vibration = *pVibration;
    if (amplification != 1.0f) {
        // Convert WORD (0-65535) to float, apply amplification, clamp, and convert back
        float left_speed = static_cast<float>(vibration.wLeftMotorSpeed);
        float right_speed = static_cast<float>(vibration.wRightMotorSpeed);

        left_speed *= amplification;
        right_speed *= amplification;

        // Clamp to valid range (0-65535)
        left_speed = (left_speed < 0.0f) ? 0.0f : (left_speed > 65535.0f) ? 65535.0f : left_speed;
        right_speed = (right_speed < 0.0f) ? 0.0f : (right_speed > 65535.0f) ? 65535.0f : right_speed;

        vibration.wLeftMotorSpeed = static_cast<WORD>(left_speed);
        vibration.wRightMotorSpeed = static_cast<WORD>(right_speed);
    }

    XInputSetState_pfn set_state = nullptr;
    if (module_index < original_xinput_set_state_procs.size()) {
        set_state = original_xinput_set_state_procs[module_index];
    }
    if (set_state == nullptr) {
        set_state = XInputSetState_Direct;  // e.g. vibration test when no XInput DLL hooked yet
    }
    if (set_state == nullptr) {
        return ERROR_DEVICE_NOT_CONNECTED;
    }

    if (call.from_game && dwUserIndex < XUSER_MAX_COUNT) {
        const bool vibrates = vibration.wLeftMotorSpeed != 0 || vibration.wRightMotorSpeed != 0;
        g_vibrating[dwUserIndex].store(vibrates ? set_state : nullptr);
    }
    return set_state(dwUserIndex, &vibration);
}

DWORD WINAPI XInputSetState_Detour(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration) {
    return XInputSetState_Detour_Impl(0, dwUserIndex, pVibration);
}

std::uint64_t GetXInputGetStateUserIndexZeroCallCount() {
    return g_getstate_userindex0_calls.load(std::memory_order_relaxed);
}

std::uint64_t GetXInputGetStateUserIndexZeroLastDurationNs() {
    return g_getstate_userindex0_last_duration_ns.load(std::memory_order_relaxed);
}

bool IsXInputHooksInstalled() { return g_xinput_hooks_installed.load(std::memory_order_relaxed); }

bool InstallXInputHooks() {
    // Check if XInput hooks should be suppressed
    if (display_commanderhooks::HookSuppressionManager::GetInstance().ShouldSuppressHook(
            display_commanderhooks::HookType::XINPUT)) {
        return false;
    }

    // Hook all XInput DLLs that are loaded
    bool hooked = false;
    for (size_t idx = 0; idx < std::size(xinput_modules); ++idx) {
        const HMODULE module = GetModuleHandleA(xinput_modules[idx]);
        if (module == nullptr || hooked_modules[idx].exchange(true)) continue;

        const auto hook = [&](LPCSTR function, auto detour, auto* original, const char* name) {
            const FARPROC target = GetProcAddress(module, function);
            if (target == nullptr) return;
            const bool ok = CreateAndEnableHook(reinterpret_cast<LPVOID>(target), reinterpret_cast<LPVOID>(detour),
                                                reinterpret_cast<LPVOID*>(original), name);
            LogInfo("%s %s in %s", ok ? "Hooked" : "Could not hook", name, xinput_modules[idx]);
            hooked |= ok;
        };
        hook("XInputGetState", xinput_get_state_detours[idx], &original_xinput_get_state_procs[idx], "XInputGetState");
        // Ordinal 100: XInputGetState with the Home button, many games use it
        hook(reinterpret_cast<LPCSTR>(100), xinput_get_state_ex_detours[idx], &original_xinput_get_state_ex_procs[idx],
             "XInputGetStateEx");
        hook("XInputSetState", xinput_set_state_detours[idx], &original_xinput_set_state_procs[idx], "XInputSetState");
    }
    if (!hooked) return false;

    g_xinput_hooks_installed.store(true);
    display_commanderhooks::HookSuppressionManager::GetInstance().MarkHookInstalled(
        display_commanderhooks::HookType::XINPUT);
    return true;
}

void SetControllerModuleOn(bool on) {
    g_controller_module_on.store(on);
    if (on) {
        InstallXInputHooks();
        return;
    }
    if (auto shared_state = display_commander::widgets::xinput_widget::XInputWidget::GetSharedState()) {
        shared_state->test_gamepad_suppression.store(false);
    }
    // Lets go of everything the module holds down.
    for (DWORD i = 0; i < XUSER_MAX_COUNT; ++i) {
        display_commander::input_remapping::release_disconnected_gamepad_for_remapping(i);
    }
}

void InstallXInputHooksForBlocking() {
    // "While a controller is connected" has to see that the game reads one.
    if (settings::g_mainTabSettings.gamepad_input_blocking.GetValue() != static_cast<int>(InputBlockingMode::kDisabled)
        || settings::g_mainTabSettings.mouse_input_blocking.GetValue()
               == static_cast<int>(InputBlockingMode::kEnabledWhenXInputDetected)) {
        InstallXInputHooks();
    }
}

}  // namespace display_commanderhooks
