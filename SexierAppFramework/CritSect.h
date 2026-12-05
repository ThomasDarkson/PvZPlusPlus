#ifndef _H_CritSect
#define _H_CritSect

#ifdef _WIN32
#include "Common.h"
#else
#include <mutex>
#endif

class CritSync;

namespace Sexier
{

class CritSect 
{
private:
	#ifdef _WIN32
	CRITICAL_SECTION mCriticalSection;
#else
	mutable std::recursive_mutex mCriticalSection;
#endif
	friend class AutoCrit;

public:
	CritSect(void);
	CritSect(const CritSect&) = delete;
	CritSect& operator=(const CritSect&) = delete;
	~CritSect(void);
};

}

#endif               
