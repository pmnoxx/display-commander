#include "detour_call_tracker.hpp"

#include <algorithm>
#include <cstddef>

namespace detour_call_tracker {
namespace {

constexpr size_t kMaxEntries = 1024;  // there are about 320 CALL_GUARDs; the last entry is shared if they get too many

Entry g_entries[kMaxEntries];
std::atomic<size_t> g_used_entries{0};

}  // namespace

Entry& AllocateEntry(const char* key) {
    Entry& entry = g_entries[(std::min)(g_used_entries.fetch_add(1), kMaxEntries - 1)];
    entry.key = key;
    return entry;
}

std::string ActiveCallSites() {
    std::string text;
    for (size_t i = 0; i < (std::min)(g_used_entries.load(), kMaxEntries); ++i) {
        const Entry& entry = g_entries[i];
        if (entry.key != nullptr && entry.active.load(std::memory_order_acquire) != 0) {
            text += (text.empty() ? "" : ", ") + std::string(entry.key);
        }
    }
    return text.empty() ? "none" : text;
}

}  // namespace detour_call_tracker
