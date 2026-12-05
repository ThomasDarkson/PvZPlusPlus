#ifndef __SEXIERMEMMGR_H__
#define __SEXIERMEMMGR_H__

                                                                          
                            
  
                                                                  
                                                                          
                                                                        
                                                                                
                                                                                
                                                
  
                                                                          


#include <list>
#include <stdio.h>
#include <stdlib.h>

extern void SexierDumpUnfreed();

#if defined(SEXIER_MEMTRACE) && !defined(RELEASEFINAL)

                                                                          
                                                   
                                                                          
void SexierMemAddTrack(void* addr,  int asize,  const char *fname, int lnum);
void SexierMemRemoveTrack(void *addr);


                                                                              
                                
inline void* __cdecl operator new(unsigned int size, const char* file, int line)
{
	void* ptr = (void*)malloc(size);
	SexierMemAddTrack(ptr, size, file, line);
	return(ptr);
}

                               
inline void* __cdecl operator new[](unsigned int size, const char* file, int line)
{
	void* ptr = (void*)malloc(size);
	SexierMemAddTrack(ptr, size, file, line);
	return(ptr);
}


                                                                               
inline void* __cdecl operator new(unsigned int size)
{
	void* ptr = (void*)malloc(size);
	return(ptr);
}

inline void* __cdecl operator new[](unsigned int size)
{
	void* ptr = (void*)malloc(size);
	return(ptr);
}


                         
inline void __cdecl operator delete(void* p)
{
	SexierMemRemoveTrack(p);
	free(p);
}

inline void __cdecl operator delete[](void* p)
{
	SexierMemRemoveTrack(p);
	free(p);
}

                                                                                     
inline void __cdecl operator delete(void* pMem, const char *file, int line)
{
	free(pMem);
}

inline void __cdecl operator delete[](void* pMem, const char *file, int line)
{
	free(pMem);
}


#define DEBUG_NEW new(__FILE__, __LINE__)
#define new DEBUG_NEW


#endif                 


#endif