#ifndef __DEBUG_INCLUDED__
#define __DEBUG_INCLUDED__

#include "Common.h"
#include <cassert>

extern bool gInAssert;

#ifdef SEXIER_TRACING_ENABLED
void SexierTrace(const char *theStr);
#define SEXIER_TRACE(theStr) SexierTrace(theStr)
#else
#define SEXIER_TRACE(theStr)
#endif

extern void SexierTraceFmt(const SexierChar* fmt ...);
extern void OutputDebug(const SexierChar* fmt ...);

#ifdef NDEBUG

#define DBG_ASSERTE(exp)	((void)0)
#define DBG_ASSERT(exp)		((void)0)

#else

#define DBG_ASSERTE(exp)	{ gInAssert = true; assert(exp); gInAssert = false; }
#define DBG_ASSERT(exp)		{ gInAssert = true; assert(exp); gInAssert = false; }

#endif          

#endif                     