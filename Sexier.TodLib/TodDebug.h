#ifndef __TODDEBUG_H__
#define __TODDEBUG_H__

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

class TodHesitationBracket
{
public:
	char			mMessage[256];
	int				mBracketStartTime;

public:
	TodHesitationBracket(const char* theFormat, ...) { ; }
	~TodHesitationBracket() { ; }

	inline void		EndBracket() { ; }
};

void				TodLog(const char* theFormat, ...);
void				TodLogString(const char* theMsg);
void				TodTrace(const char* theFormat, ...);
void				TodTraceMemory();
void				TodTraceAndLog(const char* theFormat, ...);
void				TodTraceWithoutSpamming(const char* theFormat, ...);
void				TodHesitationTrace(...);
#ifdef _WIN32
void TodReportError(LPEXCEPTION_POINTERS exceptioninfo, const char* theMessage);
#endif
void				TodAssertFailed(const char* theCondition, const char* theFile, int theLine, const char* theMsg = "", ...);
           void		TodErrorMessageBox(const char* theMessage, const char* theTitle);
#ifdef _WIN32
long __stdcall TodUnhandledExceptionFilter(LPEXCEPTION_POINTERS exceptioninfo);
#endif

           void*	TodMalloc(int theSize);
           void		TodFree(void* theBlock);
void				TodAssertInitForApp();

extern void (*gBetaSubmitFunc)();

#if defined(_DEBUG) && !defined(_WIN32)
#define TOD_ASSERT(condition, ...) do { if (!(condition)) { TodAssertFailed(#condition, __FILE__, __LINE__, ##__VA_ARGS__); std::abort(); } } while (0)
#elif defined(_DEBUG)
#define TOD_ASSERT(condition, ...) { \
if (!bool(condition)) { TodAssertFailed(""#condition, __FILE__, __LINE__, ##__VA_ARGS__); \
if (IsDebuggerPresent()) { __debugbreak(); }\
TodTraceMemory(); }\
}
#else
#define TOD_ASSERT(condition, ...)
#endif

#endif
