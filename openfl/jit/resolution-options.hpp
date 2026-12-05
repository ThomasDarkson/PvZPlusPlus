#pragma once

namespace HostedResolution
{
    inline constexpr int Widths[] = {1280, 1600, 1920, 2560, 3840, 7680};
    inline constexpr int PlatformCount = sizeof(Widths) / sizeof(Widths[0]);
    constexpr bool Valid(int index, int count) { return index >= 0 && index < count; }
    constexpr int Step(int index, int direction, int count)
    {
        if (!Valid(index, count)) return 0;
        return (index + (direction < 0 ? count - 1 : direction > 0 ? 1 : 0)) % count;
    }
    constexpr int Height(int width) { return width * 9 / 16; }
}
