#pragma once
#ifdef _WIN32
#include <winsock2.h>
#include <objbase.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <commdlg.h>
#include <mmsystem.h>
#endif
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <portaudio.h>
#include <zlib.h>
#ifdef _WIN32
#define XMD_H
#endif
extern "C"
{
#include "../../include/ImageLib/jpeg/jpeglib.h"
#include "../../include/ImageLib/jpeg/jerror.h"
#include "../../include/ImageLib/png/png.h"
#include "../../SexierAppFramework/ogg/ivorbisfile.h"
}

#if !defined(_WIN32) && defined(PVZ_LINUX_JIT_SDL_BINDINGS)
#include "linux-sdl-bindings.hpp"
#endif
