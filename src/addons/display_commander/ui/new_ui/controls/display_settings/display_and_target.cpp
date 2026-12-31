// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_settings_internal.hpp"
#include "display/display_mode/display_controls_query_worker.hpp"
#include "display/display_mode/display_controls_ui.hpp"

namespace ui::new_ui {

void DrawDisplaySettings_DisplayAndTarget(display_commander::ui::IImGuiWrapper& imgui,
                                         reshade::api::effect_runtime* runtime) {
    {
        // Target Display list and selection (needed for refresh rate fallback on same line as Game Render Resolution)
        auto display_info = display_cache::g_displayCache.GetDisplayInfoForUI();
        const std::string chosen_id = settings::g_mainTabSettings.selected_extended_display_device_id.GetValue();
        const HMONITOR game_monitor =
            MonitorFromWindow(display_commanderhooks::GetGameWindow(), MONITOR_DEFAULTTONEAREST);
        auto selected = std::ranges::find(display_info, chosen_id, &display_cache::DisplayInfoForUI::extended_device_id);
        if (selected == display_info.end()) {  // Switched off: the game stays where it is
            selected = std::ranges::find(display_info, game_monitor, &display_cache::DisplayInfoForUI::monitor_handle);
        }
        int selected_index = selected == display_info.end() ? 0 : static_cast<int>(selected - display_info.begin());

        // Backbuffer size: from runtime when available, else from game render size
        uint32_t backbuffer_w = 0;
        uint32_t backbuffer_h = 0;
        reshade::api::format backbuffer_format = reshade::api::format::unknown;
        backbuffer_w = static_cast<uint32_t>(g_game_render_width.load());
        backbuffer_h = static_cast<uint32_t>(g_game_render_height.load());
        if (backbuffer_w == 0 || backbuffer_h == 0) {
            auto desc_ptr = g_last_swapchain_desc_post.load();
            if (desc_ptr != nullptr) {
                backbuffer_w = desc_ptr->back_buffer.texture.width;
                backbuffer_h = desc_ptr->back_buffer.texture.height;
                backbuffer_format = desc_ptr->back_buffer.texture.format;
            }
        } else {
            auto desc_ptr = g_last_swapchain_desc_post.load();
            if (desc_ptr != nullptr) {
                backbuffer_format = desc_ptr->back_buffer.texture.format;
            }
        }

        if (backbuffer_w > 0 && backbuffer_h > 0) {
            imgui.TextColored(ui::colors::TEXT_LABEL, "Render resolution:");
            imgui.SameLine();
            imgui.Text("%ux%u", static_cast<unsigned>(backbuffer_w), static_cast<unsigned>(backbuffer_h));

            // Bit depth from runtime or swapchain desc (optional, in parens)
            const char* bit_depth_str = nullptr;
            switch (backbuffer_format) {
                case reshade::api::format::r8g8b8a8_unorm:
                case reshade::api::format::b8g8r8a8_unorm:     bit_depth_str = "8-bit"; break;
                case reshade::api::format::r10g10b10a2_unorm:  bit_depth_str = "10-bit"; break;
                case reshade::api::format::r16g16b16a16_float: bit_depth_str = "16-bit"; break;
                default:                                       break;
            }
            if (bit_depth_str != nullptr) {
                imgui.SameLine();
                imgui.TextColored(ui::colors::TEXT_DIMMED, " (%s)", bit_depth_str);
            }

            // Refresh rate on same line from selected display's configured rate (display cache)
            imgui.SameLine();
            imgui.TextColored(ui::colors::TEXT_LABEL, "Refresh rate:");
            imgui.SameLine();
            imgui.Text("%s", display_info.empty() ? "?" : display_info[selected_index].refresh_rate.c_str());
            if (imgui.IsItemHovered()) {
                imgui.SetTooltipEx(
                    "Render resolution: the resolution the game requested (before any modifications).\n"
                    "Refresh rate: selected display's configured rate from the display list.");
            }

            // VRAM and RAM usage on one line under Render resolution
            uint64_t vram_used = 0;
            uint64_t vram_total = 0;
            if (display_commander::dxgi::GetVramInfo(&vram_used, &vram_total) && vram_total > 0) {
                const uint64_t used_mib = vram_used / (1024ULL * 1024ULL);
                const uint64_t total_mib = vram_total / (1024ULL * 1024ULL);
                imgui.TextColored(ui::colors::TEXT_LABEL, "VRAM:");
                imgui.SameLine();
                imgui.Text("%llu / %llu MiB", static_cast<unsigned long long>(used_mib),
                           static_cast<unsigned long long>(total_mib));
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx(
                        "Video memory this game uses / how much Windows lets it use. Other programs are not counted.");
                }
            } else {
                imgui.TextColored(ui::colors::TEXT_LABEL, "VRAM:");
                imgui.SameLine();
                imgui.TextColored(ui::colors::TEXT_DIMMED, "N/A");
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx("VRAM unavailable (DXGI adapter or budget query failed).");
                }
            }

            // RAM (system memory) on the same line: X(Y)/Z = system used (current process used) / total
            imgui.SameLine();
            MEMORYSTATUSEX mem_status = {};
            mem_status.dwLength = sizeof(mem_status);
            if (GlobalMemoryStatusEx(&mem_status) != 0 && mem_status.ullTotalPhys > 0) {
                const uint64_t ram_used = mem_status.ullTotalPhys - mem_status.ullAvailPhys;
                const uint64_t ram_used_mib = ram_used / (1024ULL * 1024ULL);
                const uint64_t ram_total_mib = mem_status.ullTotalPhys / (1024ULL * 1024ULL);
                PROCESS_MEMORY_COUNTERS pmc = {};
                pmc.cb = sizeof(pmc);
                const bool have_process = (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)) != 0);
                const uint64_t process_mib = have_process ? (pmc.WorkingSetSize / (1024ULL * 1024ULL)) : 0;
                imgui.TextColored(ui::colors::TEXT_LABEL, "RAM:");
                imgui.SameLine();
                if (have_process) {
                    imgui.Text("%llu (%llu) / %llu MiB", static_cast<unsigned long long>(ram_used_mib),
                               static_cast<unsigned long long>(process_mib),
                               static_cast<unsigned long long>(ram_total_mib));
                } else {
                    imgui.Text("%llu / %llu MiB", static_cast<unsigned long long>(ram_used_mib),
                               static_cast<unsigned long long>(ram_total_mib));
                }
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx("Memory in use by all programs (by this game) / memory of the PC.");
                }
            } else {
                imgui.TextColored(ui::colors::TEXT_LABEL, "RAM:");
                imgui.SameLine();
                imgui.TextColored(ui::colors::TEXT_DIMMED, "N/A");
                if (imgui.IsItemHovered()) {
                    imgui.SetTooltipEx("System memory info unavailable.");
                }
            }
        }

        // Target Display dropdown (left-aligned with Render resolution / VRAM; flat frame — similar to DC folder buttons)
        std::vector<const char*> monitor_c_labels;
        monitor_c_labels.reserve(display_info.size() + 1);
        monitor_c_labels.push_back("Automatic: the display the game is on");
        for (const auto& info : display_info) {
            monitor_c_labels.push_back(info.display_label.c_str());
        }

        float preview_text_w = imgui.CalcTextSize("—").x;
        for (const char* lbl : monitor_c_labels) {
            preview_text_w = (std::max)(preview_text_w, imgui.CalcTextSize(lbl).x);
        }
        const ImGuiStyle& st = imgui.GetStyle();
        const float combo_ctrl_w =
            preview_text_w + (st.FramePadding.x * 2.f) + st.ItemInnerSpacing.x + imgui.GetTextLineHeight() + 4.f;

        //ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5f, 0.5f));
        // ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.f);
         //const ImVec4 frame_bg_clear(0.f, 0.f, 0.f, 0.f);
        //imgui.PushStyleColor(ImGuiCol_FrameBg, frame_bg_clear);
        //imgui.PushStyleColor(ImGuiCol_FrameBgHovered, frame_bg_clear);
        //imgui.PushStyleColor(ImGuiCol_FrameBgActive, frame_bg_clear);

        //PushFpsLimiterSliderColumnAlign(imgui, GetMainTabCheckboxColumnGutter(imgui));
        imgui.BeginGroup();
        imgui.SetNextItemWidth(600.f);  // combo_ctrl_w);

        static bool s_target_display_changed = false;
        // A picked display that is switched off is shown as automatic, that is what it does.
        int combo_index = !chosen_id.empty() && selected != display_info.end() && selected->extended_device_id == chosen_id
                              ? selected_index + 1
                              : 0;
        if (imgui.Combo("##TargetDisplay", &combo_index, monitor_c_labels.data(),
                        static_cast<int>(monitor_c_labels.size()))) {
            if (combo_index >= 0 && combo_index <= static_cast<int>(display_info.size())) {
                s_target_display_changed = true;
                // Store extended device ID so Win+Left/Right and window management use the same value.
                const std::string new_device_id =
                    combo_index == 0 ? std::string() : display_info[combo_index - 1].extended_device_id;
                settings::g_mainTabSettings.selected_extended_display_device_id.SetValue(new_device_id);
                settings::g_mainTabSettings.target_extended_display_device_id.SetValue(new_device_id);

                LogInfo("Target monitor changed to device ID: %s", new_device_id.c_str());
                modules::display_controls::NotifyDisplaysChanged();  // rebuild the mode list for the new display
            }
        }
        const bool target_display_combo_hovered = imgui.IsItemHovered();
        imgui.SameLine(0.f, st.ItemInnerSpacing.x);
        imgui.TextColored(ui::colors::TEXT_LABEL, "Target Display");
        const bool target_display_label_hovered = imgui.IsItemHovered();
        imgui.EndGroup();

        //imgui.PopStyleColor(3);
        //ImGui::PopStyleVar(2);
        if (target_display_combo_hovered || target_display_label_hovered) {
            std::string tooltip_text =
                "The display for the window mode, resolution, refresh rate and HDR.\n"
                "Automatic: the one the game is on, also after you move the game (Win+Shift+Arrow).\n"
                "A display that you pick keeps the game: it goes back there when it is moved.";
            for (const auto& info : display_info) {
                if (info.monitor_handle == game_monitor) tooltip_text += "\n\nGame window is on: " + info.display_label;
            }
            imgui.SetTooltipEx("%s", tooltip_text.c_str());
        }
        // Warn if mode does not resize; moving to another display isn't implemented in those modes
        const WindowMode mode = GetCurrentWindowMode();
        if (s_target_display_changed
            && (mode == WindowMode::kNoChanges || mode == WindowMode::kPreventFullscreenNoResize)) {
            imgui.TextColored(ui::colors::TEXT_WARNING, ICON_FK_WARNING
                              "Warning: Moving to another display isn't implemented in this window mode.");
        }

        modules::display_controls::DrawDisplayModeControls(imgui);
    }
}

}  // namespace ui::new_ui

