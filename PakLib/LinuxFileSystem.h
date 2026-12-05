#pragma once
#ifndef _WIN32
#include <cstdint>
#include <cstdio>
#include <string>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <cstring>
#include <fnmatch.h>
#include <sys/stat.h>
#include <dirent.h>
#include <codecvt>
#include <locale>
#include <memory>
#include <unordered_map>
#include <cerrno>

using HANDLE = void*;
using BOOL = int;
using DWORD = std::uint32_t;
using LPCTSTR = const char*;
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
inline constexpr DWORD FILE_ATTRIBUTE_DIRECTORY = 0x10;
inline constexpr DWORD FILE_ATTRIBUTE_NORMAL = 0x80;
struct FILETIME { DWORD dwLowDateTime, dwHighDateTime; };
struct WIN32_FIND_DATAA {
    DWORD dwFileAttributes{};
    FILETIME ftCreationTime{}, ftLastAccessTime{}, ftLastWriteTime{};
    DWORD nFileSizeHigh{}, nFileSizeLow{}, dwReserved0{}, dwReserved1{};
    char cFileName[260]{}, cAlternateFileName[14]{};
};
using WIN32_FIND_DATA = WIN32_FIND_DATAA;
using LPWIN32_FIND_DATA = WIN32_FIND_DATA*;
using LPWIN32_FIND_DATAA = WIN32_FIND_DATAA*;

namespace PvzLinuxFS {
namespace fs = std::filesystem;
inline std::string LowerASCII(std::string value) {
    for (char& c : value) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return value;
}
inline std::string Slashes(std::string value) {
    std::replace(value.begin(), value.end(), '\\', '/');
    return value;
}
class ReadDirectoryIndex {
    struct Directory {
        struct stat stamp{};
        std::unordered_map<std::string, std::string> names;
    };
    static constexpr std::size_t MaxDirectories = 8;
    static constexpr std::size_t MaxEntries = 8192;
    std::unordered_map<std::string, Directory> directories;
    static bool same(const struct stat& a, const struct stat& b) {
        return a.st_dev == b.st_dev && a.st_ino == b.st_ino &&
            a.st_mode == b.st_mode && a.st_uid == b.st_uid && a.st_gid == b.st_gid &&
            a.st_mtim.tv_sec == b.st_mtim.tv_sec && a.st_mtim.tv_nsec == b.st_mtim.tv_nsec &&
            a.st_ctim.tv_sec == b.st_ctim.tv_sec && a.st_ctim.tv_nsec == b.st_ctim.tv_nsec;
    }
public:
    bool lookup(const fs::path& parent, const std::string& folded,
                fs::path& match, bool& ambiguous) {
        struct stat before{};
        if (::stat(parent.c_str(), &before) != 0 || !S_ISDIR(before.st_mode)) return false;
        auto key = parent.string();
        auto found = directories.find(key);
        if (found != directories.end() && !same(found->second.stamp, before)) {
            directories.erase(found);
            found = directories.end();
        }
        if (found == directories.end()) {
            std::unique_ptr<DIR, int(*)(DIR*)> dir(::opendir(parent.c_str()), ::closedir);
            struct stat opened{}, after{};
            if (!dir || ::fstat(::dirfd(dir.get()), &opened) != 0 || !same(before, opened)) return false;
            Directory index;
            std::size_t count = 0;
            for (;;) {
                errno = 0;
                const auto* entry = ::readdir(dir.get());
                if (!entry) {
                    if (errno != 0) return false;
                    break;
                }
                if (++count > MaxEntries) return false;
                std::string name(entry->d_name);
                if (name == "." || name == "..") continue;
                auto inserted = index.names.emplace(LowerASCII(name), name);
                if (!inserted.second) inserted.first->second.clear();
            }
            if (::stat(parent.c_str(), &after) != 0 || !same(before, after)) return false;
            index.stamp = after;
            if (directories.size() >= MaxDirectories) directories.clear();
            found = directories.emplace(std::move(key), std::move(index)).first;
        }
        auto entry = found->second.names.find(folded);
        if (entry != found->second.names.end()) {
            ambiguous = entry->second.empty();
            if (!ambiguous) match = entry->second;
        }
        return true;
    }
};

class StartupReadScope {
    ReadDirectoryIndex index;
    ReadDirectoryIndex* previous;
public:
    StartupReadScope();
    ~StartupReadScope();
    StartupReadScope(const StartupReadScope&) = delete;
    StartupReadScope& operator=(const StartupReadScope&) = delete;
};

inline fs::path Resolve(const std::string& input, ReadDirectoryIndex* index = nullptr) {
    fs::path wanted(Slashes(input));
    std::error_code ec;
    if (!wanted.empty() && fs::exists(wanted, ec)) return wanted;
    ec.clear();
    fs::path result = wanted.root_path();
    for (const auto& part : wanted.relative_path()) {
        if (part.empty()) continue;
        auto exact = result / part;
        if (part == "." || part == ".." || fs::exists(exact, ec)) { result = exact; continue; }
        ec.clear();
        const auto folded = LowerASCII(part.string());
        fs::path match;
        bool ambiguous = false;
        const auto parent = result.empty() ? fs::path(".") : result;
        if (!index || !index->lookup(parent, folded, match, ambiguous)) {
            std::unique_ptr<DIR, int(*)(DIR*)> dir(::opendir(parent.c_str()), ::closedir);
            if (dir) {
                while (const auto* entry = ::readdir(dir.get())) {
                    const char* name = entry->d_name;
                    if (std::strlen(name) != folded.size()) continue;
                    std::size_t i = 0;
                    for (; i < folded.size(); ++i) {
                        char c = name[i];
                        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
                        if (c != folded[i]) break;
                    }
                    if (i != folded.size()) continue;
                    if (!match.empty()) { ambiguous = true; break; }
                    match = name;
                }
            }
        }
        if (ambiguous) return {};
        result /= match.empty() ? part : match;
    }
    return result.empty() ? fs::path(".") : result;
}
inline FILE* Open(const char* name, const char* mode, ReadDirectoryIndex* index = nullptr) {
    if (!name || !*name || !mode) return nullptr;
    auto path = Resolve(name, index);
    return path.empty() ? nullptr : std::fopen(path.c_str(), mode);
}
inline bool Match(const std::string& pattern, const std::string& name) {
    auto p = LowerASCII(pattern == "*.*" ? "*" : pattern);
    auto n = LowerASCII(name);
    return fnmatch(p.c_str(), n.c_str(), FNM_NOESCAPE) == 0;
}
inline FILETIME Timestamp(std::int64_t sec, long ns) {
    const auto ticks = static_cast<std::uint64_t>(sec + 11644473600LL) * 10000000ULL + ns / 100;
    return {static_cast<DWORD>(ticks), static_cast<DWORD>(ticks >> 32)};
}
inline bool Stat(const fs::path& path, WIN32_FIND_DATA& data) {
    struct stat st{};
    if (::stat(path.c_str(), &st) != 0) return false;
    const auto name = path.filename().string();
    if (name.size() >= sizeof(data.cFileName)) return false;
    data = {};
    data.dwFileAttributes = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
    auto size = S_ISDIR(st.st_mode) ? 0ULL : static_cast<std::uint64_t>(st.st_size);
    data.nFileSizeLow = static_cast<DWORD>(size);
    data.nFileSizeHigh = static_cast<DWORD>(size >> 32);
    data.ftLastWriteTime = Timestamp(st.st_mtim.tv_sec, st.st_mtim.tv_nsec);
    data.ftLastAccessTime = Timestamp(st.st_atim.tv_sec, st.st_atim.tv_nsec);
    data.ftCreationTime = data.ftLastWriteTime;
    std::memcpy(data.cFileName, name.c_str(), name.size() + 1);
    return true;
}
struct Search { std::vector<WIN32_FIND_DATA> entries; std::size_t next = 0; };
inline bool Next(Search& search, WIN32_FIND_DATA* data) {
    if (!data || search.next >= search.entries.size()) return false;
    *data = search.entries[search.next++]; return true;
}
inline void AddDiskMatches(Search& search, const std::string& name) {
    if (name.empty()) return;
    fs::path query(Slashes(name));
    auto pattern = query.filename().string();
    std::error_code ec;
    if (pattern.find_first_of("*?") == std::string::npos) {
        WIN32_FIND_DATA entry{};
        auto path = Resolve(query.string());
        if (!path.empty() && Stat(path, entry)) search.entries.push_back(entry);
        return;
    }
    auto parent = Resolve(query.parent_path().empty() ? "." : query.parent_path().string());
    if (parent.empty()) return;
    std::vector<WIN32_FIND_DATA> entries;
    for (fs::directory_iterator it(parent, ec), end; !ec && it != end; it.increment(ec)) {
        WIN32_FIND_DATA entry{};
        if (Match(pattern, it->path().filename().string()) && Stat(it->path(), entry)) entries.push_back(entry);
    }
    std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
        return std::strcmp(a.cFileName, b.cFileName) < 0;
    });
    search.entries.insert(search.entries.end(), entries.begin(), entries.end());
}
}
inline HANDLE FindFirstFileA(const char* name, LPWIN32_FIND_DATA data) {
    if (!name || !data) return INVALID_HANDLE_VALUE;
    auto search = std::make_unique<PvzLinuxFS::Search>();
    PvzLinuxFS::AddDiskMatches(*search, name);
    if (!PvzLinuxFS::Next(*search, data)) return INVALID_HANDLE_VALUE;
    return search.release();
}
inline BOOL FindNextFileA(HANDLE handle, LPWIN32_FIND_DATA data) {
    return handle && handle != INVALID_HANDLE_VALUE && PvzLinuxFS::Next(*static_cast<PvzLinuxFS::Search*>(handle), data);
}
inline BOOL FindClose(HANDLE handle) {
    if (!handle || handle == INVALID_HANDLE_VALUE) return FALSE;
    delete static_cast<PvzLinuxFS::Search*>(handle); return TRUE;
}
inline HANDLE FindFirstFile(const char* name, LPWIN32_FIND_DATA data) { return FindFirstFileA(name, data); }
inline BOOL FindNextFile(HANDLE handle, LPWIN32_FIND_DATA data) { return FindNextFileA(handle, data); }
inline FILE* _wfopen(const wchar_t* name, const wchar_t* mode) {
    if (!name || !mode) return nullptr;
    try {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> convert;
        return PvzLinuxFS::Open(convert.to_bytes(name).c_str(), convert.to_bytes(mode).c_str());
    } catch (const std::range_error&) { return nullptr; }
}
#endif
