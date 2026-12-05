#ifndef __SEXIER_PERFTIMER_H__
#define __SEXIER_PERFTIMER_H__

#include "Common.h"
#ifndef _WIN32
#include <chrono>
#endif

namespace Sexier
{

                                                                               
                                                                               
class PerfTimer 
{
protected:
	#ifdef _WIN32
	LARGE_INTEGER mStart;
#else
	std::chrono::steady_clock::time_point mStart;
#endif
	double mDuration;
	bool mRunning;

	void CalcDuration();

public:
	PerfTimer();
	void Start();
	void Stop();

	double GetDuration();

	static int64_t GetCPUSpeed();         
	static int GetCPUSpeedMHz(); 
};

                                                                               
                                                                               
class SexierPerf
{
public:
	static void BeginPerf(bool measurePerfOverhead = false);
	static void EndPerf();
	static bool IsPerfOn();

	static void StartTiming(const char *theName);
	static void StopTiming(const char *theName);

	static std::string GetResults();
};

                                                                               
                                                                               
class SexierAutoPerf
{
public:
	const char *mName;
	bool mIsStarted;

	SexierAutoPerf(const char *theName) : mName(theName), mIsStarted(true) { SexierPerf::StartTiming(theName); }
	SexierAutoPerf(const char *theName, bool doStart) : mIsStarted(doStart), mName(theName) 
	{ 
		if(doStart) 
			SexierPerf::StartTiming(theName);
	}

	~SexierAutoPerf() { Stop(); }

	void Start()
	{
		if(!mIsStarted)
		{
			mIsStarted = true;
			SexierPerf::StartTiming(mName);
		}
	}

	void Stop() 
	{ 
		if(mIsStarted) 
		{ 
			SexierPerf::StopTiming(mName);
			mIsStarted = false;
		}
	}
};

}                  

#endif

#pragma warning(push)
#pragma warning(disable:4005)

                                                                               
                                                                               
                           
#if defined(SEXIER_PERF_ENABLED) && !defined(RELEASEFINAL)

#define SEXIER_PERF_BEGIN(theName) SexierPerf::StartTiming(theName)
#define SEXIER_PERF_END(theName) SexierPerf::StopTiming(theName)
#define SEXIER_AUTO_PERF_MULTI(theName,theSuffix) SexierAutoPerf anAutoPerf##theSuffix(theName)
#define SEXIER_AUTO_PERF_2(theName,theSuffix) SEXIER_AUTO_PERF_MULTI(theName,theSuffix)
#define SEXIER_AUTO_PERFL(theName) SEXIER_AUTO_PERF_2(theName,__LINE__)                                                                         
#define SEXIER_AUTO_PERF(theName) SEXIER_AUTO_PERF_2(theName,UNIQUE)

#define SEXIER_PERF_BEGIN_COND(theName,theCond) if(theCond) SexierPerf::StartTiming(theName)
#define SEXIER_PERF_END_COND(theName,theCond) if(theCond) SexierPerf::StopTiming(theName)
#define SEXIER_AUTO_PERF_MULTI_COND(theName,theSuffix,theCond) SexierAutoPerf anAutoPerf##theSuffix(theName,theCond); 
#define SEXIER_AUTO_PERF_COND_2(theName,theSuffix,theCond) SEXIER_AUTO_PERF_MULTI_COND(theName,theSuffix,theCond); 
#define SEXIER_AUTO_PERF_CONDL(theName) SEXIER_AUTO_PERF_COND_2(theName,__LINE__,theCond)
#define SEXIER_AUTO_PERF_COND(theName) SEXIER_AUTO_PERF_COND_2(theName,UNIQUE,theCond)

#else

#define SEXIER_PERF_BEGIN(theName) 
#define SEXIER_PERF_END(theName) 
#define SEXIER_AUTO_PERF_MULTI(theName,theSuffix)
#define SEXIER_AUTO_PERF(theName) 

#define SEXIER_PERF_BEGIN_COND(theName,theCond) 
#define SEXIER_PERF_END_COND(theName,theCond) 
#define SEXIER_AUTO_PERF_MULTI_COND(theName,theSuffix,theCond) 
#define SEXIER_AUTO_PERF_COND(theName) 

#endif

#pragma warning(pop)
