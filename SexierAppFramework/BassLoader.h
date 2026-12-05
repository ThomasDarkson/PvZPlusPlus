#ifndef __BASSLOADER_H__
#define __BASSLOADER_H__

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include <stdio.h>

#include <bass.h>

                                                                               
                                                                               
namespace Sexier
{

struct BASS_INSTANCE
{
	BASS_INSTANCE(const char* dllName);
	virtual ~BASS_INSTANCE();

	BOOL BASS_MusicSetAmplify(HMUSIC handle, DWORD amp);
	BOOL BASS_MusicPlay(HMUSIC handle);
	BOOL BASS_MusicPlayEx(HMUSIC handle, DWORD pos, int flags, BOOL reset);
	BOOL BASS_ChannelResume(DWORD handle);
	BOOL BASS_StreamPlay(HSTREAM handle, BOOL flush, DWORD flags);



#ifdef _WIN32
	HMODULE         mModule;
	bool			mVersion2;

	DWORD(WINAPI* BASS_GetVersion)();

	BOOL(WINAPI* BASS_Init)(int device, DWORD freq, DWORD flags, HWND win, GUID* clsid);
	                                                                                        
	void(WINAPI* BASS_Free)();
	BOOL(WINAPI* BASS_Stop)();
	BOOL(WINAPI* BASS_Start)();
	                                                                           
	BOOL(WINAPI* BASS_SetVolume)(DWORD volume);
	BOOL(WINAPI* BASS_GetVolume)();
	BOOL(WINAPI* BASS_GetInfo)(BASS_INFO* info);

	DWORD(WINAPI* BASS_SetConfig)(DWORD option, DWORD value);
	DWORD(WINAPI* BASS_GetConfig)(DWORD option);

	BOOL(WINAPI* BASS_ChannelStop)(DWORD handle);
	BOOL(WINAPI* BASS_ChannelPlay)(DWORD handle, BOOL restart);
	BOOL(WINAPI* BASS_ChannelPause)(DWORD handle);
	BOOL(WINAPI* BASS_ChannelSetAttribute)(DWORD handle, DWORD attrib, float value);
	BOOL(WINAPI* BASS_ChannelGetAttribute)(DWORD handle, DWORD attrib, float* value);
	BOOL(WINAPI* BASS_ChannelSetPosition)(DWORD handle, QWORD pos, DWORD mode);
	QWORD(WINAPI* BASS_ChannelGetPosition)(DWORD handle, DWORD mode);
	DWORD(WINAPI* BASS_ChannelFlags)(DWORD handle, DWORD flags, DWORD mask);
	DWORD(WINAPI* BASS_ChannelIsActive)(DWORD handle);
	                                                                                                      
	BOOL(WINAPI* BASS_ChannelSlideAttribute)(DWORD handle, DWORD attrib, float value, DWORD time);
	DWORD(WINAPI* BASS_ChannelIsSliding)(DWORD handle, DWORD attrib);
	DWORD(WINAPI* BASS_ChannelGetLevel)(DWORD handle);
	HFX(WINAPI* BASS_ChannelSetFX)(DWORD handle, DWORD theType, int priority);
	BOOL(WINAPI* BASS_ChannelRemoveFX)(DWORD handle, HFX fx);
	QWORD(WINAPI* BASS_ChannelGetLength)(DWORD handle, DWORD mode);
	DWORD(WINAPI* BASS_ChannelGetData)(DWORD handle, void* buffer, DWORD length);
	                                                                
	HSYNC(WINAPI* BASS_ChannelSetSync)(DWORD handle, DWORD type, QWORD param, SYNCPROC* proc, void* user);
	BOOL(WINAPI* BASS_ChannelRemoveSync)(DWORD handle, HSYNC sync);

	HMUSIC(WINAPI* BASS_MusicLoad)(DWORD filetype, const void* file, QWORD offset, DWORD length, DWORD flags, DWORD freq);
	                                                                                                             
	BOOL(WINAPI* BASS_MusicFree)(HMUSIC handle);

	HSTREAM(WINAPI* BASS_StreamCreateFile)(BOOL mem, const void* file, QWORD offset, QWORD length, DWORD flags);
	BOOL(WINAPI* BASS_StreamFree)(HSTREAM handle);

	BOOL(WINAPI* BASS_FXSetParameters)(HFX handle, const void* params);
	BOOL(WINAPI* BASS_FXGetParameters)(HFX handle, void* params);

	                                                                    
	                                                                               

	                                                     
	                                                            

	HPLUGIN(WINAPI* BASS_PluginLoad)(char* file, DWORD flags);

	HSAMPLE(WINAPI* BASS_SampleLoad)(BOOL mem, const void* file, QWORD offset, DWORD length, DWORD max, DWORD flags);
	BOOL(WINAPI* BASS_SampleFree)(HSAMPLE handle);
	BOOL(WINAPI* BASS_SampleSetInfo)(HSAMPLE handle, BASS_SAMPLE* info);
	BOOL(WINAPI* BASS_SampleGetInfo)(HSAMPLE handle, BASS_SAMPLE* info);
	DWORD(WINAPI* BASS_SampleGetChannel)(HSAMPLE handle, DWORD flags);
	BOOL(WINAPI* BASS_SampleStop)(HSAMPLE handle);

	int (WINAPI* BASS_ErrorGetCode)();
#else
	void* mModule = nullptr;
	bool mVersion2 = true;
	decltype(&::BASS_GetVersion) BASS_GetVersion = nullptr;
	decltype(&::BASS_Init) BASS_Init = nullptr;
	decltype(&::BASS_Free) BASS_Free = nullptr;
	decltype(&::BASS_Stop) BASS_Stop = nullptr;
	decltype(&::BASS_Start) BASS_Start = nullptr;
	decltype(&::BASS_SetVolume) BASS_SetVolume = nullptr;
	decltype(&::BASS_GetVolume) BASS_GetVolume = nullptr;
	decltype(&::BASS_GetInfo) BASS_GetInfo = nullptr;
	decltype(&::BASS_SetConfig) BASS_SetConfig = nullptr;
	decltype(&::BASS_GetConfig) BASS_GetConfig = nullptr;
	decltype(&::BASS_ChannelStop) BASS_ChannelStop = nullptr;
	decltype(&::BASS_ChannelPlay) BASS_ChannelPlay = nullptr;
	decltype(&::BASS_ChannelPause) BASS_ChannelPause = nullptr;
	decltype(&::BASS_ChannelSetAttribute) BASS_ChannelSetAttribute = nullptr;
	decltype(&::BASS_ChannelGetAttribute) BASS_ChannelGetAttribute = nullptr;
	decltype(&::BASS_ChannelSetPosition) BASS_ChannelSetPosition = nullptr;
	decltype(&::BASS_ChannelGetPosition) BASS_ChannelGetPosition = nullptr;
	decltype(&::BASS_ChannelFlags) BASS_ChannelFlags = nullptr;
	decltype(&::BASS_ChannelIsActive) BASS_ChannelIsActive = nullptr;
	decltype(&::BASS_ChannelSlideAttribute) BASS_ChannelSlideAttribute = nullptr;
	decltype(&::BASS_ChannelIsSliding) BASS_ChannelIsSliding = nullptr;
	decltype(&::BASS_ChannelGetLevel) BASS_ChannelGetLevel = nullptr;
	decltype(&::BASS_ChannelSetFX) BASS_ChannelSetFX = nullptr;
	decltype(&::BASS_ChannelRemoveFX) BASS_ChannelRemoveFX = nullptr;
	decltype(&::BASS_ChannelGetLength) BASS_ChannelGetLength = nullptr;
	decltype(&::BASS_ChannelGetData) BASS_ChannelGetData = nullptr;
	decltype(&::BASS_ChannelSetSync) BASS_ChannelSetSync = nullptr;
	decltype(&::BASS_ChannelRemoveSync) BASS_ChannelRemoveSync = nullptr;
	decltype(&::BASS_MusicLoad) BASS_MusicLoad = nullptr;
	decltype(&::BASS_MusicFree) BASS_MusicFree = nullptr;
	decltype(&::BASS_StreamCreateFile) BASS_StreamCreateFile = nullptr;
	decltype(&::BASS_StreamFree) BASS_StreamFree = nullptr;
	decltype(&::BASS_FXSetParameters) BASS_FXSetParameters = nullptr;
	decltype(&::BASS_FXGetParameters) BASS_FXGetParameters = nullptr;
	decltype(&::BASS_PluginLoad) BASS_PluginLoad = nullptr;
	decltype(&::BASS_SampleLoad) BASS_SampleLoad = nullptr;
	decltype(&::BASS_SampleFree) BASS_SampleFree = nullptr;
	decltype(&::BASS_SampleSetInfo) BASS_SampleSetInfo = nullptr;
	decltype(&::BASS_SampleGetInfo) BASS_SampleGetInfo = nullptr;
	decltype(&::BASS_SampleGetChannel) BASS_SampleGetChannel = nullptr;
	decltype(&::BASS_SampleStop) BASS_SampleStop = nullptr;
	decltype(&::BASS_ErrorGetCode) BASS_ErrorGetCode = nullptr;
#endif

};


extern BASS_INSTANCE *gBass;

BASS_INSTANCE* BASS_CreateInstance(char *dllName);
void BASS_FreeInstance(BASS_INSTANCE *instance);
void LoadBassDLL();                    
void FreeBassDLL();
#ifndef _WIN32
void AcquireBassDevice(int device = -1);
void ReleaseBassDevice();
#endif

}                  

#endif