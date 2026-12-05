#pragma once
#ifndef _WIN32
#include <filesystem>
#include <cstdlib>
#include <stdexcept>
namespace Sexier::LinuxSaveDirectory {
namespace fs = std::filesystem;
inline fs::path DefaultRoot() {
    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && fs::path(xdg).is_absolute()) return fs::path(xdg) / "pvzplusplus";
    const char* home = std::getenv("HOME");
    if (home && fs::path(home).is_absolute()) return fs::path(home) / ".local/share/pvzplusplus";
    throw std::runtime_error("Cannot determine persistent Linux data directory");
}
inline void Prepare(const fs::path& root, const fs::path& legacy) {
    fs::create_directories(root);
    for (const char* name : {"userdata", "settings"}) {
        auto source = legacy / name, dest = root / name;
        if (!fs::exists(dest) && fs::is_directory(source)) {
            auto staging = root / (std::string(name) + ".migration");
            if (fs::exists(staging)) throw std::runtime_error("Incomplete save migration: " + staging.string());
            fs::copy(source, staging, fs::copy_options::recursive | fs::copy_options::skip_symlinks);
            fs::rename(staging, dest);
        }
    }
    fs::create_directories(root / "userdata");
}
}
#endif
