#pragma once
#include "SoundManager.h"
#include "SoundInstance.h"
#include <bass.h>
#include <array>
#include <memory>
namespace Sexier {
class LinuxSoundManager final : public SoundManager {
    class Instance;
    struct Source { HSAMPLE sample=0; std::string filename; double volume=1; int pan=0; };
    std::array<Source, MAX_SOURCE_SOUNDS> sources{};
    std::array<std::unique_ptr<Instance>, MAX_CHANNELS> channels;
    double volume=1, master=1;
public:
    explicit LinuxSoundManager(int device=-1);
    ~LinuxSoundManager() override;
    bool Initialized() override;
    bool LoadSound(unsigned int, const std::string&) override;
    int LoadSound(const std::string&) override;
    void ReleaseSound(unsigned int) override;
    void SetVolume(double) override;
    bool SetBaseVolume(unsigned int, double) override;
    bool SetBasePan(unsigned int, int) override;
    SoundInstance* GetSoundInstance(unsigned int) override;
    void ReleaseSounds() override;
    void ReleaseChannels() override;
    double GetMasterVolume() override;
    void SetMasterVolume(double) override;
    void Flush() override;
    void SetCooperativeWindow(SDL_Window*, bool) override {}
    void StopAllSounds() override;
    int GetFreeSoundId() override;
    int GetNumSounds() override;
};
}
