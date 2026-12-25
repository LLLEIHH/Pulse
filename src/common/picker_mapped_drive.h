#pragma once
#include "picker_user_storage.h"
#include <winnetwk.h>
#include <cwchar>
#include <string>
#include <string_view>

namespace pulse::picker_user_storage {

inline std::wstring ResolveMappedRemoteRoot(std::wstring_view root) noexcept {
    try {
        if (root.size() < 2 || root[1] != L':') return {};
        wchar_t letter = root[0];
        if (letter >= L'a' && letter <= L'z') letter = static_cast<wchar_t>(letter - L'a' + L'A');
        if (letter < L'A' || letter > L'Z') return {};
        const wchar_t local[3] = {letter, L':', L'\0'};
        DWORD length = MAX_PATH;
        std::wstring remote(length, L'\0');
        DWORD status = WNetGetConnectionW(local, remote.data(), &length);
        if (status == ERROR_MORE_DATA && length > remote.size() && length <= 32768) {
            remote.assign(length, L'\0');
            status = WNetGetConnectionW(local, remote.data(), &length);
        }
        if (status != NO_ERROR && status != ERROR_CONNECTION_UNAVAIL) return {};
        remote.resize(wcsnlen(remote.data(), remote.size()));
        return remote;
    } catch (...) {
        return {};
    }
}

inline bool SameUserStoragePath(std::wstring_view requested, std::wstring_view resolved) noexcept {
    return SamePath(requested, resolved,
        [](const std::wstring& root) { return GetDriveTypeW(root.c_str()); },
        [](const std::wstring& root) { return ResolveMappedRemoteRoot(root); });
}

} // namespace pulse::picker_user_storage
