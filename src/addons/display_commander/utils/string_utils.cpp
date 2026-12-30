// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "string_utils.hpp"

// Libraries <standard C++>
#include <algorithm>
#include <cctype>
#include <filesystem>

// Libraries <Windows.h> — before other Windows headers
#include <Windows.h>

namespace display_commander::utils {

std::wstring Utf8ToWide(std::string_view input) {
    if (input.empty()) {
        return std::wstring();
    }

    const int required_chars = MultiByteToWideChar(CP_UTF8, 0, input.data(), static_cast<int>(input.size()), nullptr, 0);
    if (required_chars <= 0) {
        return std::wstring();
    }

    std::wstring output(static_cast<size_t>(required_chars), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, input.data(), static_cast<int>(input.size()), output.data(), required_chars);
    return output;
}

std::string WideToUtf8(std::wstring_view input) {
    if (input.empty()) {
        return std::string();
    }

    const int required_chars = WideCharToMultiByte(CP_UTF8, 0, input.data(), static_cast<int>(input.size()), nullptr, 0,
                                                    nullptr, nullptr);
    if (required_chars <= 0) {
        return std::string();
    }

    std::string output(static_cast<size_t>(required_chars), '\0');
    WideCharToMultiByte(CP_UTF8, 0, input.data(), static_cast<int>(input.size()), output.data(), required_chars, nullptr,
                        nullptr);
    return output;
}

std::string FilesystemPathToUtf8(const std::filesystem::path& path) {
#if defined(_WIN32)
    return WideToUtf8(path.wstring());
#else
    return path.string();
#endif
}

std::filesystem::path Utf8ToFilesystemPath(std::string_view utf8_path) {
#if defined(_WIN32)
    return std::filesystem::path(Utf8ToWide(utf8_path));
#else
    return std::filesystem::path(utf8_path);
#endif
}

std::string TrimAsciiWhitespace(std::string_view value) {
    const auto begin = std::find_if_not(value.begin(), value.end(), [](char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    });
    if (begin == value.end()) {
        return std::string();
    }

    const auto end = std::find_if_not(value.rbegin(), value.rend(), [](char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }).base();

    return std::string(begin, end);
}

std::string UrlEncode(std::string_view value) {
    static const char kHex[] = "0123456789ABCDEF";
    std::string out;
    for (const unsigned char c : value) {
        if (std::isalnum(c) != 0 || c == '-' || c == '_' || c == '.' || c == '~') {
            out += static_cast<char>(c);
        } else {
            out += '%';
            out += kHex[c >> 4];
            out += kHex[c & 15];
        }
    }
    return out;
}

}  // namespace display_commander::utils
