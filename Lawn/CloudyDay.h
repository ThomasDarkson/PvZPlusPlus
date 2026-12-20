#pragma once

#include "../ConstEnums.h"
class Board;
class LawnApp;
class Plant;
namespace Sexier { class Graphics; }
namespace CloudyDay
{
    inline constexpr int Sources[] = {6, 7, 8, 9, 26, 27, 28, 29, 46, 47, 48, 49};
    inline constexpr int FlagCounts[] = {1, 2, 1, 3, 2, 3, 2, 3, 2, 3, 2, 3, 2};
    inline constexpr bool HeavyWave(int wave, int total)
    {
        return wave > 0 && (wave == total ||
            (wave <= total - 6 && (wave % 5 == 3 || wave % 5 == 4)));
    }
    inline constexpr int Flags(int index) { return FlagCounts[index >= 0 && index < 13 ? index : 0]; }
    bool Active(const LawnApp* app);
    bool Heavy(const Board* board);
    int LevelIndex(const Board* board);
    bool Unlocked(LawnApp* app);
    bool LevelUnlocked(LawnApp* app, int index);
    void Update(Board* board);
    void WakeSunflowers(Board* board);
    void UpdateSunflower(Plant* plant);
    bool DrawSleepingSunflower(Sexier::Graphics* graphics, Plant* plant, float offsetX, float offsetY);
    inline constexpr int SunflowerSleepStartFrames = 63;
    inline constexpr int SunflowerSleepLoopFrames = 71;
    inline constexpr int SunflowerSleepFps = 30;
    inline constexpr int SunflowerSleepStartTicks = SunflowerSleepStartFrames * 100 / SunflowerSleepFps;
    inline constexpr int SunflowerSleepFrame(unsigned long long ticks)
    {
        const unsigned long long frame = ticks * SunflowerSleepFps / 100;
        return frame < SunflowerSleepStartFrames ? static_cast<int>(frame) :
            SunflowerSleepStartFrames + static_cast<int>((frame - SunflowerSleepStartFrames) % SunflowerSleepLoopFrames);
    }
    void Reset(const Board* board);
    int WeatherPhase(const Board* board);
    double PhaseSeconds(const Board* board);
    bool Completed(LawnApp* app, int index);
    void MarkCompleted(LawnApp* app, int index);
    void ShowMenu(LawnApp* app);
    void Start(LawnApp* app, int index);
}
