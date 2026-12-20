#include "CloudyDay.h"
#include "Board.h"
#include "Plant.h"
#include "../SexierAppFramework/Graphics.h"
#include "../SexierAppFramework/SharedImage.h"
#include "../SexierAppFramework/MemoryImage.h"
#include "../Sexier.TodLib/Reanimator.h"
#include "../Sexier.TodLib/FilterEffect.h"
#include "Challenge.h"
#include "System/PlayerInfo.h"
#include "Widget/GameSelector.h"
#include "Widget/QuickplayScreen.h"
#include "Widget/GameButton.h"
#include "../LawnApp.h"
#ifdef OPENFL_HOST
#include "../openfl/jit/config.hpp"
#endif
#include "../Resources.h"
#include "../SexierAppFramework/WidgetManager.h"
#include "../Sexier.TodLib/TodFoley.h"
#include <string>
#include <map>
#include "../SexierAppFramework/SoundManager.h"
#include "../SexierAppFramework/SoundInstance.h"

using namespace Sexier;

bool CloudyDay::Active(const LawnApp* app)
{
    return app && (app->mGameMode == GAMEMODE_CLOUDY_DAY || app->mGameMode == GAMEMODE_CLOUDY_DAY_ENDLESS);
}

int CloudyDay::LevelIndex(const Board* board)
{
    if (!board || board->mApp->mGameMode == GAMEMODE_CLOUDY_DAY_ENDLESS) return 12;
    for (int index = 0; index < 12; ++index)
        if (board->mLevel == Sources[index]) return index;
    return 0;
}

bool CloudyDay::Heavy(const Board* board)
{
    return board && Active(board->mApp) && HeavyWave(board->mCurrentWave, board->mNumWaves);
}

bool CloudyDay::Unlocked(LawnApp* app)
{
    return app->mPlayerInfo && (app->mPlayerInfo->mName == _S("[All Unlocked]") ||
        app->mPlayerInfo->GetLevel() >= 41 || app->mPlayerInfo->mFinishedAdventure > 0);
}

static std::string CloudyCompletionKey(LawnApp* app, int index)
{
    return "CloudyDayCompleted_" + std::to_string(app->mPlayerInfo->mId) + "_" + std::to_string(index);
}

bool CloudyDay::Completed(LawnApp* app, int index)
{
    bool completed = false;
    if (app->mPlayerInfo) app->RegistryReadBoolean(CloudyCompletionKey(app, index), &completed);
    return completed;
}

void CloudyDay::MarkCompleted(LawnApp* app, int index)
{
    if (!app || !app->mPlayerInfo || index < 0 || index >= 12) return;
    app->RegistryWriteBoolean(CloudyCompletionKey(app, index), true);
#ifdef OPENFL_HOST
    for (int level = 0; level < 12; ++level)
        if (!Completed(app, level)) return;
    pvz_host_earn(app, "cloud_cover");
#endif
}

void CloudyDay::Start(LawnApp* app, int index)
{
    if (!LevelUnlocked(app, index)) return;
    app->mRIPMode = false;
    app->KillDialog(DIALOG_INFO);
    app->KillGameSelector();
    if (index == 12) app->PreNewGame(GAMEMODE_CLOUDY_DAY_ENDLESS, true);
    else app->PreNewGame(GAMEMODE_CLOUDY_DAY, true, Sources[index], false);
}

bool CloudyDay::LevelUnlocked(LawnApp* app, int index)
{
    return Unlocked(app) && index >= 0 && index <= 12 &&
        (app->mPlayerInfo->mName == _S("[All Unlocked]") ||
         index == 0 || Completed(app, index) || Completed(app, index - 1));
}

void CloudyDay::ShowMenu(LawnApp* app)
{
    if (!Unlocked(app) || !app->mGameSelector) return;
    app->mGameSelector->ShowQuickplayScreen();
    app->mGameSelector->mLevelSelectorWidget->SelectCloudy();
}

namespace
{
    struct CloudyWeatherState
    {
        int phase = 1;
        int phaseTicks = 0;
        bool thinningWarned = false;
        int rainSound = -1;
        int chirpingSound = -1;
        SoundInstance* rain = nullptr;
        std::map<PlantID, unsigned long long> sunflowerSleepTicks;
        std::map<PlantID, unsigned long long> sunflowerWakeTicks;
        SharedImageRef sunflowerSleepStart;
        SharedImageRef sunflowerSleepLoop;
        bool sunflowerImagesChecked = false;
    };
    std::map<const Board*, CloudyWeatherState> cloudyWeatherStates;
}

void CloudyDay::WakeSunflowers(Board* board)
{
    if (!board) return;
    auto& state = cloudyWeatherStates[board];
    Plant* plant = nullptr;
    while (board->IteratePlants(plant))
    {
        if (plant->mSeedType == SEED_SUNFLOWER || plant->mSeedType == SEED_TWINSUNFLOWER)
        {
            if (plant->mSeedType == SEED_SUNFLOWER && plant->mIsAsleep && !plant->mDead && !plant->mSquished)
            {
                const PlantID id = static_cast<PlantID>(board->mPlants.DataArrayGetID(plant));
                state.sunflowerWakeTicks[id] = 0;
            }
            plant->SetSleeping(false);
        }
    }
    state.sunflowerSleepTicks.clear();
}

void CloudyDay::UpdateSunflower(Plant* plant)
{
    if (!plant || !plant->IsOnBoard() || plant->mSeedType != SEED_SUNFLOWER || !Active(plant->mApp)) return;
    Board* board = plant->mBoard;
    if (board->mPaused || plant->mApp->mGameScene != SCENE_PLAYING) return;
    const bool wasSleeping = plant->mIsAsleep;
    auto& state = cloudyWeatherStates[board];
    const PlantID id = static_cast<PlantID>(board->mPlants.DataArrayGetID(plant));
    const bool shouldSleep = Heavy(board) && !board->HasLevelAwardDropped();
    if (wasSleeping && !shouldSleep)
        state.sunflowerWakeTicks[id] = 0;
    plant->SetSleeping(shouldSleep);

    auto wake = state.sunflowerWakeTicks.find(id);
    if (wake != state.sunflowerWakeTicks.end())
    {
        if (plant->mIsAsleep || plant->mDead || plant->mSquished)
            state.sunflowerWakeTicks.erase(wake);
        else if (++wake->second >= SunflowerSleepStartTicks)
            state.sunflowerWakeTicks.erase(wake);
    }
    if (!plant->mIsAsleep || plant->mDead || plant->mSquished)
    {
        state.sunflowerSleepTicks.erase(id);
        return;
    }
    auto [entry, inserted] = state.sunflowerSleepTicks.try_emplace(id, wasSleeping ? SunflowerSleepStartTicks : 0);
    if (!inserted) ++entry->second;
}

bool CloudyDay::DrawSleepingSunflower(Graphics* graphics, Plant* plant, float offsetX, float offsetY)
{
    if (!plant || !plant->IsOnBoard() || plant->mSeedType != SEED_SUNFLOWER ||
        !Active(plant->mApp) || plant->mDead || plant->mSquished || plant->mBurnedCounter != -1) return false;
    const auto found = cloudyWeatherStates.find(plant->mBoard);
    if (found == cloudyWeatherStates.end()) return false;
    auto& state = found->second;
    const PlantID id = static_cast<PlantID>(plant->mBoard->mPlants.DataArrayGetID(plant));
    const auto wake = state.sunflowerWakeTicks.find(id);
    const bool waking = !plant->mIsAsleep && wake != state.sunflowerWakeTicks.end();
    if (!plant->mIsAsleep && !waking) return false;
    if (!state.sunflowerImagesChecked)
    {
        state.sunflowerImagesChecked = true;
        const SexierString start = _S("../widescreen-assets/cloudy-day/sunflower-sleep-start");
        const SexierString loop = _S("../widescreen-assets/cloudy-day/sunflower-sleep-loop");
        if (FileExists(start + _S(".png")) && FileExists(loop + _S(".png")))
        {
            state.sunflowerSleepStart = plant->mApp->GetSharedImage(start);
            state.sunflowerSleepLoop = plant->mApp->GetSharedImage(loop);
        }
    }
    const auto timing = state.sunflowerSleepTicks.find(id);
    const int frame = SunflowerSleepFrame(timing == state.sunflowerSleepTicks.end() ? SunflowerSleepStartTicks : timing->second);
    const bool starting = waking || frame < SunflowerSleepStartFrames;
    const int localFrame = waking
        ? SunflowerSleepStartFrames - 1 - pvz_min(static_cast<int>(wake->second * SunflowerSleepFps / 100), SunflowerSleepStartFrames - 1)
        : (starting ? frame : frame - SunflowerSleepStartFrames);
    Image* image = starting ? static_cast<Image*>(state.sunflowerSleepStart) : static_cast<Image*>(state.sunflowerSleepLoop);
    if (!image) return false;
    const int width = starting ? 187 : 166;
    const int height = starting ? 166 : 152;
    constexpr int columns = 8, padding = 2;
    const Rect source(localFrame % columns * (width + 2 * padding) + padding,
        localFrame / columns * (height + 2 * padding) + padding, width, height);
    constexpr float artScale = 0.42f;
    const int drawWidth = static_cast<int>(width * artScale + 0.5f);
    const int drawHeight = static_cast<int>(height * artScale + 0.5f);
    const float pivotX = starting ? 96.0f : 75.0f;
    const float pivotY = starting ? 164.0f : 151.0f;
    const Rect destination(static_cast<int>(offsetX + 40 - pivotX * artScale),
        static_cast<int>(offsetY + 80 - pivotY * artScale), drawWidth, drawHeight);
    Reanimation* body = plant->mApp->ReanimationTryToGet(plant->mBodyReanimID);
    if (body && body->mFilterEffect != FILTER_EFFECT_NONE)
        image = FilterEffectGetImage(image, body->mFilterEffect);
    Graphics sprite(*graphics);
    sprite.SetLinearBlend(true);
    sprite.SetColorizeImages(true);
    sprite.SetColor(body ? body->mColorOverride : Color::White);
    sprite.DrawImage(image, destination, source);
    if (body && body->mEnableExtraAdditiveDraw)
    {
        sprite.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        sprite.SetColor(body->mExtraAdditiveColor);
        sprite.DrawImage(image, destination, source);
    }
    return true;
}

void CloudyDay::Reset(const Board* board)
{
    const auto found = cloudyWeatherStates.find(board);
    if (found == cloudyWeatherStates.end()) return;
    auto& state = found->second;
    if (state.rain) state.rain->Release();
    auto* sounds = board->mApp->mSoundManager;
    if (sounds)
    {
        if (state.rainSound >= 0) sounds->ReleaseSound(state.rainSound);
        if (state.chirpingSound >= 0) sounds->ReleaseSound(state.chirpingSound);
    }
    cloudyWeatherStates.erase(found);
}

int CloudyDay::WeatherPhase(const Board* board)
{
    if (!board || !Active(board->mApp)) return 0;
    const auto found = cloudyWeatherStates.find(board);
    return found == cloudyWeatherStates.end() ? (Heavy(board) ? 2 : 1) : found->second.phase;
}

double CloudyDay::PhaseSeconds(const Board* board)
{
    const auto found = cloudyWeatherStates.find(board);
    return found == cloudyWeatherStates.end() ? 0.0 : found->second.phaseTicks / 100.0;
}

void CloudyDay::Update(Board* board)
{
    if (!Active(board->mApp)) return;
    const bool suspended = board->mPaused || board->mApp->GetDialogCount() ||
        board->mApp->mGameScene != SCENE_PLAYING;
    if (suspended)
    {
        const auto found = cloudyWeatherStates.find(board);
        if (found != cloudyWeatherStates.end() && found->second.rain) found->second.rain->Stop();
        return;
    }
    auto [entry, inserted] = cloudyWeatherStates.try_emplace(board);
    auto& state = entry->second;
    for (auto it = state.sunflowerSleepTicks.begin(); it != state.sunflowerSleepTicks.end();)
    {
        Plant* plant = board->mPlants.DataArrayTryToGet(static_cast<unsigned int>(it->first));
        if (!plant || plant->mDead || plant->mSquished || plant->mSeedType != SEED_SUNFLOWER || !plant->mIsAsleep)
            it = state.sunflowerSleepTicks.erase(it);
        else ++it;
    }
    for (auto it = state.sunflowerWakeTicks.begin(); it != state.sunflowerWakeTicks.end();)
    {
        Plant* plant = board->mPlants.DataArrayTryToGet(static_cast<unsigned int>(it->first));
        if (!plant || plant->mDead || plant->mSquished || plant->mSeedType != SEED_SUNFLOWER || plant->mIsAsleep)
            it = state.sunflowerWakeTicks.erase(it);
        else ++it;
    }
    if (inserted) state.phase = Heavy(board) ? 2 : 1;
    if (board->HasLevelAwardDropped())
    {
        if (state.phase != 5)
        {
            state.phase = 5;
            state.phaseTicks = 0;
        }
        else if (state.phaseTicks < 100) ++state.phaseTicks;
        if (state.rain)
        {
            const double progress = state.phaseTicks / 100.0;
            state.rain->SetVolume(1.0 - progress * progress * (3.0 - 2.0 * progress));
            if (state.phaseTicks >= 100 || board->mBoardFadeOutCounter >= 0)
            {
                state.rain->Stop();
                WakeSunflowers(board);
            }
        }
        else if (state.phaseTicks >= 100 || board->mBoardFadeOutCounter >= 0)
            WakeSunflowers(board);
        return;
    }
    ++state.phaseTicks;
    const bool heavy = Heavy(board);
    if (heavy && state.phase != 2)
    {
        state.phase = 2;
        state.phaseTicks = 0;
        state.thinningWarned = false;
    }
    else if (!heavy && state.phase == 2)
    {
        state.phase = 4;
        state.phaseTicks = 0;
        auto* sounds = board->mApp->mSoundManager;
        if (sounds)
        {
            if (state.chirpingSound < 0) state.chirpingSound = sounds->LoadSound("../widescreen-assets/cloudy-day/chirping");
            if (state.chirpingSound >= 0) board->mApp->PlaySample(state.chirpingSound);
        }
    }
    else if (state.phase == 4 && state.phaseTicks >= 200)
    {
        state.phase = 1;
        state.phaseTicks = 0;
    }
    auto* sounds = board->mApp->mSoundManager;
    const bool raining = heavy || (state.phase == 4 && state.phaseTicks < 100);
    if (sounds && raining)
    {
        if (state.rainSound < 0) state.rainSound = sounds->LoadSound("../widescreen-assets/cloudy-day/rain");
        if (!state.rain && state.rainSound >= 0) state.rain = sounds->GetSoundInstance(state.rainSound);
        if (state.rain)
        {
            const double fadeIn = pvz_min(1.0, state.phaseTicks / 150.0);
            const double volume = heavy ? fadeIn * fadeIn * (3.0 - 2.0 * fadeIn) : 1.0 - state.phaseTicks / 100.0;
            state.rain->SetVolume(volume);
            if (!state.rain->IsPlaying()) state.rain->Play(true, false);
        }
    }
    else if (state.rain) state.rain->Stop();

    if (heavy && !state.thinningWarned && board->mCurrentWave < board->mNumWaves &&
        !HeavyWave(board->mCurrentWave + 1, board->mNumWaves) &&
        board->mZombieCountDown > 0 && board->mZombieCountDown <= 200)
    {
        state.thinningWarned = true;
        board->DisplayAdvice(_S("Heavy clouds are thinning out!"), MESSAGE_STYLE_HINT_LONG, ADVICE_NONE);
    }
    if (!heavy && state.phase != 3 && board->mCurrentWave > 0 &&
        HeavyWave(board->mCurrentWave + 1, board->mNumWaves))
    {
        const bool nextIsFlag = board->IsFlagWave(board->mCurrentWave);
        const bool approaching = nextIsFlag ? board->mHugeWaveCountDown > 0 && board->mHugeWaveCountDown <= 200 :
            board->mZombieCountDown > 0 && board->mZombieCountDown <= 200;
        if (approaching)
        {
            state.phase = 3;
            state.phaseTicks = 0;
            board->DisplayAdvice(_S("Heavy clouds are rolling in!"), MESSAGE_STYLE_HINT_LONG, ADVICE_NONE);
        }
    }
}
