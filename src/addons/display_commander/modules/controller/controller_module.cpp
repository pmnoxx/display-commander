// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "controller_module.hpp"
#include "controller_tab.hpp"

// Source Code <Display Commander>
#include "../../settings/advanced_tab_settings.hpp"
#include "../../utils/logging.hpp"
#include "input_remapping.hpp"
#include "remapping_widget.hpp"
#include "windows_gaming_input_hooks.hpp"
#include "xinput_hooks.hpp"
#include "xinput_widget.hpp"

// Libraries <ReShade> / <imgui>
#include <reshade.hpp>

// Libraries <standard C++>
#include <cwchar>

namespace modules::controller {

namespace {
// Before the game asks for the first time: that request loads windows.gaming.input.dll.
void InstallWindowsGamingInputHooksIfWanted() {
    if (settings::g_advancedTabSettings.suppress_wgi_enabled.GetValue()) {
        display_commanderhooks::InstallWindowsGamingInputHooks();
    }
}

void UninstallWindowsGamingInputHooksForController() {
    display_commanderhooks::UninstallWindowsGamingInputHooks();
    LogInfo("[ControllerModule] Windows.Gaming.Input hooks uninstalled");
}
}  // namespace

void Initialize(ModuleConfigApi* config_api) {
    (void)config_api;
    display_commander::widgets::xinput_widget::InitializeXInputWidget();
    display_commander::widgets::remapping_widget::InitializeRemappingWidget();
    display_commander::input_remapping::initialize_input_remapping();
    LogInfo("[ControllerModule] Input remapping initialized");
}

void OnEnabled() {
    display_commanderhooks::SetControllerModuleOn(true);
    InstallWindowsGamingInputHooksIfWanted();
}

void OnDisabled() {
    display_commanderhooks::SetControllerModuleOn(false);
    UninstallWindowsGamingInputHooksForController();
}

void OnUninstallApiHooks() { UninstallWindowsGamingInputHooksForController(); }

void OnReshadePresentBefore() { display_commander::widgets::xinput_widget::XInputWidget::OnPresent(); }

void OnLibraryLoaded(HMODULE h_module, const wchar_t* module_path_lower) {
    if (!modules::IsModuleEnabled("controller") || h_module == nullptr || module_path_lower == nullptr) {
        return;
    }
    if (std::wcsstr(module_path_lower, L"xinput") != nullptr) {
        display_commanderhooks::InstallXInputHooks();
    }
    if (std::wcsstr(module_path_lower, L"combase.dll") != nullptr) {
        InstallWindowsGamingInputHooksIfWanted();
    }
}

void DrawTab(display_commander::ui::IImGuiWrapper& imgui, reshade::api::effect_runtime* runtime) {
    (void)runtime;
    DrawControllerTab(imgui);
}

}  // namespace modules::controller
