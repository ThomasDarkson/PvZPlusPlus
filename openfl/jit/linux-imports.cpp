#ifndef _WIN32
#include <dlfcn.h>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <cstdlib>
#include "api.hpp"

namespace OpenPVZImports {
std::string& errors() { static std::string value; return value; }
void* resolve(const char* library, const char* symbol)
{
    static std::mutex lock;
    static std::map<std::string, void*> modules;
    const std::lock_guard guard(lock);
    static const std::map<std::string, std::string> names = {
        {"SDL3.dll", "libSDL3.so.0"}, {"SDL3_ttf.dll", "libSDL3_ttf.so.0"},
        {"portaudio_x64.dll", "libportaudio.so.2"}, {"pvz_codecs.dll", "libpvz_codecs.so"},
        {"bass.dll", "libbass.so"}, {"libSDL3.so.0", "libSDL3.so.0"},
        {"libSDL3_ttf.so.0", "libSDL3_ttf.so.0"}, {"libportaudio.so.2", "libportaudio.so.2"},
        {"libpvz_codecs.so", "libpvz_codecs.so"}, {"libbass.so", "libbass.so"}
    };
    const auto name = names.find(library);
    if (name == names.end()) {
        errors() += std::string("Unsupported Linux native library: ") + library + "\n";
        return nullptr;
    }
    auto& module = modules[name->second];
    if (!module) {
        namespace fs = std::filesystem;
        std::error_code ec;
        const fs::path directory = fs::read_symlink("/proc/self/exe", ec).parent_path() / "pvz-runtime";
        if (ec) {
            errors() += "Cannot locate pvz-runtime: " + ec.message() + "\n";
            return nullptr;
        }
        const auto path = directory / name->second;
        module = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!module) {
            const char* reason = dlerror();
            errors() += "Cannot load " + path.string() + ": " + (reason ? reason : "unknown error") + "\n";
            return nullptr;
        }
    }
    dlerror();
    void* address = dlsym(module, symbol);
    if (const char* reason = dlerror()) {
        errors() += std::string("Missing export ") + name->second + "!" + symbol + ": " + reason + "\n";
        return nullptr;
    }
    return address;
}
}
#ifdef PVZ_LINUX_JIT_SDL_BINDINGS
#define PVZ_DEFINE_SDL_BINDINGS
#include "linux-sdl-bindings.hpp"
#undef PVZ_DEFINE_SDL_BINDINGS
#endif
const char* pvz_import_error() { return OpenPVZImports::errors().c_str(); }
#endif
