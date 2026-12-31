#pragma once

#include <string>

namespace display_commander::config {

// Parse a single TOML line: key = "value" or key = value (unquoted). Trims key and value; strips surrounding quotes from value. Returns true if parsed.
inline bool ParseTomlLine(const std::string& line, std::string& out_key, std::string& out_value) {
    size_t eq = line.find('=');
    if (eq == std::string::npos) return false;
    out_key = line.substr(0, eq);
    out_value = line.substr(eq + 1);
    out_key.erase(0, out_key.find_first_not_of(" \t"));
    out_key.erase(out_key.find_last_not_of(" \t") + 1);
    out_value.erase(0, out_value.find_first_not_of(" \t"));
    out_value.erase(out_value.find_last_not_of(" \t") + 1);
    if (!out_value.empty() && (out_value.front() == '"' || out_value.front() == '\'')) {
        // Behind the closing quote there can be a comment. Files of older versions have quotes inside a text: then the last one.
        size_t end = out_value.find(out_value.front(), 1);
        if (end != std::string::npos) {
            const size_t next = out_value.find_first_not_of(" \t", end + 1);
            if (next != std::string::npos && out_value[next] != '#') end = out_value.rfind(out_value.front());
            out_value = out_value.substr(1, end - 1);
        }
    } else if (const size_t comment = out_value.find('#'); comment != std::string::npos) {
        out_value.erase(comment);
        out_value.erase(out_value.find_last_not_of(" \t") + 1);
    }
    return !out_key.empty();
}

}  // namespace display_commander::config
