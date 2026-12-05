#ifndef __SEXIERAPPFRAMEWORK_COMMON_H__
#define __SEXIERAPPFRAMEWORK_COMMON_H__

#pragma warning(disable:4786)
#pragma warning(disable:4503)

#include <string>
#include "SexierString.h"
#include <vector>
#include <set>
#include <map>
#include <list>
#include <algorithm>
#include <cstdlib>

#include <cstdint>
#include <cstdarg>
#include <ctime>
#include <cwctype>
#include <cstring>
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h> 
#include <mmsystem.h>
#else
#include <strings.h>
#include <unistd.h>
#include <sys/stat.h>
#include "LinuxPlatform.h"
using HINSTANCE = void*;
#endif
#include "ModVal.h"

#include "../PakLib/PakInterface.h"


#ifdef _USE_WIDE_STRING



#define _S(x)				L ##x


#define sexierstrncmp			wcsncmp
#define sexierstrcmp			wcscmp
#define sexierstricmp			wcsicmp
#define sexiersscanf			swscanf
#define sexieratoi			_wtoi
#define sexierstrcpy			wcscpy
#define sexierstrstr			wcsstr
#define sexierstrnicmp		wcsnicmp
#define sexierstrlen			wcslen
#define sexiervsnprintf		vswprintf
#define sexierstrchr			wcschr
#define sexierstrspn			wcsspn
#define sexierstrcat			wcscat
#define sexierstrncpy			wcsncpy
#define sexier_stricmp        _wcsicmp	
#define sexierfopen			_wfopen
#define sexierchdir			_wchdir
#define sexiermkdir			_wmkdir
#define sexiersprintf			swprintf
#define sexier_strtime		_wstrtime
#define sexierfprintf			fwprintf

#define SexierStringToStringFast(x)	WStringToString(x)
#define SexierStringToWStringFast(x)	(x)
#define StringToSexierStringFast(x)	StringToWString(x)
#define WStringToSexierStringFast(x)	(x)

#ifndef SEXIERFRAMEWORK_NO_REDEFINE_WIN_API
                                                               
#undef CreateWindowEx
#undef RegisterClass
#undef MessageBox
#undef ShellExecute
#undef GetTextExtentPoint32
#undef RegisterWindowMessage
#undef CreateMutex
#undef DrawTextEx
#undef TextOut

#define CreateWindowEx				CreateWindowExW
#define RegisterClass				RegisterClassW
#define WNDCLASS					WNDCLASSW
#define MessageBox					MessageBoxW
#define ShellExecute				ShellExecuteW
#define GetTextExtentPoint32		GetTextExtentPoint32W
#define RegisterWindowMessage		RegisterWindowMessageW
#define CreateMutex					CreateMutexW
#define DrawTextEx					DrawTextExW
#define TextOut						TextOutW
#endif

#else


#define _S(x)				x


#define sexierstrncmp			strncmp
#define sexierstrcmp			strcmp
#define sexierstricmp			sexier_stricmp
#define sexiersscanf			sscanf
#define sexieratoi			atoi
#define sexierstrcpy			strcpy
#define sexierstrstr			strstr
#define sexierstrnicmp		sexier_strnicmp
#define sexierstrlen			strlen
#define sexiervsnprintf		_vsnprintf
#define sexierstrchr			strchr
#define sexierstrspn			strspn
#define sexierstrcat			strcat
#define sexierstrncpy			strncpy
#ifdef _WIN32
#define sexier_stricmp        _stricmp
#define sexier_strnicmp       _strnicmp
#else
#define sexier_stricmp        strcasecmp
#define sexier_strnicmp       strncasecmp
#undef sexiervsnprintf
#define sexiervsnprintf       vsnprintf
#endif	
#define sexierfopen			fopen
#define sexierchdir			chdir
#ifdef _WIN32
#define sexiermkdir			mkdir
#else
#define sexiermkdir(path) mkdir(path, 0777)
#endif
#define sexiersprintf			sprintf
#define sexier_strtime		_strtime
#define sexierfprintf			fprintf


#define SexierStringToStringFast(x)	(x)
#define SexierStringToWStringFast(x)	StringToWString(x)
#define StringToSexierStringFast(x)	(x)
#define WStringToSexierStringFast(x)	WStringToString(x)

#endif

#define LONG_BIGE_TO_NATIVE(l) (((l >> 24) & 0xFF) | ((l >> 8) & 0xFF00) | ((l << 8) & 0xFF0000) | ((l << 24) & 0xFF000000))
#define WORD_BIGE_TO_NATIVE(w) (((w >> 8) & 0xFF) | ((w << 8) & 0xFF00))
#define LONG_LITTLEE_TO_NATIVE(l) (l)
#define WORD_LITTLEE_TO_NATIVE(w) (w)

#define LENGTH(anyarray) (sizeof(anyarray) / sizeof(anyarray[0]))

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
using Pixel32 = DWORD;
static_assert(sizeof(Pixel32) == 4);
typedef std::int64_t int64;

typedef std::map<std::string, std::string>		DefinesMap;
typedef std::map<std::wstring, std::wstring>	WStringWStringMap;
typedef SexierString::value_type					SexierChar;
#define HAS_SEXIERCHAR

namespace Sexier
{

const ulong SEXIER_RAND_MAX = 0x7FFFFFFF;

extern bool			gDebug;
extern HINSTANCE	gHInstance;

int					Rand();
int					Rand(int range);
float				Rand(float range);
void				SRand(ulong theSeed);
extern std::string	vformat(const char* fmt, va_list argPtr);
extern std::wstring	vformat(const wchar_t* fmt, va_list argPtr);
extern std::string	StrFormat(const char* fmt ...);
extern std::wstring	StrFormat(const wchar_t* fmt ...);
bool				CheckFor98Mill();
bool				CheckForVista();
bool				CheckForWindows7OrLater();
SexierString			GetAppDataFolder();
void				SetAppDataFolder(const std::string& thePath);
std::string			URLEncode(const std::string& theString);
std::string			StringToUpper(const std::string& theString);
std::wstring		StringToUpper(const std::wstring& theString);
std::string			StringToLower(const std::string& theString);
std::wstring		StringToLower(const std::wstring& theString);
std::wstring		StringToWString(const std::string &theString);
std::string			WStringToString(const std::wstring &theString);
SexierString			StringToSexierString(const std::string& theString);
SexierString			WStringToSexierString(const std::wstring& theString);
std::string			SexierStringToString(const SexierString& theString);
std::wstring		SexierStringToWString(const SexierString& theString);
std::string			Upper(const std::string& theData);
std::wstring		Upper(const std::wstring& theData);
std::string			Lower(const std::string& theData);
std::wstring		Lower(const std::wstring& theData);
std::string			Trim(const std::string& theString);
std::wstring		Trim(const std::wstring& theString);
bool				StringToInt(const std::string theString, int* theIntVal);
bool				StringToDouble(const std::string theString, double* theDoubleVal);
bool				StringToInt(const std::wstring theString, int* theIntVal);
bool				StringToDouble(const std::wstring theString, double* theDoubleVal);
int					StrFindNoCase(const char *theStr, const char *theFind);
bool				StrPrefixNoCase(const char *theStr, const char *thePrefix, int maxLength = 10000000);
SexierString			CommaSeperate(int theValue);
std::string			Evaluate(const std::string& theString, const DefinesMap& theDefinesMap);
std::string			XMLDecodeString(const std::string& theString);
std::string			XMLEncodeString(const std::string& theString);
std::wstring		XMLDecodeString(const std::wstring& theString);
std::wstring		XMLEncodeString(const std::wstring& theString);

bool				Deltree(const SexierString& thePath);
bool				FileExists(const SexierString& theFileName);
void				MkDir(const SexierString& theDir);
SexierString			GetFileName(const SexierString& thePath, bool noExtension = false);
SexierString			GetFileDir(const SexierString& thePath, bool withSlash = false);
SexierString			RemoveTrailingSlash(const SexierString& theDirectory);
SexierString			AddTrailingSlash(const SexierString& theDirectory, bool backSlash = false);
time_t				GetFileDate(const SexierString& theFileName);
SexierString			GetCurDir();
SexierString			GetFullPath(const SexierString& theRelPath);
SexierString			GetPathFrom(const SexierString& theRelPath, const SexierString& theDir);
bool				AllowAllAccess(const SexierString& theFileName);

void				SMemR(void*& _Src, void* _Dst, size_t _Size);
void				SMemRStr(void*& _Src, std::string& theString);
void				SMemW(void*& _Dst, const void* _Src, size_t _Size);
void				SMemWStr(void*& _Dst, const std::string& theString);

inline void			inlineUpper(std::string& theData)
{
                                                                               

	int aStrLen = (int) theData.length();
	for (int i = 0; i < aStrLen; i++)
	{
		theData[i] = toupper(theData[i]);
	}
}

inline void			inlineUpper(std::wstring &theData)
{
                                                                               

	int aStrLen = (int) theData.length();
	for (int i = 0; i < aStrLen; i++)
	{
		theData[i] = towupper(theData[i]);
	}
}

inline void			inlineLower(std::string &theData)
{
    std::transform(theData.begin(), theData.end(), theData.begin(), tolower);
}

inline void			inlineLower(std::wstring &theData)
{
    std::transform(theData.begin(), theData.end(), theData.begin(), tolower);
}

inline void			inlineLTrim(std::string &theData, const std::string& theChars = " \t\r\n")
{
    theData.erase(0, theData.find_first_not_of(theChars));
}

inline void			inlineLTrim(std::wstring &theData, const std::wstring& theChars = L" \t\r\n")
{
    theData.erase(0, theData.find_first_not_of(theChars));
}


inline void			inlineRTrim(std::string &theData, const std::string& theChars = " \t\r\n")
{
    theData.resize(theData.find_last_not_of(theChars) + 1);
}

inline void			inlineTrim(std::string &theData, const std::string& theChars = " \t\r\n")
{
	inlineRTrim(theData, theChars);
	inlineLTrim(theData, theChars);
}

struct StringLessNoCase { bool operator()(const SexierString &s1, const SexierString&s2) const { return sexier_stricmp(s1.c_str(),s2.c_str())<0; } };

}

#endif                                
