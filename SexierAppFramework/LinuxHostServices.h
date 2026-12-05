#pragma once
#ifndef _WIN32
#include <SDL3/SDL.h>
#include <filesystem>
#include <memory>
#include <string>
#include <cstdio>

namespace Sexier::LinuxHostServices {
inline std::filesystem::path LogPath(const std::filesystem::path& directory) {
    return directory / "pvz-native.log";
}
inline bool SetClipboard(const std::string& text) {
    return SDL_SetClipboardText(text.c_str());
}
inline std::string GetClipboard() {
    std::unique_ptr<char, decltype(&SDL_free)> text(SDL_GetClipboardText(), SDL_free);
    return text ? std::string(text.get()) : std::string();
}
inline bool OpenURL(const std::string& url) {
    return SDL_OpenURL(url.c_str());
}
inline SDL_MessageBoxFlags MessageIcon(int flags) {
    return (flags & 0xf0) == 0x10 ? SDL_MESSAGEBOX_ERROR :
           (flags & 0xf0) == 0x30 ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION;
}
inline int Message(const std::string& text, const std::string& title, int flags) {
    if ((flags & 0xf) != 0) return 0;
    if (SDL_ShowSimpleMessageBox(MessageIcon(flags), title.c_str(), text.c_str(), nullptr)) return 1;
    std::fprintf(stderr, "%s: %s (%s)\n", title.c_str(), text.c_str(), SDL_GetError());
    return 0;
}
inline SDL_Renderer* CreateRenderer(SDL_Window* window) {
    return SDL_CreateRenderer(window, nullptr);
}
}
#endif
