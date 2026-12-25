// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "section_open_state.hpp"
#include "../config/display_commander_config.hpp"
#include "../utils/srwlock_wrapper.hpp"

// Libraries <standard C++>
#include <cstdio>
#include <map>
#include <sstream>
#include <string>

namespace display_commander::ui {
namespace {

constexpr char kSection[] = "DisplayCommander";
constexpr char kKey[] = "Window.OpenSections";

// Only sections the user left different from their default. Saved as "<hex id>=<0|1> ...".
using OpenSections = std::map<uint32_t, bool>;

SRWLOCK g_lock = SRWLOCK_INIT;

// Caller holds g_lock exclusively. Loaded on first use: the UI draws after the config is ready.
OpenSections& Sections() {
    static OpenSections sections = [] {
        OpenSections out;
        std::string text;
        config::get_config_value(kSection, kKey, text);
        std::istringstream in(text);
        in >> std::hex;
        uint32_t id = 0;
        char separator = 0;
        int open = 0;
        while (in >> id >> separator >> open) {
            out[id] = open != 0;
        }
        return out;
    }();
    return sections;
}

}  // namespace

bool GetSavedSectionOpen(uint32_t id, bool& open) {
    utils::SRWLockExclusive lock(g_lock);
    const OpenSections& sections = Sections();
    const auto it = sections.find(id);
    if (it == sections.end()) {
        return false;
    }
    open = it->second;
    return true;
}

void SaveSectionOpen(uint32_t id, bool open, bool default_open) {
    std::string text;
    {
        utils::SRWLockExclusive lock(g_lock);
        OpenSections& sections = Sections();
        if (open == default_open) {
            sections.erase(id);
        } else {
            sections[id] = open;
        }
        for (const auto& [section_id, section_open] : sections) {
            char entry[16];
            snprintf(entry, sizeof(entry), "%s%08X=%d", text.empty() ? "" : " ", section_id, section_open ? 1 : 0);
            text += entry;
        }
    }
    config::set_config_value(kSection, kKey, text);
    config::save_config("UI section opened or closed");
}

}  // namespace display_commander::ui
