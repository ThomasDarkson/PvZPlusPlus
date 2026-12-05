#ifndef __AUTOCRIT_INCLUDED__
#define __AUTOCRIT_INCLUDED__

#include "CritSect.h"

namespace Sexier
{

class AutoCrit
{
#ifdef _WIN32
	LPCRITICAL_SECTION		mCritSec;
public:
	AutoCrit(LPCRITICAL_SECTION theCritSec) : 
		mCritSec(theCritSec)
	{ 
		EnterCriticalSection(mCritSec); 
	}

	AutoCrit(const CritSect& theCritSect) : 
		mCritSec((LPCRITICAL_SECTION) &theCritSect.mCriticalSection)
	{ 
		EnterCriticalSection(mCritSec); 
	}

	~AutoCrit()
	{ 
		LeaveCriticalSection(mCritSec); 
	}
#else
	std::lock_guard<std::recursive_mutex> mGuard;
public:
	explicit AutoCrit(const CritSect& section) : mGuard(section.mCriticalSection) {}
#endif
	AutoCrit(const AutoCrit&) = delete;
	AutoCrit& operator=(const AutoCrit&) = delete;
};

}

#endif                        