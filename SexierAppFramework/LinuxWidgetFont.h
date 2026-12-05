#pragma once
#include "SDL3Font.h"
#include <filesystem>
#include <stdexcept>
#include <memory>
namespace Sexier {
inline Font* CreateLinuxWidgetFont(SexierAppBase* app, int size) {
    for (const char* path : {"/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
                             "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
                             "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}) {
        if (!std::filesystem::is_regular_file(path)) continue;
        auto font = std::make_unique<SDL3Font>(app, path, size);
        if (font->mFont) return font.release();
    }
    throw std::runtime_error("No usable Linux widget font; install Liberation Sans or DejaVu Sans");
}
}
