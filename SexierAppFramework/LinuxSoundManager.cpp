#include "LinuxSoundManager.h"
#include "BassLoader.h"
#include "../PakLib/PakInterface.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
namespace Sexier {
namespace {
double clampVolume(double v) { return std::isfinite(v) ? std::clamp(v,0.0,1.0) : 0.0; }
std::vector<unsigned char> auToWave(const std::vector<unsigned char>& src) {
    if (src.size()<24 || std::memcmp(src.data(), ".snd", 4)) return {};
    auto be=[&](size_t i){return (uint32_t(src[i])<<24)|(uint32_t(src[i+1])<<16)|(uint32_t(src[i+2])<<8)|src[i+3];};
    auto offset=be(4), count=be(8), encoding=be(12), rate=be(16), channels=be(20);
    if(offset<24 || offset>src.size() || !rate || rate>384000 || !channels || channels>2 || (encoding!=1 && encoding!=2 && encoding!=3)) return {};
    if(count==UINT32_MAX) count=static_cast<uint32_t>(src.size()-offset);
    unsigned bytes=encoding==3?2:1;
    if(!count || count>src.size()-offset || count%(bytes*channels) || count/bytes>(UINT32_MAX-36)/2) return {};
    uint32_t pcmSize=count/bytes*2;
    std::vector<unsigned char> wav; wav.reserve(size_t(pcmSize)+44);
    auto tag=[&](const char* t){wav.insert(wav.end(),t,t+4);};
    auto le=[&](uint32_t v,unsigned n){for(unsigned i=0;i<n;++i)wav.push_back(static_cast<unsigned char>(v>>(8*i)));};
    tag("RIFF");le(36+pcmSize,4);tag("WAVE");tag("fmt ");le(16,4);le(1,2);le(channels,2);le(rate,4);le(rate*channels*2,4);le(channels*2,2);le(16,2);tag("data");le(pcmSize,4);
    for(size_t i=offset;i<size_t(offset)+count;i+=bytes){
        int sample;
        if(encoding==1){unsigned u=src[i]^255;int magnitude=((int(u&15)<<3)+132)<<((u>>4)&7);sample=(u&128)?132-magnitude:magnitude-132;}
        else if(encoding==2) sample=(int(src[i])- (src[i]>=128?256:0))*256;
        else sample=(unsigned(src[i])<<8)|src[i+1];
        le(static_cast<uint16_t>(sample),2);
    }
    return wav;
}
HSAMPLE readSample(const std::string& path) {
    std::unique_ptr<PFILE, decltype(&p_fclose)> f(p_fopen(path.c_str(), "rb"), p_fclose);
    if (!f) return 0;
    if (p_fseek(f.get(),0,SEEK_END)!=0) {std::fprintf(stderr,"Sound seek failed: %s\n",path.c_str());return 0;}
    int size=p_ftell(f.get());
    if (size<=0 || p_fseek(f.get(),0,SEEK_SET)!=0) {std::fprintf(stderr,"Sound invalid size: %s (%d)\n",path.c_str(),size);return 0;}
    std::vector<unsigned char> data(size);
    if (p_fread(data.data(),1,size,f.get())!=data.size()) {std::fprintf(stderr,"Sound short read: %s\n",path.c_str());return 0;}
    if(data.size()>=4 && !std::memcmp(data.data(),".snd",4)) {
        auto wav=auToWave(data);
        if(!wav.empty()) data=std::move(wav);
        else std::fprintf(stderr,"Unsupported or invalid AU: %s\n",path.c_str());
    }
    auto sample=gBass->BASS_SampleLoad(BASS_FILE_MEM,data.data(),0,static_cast<DWORD>(data.size()),MAX_CHANNELS,0);
    if(!sample) std::fprintf(stderr,"BASS sample decode failed: %s (%d bytes, error %d)\n",path.c_str(),size,gBass->BASS_ErrorGetCode());
    return sample;
}
}
class LinuxSoundManager::Instance final : public SoundInstance {
    LinuxSoundManager& owner;
    DWORD channel=0;
    bool released=false, automatic=false, played=false;
    double baseVolume=1, volume=1, steps=0;
    int basePan=0, pan=0;
public:
    unsigned id;
    Instance(LinuxSoundManager& o,unsigned i):owner(o),id(i) {baseVolume=o.sources[i].volume; basePan=o.sources[i].pan;}
    ~Instance() override { Stop(); }
    void Refresh() {
        if (!channel) return;
        gBass->BASS_ChannelSetAttribute(channel,BASS_ATTRIB_VOL,float(clampVolume(baseVolume*volume*owner.volume*owner.master)));
        gBass->BASS_ChannelSetAttribute(channel,BASS_ATTRIB_PAN,float(std::clamp((double(basePan)+pan)/10000.0,-1.0,1.0)));
        BASS_SAMPLE info{};
        if (gBass->BASS_SampleGetInfo(owner.sources[id].sample,&info))
            gBass->BASS_ChannelSetAttribute(channel,BASS_ATTRIB_FREQ,float(std::clamp(info.freq*std::exp2(steps/12),100.0,100000.0)));
    }
    void Release() override { Stop(); released=true; }
    void SetBaseVolume(double v) override {baseVolume=clampVolume(v);Refresh();}
    void SetBasePan(int v) override {basePan=v;Refresh();}
    void AdjustPitch(double v) override {if(std::isfinite(v)) steps=v;Refresh();}
    void SetVolume(double v) override {volume=clampVolume(v);Refresh();}
    void SetPan(int v) override {pan=v;Refresh();}
    bool Play(bool looping,bool autoRelease) override {
        if(released) return false;
        Stop(); played=true; automatic=autoRelease;
        channel=gBass->BASS_SampleGetChannel(owner.sources[id].sample,BASS_SAMCHAN_NEW);
        if(!channel) return false;
        Refresh();
        if(gBass->BASS_ChannelFlags(channel,looping?BASS_SAMPLE_LOOP:0,BASS_SAMPLE_LOOP)==DWORD(-1) || !gBass->BASS_ChannelPlay(channel,TRUE)) {
            gBass->BASS_ChannelStop(channel); channel=0; return false;
        }
        return true;
    }
    void Stop() override {if(channel) gBass->BASS_ChannelStop(channel);channel=0;automatic=false;}
    void StopForManager() {bool a=automatic;Stop();automatic=a;}
    bool PausePlayback() override { return channel && gBass->BASS_ChannelPause(channel); }
    bool ResumePlayback() override { return channel && gBass->BASS_ChannelPlay(channel,FALSE); }
    bool IsPlaying() override {return channel && gBass->BASS_ChannelIsActive(channel)==BASS_ACTIVE_PLAYING;}
    bool IsReleased() override {if(!released && automatic && played && (!channel || gBass->BASS_ChannelIsActive(channel)==BASS_ACTIVE_STOPPED)) Release();return released;}
    double GetVolume() override {return volume;}
};
LinuxSoundManager::LinuxSoundManager(int device) {AcquireBassDevice(device);}
LinuxSoundManager::~LinuxSoundManager(){ReleaseChannels();ReleaseSounds();ReleaseBassDevice();}
bool LinuxSoundManager::Initialized(){return true;}
bool LinuxSoundManager::LoadSound(unsigned id,const std::string& name){
    if(id>=sources.size())return false;
    HSAMPLE sample=readSample(name);
    for(auto ext:{".wav",".ogg",".mp3",".au"})if(!sample)sample=readSample(name+ext);
    if(!sample){std::fprintf(stderr,"Sound failed (tried original, WAV, OGG, MP3, AU): %s\n",name.c_str());return false;}
    ReleaseSound(id);sources[id].sample=sample;sources[id].filename=name;return true;
}
int LinuxSoundManager::LoadSound(const std::string& name){
    for(unsigned i=0;i<sources.size();++i)if(sources[i].sample && sources[i].filename==name)return i;
    for(int i=int(sources.size())-1;i>=0;--i)if(!sources[i].sample)return LoadSound(i,name)?i:-1;
    return -1;
}
void LinuxSoundManager::ReleaseSound(unsigned id){if(id>=sources.size())return;for(auto& c:channels)if(c && c->id==id)c->Release();if(sources[id].sample)gBass->BASS_SampleFree(sources[id].sample);sources[id].sample=0;sources[id].filename.clear();}
void LinuxSoundManager::SetVolume(double v){volume=clampVolume(v);for(auto& c:channels)if(c)c->Refresh();}
bool LinuxSoundManager::SetBaseVolume(unsigned id,double v){if(id>=sources.size())return false;sources[id].volume=clampVolume(v);return true;}
bool LinuxSoundManager::SetBasePan(unsigned id,int v){if(id>=sources.size())return false;sources[id].pan=v;return true;}
SoundInstance* LinuxSoundManager::GetSoundInstance(unsigned id){if(id>=sources.size()||!sources[id].sample)return nullptr;Flush();for(auto& c:channels)if(!c){c=std::make_unique<Instance>(*this,id);return c.get();}return nullptr;}
void LinuxSoundManager::ReleaseSounds(){for(unsigned i=0;i<sources.size();++i)ReleaseSound(i);}
void LinuxSoundManager::ReleaseChannels(){for(auto& c:channels)c.reset();}
double LinuxSoundManager::GetMasterVolume(){return master;}
void LinuxSoundManager::SetMasterVolume(double v){master=clampVolume(v);for(auto& c:channels)if(c)c->Refresh();}
void LinuxSoundManager::Flush(){for(auto& c:channels)if(c && c->IsReleased())c.reset();}
void LinuxSoundManager::StopAllSounds(){for(auto& c:channels)if(c)c->StopForManager();}
int LinuxSoundManager::GetFreeSoundId(){for(unsigned i=0;i<sources.size();++i)if(!sources[i].sample)return i;return -1;}
int LinuxSoundManager::GetNumSounds(){return int(std::count_if(sources.begin(),sources.end(),[](const Source& s){return s.sample!=0;}));}
}
