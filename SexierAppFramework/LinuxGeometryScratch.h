#pragma once
#include <SDL3/SDL.h>
#include <cstddef>
#include <vector>

namespace Sexier {
class LinuxGeometryScratch {
    static constexpr std::size_t InlineCount = 192;
    SDL_Vertex mInline[InlineCount];
    std::vector<SDL_Vertex> mLarge;
    std::size_t mCount;
public:
    explicit LinuxGeometryScratch(std::size_t count) : mCount(count) {
        if (count > InlineCount) mLarge.resize(count);
    }
    SDL_Vertex* data() { return mCount <= InlineCount ? mInline : mLarge.data(); }
    std::size_t size() const { return mCount; }
    SDL_Vertex& operator[](std::size_t i) { return data()[i]; }
};
}
