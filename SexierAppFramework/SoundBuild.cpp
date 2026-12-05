#ifdef _WIN32
#include "DSoundManager.cpp"                                                                  

#include "DSoundInstance.cpp"
#include "BassLoader.cpp"
#include "BassMusicInterface.cpp"
#include "FModLoader.cpp"
#include "FModMusicInterface.cpp"
#include "FModSoundInstance.cpp"
#include "MusicInterface.cpp"

#else
#include "BassLoader.cpp"
#include "LinuxSoundManager.cpp"
#include "BassMusicInterface.cpp"
#include "MusicInterface.cpp"
#endif
