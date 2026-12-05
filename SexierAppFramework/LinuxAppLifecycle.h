#pragma once
#ifndef _WIN32
#include <filesystem>
#include <string>
#include <charconv>
#include <set>
#include <algorithm>

namespace Sexier::LinuxAppLifecycle {
inline std::filesystem::path InitialDirectory() {
    return std::filesystem::current_path();
}
inline std::filesystem::path DemoPath(const std::filesystem::path& root, std::string name) {
    std::replace(name.begin(), name.end(), '\\', '/');
    std::filesystem::path path(name);
    return path.is_absolute() ? path : root / path;
}
inline int MaxDemoNumber(const std::filesystem::path& prefix, int keep, bool erase) {
    const auto dir = prefix.has_parent_path() ? prefix.parent_path() : std::filesystem::path(".");
    const auto stem = prefix.filename().string();
    std::set<int> numbers;
    std::error_code ec;
    for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code status;
        if (!it->is_regular_file(status)) continue;
        const auto name = it->path().filename().string();
        if (!name.starts_with(stem) || !name.ends_with(".dmo") || name.size() <= stem.size()+4) continue;
        auto first = name.data()+stem.size(), last = name.data()+name.size()-4;
        int n = 0;
        const auto result = std::from_chars(first,last,n);
        if (result.ec == std::errc{} && result.ptr == last && n > 0 && std::to_string(n) == std::string(first,last)) numbers.insert(n);
    }
    if (numbers.empty()) return 0;
    const int max = *numbers.rbegin();
    if (!ec && erase && keep > 0) {
        while (numbers.size() >= static_cast<std::size_t>(keep)) {
            std::error_code error;
            if (!std::filesystem::remove(dir / (stem+std::to_string(*numbers.begin())+".dmo"),error) || error) break;
            numbers.erase(numbers.begin());
        }
    }
    return max;
}
}
#endif
