#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <limits>

namespace Sexier::LinuxTextureUpload {
inline SDL_Texture* Create(SDL_Renderer* renderer, const std::uint32_t* bits, int width, int height)
{
    if (!renderer || !bits || width <= 0 || height <= 0 ||
        width > std::numeric_limits<int>::max() / 4 ||
        static_cast<std::size_t>(height) > std::numeric_limits<std::size_t>::max() / (static_cast<std::size_t>(width) * 4))
        return nullptr;
    SDL_Surface* surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_ARGB8888,
        const_cast<std::uint32_t*>(bits), width * 4);
    if (!surface) return nullptr;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (texture && !SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
        SDL_DestroyTexture(texture);
        return nullptr;
    }
    return texture;
}
}
