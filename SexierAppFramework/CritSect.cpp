#pragma warning( disable : 4786 )

#include "CritSect.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace Sexier;

                                                                                

CritSect::CritSect(void)
{
	#ifdef _WIN32
	InitializeCriticalSection(&mCriticalSection);
#endif
}

                                                                                

CritSect::~CritSect(void)
{
	#ifdef _WIN32
	DeleteCriticalSection(&mCriticalSection);
#endif
}
