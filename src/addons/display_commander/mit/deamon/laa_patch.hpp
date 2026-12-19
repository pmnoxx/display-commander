// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <standard C++>
#include <cstdint>
#include <string>
#include <vector>

namespace display_commander::mit::deamon {

// PE optional-header CheckSum of `bytes` (the stored CheckSum field is skipped), as CheckSumMappedFile computes it.
std::uint32_t ComputePeChecksum(const std::vector<std::uint8_t>& bytes, std::size_t checksum_offset);

// True when `exe_path` is a 32-bit (i386) PE without IMAGE_FILE_LARGE_ADDRESS_AWARE: on 64-bit Windows it gets 2 GB
// of address space instead of 4 GB.
bool IsLargeAddressAwareCandidate(const std::wstring& exe_path);

// Sets IMAGE_FILE_LARGE_ADDRESS_AWARE in `exe_path` and fixes its CheckSum (when non-zero). Copies the original to
// `<exe_path>.dc_backup` first (an existing backup is kept). Returns an empty string on success, else the error.
std::wstring PatchLargeAddressAware(const std::wstring& exe_path);

}  // namespace display_commander::mit::deamon
