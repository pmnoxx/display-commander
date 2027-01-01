// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "display_controls_ui.hpp"
#include "display_controls_confirm.hpp"
#include "display_controls_display_mode.hpp"
#include "display_controls_query_worker.hpp"
#include "display_controls_settings.hpp"

// Libraries <ReShade> / <imgui>
#include <imgui.h>

// Libraries <standard C++>
#include <cstdio>
#include <string>
#include <vector>

// Libraries <Windows.h>
#include <Windows.h>

namespace modules::display_controls {
namespace {

int RemainingConfirmSeconds(const ConfirmView& confirm) {
    const ULONGLONG now = ConfirmNowMs();
    const ULONGLONG remaining_ms = (confirm.deadline_ms > now) ? (confirm.deadline_ms - now) : 0;
    return static_cast<int>((remaining_ms + 999) / 1000);
}

// Spec: 30 second confirm. Drawn inline in the Display section, not as an ImGui modal popup: in Arknights: Endfield
// the modal after a resolution change went along with a swapchain recreate storm and a broken overlay (missing tab bar),
// which did not happen when the resolution was changed outside Display Commander.
void DrawConfirmPrompt(display_commander::ui::IImGuiWrapper& imgui, const ConfirmView& confirm) {
    if (!confirm.active) {
        return;
    }
    imgui.Separator();
    imgui.TextColored(ImVec4(1.f, 0.8f, 0.2f, 1.f), "%s",
                      confirm.title.empty() ? "Keep display changes?" : confirm.title.c_str());
    imgui.Text("Reverts in %d s if you do not accept.", RemainingConfirmSeconds(confirm));
    if (imgui.Button("Accept##display_controls_confirm")) {
        QueueCommand(CommandKind::Accept);
    }
    imgui.SameLine();
    if (imgui.Button("Cancel##display_controls_confirm")) {
        QueueCommand(CommandKind::Cancel);
    }
    imgui.Separator();
}

// Combo index 0 is "Default (<current>)": selected while the hidden *Changed flag is false (spec: Default entry).
int SelectedResolutionIndex(const std::vector<ModeEntry>& modes, const DisplayPick& pick) {
    if (!pick.resolution_changed) {
        return 0;
    }
    int current_index = 0;
    for (size_t i = 0; i < modes.size(); ++i) {
        if (modes[i].res.width == pick.width && modes[i].res.height == pick.height) {
            return static_cast<int>(i) + 1;
        }
        if (modes[i].res.is_current) {
            current_index = static_cast<int>(i) + 1;
        }
    }
    return current_index;
}

int SelectedRefreshIndex(const std::vector<RefreshEntry>& refreshes, const DisplayPick& pick) {
    if (!pick.refresh_rate_changed) {
        return 0;
    }
    int current_index = 0;
    for (size_t i = 0; i < refreshes.size(); ++i) {
        if (refreshes[i].numerator == pick.refresh_num && refreshes[i].denominator == pick.refresh_den) {
            return static_cast<int>(i) + 1;
        }
        if (refreshes[i].is_current) {
            current_index = static_cast<int>(i) + 1;
        }
    }
    return current_index;
}

// Disabled placeholder combos while the query worker has not built the list for this display yet.
void DrawLoadingCombos(display_commander::ui::IImGuiWrapper& imgui) {
    const char* loading[] = {"(loading...)"};
    int zero = 0;
    imgui.BeginDisabled();
    imgui.Combo("Resolution", &zero, loading, 1);
    imgui.Combo("Refresh rate", &zero, loading, 1);
    imgui.Combo("HDR (Windows)", &zero, loading, 1);
    imgui.EndDisabled();
}

}  // namespace

void DrawDisplayModeControls(display_commander::ui::IImGuiWrapper& imgui) {
    // Wakes the worker when the snapshot is missing, and keeps the 2 s refresh going while the UI is open.
    RequestDisplayStateRefresh();
    const auto state = GetDisplayState();

    if (state == nullptr) {
        DrawLoadingCombos(imgui);
    } else {
        DisplayPick pick = state->confirm.active ? state->confirm.pick : ReadPick();
        if (GetOwnedMode().overridden_outside) {  // spec: Outside mode change
            pick.resolution_changed = false;
            pick.refresh_rate_changed = false;
        }
        const std::vector<ModeEntry>& modes = state->modes;
        const ModeEntry* current_mode = nullptr;
        const RefreshEntry* current_refresh = nullptr;
        for (const ModeEntry& e : modes) {
            if (e.res.is_current) {
                current_mode = &e;
                for (const RefreshEntry& r : e.refreshes) {
                    if (r.is_current) {
                        current_refresh = &r;
                    }
                }
            }
        }

        int selected_res = SelectedResolutionIndex(modes, pick);
        const std::string res_default =
            "Default (" + (current_mode != nullptr ? current_mode->res.label : std::string("?")) + ")";
        std::vector<const char*> res_items;
        res_items.reserve(modes.size() + 1);
        res_items.push_back(res_default.c_str());
        for (const ModeEntry& e : modes) {
            res_items.push_back(e.res.label.c_str());
        }
        if (!modes.empty()
            && imgui.Combo("Resolution", &selected_res, res_items.data(), static_cast<int>(res_items.size()))) {
            if (selected_res == 0) {
                QueueCommand(CommandKind::ResetResolution);
            } else if (selected_res <= static_cast<int>(modes.size())) {
                Command command;
                command.kind = CommandKind::ApplyResolution;
                command.display_id = state->display_id;
                command.width = modes[static_cast<size_t>(selected_res - 1)].res.width;
                command.height = modes[static_cast<size_t>(selected_res - 1)].res.height;
                QueueCommand(command);
            }
        }

        // Refresh rates of the resolution shown in the combo; Default shows the current mode's.
        const ModeEntry* shown = (selected_res >= 1 && selected_res <= static_cast<int>(modes.size()))
                                     ? &modes[static_cast<size_t>(selected_res - 1)]
                                     : current_mode;
        if (shown != nullptr && !shown->refreshes.empty()) {
            const std::vector<RefreshEntry>& refreshes = shown->refreshes;
            int selected_refresh = SelectedRefreshIndex(refreshes, pick);
            const std::string refresh_default =
                "Default (" + (current_refresh != nullptr ? current_refresh->label : std::string("?")) + ")";
            std::vector<const char*> refresh_items;
            refresh_items.reserve(refreshes.size() + 1);
            refresh_items.push_back(refresh_default.c_str());
            for (const RefreshEntry& e : refreshes) {
                refresh_items.push_back(e.label.c_str());
            }
            if (imgui.Combo("Refresh rate", &selected_refresh, refresh_items.data(),
                            static_cast<int>(refresh_items.size()))) {
                if (selected_refresh == 0) {
                    QueueCommand(CommandKind::ResetRefresh);
                } else if (selected_refresh <= static_cast<int>(refreshes.size())) {
                    const RefreshEntry& e = refreshes[static_cast<size_t>(selected_refresh - 1)];
                    Command command;
                    command.kind = CommandKind::ApplyRefresh;
                    command.display_id = state->display_id;
                    command.width = shown->res.width;
                    command.height = shown->res.height;
                    command.refresh_num = e.numerator;
                    command.refresh_den = e.denominator;
                    QueueCommand(command);
                }
            }
        }

        char hdr_default_label[64];
        if (state->hdr_supported) {
            std::snprintf(hdr_default_label, sizeof(hdr_default_label), "Default (%s)",
                          state->hdr_enabled ? "On" : "Off");
        } else {
            std::snprintf(hdr_default_label, sizeof(hdr_default_label), "Default");
        }
        const char* hdr_labels[] = {hdr_default_label, "Force On", "Force Off"};
        int hdr_value = static_cast<int>(pick.hdr);
        if (imgui.Combo("HDR (Windows)", &hdr_value, hdr_labels, 3)) {
            Command command;
            command.kind = CommandKind::ApplyHdr;
            command.display_id = state->display_id;
            command.hdr = static_cast<HdrMode>(hdr_value);
            QueueCommand(command);
        }
    }

    if (state != nullptr) {
        DrawConfirmPrompt(imgui, state->confirm);
    }
}

}  // namespace modules::display_controls
