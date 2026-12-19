// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "laa_patch.hpp"

// Libraries <standard C++>
#include <cstddef>
#include <cstring>

// Libraries <Windows.h>
#include <Windows.h>

namespace display_commander::mit::deamon {
namespace {

struct PeOffsets {
    std::size_t characteristics = 0;  // IMAGE_FILE_HEADER::Characteristics
    std::size_t checksum = 0;         // IMAGE_OPTIONAL_HEADER32::CheckSum
};

std::uint16_t Read16(const std::vector<std::uint8_t>& b, std::size_t at) {
    return static_cast<std::uint16_t>(b[at] | (b[at + 1] << 8));
}

std::uint32_t Read32(const std::vector<std::uint8_t>& b, std::size_t at) {
    return static_cast<std::uint32_t>(Read16(b, at)) | (static_cast<std::uint32_t>(Read16(b, at + 2)) << 16);
}

// Offsets of the fields to patch when `b` is an i386 PE32 image; false otherwise.
bool FindPe32Offsets(const std::vector<std::uint8_t>& b, PeOffsets& out) {
    if (b.size() < 0x40 || b[0] != 'M' || b[1] != 'Z') return false;
    const std::size_t pe = Read32(b, 0x3C);
    const std::size_t optional = pe + 4 + sizeof(IMAGE_FILE_HEADER);
    if (pe > b.size() || b.size() - pe < 4 + sizeof(IMAGE_FILE_HEADER) + 68) return false;
    if (std::memcmp(&b[pe], "PE\0\0", 4) != 0) return false;
    if (Read16(b, pe + 4) != IMAGE_FILE_MACHINE_I386) return false;
    if (Read16(b, optional) != IMAGE_NT_OPTIONAL_HDR32_MAGIC) return false;
    out.characteristics = pe + 4 + offsetof(IMAGE_FILE_HEADER, Characteristics);
    out.checksum = optional + offsetof(IMAGE_OPTIONAL_HEADER32, CheckSum);
    return true;
}

bool ReadWholeFile(const std::wstring& path, std::vector<std::uint8_t>& out) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) != FALSE && size.QuadPart > 0 && size.QuadPart < (1LL << 30);
    if (ok) {
        out.resize(static_cast<std::size_t>(size.QuadPart));
        DWORD read = 0;
        ok = ReadFile(file, out.data(), static_cast<DWORD>(out.size()), &read, nullptr) != FALSE
             && read == out.size();
    }
    CloseHandle(file);
    return ok;
}

std::wstring LastErrorText(const wchar_t* what) {
    return std::wstring(what) + L" (error " + std::to_wstring(GetLastError()) + L")";
}

}  // namespace

std::uint32_t ComputePeChecksum(const std::vector<std::uint8_t>& bytes, std::size_t checksum_offset) {
    std::uint64_t sum = 0;
    for (std::size_t i = 0; i + 1 < bytes.size(); i += 2) {
        if (i == checksum_offset || i == checksum_offset + 2) continue;
        sum += Read16(bytes, i);
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    if (bytes.size() % 2 != 0) {
        sum += bytes.back();
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    sum = (sum & 0xFFFF) + (sum >> 16);
    return static_cast<std::uint32_t>(sum + bytes.size());
}

bool IsLargeAddressAwareCandidate(const std::wstring& exe_path) {
    std::vector<std::uint8_t> bytes;
    PeOffsets at;
    return ReadWholeFile(exe_path, bytes) && FindPe32Offsets(bytes, at)
           && (Read16(bytes, at.characteristics) & IMAGE_FILE_LARGE_ADDRESS_AWARE) == 0;
}

std::wstring PatchLargeAddressAware(const std::wstring& exe_path) {
    std::vector<std::uint8_t> bytes;
    if (!ReadWholeFile(exe_path, bytes)) return LastErrorText(L"Could not read the game exe");
    PeOffsets at;
    if (!FindPe32Offsets(bytes, at)) return L"The game exe is not a 32-bit Windows program.";

    const std::uint16_t characteristics =
        static_cast<std::uint16_t>(Read16(bytes, at.characteristics) | IMAGE_FILE_LARGE_ADDRESS_AWARE);
    std::memcpy(&bytes[at.characteristics], &characteristics, sizeof(characteristics));
    // A zero CheckSum is never checked for exes: keep it zero.
    const std::uint32_t checksum = Read32(bytes, at.checksum) != 0 ? ComputePeChecksum(bytes, at.checksum) : 0;

    const std::wstring backup = exe_path + L".dc_backup";
    if (CopyFileW(exe_path.c_str(), backup.c_str(), TRUE) == FALSE && GetLastError() != ERROR_FILE_EXISTS) {
        return LastErrorText((L"Could not save the backup " + backup).c_str());
    }

    // Write only the two changed fields: a failed write cannot truncate the exe.
    HANDLE file = CreateFileW(exe_path.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return LastErrorText(L"Could not open the game exe for writing");
    const auto write_at = [file](std::size_t offset, const void* data, DWORD size) {
        LARGE_INTEGER pos{};
        pos.QuadPart = static_cast<LONGLONG>(offset);
        DWORD written = 0;
        return SetFilePointerEx(file, pos, nullptr, FILE_BEGIN) != FALSE
               && WriteFile(file, data, size, &written, nullptr) != FALSE && written == size;
    };
    const bool ok = write_at(at.characteristics, &characteristics, sizeof(characteristics))
                    && write_at(at.checksum, &checksum, sizeof(checksum));
    std::wstring error = ok ? std::wstring() : LastErrorText(L"Could not write the game exe");
    CloseHandle(file);
    return error;
}

}  // namespace display_commander::mit::deamon
