#pragma once
#include <string_view>
namespace pulse::picker_navigation {
inline constexpr wchar_t kComputerPath[] = L"pulse:computer";
inline bool IsComputerPath(std::wstring_view path) noexcept { return path == kComputerPath; }
// "\\server", "\\server\" or "\\?\UNC\server": one host's share list.
// Not a selectable filesystem object, only a browsable container.
inline bool IsServerRoot(std::wstring_view path) noexcept {
    if (path.size() > 8 &&
        path[0] == L'\\' && path[1] == L'\\' && path[2] == L'?' && path[3] == L'\\' &&
        (path[4] == L'U' || path[4] == L'u') && (path[5] == L'N' || path[5] == L'n') &&
        (path[6] == L'C' || path[6] == L'c') && path[7] == L'\\') {
        path.remove_prefix(8);
    } else if (path.size() >= 2 && path[0] == L'\\' && path[1] == L'\\') {
        path.remove_prefix(2);
    } else {
        return false;
    }
    if (!path.empty() && path.back() == L'\\') path.remove_suffix(1);
    if (path.empty() || path.front() == L'.' || path.front() == L'?' ||
        path.find_first_of(L"\\/:*?\"<>|") != path.npos) {
        return false;
    }
    for (wchar_t ch : path) if (ch < 32) return false;
    return true;
}
}
