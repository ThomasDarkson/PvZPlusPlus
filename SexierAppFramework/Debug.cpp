#include "Common.h"
#include "Debug.h"

#include "AutoCrit.h"
#include "CritSect.h"

#include <time.h>
#ifndef _WIN32
#include <limits.h>
#endif

#include "memmgr.h"

bool gInAssert = false;
bool gSexierDumpLeakedMem = false;

static FILE *gTraceFile = NULL;
static int gTraceFileLen = 0;
static int gTraceFileNum = 1;

using namespace Sexier;

                                                                               
                                                                               
struct SEXIER_ALLOC_INFO
{
	int		size;
	#ifdef _WIN32
	char	file[_MAX_PATH+1];
#else
	char	file[PATH_MAX+1];
#endif
	int		line;
};
static bool gShowLeaks = false;
static bool gSexierAllocMapValid = false;
class SexierAllocMap : public std::map<void*,SEXIER_ALLOC_INFO>
{
public:
	CritSect mCrit;

public:
	SexierAllocMap() { gSexierAllocMapValid = true; }
	~SexierAllocMap() 
	{ 
		if (gShowLeaks) 
			SexierDumpUnfreed();		

		gSexierAllocMapValid = false; 
	}
};
static SexierAllocMap gSexierAllocMap;

                                                                               
                                                                               
void SexierTrace(const char *theStr)
{
	if (gTraceFile==NULL)
	{
		gTraceFileNum = (gTraceFileNum+1)%2;
		char aBuf[50];
		sprintf(aBuf,"trace%d.txt",gTraceFileNum+1);
		gTraceFile = fopen(aBuf,"w");
		if (gTraceFile==NULL)
			return;
	}

	fprintf(gTraceFile,"%s\n",theStr);
	fflush(gTraceFile);

	gTraceFileLen += strlen(theStr);
	if (gTraceFileLen > 100000)
	{
		fclose(gTraceFile);
		gTraceFile = NULL;
		gTraceFileLen = 0;
	}
}

                                                                          
                                                                          
void SexierTraceFmt(const SexierChar* fmt ...)
{
	                                                                     

	va_list argList;
	va_start(argList, fmt);
	std::string result = SexierStringToStringFast(vformat(fmt, argList));
	va_end(argList);

	
	if (gTraceFile==NULL)
	{
		gTraceFileNum = (gTraceFileNum+1)%2;
		char aBuf[50];
		sprintf(aBuf,"trace%d.txt",gTraceFileNum+1);
		gTraceFile = fopen(aBuf,"w");
		if (gTraceFile==NULL)
			return;
	}

	fprintf(gTraceFile,"%s",result.c_str());
	fflush(gTraceFile);

	gTraceFileLen += result.length();
	if (gTraceFileLen > 100000)
	{
		fclose(gTraceFile);
		gTraceFile = NULL;
		gTraceFileLen = 0;
	}
}

                                                                               
                                                                               
void SexierMemAddTrack(void *addr,  int asize,  const char* fname, int lnum)
{
	if (!gSexierAllocMapValid)
		return;

	AutoCrit aCrit(gSexierAllocMap.mCrit);
	gShowLeaks = true;

	SEXIER_ALLOC_INFO &info = gSexierAllocMap[addr];
	strncpy(info.file, fname, sizeof(info.file)-1);
	info.file[sizeof(info.file)-1] = '\0';
	info.line = lnum;
	info.size = asize;
};

                                                                               
                                                                               
void SexierMemRemoveTrack(void* addr)
{
	if (!gSexierAllocMapValid)
		return;

	AutoCrit aCrit(gSexierAllocMap.mCrit);
	SexierAllocMap::iterator anItr = gSexierAllocMap.find(addr);
	if (anItr != gSexierAllocMap.end())
		gSexierAllocMap.erase(anItr);
};

                                                                               
                                                                               
#include "../Sexier.TodLib/TodDebug.h"
void SexierDumpUnfreed()
{
	if (!gSexierAllocMapValid)
		return;

	AutoCrit aCrit(gSexierAllocMap.mCrit);
	SexierAllocMap::iterator i;
	int totalSize = 0;
	char buf[8192];

#ifdef SEXIER_DUMP_LEAKED_MEM
	char hex_dump[1024];
	char ascii_dump[1024];
	int count = 0;
	int index = 0;
#endif

	FILE* f = fopen("mem_leaks.txt", "wt");
	if (!f)
		return;

	time_t aTime = time(NULL);
	sprintf(buf, "Memory Leak Report for %s\n",	asctime(localtime(&aTime)));
	fputs(buf, f);
	TodTrace("\n");
	TodTrace(buf);
	for(i = gSexierAllocMap.begin(); i != gSexierAllocMap.end(); i++) 
	{
		sprintf(buf, "%s(%d) : Leak %d byte%s\n", i->second.file, i->second.line, i->second.size,i->second.size>1?"s":"");
		TodTrace(buf);
		fputs(buf, f);

#ifdef SEXIER_DUMP_LEAKED_MEM
		unsigned char* data = (unsigned char*)i->first;

		for (index = 0; index < i->second.size; index++)
		{			
			unsigned char _c = *data;
			
			if (count == 0)
				sprintf(hex_dump, "\t%02X ", _c);
			else
				sprintf(hex_dump, "%s%02X ", hex_dump, _c);
		
			if ((_c < 32) || (_c > 126))
				_c = '.';

			if (count == 7)
				sprintf(ascii_dump, "%s%c ", ascii_dump, _c);
			else
				sprintf(ascii_dump, "%s%c", count == 0 ? "\t" : ascii_dump, _c);
			

			if (++count == 16)
			{
				count = 0;
				sprintf(buf, "%s\t%s\n", hex_dump, ascii_dump);
				fputs(buf, f);

				memset((void*)hex_dump, 0, 1024);
				memset((void*)ascii_dump, 0, 1024);
			}

			data++;
		}

		if (count != 0)
		{
			fputs(hex_dump, f);
			for (index = 0; index < 16 - count; index++)
				fprintf(f, "\t");

			fputs(ascii_dump, f);

			for (index = 0; index < 16 - count; index++)
				fprintf(f, ".");
		}

		count = 0;
		fprintf(f, "\n\n");
		memset((void*)hex_dump, 0, 1024);	
		memset((void*)ascii_dump, 0, 1024);

#endif                        

		totalSize += i->second.size;
	}


	sprintf(buf, "-----------------------------------------------------------\n");
	fputs(buf, f);
	TodTrace(buf);
	sprintf(buf, "Total Unfreed: %d bytes (%dKB)\n\n", totalSize, totalSize / 1024);
	TodTrace(buf);
	fputs(buf, f);
}

                                                                               
                                                                               
void OutputDebug(const SexierChar* fmt ...)
{
	va_list argList;
    va_start(argList, fmt);
    std::string result = SexierStringToStringFast(vformat(fmt, argList));
    va_end(argList);

	#ifdef _WIN32
	OutputDebugStringA(result.c_str());
#else
	fputs(result.c_str(), stderr);
#endif
}

