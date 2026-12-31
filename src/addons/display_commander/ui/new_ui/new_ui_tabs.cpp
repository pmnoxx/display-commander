// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "new_ui_tabs.hpp"
#include "../../globals.hpp"
#include "../../modules/module_registry.hpp"
#include "../../settings/main_tab_settings.hpp"
#include "../../ui/imgui_wrapper_reshade.hpp"
#include "../../ui/ui_scale.hpp"
#include "../../utils/detour_call_tracker.hpp"
#include "../../utils/logging.hpp"
#if defined(DISPLAY_COMMANDER_DEBUG_TABS)
#include "debug/debug_tab.hpp"
#endif
#include "hotkeys_tab.hpp"
#include "main_new_tab.hpp"

// Libraries <ReShade> / <imgui>
#include <imgui.h>
#include <reshade_imgui.hpp>

// Libraries <standard C++>
#include <algorithm>
#include <cstdio>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

// Current section of the rendering UI (for crash/stuck reporting). Global namespace to match globals.hpp extern.
std::atomic<const char*> g_rendering_ui_section{nullptr};

namespace ui::new_ui {

namespace {

constexpr int kFontScaledStyleVarCount = 9;

/** Font-relative style scaling + fixed max-width child so every tab shares the same client width. */
struct FontScaledUiLayoutScope {
    display_commander::ui::IImGuiWrapper& gui_;

    explicit FontScaledUiLayoutScope(display_commander::ui::IImGuiWrapper& g) : gui_(g) {
        const float s = display_commander::ui::get_ui_scale(g);
        const ImGuiStyle& st = g.GetStyle();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(st.ItemSpacing.x * s, st.ItemSpacing.y * s));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(st.FramePadding.x * s, st.FramePadding.y * s));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemInnerSpacing,
                            ImVec2(st.ItemInnerSpacing.x * s, st.ItemInnerSpacing.y * s));
        ImGui::PushStyleVar(ImGuiStyleVar_IndentSpacing, st.IndentSpacing * s);
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(st.CellPadding.x * s, st.CellPadding.y * s));
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, st.ScrollbarSize * s);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, st.GrabMinSize * s);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(st.WindowPadding.x * s, st.WindowPadding.y * s));
        ImGui::PushStyleVar(ImGuiStyleVar_TabRounding, st.TabRounding * s);

        // The scroll bar gets its own room next to the content.
        const float cap_w = display_commander::ui::scale_px(g, display_commander::ui::kUiMaxContentWidthPx)
                            + ImGui::GetStyle().ScrollbarSize;
        const float avail_x = g.GetContentRegionAvail().x;
        float child_w = cap_w;
        if (avail_x > 0.0f) {
            child_w = (std::min)(cap_w, avail_x);
        }
        gui_.BeginChild("dc_ui_content_cap", ImVec2(child_w, 0.0f), false);
    }

    ~FontScaledUiLayoutScope() {
        gui_.EndChild();
        ImGui::PopStyleVar(kFontScaledStyleVarCount);
    }

    FontScaledUiLayoutScope(const FontScaledUiLayoutScope&) = delete;
    FontScaledUiLayoutScope& operator=(const FontScaledUiLayoutScope&) = delete;
};

}  // namespace

// Global tab manager instance
TabManager g_tab_manager;

// A module's tab follows the "Tab" checkbox of the module, the Hotkeys tab has its own checkbox.
static bool IsTabVisible(const std::string& tab_id) {
    if (tab_id == "hotkeys") {
        return settings::g_mainTabSettings.show_hotkeys_tab.GetValue();
    }
    return modules::IsModuleTabVisible(tab_id);
}

// TabManager implementation
TabManager::TabManager() : active_tab_(0) {
    // Initialize with empty vector
    tabs_.store(std::make_shared<const std::vector<Tab>>(std::vector<Tab>{}));
}

void TabManager::AddTab(const std::string& name, const std::string& id,
                        std::function<void(reshade::api::effect_runtime* runtime)> on_draw) {
    // Get current tabs atomically
    auto current_tabs = tabs_.load();

    // Create new vector with existing tabs plus the new one
    auto new_tabs = std::make_shared<std::vector<Tab>>(*current_tabs);
    new_tabs->push_back({name, id, on_draw});

    // Atomically replace the tabs with const version
    // This ensures thread-safe updates with copy-on-write semantics
    tabs_.store(std::shared_ptr<const std::vector<Tab>>(new_tabs));
}

bool TabManager::HasTab(const std::string& id) const {
    auto current_tabs = tabs_.load();
    if (!current_tabs) {
        return false;
    }
    for (const auto& tab : *current_tabs) {
        if (tab.id == id) {
            return true;
        }
    }
    return false;
}

void TabManager::Draw(reshade::api::effect_runtime* runtime, display_commander::ui::IImGuiWrapper& gui) {
    g_rendering_ui_section.store("ui:draw:entry", std::memory_order_release);

    // Get current tabs atomically
    auto current_tabs = tabs_.load();

    // Safety check for null pointer (should never happen with proper initialization)
    if (!current_tabs || current_tabs->empty()) {
        g_rendering_ui_section.store(nullptr, std::memory_order_release);
        LogError("No tabs to draw");
        return;
    }

    g_rendering_ui_section.store("ui:draw:visible_count", std::memory_order_release);

    // Count visible tabs first
    int visible_tab_count = 0;
    int first_visible_tab_index = -1;

    for (size_t i = 0; i < current_tabs->size(); ++i) {
        if (IsTabVisible((*current_tabs)[i].id)) {
            visible_tab_count++;
            if (first_visible_tab_index == -1) {
                first_visible_tab_index = static_cast<int>(i);
            }
        }
    }

    {
        FontScaledUiLayoutScope scaled_layout(gui);

        // If only one tab is visible, draw it directly without tab bar
        if (visible_tab_count == 1) {
            if (first_visible_tab_index >= 0 && (*current_tabs)[first_visible_tab_index].on_draw) {
                static thread_local char s_ui_section_buf[64];
                snprintf(s_ui_section_buf, sizeof(s_ui_section_buf), "ui:tab:%s",
                         (*current_tabs)[first_visible_tab_index].id.c_str());
                g_rendering_ui_section.store(s_ui_section_buf, std::memory_order_release);
                (*current_tabs)[first_visible_tab_index].on_draw(runtime);
            }
            g_rendering_ui_section.store("ui:draw:done", std::memory_order_release);
            return;
        }

        g_rendering_ui_section.store("ui:draw:tab_bar", std::memory_order_release);

        // Draw tab bar only when multiple tabs are visible
        if (gui.BeginTabBar("MainTabs", 0)) {
            // The saved tab, whenever the window (re)appears: also after a restart or a recreated ImGui context.
            const bool restore = ImGui::IsWindowAppearing();
            for (size_t i = 0; i < current_tabs->size(); ++i) {
                if (!IsTabVisible((*current_tabs)[i].id)) {
                    continue;
                }

                const bool select =
                    restore && (*current_tabs)[i].id == settings::g_mainTabSettings.active_tab.GetValue();
                const bool visible = gui.BeginTabItem((*current_tabs)[i].name.c_str(), nullptr,
                                                      select ? ImGuiTabItemFlags_SetSelected : 0);
                // Only the user's choice: a saved tab that is hidden now stays saved.
                if (ImGui::IsItemActivated()) {
                    settings::g_mainTabSettings.active_tab.SetValue((*current_tabs)[i].id);
                }
                if (visible) {
                    active_tab_ = static_cast<int>(i);

                    // Draw tab content
                    if ((*current_tabs)[i].on_draw) {
                        static thread_local char s_ui_section_buf[64];
                        snprintf(s_ui_section_buf, sizeof(s_ui_section_buf), "ui:tab:%s",
                                 (*current_tabs)[i].id.c_str());
                        g_rendering_ui_section.store(s_ui_section_buf, std::memory_order_release);
                        (*current_tabs)[i].on_draw(runtime);
                    }

                    gui.EndTabItem();
                }
            }
            gui.EndTabBar();
        }
    }
    g_rendering_ui_section.store("ui:draw:done", std::memory_order_release);
}

// Initialize the new UI system
void InitializeNewUI() {
    CALL_GUARD_NO_TS();
    // call guard

    LogInfo("Initializing new UI");

    // Ensure settings for main and advanced tabs are loaded at UI init time
    ui::new_ui::InitMainNewTab();

    modules::InitializeModuleRegistry();

    g_tab_manager.AddTab(
        "Main", "main_new",
        [](reshade::api::effect_runtime* runtime) {
            try {
                display_commander::ui::ImGuiWrapperReshade wrapper;
                ui::new_ui::DrawMainNewTab(ui::new_ui::GetGraphicsApiFromRuntime(runtime), wrapper, runtime);
            } catch (const std::exception& e) {
                LogError("Error drawing main new tab: %s", e.what());
            } catch (...) {
                LogError("Unknown error drawing main new tab");
            }
        });

    g_tab_manager.AddTab(
        "Hotkeys", "hotkeys",
        [](reshade::api::effect_runtime* runtime) {
            (void)runtime;
            try {
                display_commander::ui::ImGuiWrapperReshade wrapper;
                ui::new_ui::DrawHotkeysTab(wrapper);
            } catch (const std::exception& e) {
                LogError("Error drawing hotkeys tab: %s", e.what());
            } catch (...) {
                LogError("Unknown error drawing hotkeys tab");
            }
        });

    const std::vector<modules::ModuleDescriptor> modules_list = modules::GetModules();
    for (const modules::ModuleDescriptor& module : modules_list) {
        if (!module.has_tab || module.tab_id.empty()) {
            continue;
        }
        if (g_tab_manager.HasTab(module.tab_id)) {
            continue;
        }
        g_tab_manager.AddTab(
            module.tab_name, module.tab_id,
            [module_id = module.id](reshade::api::effect_runtime* runtime) {
                try {
                    display_commander::ui::ImGuiWrapperReshade wrapper;
                    modules::DrawModuleTabById(module_id, wrapper, runtime);
                } catch (const std::exception& e) {
                    LogError("Error drawing module tab '%s': %s", module_id.c_str(), e.what());
                } catch (...) {
                    LogError("Unknown error drawing module tab '%s'", module_id.c_str());
                }
            });
    }

#if defined(DISPLAY_COMMANDER_DEBUG_TABS)
    // After module tabs: single Debug tab with nested sub-tabs (see debug/debug_tab.cpp).
    g_tab_manager.AddTab(
        "Debug", "debug",
        [](reshade::api::effect_runtime* runtime) {
            (void)runtime;
            try {
                display_commander::ui::ImGuiWrapperReshade wrapper;
                ui::new_ui::debug::DrawDebugTab(wrapper);
            } catch (const std::exception& e) {
                LogError("Error drawing Debug tab: %s", e.what());
            } catch (...) {
                LogError("Unknown error drawing Debug tab");
            }
        });
#endif
}

// Draw the new UI
void DrawNewUI(reshade::api::effect_runtime* runtime, display_commander::ui::IImGuiWrapper& gui) {
    g_tab_manager.Draw(runtime, gui);
}

}  // namespace ui::new_ui
