#include "BassLoader.h"
#include <stdexcept>
#include <memory>
#include <string>
#include <mutex>
namespace OpenPVZImports { void* resolve(const char*, const char*); }
namespace Sexier {
BASS_INSTANCE* gBass = nullptr;
namespace { std::mutex bassMutex; unsigned bassUsers = 0, deviceUsers = 0; }
BASS_INSTANCE::BASS_INSTANCE(const char* dllName) {
#define BIND(name) name = reinterpret_cast<decltype(name)>(OpenPVZImports::resolve(dllName, #name)); if (!name) throw std::runtime_error("Missing BASS export: " #name);
    BIND(BASS_GetVersion)
    BIND(BASS_Init)
    BIND(BASS_Free)
    BIND(BASS_Stop)
    BIND(BASS_Start)
    BIND(BASS_SetVolume)
    BIND(BASS_GetVolume)
    BIND(BASS_GetInfo)
    BIND(BASS_SetConfig)
    BIND(BASS_GetConfig)
    BIND(BASS_ChannelStop)
    BIND(BASS_ChannelPlay)
    BIND(BASS_ChannelPause)
    BIND(BASS_ChannelSetAttribute)
    BIND(BASS_ChannelGetAttribute)
    BIND(BASS_ChannelSetPosition)
    BIND(BASS_ChannelGetPosition)
    BIND(BASS_ChannelFlags)
    BIND(BASS_ChannelIsActive)
    BIND(BASS_ChannelSlideAttribute)
    BIND(BASS_ChannelIsSliding)
    BIND(BASS_ChannelGetLevel)
    BIND(BASS_ChannelSetFX)
    BIND(BASS_ChannelRemoveFX)
    BIND(BASS_ChannelGetLength)
    BIND(BASS_ChannelGetData)
    BIND(BASS_ChannelSetSync)
    BIND(BASS_ChannelRemoveSync)
    BIND(BASS_MusicLoad)
    BIND(BASS_MusicFree)
    BIND(BASS_StreamCreateFile)
    BIND(BASS_StreamFree)
    BIND(BASS_FXSetParameters)
    BIND(BASS_FXGetParameters)
    BIND(BASS_PluginLoad)
    BIND(BASS_SampleLoad)
    BIND(BASS_SampleFree)
    BIND(BASS_SampleSetInfo)
    BIND(BASS_SampleGetInfo)
    BIND(BASS_SampleGetChannel)
    BIND(BASS_SampleStop)
    BIND(BASS_ErrorGetCode)
#undef BIND
    if (BASS_GetVersion() >> 16 != BASSVERSION) throw std::runtime_error("Unsupported BASS version");
}
BASS_INSTANCE::~BASS_INSTANCE() = default;
BOOL BASS_INSTANCE::BASS_MusicSetAmplify(HMUSIC h, DWORD a) { return BASS_ChannelSetAttribute(h, BASS_ATTRIB_MUSIC_AMPLIFY, float(a)); }
BOOL BASS_INSTANCE::BASS_MusicPlay(HMUSIC h) { return BASS_ChannelPlay(h, TRUE); }
BOOL BASS_INSTANCE::BASS_MusicPlayEx(HMUSIC h, DWORD pos, int flags, BOOL) {
    BASS_ChannelStop(h); BASS_ChannelSetPosition(h, MAKELONG(pos, 0), BASS_POS_MUSIC_ORDER);
    BASS_ChannelFlags(h, flags, DWORD(-1)); return BASS_ChannelPlay(h, FALSE);
}
BOOL BASS_INSTANCE::BASS_ChannelResume(DWORD h) { return BASS_ChannelPlay(h, FALSE); }
BOOL BASS_INSTANCE::BASS_StreamPlay(HSTREAM h, BOOL flush, DWORD flags) {
    BASS_ChannelFlags(h, flags, BASS_SAMPLE_LOOP); return BASS_ChannelPlay(h, flush);
}
void LoadBassDLL() { std::lock_guard guard(bassMutex); if (!gBass) gBass = new BASS_INSTANCE("libbass.so"); ++bassUsers; }
void FreeBassDLL() { std::lock_guard guard(bassMutex); if (bassUsers && --bassUsers == 0) { delete gBass; gBass = nullptr; } }
void AcquireBassDevice(int device) {
    LoadBassDLL();
    try { std::lock_guard guard(bassMutex);
        if (!deviceUsers && !gBass->BASS_Init(device, 44100, 0, nullptr, nullptr))
            throw std::runtime_error("BASS_Init failed: " + std::to_string(gBass->BASS_ErrorGetCode()));
        ++deviceUsers;
    } catch (...) { FreeBassDLL(); throw; }
}
void ReleaseBassDevice() {
    { std::lock_guard guard(bassMutex); if (!deviceUsers) return; if (--deviceUsers == 0) gBass->BASS_Free(); }
    FreeBassDLL();
}
}
