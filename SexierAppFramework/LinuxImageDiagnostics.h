#pragma once
#include <cstdint>
#include <SDL3/SDL.h>

namespace LinuxImageDiagnostics {
inline std::uint64_t PixelCount(int width, int height) {
    return width > 0 && height > 0 ? std::uint64_t(width) * height : 0;
}
inline std::uint64_t CpuBytes(std::uint64_t pixels, bool bits, bool palette,
                              bool indices, bool alpha, bool runs, bool additive) {
    return (bits ? (pixels + 1) * sizeof(std::uint32_t) : 0)
        + (palette ? 256 * sizeof(std::uint32_t) : 0)
        + (indices ? pixels : 0)
        + (alpha ? (palette ? 256 : pixels) * sizeof(std::uint32_t) : 0)
        + (runs ? pixels : 0) + (additive ? pixels : 0);
}
inline std::uint64_t TextureBytes(const SDL_Texture* texture) {
    return texture ? PixelCount(texture->w, texture->h) * SDL_BYTESPERPIXEL(texture->format) : 0;
}
}
