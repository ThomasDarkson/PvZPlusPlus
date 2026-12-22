                              
                           
                       

#include "SexierAppBase.h"
#ifndef _WIN32
#include "LinuxSettings.h"
#include "LinuxDemoEvent.h"
#include "LinuxHostServices.h"
#include "LinuxAppLifecycle.h"
#include "LinuxImageDiagnostics.h"
#include <limits>
static constexpr unsigned long REG_SZ = 1, REG_BINARY = 3, REG_DWORD = 4;
static std::filesystem::path LinuxRegistryRoot(const SexierString& name) {
    return Sexier::LinuxSettings::key(std::filesystem::path(Sexier::SexierStringToString(Sexier::GetAppDataFolder())) / "settings", Sexier::SexierStringToString(name));
}
#endif
#ifdef _WIN32
#include "SEHCatcher.h"
#endif
#include "WidgetManager.h"
#include "Widget.h"
#include "Debug.h"
#include "KeyCodes.h"
#include "DDInterface.h"
#ifdef _WIN32
#include "D3DInterface.h"
#include "D3DTester.h"
#endif
#include "DDImage.h"
#include "MemoryImage.h"
#include "HTTPTransfer.h"
#include "Dialog.h"
#include "../include/ImageLib/ImageLib.h"
#ifdef _WIN32
#include "DSoundManager.h"
#include "DSoundInstance.h"
#else
#include "LinuxSoundManager.h"
#include "SoundInstance.h"
#endif
#include "Rect.h"
#ifdef _WIN32
#include "FModMusicInterface.h"
#endif
#include "PropertiesParser.h"
#include "PerfTimer.h"
#include "MTRand.h"
#include "ModVal.h"
#ifdef _WIN32
#include <process.h>
#endif
#ifdef _WIN32
#include <direct.h>
#endif
#include <fstream>
#include <time.h>
#include <math.h>
#ifdef _WIN32
#include <regstr.h>
#endif
#ifdef _WIN32
#include "SysFont.h"
#endif
#include "ResourceManager.h"
#include "BassMusicInterface.h"
#include "AutoCrit.h"
#include "Debug.h"
#include "../PakLib/PakInterface.h"
#include <string>
#ifdef _WIN32
#include <shlobj.h>
#endif
#ifdef _WIN32
#include <windows.h>
#endif
#include "memmgr.h"

#include "../Sexier.TodLib/TodDebug.h"

#include "../GameConstants.h"
#ifdef _WIN32
#include <windowsx.h>
#endif

#include "../LawnApp.h"

using namespace Sexier;

const int DEMO_FILE_ID = 0x42BEEF78;
const int DEMO_VERSION = 2;

SexierAppBase* Sexier::gSexierAppBase = NULL;

#ifdef _WIN32
SEHCatcher Sexier::gSEHCatcher;
#endif

#ifdef _WIN32
HMODULE gDDrawDLL = NULL;
HMODULE gDSoundDLL = NULL;
HMODULE gVersionDLL = NULL;

                                                              
typedef BOOL (WINAPI*GetLastInputInfoFunc)(LASTINPUTINFO *plii);
GetLastInputInfoFunc gGetLastInputInfoFunc = NULL;
#endif
static bool gScreenSaverActive = false;

#ifndef SPI_GETSCREENSAVERRUNNING
#define SPI_GETSCREENSAVERRUNNING 114
#endif


               
             
unsigned char gFingerCursorData[] = {
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xff, 0xff, 0xe7, 0xff, 0xff, 0xff, 0xc3, 0xff, 0xff, 0xff, 0xc3, 0xff, 0xff, 0xff, 0xc3, 
	0xff, 0xff, 0xff, 0xc3, 0xff, 0xff, 0xff, 0xc0, 0xff, 0xff, 0xff, 0xc0, 0x1f, 0xff, 0xff, 
	0xc0, 0x07, 0xff, 0xff, 0xc0, 0x03, 0xff, 0xfc, 0x40, 0x01, 0xff, 0xfc, 0x00, 0x01, 0xff, 
	0xfc, 0x00, 0x01, 0xff, 0xfc, 0x00, 0x01, 0xff, 0xff, 0x00, 0x01, 0xff, 0xff, 0x00, 0x01, 
	0xff, 0xff, 0x80, 0x01, 0xff, 0xff, 0x80, 0x03, 0xff, 0xff, 0xc0, 0x03, 0xff, 0xff, 0xc0, 
	0x03, 0xff, 0xff, 0xe0, 0x07, 0xff, 0xff, 0xe0, 0x07, 0xff, 0xff, 0xe0, 0x07, 0xff, 0xff, 
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 
	0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 
	0x18, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x1b, 0x60, 0x00, 0x00, 0x1b, 0x68, 0x00, 
	0x00, 0x1b, 0x6c, 0x00, 0x01, 0x9f, 0xec, 0x00, 0x01, 0xdf, 0xfc, 0x00, 0x00, 0xdf, 0xfc, 
	0x00, 0x00, 0x5f, 0xfc, 0x00, 0x00, 0x7f, 0xfc, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x3f, 
	0xf8, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x0f, 0xf0, 0x00, 0x00, 
	0x0f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00
};

                
             
unsigned char gDraggingCursorData[] = {
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xff, 0xff, 0xfe, 0x7f, 0xff, 0xff, 0xfc, 0x0f, 0xff, 0xff, 0xf0, 0x07, 0xff, 0xff, 0xe0, 
	0x01, 0xff, 0xff, 0xe0, 0x00, 0xff, 0xff, 0xe0, 0x00, 0xff, 0xff, 0xe0, 0x00, 0xff, 0xff, 
	0xe0, 0x00, 0xff, 0xfe, 0x60, 0x00, 0xff, 0xfc, 0x20, 0x00, 0xff, 0xfc, 0x00, 0x00, 0xff, 
	0xfe, 0x00, 0x00, 0xff, 0xfe, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0x80, 0x00, 
	0xff, 0xff, 0x80, 0x01, 0xff, 0xff, 0xc0, 0x01, 0xff, 0xff, 0xe0, 0x01, 0xff, 0xff, 0xf0, 
	0x03, 0xff, 0xff, 0xf8, 0x03, 0xff, 0xff, 0xf8, 0x03, 0xff, 0xff, 0xf8, 0x03, 0xff, 0xff, 
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 
	0x80, 0x00, 0x00, 0x01, 0xb0, 0x00, 0x00, 0x0d, 0xb0, 0x00, 0x00, 0x0d, 0xb6, 0x00, 0x00, 
	0x0d, 0xb6, 0x00, 0x00, 0x0d, 0xb6, 0x00, 0x00, 0x0d, 0xb6, 0x00, 0x00, 0x0d, 0xb6, 0x00, 
	0x01, 0x8d, 0xb6, 0x00, 0x01, 0xcf, 0xfe, 0x00, 0x00, 0xef, 0xfe, 0x00, 0x00, 0xff, 0xfe, 
	0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x1f, 
	0xfc, 0x00, 0x00, 0x0f, 0xfc, 0x00, 0x00, 0x07, 0xf8, 0x00, 0x00, 0x03, 0xf8, 0x00, 0x00, 
	0x03, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00
};

static const int Base_mWidths[] = { 800, 1066, 1280};
static const int Base_mHeights[] = { 600, 720, 800};
static const int Base_mNumWidths = sizeof(Base_mWidths) / sizeof(int);
static const int Base_mNumHeights = sizeof(Base_mHeights) / sizeof(int);

#include "SDL3Image.h"

static SDL3Image* gFPSImage = NULL;

                                                                          
#ifdef _WIN32
#ifdef _USE_WIDE_STRING
typedef HRESULT(WINAPI* SHGetFolderPathFunc)(HWND, int, HANDLE, DWORD, LPWSTR);
#else 
typedef HRESULT(WINAPI* SHGetFolderPathFunc)(HWND, int, HANDLE, DWORD, LPTSTR);
#endif
void* GetSHGetFolderPath(const SexierChar* theDLL, HMODULE* theMod)
{
#ifdef _USE_WIDE_STRING
	HMODULE aMod = LoadLibraryW(theDLL);
#else 
	HMODULE aMod = LoadLibrary(theDLL);
#endif
	SHGetFolderPathFunc aFunc = NULL;

	if (aMod != NULL)
	{
#ifdef _USE_WIDE_STRING
		*((void**)&aFunc) = (void*)GetProcAddress(aMod, "SHGetFolderPathW");
#else 
		* ((void**)&aFunc) = (void*)GetProcAddress(aMod, "SHGetFolderPathA");
#endif
		if (aFunc == NULL)
		{
			FreeLibrary(aMod);
			aMod = NULL;
		}
	}	

	*theMod = aMod;
	return reinterpret_cast<void*>(aFunc);
}

                                                                          

#endif
SexierAppBase::SexierAppBase()
{
	gSexierAppBase = this;

#ifdef _WIN32
	gVersionDLL = LoadLibraryA("version.dll");
	                                        
	gDSoundDLL = LoadLibraryA("dsound.dll");
	gGetLastInputInfoFunc = (GetLastInputInfoFunc) GetProcAddress(GetModuleHandleA("user32.dll"),"GetLastInputInfo");

#endif
	ImageLib::InitJPEG2000();

#ifdef _WIN32
	mMutex = NULL;
#endif
	mNotifyGameMessage = 0;

#ifdef _DEBUG
	mOnlyAllowOneCopyToRun = false;
#else
	mOnlyAllowOneCopyToRun = true;
#endif

	                          
#ifdef _WIN32
	SexierChar aPath[_MAX_PATH];
#ifdef _USE_WIDE_STRING
	GetModuleFileNameW(NULL, aPath, 256);
#else
	GetModuleFileName(NULL, aPath, 256);
#endif
	mProductVersion = GetProductVersion(aPath);	
	mChangeDirTo = GetFileDir(aPath);

#else
	mChangeDirTo = LinuxAppLifecycle::InitialDirectory().string();
	mProductVersion = _S("3.0.1");
#endif

	mNoDefer = false;	
	mFullScreenPageFlip = true;                                      
	mTimeLoaded = GetTickCount();
	mSEHOccured = false;
	mProdName = _S("Product");
	mTitle = _S("SexierApp");
	mShutdown = false;
	mExitToTop = false;
	mWidth = 600; 
	mHeight = 480;
	mFullscreenBits = 16;
	mIsWindowed = true;
	mIsPhysWindowed = true;
	mFullScreenWindow = false;
	mPreferredX = -1;
	mPreferredY = -1;
	mPreferredWIDTH = -1;
	mPreferredHEIGHT = -1;
	mPreferredMAXIMIZED = false;
	mIsScreenSaver = false;
	mAllowMonitorPowersave = true;
	mHWnd = NULL;
	mDDInterface = NULL;	
	mMusicInterface = NULL;
	mInvisHWnd = NULL;
	mFrameTime = 10;
	mNonDrawCount = 0;
	mDrawCount = 0;
	mSleepCount = 0;
	mUpdateCount = 0;	
	mUpdateAppState = 0;
	mUpdateAppDepth = 0;
	mPendingUpdatesAcc = 0.0;
	mUpdateFTimeAcc = 0.0;
	mHasPendingDraw = true;
	mIsDrawing = false;
	mLastDrawWasEmpty = false;	
	mLastTimeCheck = 0;
	mUpdateMultiplier = 1;
	mPaused = false;
	mFastForwardToUpdateNum = 0;
	mFastForwardToMarker = false;
	mFastForwardStep = false;
	mSoundManager = NULL;
	mCursorNum = CURSOR_POINTER;		
	mMouseIn = false;
	mRunning = false;
	mActive = true;
	mProcessInTimer = false;
	mMinimized = false;	
	mPhysMinimized = false;
	mIsDisabled = false;
	mLoaded = false;	
	mYieldMainThread = false; 
	mLoadingFailed = false;	
	mLoadingThreadStarted = false;
	mAutoStartLoadingThread = true;
	mLoadingThreadCompleted = false;
	mCursorThreadRunning = false;
	mNumLoadingThreadTasks = 0;
	mCompletedLoadingThreadTasks = 0;	
	mLastDrawTick = timeGetTime();
	mNextDrawTick = timeGetTime();
	mSysCursor = true;	
	mForceFullscreen = false;
	mForceWindowed = false;
	mHasFocus = true;			
	mCustomCursorsEnabled = false;	
	mCustomCursorDirty = false;
	mOverrideCursor = NULL;
	mHandCursor = NULL;
	mDraggingCursor = NULL;
	mIsOpeningURL = false;		
	mInitialized = false;	
	mLastShutdownWasGraceful = true;	
	mReadFromRegistry = false;	
	mCmdLineParsed = false;
	mSkipSignatureChecks = false;	
	mCtrlDown = false;
	mAltDown = false;
	mStepMode = 0;
	mCleanupSharedImages = false;
	mStandardWordWrap = true;
	mbAllowExtendedChars = true;
	mEnableMaximizeButton = true;

	mMusicVolume = 0.85;
	mSfxVolume = 0.85;
	mDemoMusicVolume = mDemoSfxVolume = 0.0;
	mMuteCount = 0;	
	mAutoMuteCount = 0;
	mDemoMute = false;
	mMuteOnLostFocus = true;
	mCurHandleNum = 0;
	mFPSTime = 0;
	mFPSStartTick = GetTickCount();
	mFPSFlipCount = 0;
	mFPSCount = 0;
	mFPSDirtyCount = 0;
	mShowFPS = false;
	mShowFPSMode = FPS_ShowFPS;
	mDrawTime = 0;
	mScreenBltTime = 0;
	mAlphaDisabled = false;	
	mDebugKeysEnabled = false;
#ifdef _WIN32
	mOldWndProc = 0;
#endif
	mNoSoundNeeded = false;
	mWantFMod = false;

	mSyncRefreshRate = 100;
	mVSyncUpdates = false;
	mVSyncBroken = false;
	mVSyncBrokenCount = 0;
	mVSyncBrokenTestStartTick = 0;
	mVSyncBrokenTestUpdates = 0;
	mWaitForVSync = false;
	mSoftVSyncWait = true;
	mUserChanged3DSetting = false;
	mAutoEnable3D = false;
	mTest3D = false;
	mMinVidMemory3D = 6;
	mRecommendedVidMemory3D = 14;
	mRelaxUpdateBacklogCount = 0;
	mWidescreenAware = true;
	mEnableWindowAspect = false;
	mWindowAspect.Set(4, 3);
#ifdef _USE_WIDE_STRING
	mIsWideWindow = true;
#else
	mIsWideWindow = false;
#endif
	mIsPreviewSaver = false;
	mPreviewHWnd = NULL;
	mIsParticleEditor = false;
	mIsTouch = false;
	mResolutionMode = 0;
	mEnableVsync = true;

	int i;

	for (i = 0; i < NUM_CURSORS; i++)
		mCursorImages[i] = NULL;	

	for (i = 0; i < 256; i++)
		mAdd8BitMaxTable[i] = i;

	for (i = 256; i < 512; i++)
		mAdd8BitMaxTable[i] = 255;
	
	                                                                      
	SetString(_S("DIALOG_BUTTON_OK"),		L"OK");
	SetString(_S("DIALOG_BUTTON_CANCEL"),	L"CANCEL");

	SetString(_S("UPDATE_CHECK_TITLE"),		L"Update Check");
	SetString(_S("UPDATE_CHECK_BODY"),		L"Checking if there are any updates available for this product ...");

	SetString(_S("UP_TO_DATE_TITLE"),		L"Up to Date");
	SetString(_S("UP_TO_DATE_BODY"),		L"There are no updates available for this product at this time.");
	SetString(_S("NEW_VERSION_TITLE"),		L"New Version");
	SetString(_S("NEW_VERSION_BODY"),		L"There is an update available for this product.  Would you like to visit the web site to download it?");
	

	mDemoPrefix = _S("sexierapp");
	mDemoFileName = mDemoPrefix + _S(".dmo");
	mPlayingDemoBuffer = false;
	mManualShutdown = false;
	mRecordingDemoBuffer = false;
	mLastDemoMouseX = 0;
	mLastDemoMouseY = 0;
	mLastDemoUpdateCnt = 0;
	mDemoNeedsCommand = true;
	mDemoLoadingComplete = false;
	mDemoLength = 0;
	mDemoCmdNum = 0;
	mDemoCmdOrder = -1;                                                    
	mDemoCmdBitPos = 0;

	mWidgetManager = new WidgetManager(this);
	mResourceManager = new ResourceManager(this);

	mPrimaryThreadId = 0;

#ifdef _WIN32
	if (GetSystemMetrics(86))                       
	{
		mTabletPC = true;
		mFullScreenPageFlip = false;                                       
	}
	else
		mTabletPC = false;	

#endif
#ifndef _WIN32
	mTabletPC = false;
#endif
	#ifdef _WIN32
	gSEHCatcher.mApp = this;
#endif	
	
	                                                                         
	  
	                  
	   
	                                                                                                                    
	             
	   
	                                                             
	                                                          
	                                                             
	                                                   
	                                                               
	                                                          
	                                                    
	                                                             
	                                                     
	                                                    
	                                                          
	                                                
	                                                            
	                                                  
	                                                         
	                      
}

SexierAppBase::~SexierAppBase()
{
	Shutdown();
#ifndef _WIN32
	WaitForLoadingThread();
#endif

	                                                  
	                            
	                            
	   
	                               
	                     
	                                                               
	                                                    
	    
	                                                                                                        
	     
	                           
	      
	                          
	                                    
	                                                      
	                                                                                    
	                                                                                            
	                                                                                         
	                                   
	                                                                                                           
	                                      

	                                                            
	                         
	                               
	      
	         
	                              
	     
	    

	                       
	                                                          
	   

	  
	                                                                     
	   
	                                  
	                                                  
	                                                                                                  
	                                                                                                     
	                                                                                   
	                                
	                                                                                                        
	                                   

	                     
	                                            
	   


	DialogMap::iterator aDialogItr = mDialogMap.begin();
	while (aDialogItr != mDialogMap.end())
	{
		mWidgetManager->RemoveWidget(aDialogItr->second);
		delete aDialogItr->second;
		++aDialogItr;
	}
	mDialogMap.clear();
	mDialogList.clear();
	
#ifdef _WIN32
	if (mInvisHWnd != NULL)
	{
		HWND aWindow = mInvisHWnd;
		mInvisHWnd = NULL;
#ifdef _WIN64
		SetWindowLong(aWindow, GWLP_USERDATA, NULL);
#else
		SetWindowLong(aWindow, GWL_USERDATA, NULL);
#endif
		DestroyWindow(aWindow);
	}	
	
#endif
	delete mWidgetManager;	
	delete mResourceManager;
	delete gFPSImage;
	gFPSImage = NULL;
	
	SharedImageMap::iterator aSharedImageItr = mSharedImageMap.begin();
	while (aSharedImageItr != mSharedImageMap.end())
	{
		SharedImage* aSharedImage = &aSharedImageItr->second;
		                                              
		delete aSharedImage->mImage;
		mSharedImageMap.erase(aSharedImageItr++);
	}
	
	delete mDDInterface;
	delete mMusicInterface;
	delete mSoundManager;			

#ifdef _WIN32
	if (mHWnd != NULL)
	{
		HWND aWindow = mHWnd;
		mHWnd = NULL;
#ifdef _WIN64
		SetWindowLong(aWindow, GWLP_USERDATA, NULL);
#else 
		SetWindowLong(aWindow, GWL_USERDATA, NULL);
#endif
		char aStr[256];
		sprintf(aStr, "HWND: %d\r\n", aWindow);
		TodTrace(aStr);
				
		DestroyWindow(aWindow);
	}	
	
	WaitForLoadingThread();	

	DestroyCursor(mHandCursor);
	DestroyCursor(mDraggingCursor);			

#else
	mHWnd = mInvisHWnd = nullptr;
	if (mHandCursor) SDL_DestroyCursor(mHandCursor);
	if (mDraggingCursor && mDraggingCursor != mHandCursor) SDL_DestroyCursor(mDraggingCursor);
#endif

	gSexierAppBase = NULL;

	WriteDemoBuffer();

#ifdef _WIN32
	if (mMutex != NULL)
		::CloseHandle(mMutex);
#endif	

	                         
#ifdef _WIN32
	FreeLibrary(gDSoundDLL);
	FreeLibrary(gVersionDLL);
#endif
}

#ifdef _WIN32
static BOOL CALLBACK ChangeDisplayWindowEnumProc(HWND hwnd, LPARAM lParam)
{
	typedef std::map<HWND,RECT> WindowMap;
	static WindowMap aMap;

	if (lParam==0 && aMap.find(hwnd)==aMap.end())          
	{
		RECT aRect;
		if (!IsIconic(hwnd) && IsWindowVisible(hwnd))
		{
			if (GetWindowRect(hwnd,&aRect))
			{
                      
                                    
                           
                                                 
                                                                                                                         
				aMap[hwnd] = aRect;
			}
		}
	}
	else 
	{
		WindowMap::iterator anItr = aMap.find(hwnd);
		if (anItr != aMap.end())
		{
			RECT &r = anItr->second;
			MoveWindow(hwnd,r.left,r.top,abs(r.right-r.left),abs(r.bottom-r.top),TRUE);
		}
	}
	return TRUE;
}

#endif
void SexierAppBase::ClearUpdateBacklog(bool relaxForASecond)
{
	mLastTimeCheck = timeGetTime();
	mUpdateFTimeAcc = 0.0;

	if (relaxForASecond)
		mRelaxUpdateBacklogCount = 1000;
}

bool SexierAppBase::IsScreenSaver()
{
	return mIsScreenSaver;
}

bool SexierAppBase::AppCanRestore()
{
	return !mIsDisabled;
}

bool SexierAppBase::ReadDemoBuffer(SexierString &theError)
{
	FILE* aFP = sexierfopen(mDemoFileName.c_str(), _S("rb"));

	if (aFP == NULL)
	{
		theError = _S("Demo file not found: ") + mDemoFileName;
		return false;
	}

	struct AutoFile { FILE *f; AutoFile(FILE *file) : f(file) {} ~AutoFile() { fclose(f); } };
	AutoFile aCloseFile(aFP);

	ulong aFileID;
	fread(&aFileID, 4, 1, aFP);

	DBG_ASSERTE(aFileID == DEMO_FILE_ID);
	if (aFileID != DEMO_FILE_ID)
	{
		theError = _S("Invalid demo file.");
		return false;
	}


	ulong aVersion;
	fread(&aVersion, 4, 1, aFP);
	
	fread(&mRandSeed, 4, 1, aFP);
	SRand(mRandSeed);

	ushort aStrLen = 4;
	fread(&aStrLen, 2, 1, aFP);
	if (aStrLen > 255)
		aStrLen = 255;
	SexierChar aStr[256];
	fread(aStr, 1, aStrLen, aFP);
	aStr[aStrLen] = _S('\0');

	DBG_ASSERTE(mProductVersion == aStr);
	if (mProductVersion != aStr)
	{
		theError = _S("This demo file appears to be for '") + SexierString(aStr) + _S("'");
		return false;
	}

	int aFilePos = ftell(aFP);
	fseek(aFP, 0, SEEK_END);
	int aBytesLeft = ftell(aFP) - aFilePos;
	fseek(aFP, aFilePos, SEEK_SET);

	uchar* aBuffer;
	                   
	if (aVersion >= 2) 
	{
		int aSize;
		fread(&aSize, 4, 1, aFP);
		aBytesLeft -= 4;

		if (aSize >= aBytesLeft)
		{
			theError = _S("Invalid demo file.");
			return false;
		}

		Buffer aMarkerBuffer;

		aBuffer = new uchar[aSize];
		fread(aBuffer, 1, aSize, aFP);
		aMarkerBuffer.WriteBytes(aBuffer, aSize);
		aMarkerBuffer.SeekFront();

		int aNumItems = aMarkerBuffer.ReadLong();
		int i;
		for (i=0; i<aNumItems && !aMarkerBuffer.AtEnd(); i++)
		{
			mDemoMarkerList.push_back(DemoMarker());
			DemoMarker &aMarker = mDemoMarkerList.back();
			aMarker.first = aMarkerBuffer.ReadString();
			aMarker.second = aMarkerBuffer.ReadLong();
		}

		if (i!=aNumItems)
		{
			theError = _S("Invalid demo file.");
			return false;
		}

		aBytesLeft -= aSize;

		delete [] aBuffer;			
	}

	                     
	fread(&mDemoLength, 4, 1, aFP);
	aBytesLeft -= 4;
	
	if (aBytesLeft <= 0)
	{
		theError = _S("Invalid demo file.");
		return false;
	}


	aBuffer = new uchar[aBytesLeft];
	fread(aBuffer, 1, aBytesLeft, aFP);		

	mDemoBuffer.WriteBytes(aBuffer, aBytesLeft);
	mDemoBuffer.SeekFront();

	delete [] aBuffer;
	return true;
}

void SexierAppBase::WriteDemoBuffer()
{
	if (mRecordingDemoBuffer)
	{
		FILE* aFP = sexierfopen(mDemoFileName.c_str(), _S("w+b"));

		if (aFP != NULL)
		{
			ulong aFileID = DEMO_FILE_ID;
			fwrite(&aFileID, 4, 1, aFP);		

			ulong aVersion = DEMO_VERSION;
			fwrite(&aVersion, 4, 1, aFP);
			
			fwrite(&mRandSeed, 4, 1, aFP);

			ushort aStrLen = mProductVersion.length();
			fwrite(&aStrLen, 2, 1, aFP);		
			fwrite(mProductVersion.c_str(), 1, mProductVersion.length(), aFP);

			Buffer aMarkerBuffer;
			aMarkerBuffer.WriteLong(mDemoMarkerList.size());
			for (DemoMarkerList::iterator aMarkerItr = mDemoMarkerList.begin(); aMarkerItr != mDemoMarkerList.end(); ++aMarkerItr)
			{
				aMarkerBuffer.WriteString(aMarkerItr->first);
				aMarkerBuffer.WriteLong(aMarkerItr->second);
			}
			int aMarkerBufferSize = aMarkerBuffer.GetDataLen();
			fwrite(&aMarkerBufferSize, 4, 1, aFP);
			fwrite(aMarkerBuffer.GetDataPtr(), aMarkerBufferSize, 1, aFP);

			ulong aDemoLength = mUpdateCount;
			fwrite(&aDemoLength, 4, 1, aFP);

			fwrite(mDemoBuffer.GetDataPtr(), 1, mDemoBuffer.GetDataLen(), aFP);
			fclose(aFP);
		}		
	}
}

void SexierAppBase::DemoSyncBuffer(Buffer* theBuffer)
{
	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);
		DBG_ASSERTE(mDemoCmdNum == DEMO_SYNC);

		ulong aLen = mDemoBuffer.ReadLong();
		
		theBuffer->Clear();
		for (int i = 0; i < (int) aLen; i++)
			theBuffer->WriteByte(mDemoBuffer.ReadByte());		
	}
	else if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_SYNC, 5);		
		mDemoBuffer.WriteLong(theBuffer->GetDataLen());
		mDemoBuffer.WriteBytes((uchar*) theBuffer->GetDataPtr(), theBuffer->GetDataLen());
	}
}

void SexierAppBase::DemoSyncString(SexierString* theString)
{
	Buffer aBuffer;
	aBuffer.WriteString(*theString);
	DemoSyncBuffer(&aBuffer);
	*theString = aBuffer.ReadString();
}

void SexierAppBase::DemoSyncInt(int* theInt)
{
	Buffer aBuffer;
	aBuffer.WriteLong(*theInt);
	DemoSyncBuffer(&aBuffer);
	*theInt = aBuffer.ReadLong();
}

void SexierAppBase::DemoSyncBool(bool* theBool)
{
	Buffer aBuffer;
	aBuffer.WriteBoolean(*theBool);
	DemoSyncBuffer(&aBuffer);
	*theBool = aBuffer.ReadBoolean();
}

void SexierAppBase::DemoAssertStringEqual(const SexierString& theString)
{
	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);
		DBG_ASSERTE(mDemoCmdNum == DEMO_ASSERT_STRING_EQUAL);

		SexierString aString = mDemoBuffer.ReadString();
		DBG_ASSERTE(aString == theString);
	}
	else if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_ASSERT_STRING_EQUAL, 5);				
		mDemoBuffer.WriteString(theString);
	}
}

void SexierAppBase::DemoAddMarker(const SexierString& theString)
{
	if (mPlayingDemoBuffer)
	{
		mFastForwardToMarker = false;
	}
	else if (mRecordingDemoBuffer)
	{
		mDemoMarkerList.push_back(DemoMarker(theString,mUpdateCount));
	}
}

namespace {
void WaitForDemoEvent(DemoHandle handle) {
#ifdef _WIN32
    WaitForSingleObject(handle, INFINITE);
#else
    handle->Wait();
#endif
}
bool TryDemoEvent(DemoHandle handle) {
#ifdef _WIN32
    return WaitForSingleObject(handle, 0) == WAIT_OBJECT_0;
#else
    return handle->TryWait();
#endif
}
}
void SexierAppBase::DemoRegisterHandle(DemoHandle theHandle)
{
	if ((mRecordingDemoBuffer) || (mPlayingDemoBuffer))
	{
		                                                                   
		                                                                 
		                                                               
		std::pair<HandleToIntMap::iterator, bool> aPair = mHandleToIntMap.insert(HandleToIntMap::value_type(theHandle, mCurHandleNum));
		DBG_ASSERT(aPair.second);
		mCurHandleNum++;
	}
}

void SexierAppBase::DemoWaitForHandle(DemoHandle theHandle)
{
	WaitForDemoEvent(theHandle);
	
	if ((mRecordingDemoBuffer) || (mPlayingDemoBuffer))
	{
		                                         
		HandleToIntMap::iterator anItr = mHandleToIntMap.find(theHandle);					
		DBG_ASSERT(anItr != mHandleToIntMap.end());
		mHandleToIntMap.erase(anItr);
	}
}

bool SexierAppBase::DemoCheckHandle(DemoHandle theHandle)
{
	if (mPlayingDemoBuffer)
	{	
		                                                                            
		if (gSexierAppBase->PrepareDemoCommand(false))
		{
			if ((!gSexierAppBase->mDemoIsShortCmd) && (gSexierAppBase->mDemoCmdNum == DEMO_HANDLE_COMPLETE))
			{
				                                                
				HandleToIntMap::iterator anItr = mHandleToIntMap.find(theHandle);					
				DBG_ASSERT(anItr != mHandleToIntMap.end());

				int anOldBufferPos = gSexierAppBase->mDemoBuffer.mReadBitPos;

				                                                                        
				                                
				int aDemoHandleNum = gSexierAppBase->mDemoBuffer.ReadLong();
				
				if (aDemoHandleNum == anItr->second)
				{
					                                                    
					gSexierAppBase->mDemoNeedsCommand = true;

					                                                
					WaitForDemoEvent(theHandle);
					mHandleToIntMap.erase(anItr);

					return true;
				}
				else
				{
					                  
					gSexierAppBase->mDemoBuffer.mReadBitPos = anOldBufferPos;
				}
			}
		}

		return false;	
	}
	else 
	{
		if (TryDemoEvent(theHandle))
		{
			if (mRecordingDemoBuffer)
			{
				                                                
				HandleToIntMap::iterator anItr = mHandleToIntMap.find(theHandle);					
				DBG_ASSERT(anItr != mHandleToIntMap.end());

				gSexierAppBase->WriteDemoTimingBlock();
				gSexierAppBase->mDemoBuffer.WriteNumBits(0, 1);
				gSexierAppBase->mDemoBuffer.WriteNumBits(DEMO_HANDLE_COMPLETE, 5);
				gSexierAppBase->mDemoBuffer.WriteLong(anItr->second);

				mHandleToIntMap.erase(anItr);
			}

			return true;
		}

		return false;
	}
}


void SexierAppBase::DemoAssertIntEqual(int theInt)
{
	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);
		DBG_ASSERTE(mDemoCmdNum == DEMO_ASSERT_INT_EQUAL);

		int anInt = mDemoBuffer.ReadLong();
		DBG_ASSERTE(anInt == theInt);
	}
	else if (mRecordingDemoBuffer)
	{		
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_ASSERT_INT_EQUAL, 5);				
		mDemoBuffer.WriteLong(theInt);
	}
}

Dialog* SexierAppBase::NewDialog(int theDialogId, bool isModal, const SexierString& theDialogHeader, const SexierString& theDialogLines, const SexierString& theDialogFooter, int theButtonMode)
{	
	Dialog* aDialog = new Dialog(NULL, NULL, theDialogId, isModal, theDialogHeader,	theDialogLines, theDialogFooter, theButtonMode);		
	return aDialog;
}

Dialog* SexierAppBase::DoDialog(int theDialogId, bool isModal, const SexierString& theDialogHeader, const SexierString& theDialogLines, const SexierString& theDialogFooter, int theButtonMode)
{
	KillDialog(theDialogId);

	Dialog* aDialog = NewDialog(theDialogId, isModal, theDialogHeader, theDialogLines, theDialogFooter, theButtonMode);		

	AddDialog(theDialogId, aDialog);

	return aDialog;
}


Dialog*	SexierAppBase::GetDialog(int theDialogId)
{
	DialogMap::iterator anItr = mDialogMap.find(theDialogId);

	if (anItr != mDialogMap.end())	
		return anItr->second;

	return NULL;
}

bool SexierAppBase::KillDialog(int theDialogId, bool removeWidget, bool deleteWidget)
{
	DialogMap::iterator anItr = mDialogMap.find(theDialogId);

	if (anItr != mDialogMap.end())
	{
		Dialog* aDialog = anItr->second;

		                                                                                
		                                     
		if (aDialog->mResult == -1) 
			aDialog->mResult = 0;
		
		DialogList::iterator aListItr = std::find(mDialogList.begin(),mDialogList.end(),aDialog);
		if (aListItr != mDialogList.end())
			mDialogList.erase(aListItr);
		
		mDialogMap.erase(anItr);

		if (removeWidget || deleteWidget)
		mWidgetManager->RemoveWidget(aDialog);

		if (aDialog->IsModal())
		{			
			ModalClose();
			mWidgetManager->RemoveBaseModal(aDialog);
		}				

		if (deleteWidget)
		SafeDeleteWidget(aDialog);
		
		return true;
	}

	return false;
}

bool SexierAppBase::KillDialog(int theDialogId)
{
	return KillDialog(theDialogId,true,true);
}

bool SexierAppBase::KillDialog(Dialog* theDialog)
{
	return KillDialog(theDialog->mId);
}

int SexierAppBase::GetDialogCount()
{
	return mDialogMap.size();
}

void SexierAppBase::AddDialog(int theDialogId, Dialog* theDialog)
{
	KillDialog(theDialogId);

	if (theDialog->mWidth == 0)
	{
		                                    
		int aWidth = mWidth/2;
		theDialog->Resize((mWidth - aWidth)/2, mHeight / 5, aWidth, theDialog->GetPreferredHeight(aWidth));
	}

	mDialogMap.insert(DialogMap::value_type(theDialogId, theDialog));
	mDialogList.push_back(theDialog);
	for (Widget* aWidget : mWidgetManager->mWidgets)
		if (aWidget->mZOrder >= theDialog->mZOrder)
			theDialog->mZOrder = aWidget->mZOrder + 1;

	mWidgetManager->AddWidget(theDialog);
	if (theDialog->IsModal())
	{
		mWidgetManager->AddBaseModal(theDialog);
		ModalOpen();
	}
}

void SexierAppBase::AddDialog(Dialog* theDialog)
{
	AddDialog(theDialog->mId, theDialog);
}

void SexierAppBase::ModalOpen()
{
}

void SexierAppBase::ModalClose()
{
}

void SexierAppBase::DialogButtonPress(int theDialogId, int theButtonId)
{	
	if (theButtonId == Dialog::ID_YES)
		ButtonPress(2000 + theDialogId);
	else if (theButtonId == Dialog::ID_NO)
		ButtonPress(3000 + theDialogId);	
}

void SexierAppBase::DialogButtonDepress(int theDialogId, int theButtonId)
{
	if (theButtonId == Dialog::ID_YES)
		ButtonDepress(2000 + theDialogId);
	else if (theButtonId == Dialog::ID_NO)
		ButtonDepress(3000 + theDialogId);
}

void SexierAppBase::GotFocus()
{	
}

void SexierAppBase::LostFocus()
{	
}

void SexierAppBase::URLOpenFailed(const SexierString& theURL)
{
	mIsOpeningURL = false;
}

void SexierAppBase::URLOpenSucceeded(const SexierString& theURL)
{	
	mIsOpeningURL = false;

	if (mShutdownOnURLOpen)
		Shutdown();	
}

bool SexierAppBase::OpenURL(const SexierString& theURL, bool shutdownOnOpen)
{
#ifndef _WIN32
    mShutdownOnURLOpen = shutdownOnOpen;
    mOpeningURL = theURL;
    mIsOpeningURL = true;
    mOpeningURLTime = GetTickCount();
    if (LinuxHostServices::OpenURL(SexierStringToString(theURL))) {
        URLOpenSucceeded(theURL);
        return true;
    }
    URLOpenFailed(theURL);
    return false;
#else
	if ((!mIsOpeningURL) || (theURL != mOpeningURL))
	{
		mShutdownOnURLOpen = shutdownOnOpen;
		mIsOpeningURL = true;
		mOpeningURL = theURL;
		mOpeningURLTime = GetTickCount();		

		if ((int) ShellExecute(NULL, _S("open"), theURL.c_str(), NULL, NULL, SW_SHOWNORMAL) > 32)
		{
			return true;
		}
		else
		{
			URLOpenFailed(theURL);
			return false;
		}
	}

	return true;
#endif
}

SexierString SexierAppBase::GetProductVersion(const SexierString& thePath)
{
#ifndef _WIN32
	(void)thePath;
	return mProductVersion;
#else
	
	                               
#ifdef _USE_WIDE_STRING
	typedef DWORD(APIENTRY* GetFileVersionInfoSizeFunc)(LPWSTR lptstrFilename, LPDWORD lpdwHandle);
	typedef BOOL(APIENTRY* GetFileVersionInfoFunc)(LPWSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData);
	typedef BOOL(APIENTRY* VerQueryValueFunc)(const LPVOID pBlock, LPWSTR lpSubBlock, LPVOID* lplpBuffer, PUINT puLen);

	static GetFileVersionInfoSizeFunc aGetFileVersionInfoSizeFunc = NULL;
	static GetFileVersionInfoFunc aGetFileVersionInfoFunc = NULL;
	static VerQueryValueFunc aVerQueryValueFunc = NULL;

	if (aGetFileVersionInfoSizeFunc == NULL)
	{
		aGetFileVersionInfoSizeFunc = (GetFileVersionInfoSizeFunc)GetProcAddress(gVersionDLL, "GetFileVersionInfoSizeW");
		aGetFileVersionInfoFunc = (GetFileVersionInfoFunc)GetProcAddress(gVersionDLL, "GetFileVersionInfoW");
		aVerQueryValueFunc = (VerQueryValueFunc)GetProcAddress(gVersionDLL, "VerQueryValueW");
	}
#else
	typedef DWORD (APIENTRY *GetFileVersionInfoSizeFunc)(LPSTR lptstrFilename, LPDWORD lpdwHandle);
	typedef BOOL (APIENTRY *GetFileVersionInfoFunc)(LPSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData);
	typedef BOOL (APIENTRY *VerQueryValueFunc)(const LPVOID pBlock, LPSTR lpSubBlock, LPVOID * lplpBuffer, PUINT puLen);

	static GetFileVersionInfoSizeFunc aGetFileVersionInfoSizeFunc = NULL;
	static GetFileVersionInfoFunc aGetFileVersionInfoFunc = NULL;
	static VerQueryValueFunc aVerQueryValueFunc = NULL;

	if (aGetFileVersionInfoSizeFunc==NULL)
	{
		aGetFileVersionInfoSizeFunc = (GetFileVersionInfoSizeFunc)GetProcAddress(gVersionDLL,"GetFileVersionInfoSizeA");
		aGetFileVersionInfoFunc = (GetFileVersionInfoFunc)GetProcAddress(gVersionDLL,"GetFileVersionInfoA");
		aVerQueryValueFunc = (VerQueryValueFunc)GetProcAddress(gVersionDLL,"VerQueryValueA");
	}
#endif

	                      
	SexierString aProductVersion;
	
	uint aSize = aGetFileVersionInfoSizeFunc((SexierChar*) thePath.c_str(), 0);
	if (aSize > 0)		
	{
		uchar* aVersionBuffer = new uchar[aSize];
		aGetFileVersionInfoFunc((SexierChar*) thePath.c_str(), 0, aSize, aVersionBuffer);
		SexierChar* aBuffer;
		if (aVerQueryValueFunc(aVersionBuffer, 
			const_cast<LPSTR>(_S("\\StringFileInfo\\040904B0\\ProductVersion")),
				  (void**) &aBuffer, 
				  &aSize))
		{
			aProductVersion = aBuffer;
		}
		else if (aVerQueryValueFunc(aVersionBuffer, 
			const_cast<LPSTR>(_S("\\StringFileInfo\\040904E4\\ProductVersion")),
				  (void**) &aBuffer, 
				  &aSize))
		{
			aProductVersion = aBuffer;
		}

		delete aVersionBuffer;	
	}

	return aProductVersion;
#endif
}

void SexierAppBase::WaitForLoadingThread()
{
	while ((mLoadingThreadStarted) && (!mLoadingThreadCompleted))
		Sleep(20);
}

void SexierAppBase::SetCursorImage(int theCursorNum, Image* theImage)
{
	if ((theCursorNum >= 0) && (theCursorNum < NUM_CURSORS))
	{
		mCursorImages[theCursorNum] = theImage;
		EnforceCursor();
	}
}

#include <SDL3/SDL.h>
#include <thread>

void SexierAppBase::TakeScreenshot()
{
	SexierString anImageDir = SDL_GetBasePath();
	anImageDir += "//screenshots";
	MkDir(anImageDir);
	anImageDir += _S("/");

	WIN32_FIND_DATAA aData;
	int aMaxId = 0;
	SexierString anImagePrefix = "image";
	HANDLE aHandle = FindFirstFileA((anImageDir + "*.png").c_str(), &aData);

	if (aHandle!=INVALID_HANDLE_VALUE)
	{
		do {
			int aNum = 0;
			if (sexiersscanf(aData.cFileName, (anImagePrefix + "%d.png").c_str(), &aNum) == 1)
			{
				if (aNum>aMaxId)
					aMaxId = aNum;
			}

		} 
		while (FindNextFileA(aHandle, &aData));
		FindClose(aHandle);
	}

	SexierString anImageName = anImageDir + anImagePrefix + StrFormat("%d.png",aMaxId+1).c_str();

	SDL_Surface* surface = SDL_RenderReadPixels(LawnApp::mSDLRenderer, NULL);
	if (!surface) return;
	std::thread([surface, anImageName]() {
		SDL_SavePNG(surface, anImageName.c_str());
		SDL_DestroySurface(surface);
	}).detach();
	ClearUpdateBacklog();
}

#ifdef _WIN32
void SexierAppBase::DumpProgramInfo()
{
	Deltree(GetAppDataFolder() + _S("_dump"));

	for (;;)
	{
		if (sexiermkdir((GetAppDataFolder() + _S("_dump")).c_str()))
			break;
		Sleep(100);
	}

	std::fstream aDumpStream((GetAppDataFolder() + _S("_dump\\imagelist.html")).c_str(), std::ios::out);

	time_t aTime;
	time(&aTime);
	tm* aTM = localtime(&aTime);

	aDumpStream << "<HTML><BODY BGCOLOR=EEEEFF><CENTER><FONT SIZE=+2><B>" << asctime(aTM) << "</B></FONT><BR>" << std::endl;

	int anImgNum = 0;

	int aThumbWidth = 54;
	int aThumbHeight = 54;

	ImageLib::Image anImageLibImage;
	anImageLibImage.mWidth = aThumbWidth;
	anImageLibImage.mHeight = aThumbHeight;
	anImageLibImage.mBits = new Pixel32[aThumbWidth*aThumbHeight];	

	typedef std::multimap<int, MemoryImage*, std::greater<int> > SortedImageMap;

	int aTotalMemory = 0;

	SortedImageMap aSortedImageMap;
	MemoryImageSet::iterator anItr = mMemoryImageSet.begin();
	while (anItr != mMemoryImageSet.end())
	{
		MemoryImage* aMemoryImage = *anItr;				

		int aNumPixels = aMemoryImage->mWidth*aMemoryImage->mHeight;

		DDImage* aDDImage = dynamic_cast<DDImage*>(aMemoryImage);

		int aBitsMemory = 0;
		int aSurfaceMemory = 0;
		int aPalletizedMemory = 0;
		int aNativeAlphaMemory = 0;
		int aRLAlphaMemory = 0;
		int aRLAdditiveMemory = 0;
		int aTextureMemory = 0;

		int aMemorySize = 0;
		if (aMemoryImage->mBits != NULL)
			aBitsMemory = aNumPixels * 4;
		if ((aDDImage != NULL) && (aDDImage->mSurface != NULL))
			aSurfaceMemory = aNumPixels * 4;                          
		if (aMemoryImage->mColorTable != NULL)
			aPalletizedMemory = aNumPixels + 256*4;
		if (aMemoryImage->mNativeAlphaData != NULL)
		{
			if (aMemoryImage->mColorTable != NULL)
				aNativeAlphaMemory = 256*4;
			else
				aNativeAlphaMemory = aNumPixels * 4;
		}
		if (aMemoryImage->mRLAlphaData != NULL)
			aRLAlphaMemory = aNumPixels;
		if (aMemoryImage->mRLAdditiveData != NULL)
			aRLAdditiveMemory = aNumPixels;
		if (aMemoryImage->mD3DData != NULL)
			aTextureMemory += ((TextureData*)aMemoryImage->mD3DData)->mTexMemSize;

		aMemorySize = aBitsMemory + aSurfaceMemory + aPalletizedMemory + aNativeAlphaMemory + aRLAlphaMemory + aRLAdditiveMemory + aTextureMemory;
		aTotalMemory += aMemorySize;

		aSortedImageMap.insert(SortedImageMap::value_type(aMemorySize, aMemoryImage));

		++anItr;
	}

	aDumpStream << "Total Image Allocation: " << CommaSeperate(aTotalMemory).c_str() << " bytes<BR>";
	aDumpStream << "<TABLE BORDER=1 CELLSPACING=0 CELLPADDING=4>";

	int aTotalMemorySize = 0;
	int aTotalBitsMemory = 0;
	int aTotalSurfaceMemory = 0;
	int aTotalPalletizedMemory = 0;
	int aTotalNativeAlphaMemory = 0;
	int aTotalRLAlphaMemory = 0;
	int aTotalRLAdditiveMemory = 0;
	int aTotalTextureMemory = 0;

	SortedImageMap::iterator aSortedItr = aSortedImageMap.begin();
	while (aSortedItr != aSortedImageMap.end())
	{
		MemoryImage* aMemoryImage = aSortedItr->second;				

		SexierChar anImageName[256];
		sexiersprintf(anImageName, _S("img%04d.png"), anImgNum);

		SexierChar aThumbName[256];
		sexiersprintf(aThumbName, _S("thumb%04d.jpg"), anImgNum);
		
		aDumpStream << "<TR>" << std::endl;

		aDumpStream << "<TD><A HREF=" << anImageName << "><IMG SRC=" << aThumbName << " WIDTH=" << aThumbWidth << " HEIGHT=" << aThumbHeight << "></A></TD>" << std::endl;
		
		int aNumPixels = aMemoryImage->mWidth*aMemoryImage->mHeight;

		DDImage* aDDImage = dynamic_cast<DDImage*>(aMemoryImage);

		int aMemorySize = aSortedItr->first;

		int aBitsMemory = 0;
		int aSurfaceMemory = 0;
		int aPalletizedMemory = 0;
		int aNativeAlphaMemory = 0;
		int aRLAlphaMemory = 0;
		int aRLAdditiveMemory = 0;
		int aTextureMemory = 0;
		std::string aTextureFormatName;
		
		if (aMemoryImage->mBits != NULL)
			aBitsMemory = aNumPixels * 4;
		if ((aDDImage != NULL) && (aDDImage->mSurface != NULL))
			aSurfaceMemory = aNumPixels * 4;                          
		if (aMemoryImage->mColorTable != NULL)
			aPalletizedMemory = aNumPixels + 256*4;
		if (aMemoryImage->mNativeAlphaData != NULL)
		{
			if (aMemoryImage->mColorTable != NULL)
				aNativeAlphaMemory = 256*4;
			else
				aNativeAlphaMemory = aNumPixels * 4;
		}
		if (aMemoryImage->mRLAlphaData != NULL)
			aRLAlphaMemory = aNumPixels;
		if (aMemoryImage->mRLAdditiveData != NULL)
			aRLAdditiveMemory = aNumPixels;		
		if (aMemoryImage->mD3DData != NULL)
		{
			aTextureMemory += ((TextureData*)aMemoryImage->mD3DData)->mTexMemSize;

			switch (((TextureData*)aMemoryImage->mD3DData)->mPixelFormat)
			{				
			case PixelFormat_A8R8G8B8: aTextureFormatName = "A8R8G8B8"; break;
			case PixelFormat_A4R4G4B4: aTextureFormatName = "A4R4G4B4"; break;
			case PixelFormat_R5G6B5: aTextureFormatName = "R5G6B5"; break;
			case PixelFormat_Palette8: aTextureFormatName = "Palette8"; break;
			}			
		}

		aTotalMemorySize		+= aMemorySize;
		aTotalBitsMemory		+= aBitsMemory;
		aTotalTextureMemory		+= aTextureMemory;
		aTotalSurfaceMemory		+= aSurfaceMemory;
		aTotalPalletizedMemory	+= aPalletizedMemory;
		aTotalNativeAlphaMemory	+= aNativeAlphaMemory;
		aTotalRLAlphaMemory		+= aRLAlphaMemory;
		aTotalRLAdditiveMemory	+= aRLAdditiveMemory;

				

		char aStr[256];
		sprintf(aStr, "%d x %d<BR>%s bytes", aMemoryImage->mWidth, aMemoryImage->mHeight, CommaSeperate(aMemorySize).c_str());
		aDumpStream << "<TD ALIGN=RIGHT>" << aStr << "</TD>" << std::endl;

		aDumpStream << "<TD>" << SexierStringToString(((aBitsMemory != 0) ? _S("mBits<BR>") + CommaSeperate(aBitsMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;	
		aDumpStream << "<TD>" << SexierStringToString(((aPalletizedMemory != 0) ? _S("Palletized<BR>") + CommaSeperate(aPalletizedMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;				
		aDumpStream << "<TD>" << SexierStringToString(((aSurfaceMemory != 0) ? _S("DDSurface<BR>") + CommaSeperate(aSurfaceMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;		
		aDumpStream << "<TD>" << SexierStringToString(((aMemoryImage->mD3DData!=NULL) ? _S("Texture<BR>") + StringToSexierString(aTextureFormatName) + _S("<BR>") + CommaSeperate(aTextureMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;

		aDumpStream << "<TD>" << SexierStringToString(((aMemoryImage->mIsVolatile) ? _S("Volatile") : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << SexierStringToString(((aMemoryImage->mForcedMode) ? _S("Forced") : _S("&nbsp;"))) << "</TD>" << std::endl;		
		aDumpStream << "<TD>" << SexierStringToString(((aMemoryImage->mHasAlpha) ? _S("HasAlpha") : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << SexierStringToString(((aMemoryImage->mHasTrans) ? _S("HasTrans") : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << SexierStringToString(((aNativeAlphaMemory != 0) ? _S("NativeAlpha<BR>") + CommaSeperate(aNativeAlphaMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << SexierStringToString(((aRLAlphaMemory != 0) ? _S("RLAlpha<BR>") + CommaSeperate(aRLAlphaMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << SexierStringToString(((aRLAdditiveMemory != 0) ? _S("RLAdditive<BR>") + CommaSeperate(aRLAdditiveMemory) : _S("&nbsp;"))) << "</TD>" << std::endl;
		aDumpStream << "<TD>" << (aMemoryImage->mFilePath.empty()? "&nbsp;":aMemoryImage->mFilePath) << "</TD>" << std::endl;

		aDumpStream << "</TR>" << std::endl;
		
		              

		MemoryImage aCopiedImage(*aMemoryImage);

		Pixel32* aBits = aCopiedImage.GetBits();

		Pixel32* aThumbBitsPtr = anImageLibImage.mBits;

		for (int aThumbY = 0; aThumbY < aThumbHeight; aThumbY++)
			for (int aThumbX = 0; aThumbX < aThumbWidth; aThumbX++)
			{
				int aSrcX = (int) (aCopiedImage.mWidth  * (aThumbX + 0.5)) / aThumbWidth;
				int aSrcY = (int) (aCopiedImage.mHeight * (aThumbY + 0.5)) / aThumbHeight;
				
				*(aThumbBitsPtr++) = aBits[aSrcX + (aSrcY*aCopiedImage.mWidth)];
			}

		ImageLib::WriteJPEGImage((GetAppDataFolder() + SexierString(_S("_dump\\")) + aThumbName).c_str(), &anImageLibImage);

		                              

		ImageLib::Image anFullImage;
		anFullImage.mBits = aCopiedImage.GetBits();
		anFullImage.mWidth = aCopiedImage.GetWidth();
		anFullImage.mHeight = aCopiedImage.GetHeight();

		ImageLib::WritePNGImage((GetAppDataFolder() + SexierString(_S("_dump\\")) + anImageName).c_str(), &anFullImage);

		anFullImage.mBits = NULL;

		anImgNum++;

		aSortedItr++;		
	}

	aDumpStream << "<TD>Totals</TD>" << std::endl;
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalMemorySize)) << "</TD>" << std::endl;	
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalBitsMemory)) << "</TD>" << std::endl;	
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalPalletizedMemory)) << "</TD>" << std::endl;				
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalSurfaceMemory)) << "</TD>" << std::endl;		
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalTextureMemory)) << "</TD>" << std::endl;		
	aDumpStream << "<TD>&nbsp;</TD>" << std::endl;
	aDumpStream << "<TD>&nbsp;</TD>" << std::endl;
	aDumpStream << "<TD>&nbsp;</TD>" << std::endl;
	aDumpStream << "<TD>&nbsp;</TD>" << std::endl;
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalNativeAlphaMemory)) << "</TD>" << std::endl;
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalRLAlphaMemory)) << "</TD>" << std::endl;
	aDumpStream << "<TD>" << SexierStringToString(CommaSeperate(aTotalRLAdditiveMemory)) << "</TD>" << std::endl;
	aDumpStream << "<TD>&nbsp;</TD>" << std::endl;

	aDumpStream << "</TABLE></CENTER></BODY></HTML>" << std::endl;
}

#else
void SexierAppBase::DumpProgramInfo()
{
    const auto directory = std::filesystem::path(GetAppDataFolder()) / "_dump";
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) return;
    std::ofstream report(directory / "imagelist.txt");
    if (!report) return;
    std::uint64_t totalCpu = 0, totalTexture = 0;
    report << "Image allocations (CPU payload bytes; estimated texture bytes)\n";
    for (const auto* image : mMemoryImageSet)
    {
        if (!image) continue;
        const auto pixels = LinuxImageDiagnostics::PixelCount(image->mWidth, image->mHeight);
        const auto cpu = LinuxImageDiagnostics::CpuBytes(pixels, image->mBits != nullptr,
            image->mColorTable != nullptr, image->mColorIndices != nullptr,
            image->mNativeAlphaData != nullptr, image->mRLAlphaData != nullptr,
            image->mRLAdditiveData != nullptr);
        const auto texture = LinuxImageDiagnostics::TextureBytes(static_cast<SDL_Texture*>(image->mD3DData));
        totalCpu += cpu;
        totalTexture += texture;
        report << image->mWidth << 'x' << image->mHeight << '\t' << cpu << '\t' << texture
               << '\t' << image->mFilePath << '\n';
    }
    report << "Total CPU bytes: " << totalCpu << "\nEstimated texture bytes: " << totalTexture << '\n';
}
#endif

double SexierAppBase::GetLoadingThreadProgress()
{
	if (mLoaded)
		return 1.0;
	if (!mLoadingThreadStarted)
		return 0.0;
	if (mNumLoadingThreadTasks == 0)
		return 0.0;
	return pvz_min(mCompletedLoadingThreadTasks / (double) mNumLoadingThreadTasks, 1.0);
}

bool SexierAppBase::RegistryWrite(const SexierString& theValueName, ulong theType, const uchar* theValue, ulong theLength)
{
	if (mRegKey.length() == 0)
		return false;

	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return true;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;

		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_REGISTRY_WRITE);

		return mDemoBuffer.ReadNumBits(1, false) != 0;		
	}

#ifndef _WIN32
    bool saved = LinuxSettings::write(LinuxRegistryRoot(mRegKey), SexierStringToString(theValueName), theType, theValue, theLength);
#else
	HKEY aGameKey;
	
	SexierString aKeyName = RemoveTrailingSlash(_S("SOFTWARE\\") + mRegKey);
	SexierString aValueName;

	int aSlashPos = (int) theValueName.rfind(_S('\\'));
	if (aSlashPos != -1)
	{
		aKeyName += _S("\\") + theValueName.substr(0, aSlashPos);
		aValueName = theValueName.substr(aSlashPos + 1);
	}
	else
	{
		aValueName = theValueName;
	}

#ifdef _USE_WIDE_STRING
	int aResult = RegOpenKeyExW(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_WRITE, &aGameKey);
	if (aResult != ERROR_SUCCESS)
	{
		ulong aDisp;
		aResult = RegCreateKeyExW(HKEY_CURRENT_USER, aKeyName.c_str(), 0, _S("Key"), REG_OPTION_NON_VOLATILE,
			KEY_ALL_ACCESS, NULL, &aGameKey, &aDisp);
	}

	if (aResult != ERROR_SUCCESS)
	{
		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_REGISTRY_WRITE, 5);
			mDemoBuffer.WriteNumBits(0, 1);           
		}

		return false;
	}

	RegSetValueExW(aGameKey, aValueName.c_str(), 0, theType, theValue, theLength);
#else 
	int aResult = RegOpenKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_WRITE, &aGameKey);
	if (aResult != ERROR_SUCCESS)
	{
		ulong aDisp;
		aResult = RegCreateKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, const_cast<char*>("Key"), REG_OPTION_NON_VOLATILE,
			KEY_ALL_ACCESS, NULL, &aGameKey, &aDisp);
	}

	if (aResult != ERROR_SUCCESS)
	{
		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_REGISTRY_WRITE, 5);
			mDemoBuffer.WriteNumBits(0, 1);           
		}

		return false;
	}

	RegSetValueExA(aGameKey, aValueName.c_str(), 0, theType, theValue, theLength);
#endif
	RegCloseKey(aGameKey);
    bool saved = true;
#endif


	if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_REGISTRY_WRITE, 5);
		mDemoBuffer.WriteNumBits(saved ? 1 : 0, 1);           
	}

	return saved;
}

bool SexierAppBase::RegistryWriteString(const SexierString& theValueName, const SexierString& theString)
{
	return RegistryWrite(theValueName, REG_SZ, (uchar*) theString.c_str(), theString.length());
}

bool SexierAppBase::RegistryWriteInteger(const SexierString& theValueName, int theValue)
{
	return RegistryWrite(theValueName, REG_DWORD, (uchar*) &theValue, sizeof(int));
}

bool SexierAppBase::RegistryWriteBoolean(const SexierString& theValueName, bool theValue)
{
	int aValue = theValue ? 1 : 0;
	return RegistryWrite(theValueName, REG_DWORD, (uchar*) &aValue, sizeof(int));
}

bool SexierAppBase::RegistryWriteData(const SexierString& theValueName, const uchar* theValue, ulong theLength)
{
	return RegistryWrite(theValueName, REG_BINARY, (uchar*) theValue, theLength);
}

void SexierAppBase::WriteToRegistry()
{	
	if (IsScreenSaver() || IsPreviewSaver() || IsParticleEditor())	return;
	RegistryWriteInteger(_S("MusicVolume"), (int) (mMusicVolume * 100));
	RegistryWriteInteger(_S("SfxVolume"), (int) (mSfxVolume * 100));
	RegistryWriteInteger(_S("Muted"), (mMuteCount - mAutoMuteCount > 0) ? 1 : 0);
	RegistryWriteInteger(_S("ScreenMode"), mIsWindowed ? 0 : 1);
	RegistryWriteInteger(_S("PreferredX"), mPreferredX);
	RegistryWriteInteger(_S("PreferredY"), mPreferredY);
	RegistryWriteInteger(_S("PreferredWIDTH"), mPreferredWIDTH);
	RegistryWriteInteger(_S("PreferredHEIGHT"), mPreferredHEIGHT);
	RegistryWriteInteger(_S("PreferredMAXIMIZED"), mPreferredMAXIMIZED);
	RegistryWriteInteger(_S("CustomCursors"), mCustomCursorsEnabled ? 1 : 0);		
	RegistryWriteInteger(_S("InProgress"), 0);
	RegistryWriteBoolean(_S("WaitForVSync"), mWaitForVSync);
	RegistryWriteBoolean(_S("EnableVsync"), mEnableVsync);
}

bool SexierAppBase::RegistryEraseKey(const SexierString& _theKeyName)
{
	SexierString theKeyName = _theKeyName;
	if (mRegKey.length() == 0)
		return false;

	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return true;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;

		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_REGISTRY_ERASE);

		return mDemoBuffer.ReadNumBits(1, false) != 0;		
	}	
	
#ifndef _WIN32
    bool erased = LinuxSettings::eraseKey(LinuxRegistryRoot(mRegKey), SexierStringToString(theKeyName));
#else
	SexierString aKeyName = RemoveTrailingSlash(_S("SOFTWARE\\") + mRegKey) + _S("\\") + theKeyName;

#ifdef _USE_WIDE_STRING
	int aResult = RegDeleteKeyW(HKEY_CURRENT_USER, aKeyName.c_str());
#else
	int aResult = RegDeleteKeyA(HKEY_CURRENT_USER, aKeyName.c_str());
#endif
    bool erased = aResult == ERROR_SUCCESS;
#endif
	if (!erased)
	{
		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_REGISTRY_ERASE, 5);
			mDemoBuffer.WriteNumBits(0, 1);           
		}

		return false;
	}		

	if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_REGISTRY_ERASE, 5);
		mDemoBuffer.WriteNumBits(1, 1);           
	}

	return true;
}

void SexierAppBase::RegistryEraseValue(const SexierString& _theValueName)
{
	SexierString theValueName = _theValueName;
	if (mRegKey.length() == 0)
		return;

#ifndef _WIN32
    LinuxSettings::eraseValue(LinuxRegistryRoot(mRegKey), SexierStringToString(theValueName));
#else
	HKEY aGameKey;	
	SexierString aKeyName = RemoveTrailingSlash(_S("SOFTWARE\\") + mRegKey);
	SexierString aValueName;

	int aSlashPos = (int) theValueName.rfind(_S('\\'));
	if (aSlashPos != -1)
	{
		aKeyName += _S("\\") + theValueName.substr(0, aSlashPos);
		aValueName = theValueName.substr(aSlashPos + 1);
	}
	else
	{
		aValueName = theValueName;
	}

#ifdef _USE_WIDE_STRING
	int aResult = RegOpenKeyExW(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_WRITE, &aGameKey);
	if (aResult == ERROR_SUCCESS)
	{
		RegDeleteValueW(aGameKey, aValueName.c_str());
		RegCloseKey(aGameKey);
	}
#else
	int aResult = RegOpenKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_WRITE, &aGameKey);
	if (aResult == ERROR_SUCCESS)
	{
		RegDeleteValueA(aGameKey, aValueName.c_str());
		RegCloseKey(aGameKey);
	}
#endif
#endif
}

bool SexierAppBase::RegistryGetSubKeys(const SexierString& theKeyName, StringVector* theSubKeys)
{
	theSubKeys->clear();

	if (mRegKey.length() == 0)
		return false;

	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return true;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;

		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_REGISTRY_GETSUBKEYS);

		bool success = mDemoBuffer.ReadNumBits(1, false) != 0;
		if (!success)
			return false;

		int aNumKeys = mDemoBuffer.ReadLong();

		for (int i = 0; i < aNumKeys; i++)
			theSubKeys->push_back(mDemoBuffer.ReadString());

		return true;
	}
	else
	{
#ifndef _WIN32
        std::vector<std::string> keys;
        if (LinuxSettings::subKeys(LinuxRegistryRoot(mRegKey), SexierStringToString(theKeyName), keys)) {
            for (const auto& key : keys) theSubKeys->push_back(StringToSexierString(key));
#else
		HKEY aKey;
		
		SexierString aKeyName = RemoveTrailingSlash(RemoveTrailingSlash(_S("SOFTWARE\\") + mRegKey) + _S("\\") + theKeyName);
#ifdef _USE_WIDE_STRING
		int aResult = RegOpenKeyExW(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &aKey);
#else 
		int aResult = RegOpenKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &aKey);
#endif
		
		if (aResult == ERROR_SUCCESS)
		{		
			for (int anIdx = 0; ; anIdx++)
			{
				SexierChar aStr[1024];
#ifdef _USE_WIDE_STRING
				aResult = RegEnumKeyW(aKey, anIdx, aStr, 1024);
#else
				aResult = RegEnumKeyA(aKey, anIdx, aStr, 1024);
#endif
				if (aResult != ERROR_SUCCESS)
					break;

				theSubKeys->push_back(aStr);
			}

			RegCloseKey(aKey);
#endif


			if (mRecordingDemoBuffer)
			{
				WriteDemoTimingBlock();
				mDemoBuffer.WriteNumBits(0, 1);
				mDemoBuffer.WriteNumBits(DEMO_REGISTRY_GETSUBKEYS, 5);
				mDemoBuffer.WriteNumBits(1, 1);           
				mDemoBuffer.WriteLong(theSubKeys->size());

				for (int i = 0; i < (int) theSubKeys->size(); i++)
					mDemoBuffer.WriteString((*theSubKeys)[i]);				
			}

			return true;
		}
		else
		{
			if (mRecordingDemoBuffer)
			{
				WriteDemoTimingBlock();
				mDemoBuffer.WriteNumBits(0, 1);
				mDemoBuffer.WriteNumBits(DEMO_REGISTRY_GETSUBKEYS, 5);
				mDemoBuffer.WriteNumBits(0, 1);           
			}

			return false;	
		}
	}
}

bool SexierAppBase::RegistryRead(const SexierString& theValueName, ulong* theType, uchar* theValue, ulong* theLength)
{
	#ifdef _WIN32
	return RegistryReadKey(theValueName, theType, theValue, theLength, HKEY_CURRENT_USER);
#else
	return RegistryReadKey(theValueName, theType, theValue, theLength);
#endif
}

bool SexierAppBase::RegistryReadKey(const SexierString& theValueName, ulong* theType, uchar* theValue, ulong* theLength
#ifdef _WIN32
, HKEY theKey
#endif
)
{
	if (mRegKey.length() == 0)
		return false;

	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return false;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
				
		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_REGISTRY_READ);

		bool success = mDemoBuffer.ReadNumBits(1, false) != 0;
		if (!success)
			return false;

		*theType = mDemoBuffer.ReadLong();

		ulong aLen = mDemoBuffer.ReadLong();
		ulong capacity = *theLength;
		*theLength = aLen;
		
		if (capacity >= aLen && theValue)
		{			
			mDemoBuffer.ReadBytes(theValue, aLen);
			return true;
		}
		else
		{
			for (int i = 0; i < (int) aLen; i++)
				mDemoBuffer.ReadByte();
			return false;
		}		
	}
	else
	{		
#ifndef _WIN32
        if (LinuxSettings::read(LinuxRegistryRoot(mRegKey), SexierStringToString(theValueName), theType, theValue, theLength)) {
            if (mRecordingDemoBuffer && theValue) {
                WriteDemoTimingBlock();
                mDemoBuffer.WriteNumBits(0, 1);
                mDemoBuffer.WriteNumBits(DEMO_REGISTRY_READ, 5);
                mDemoBuffer.WriteNumBits(1, 1);
                mDemoBuffer.WriteLong(*theType);
                mDemoBuffer.WriteLong(*theLength);
                mDemoBuffer.WriteBytes(theValue, *theLength);
            }
            return true;
        }
#else
		HKEY aGameKey;

		SexierString aKeyName = RemoveTrailingSlash(_S("SOFTWARE\\") + mRegKey);
		SexierString aValueName;

		int aSlashPos = (int) theValueName.rfind(_S('\\'));
		if (aSlashPos != -1)
		{
			aKeyName += _S("\\") + theValueName.substr(0, aSlashPos);
			aValueName = theValueName.substr(aSlashPos + 1);
		}
		else
		{
			aValueName = theValueName;
		}		

#ifdef _USE_WIDE_STRING
		if (RegOpenKeyExW(theKey, aKeyName.c_str(), 0, KEY_READ, &aGameKey) == ERROR_SUCCESS)
		{
			if (RegQueryValueExW(aGameKey, aValueName.c_str(), 0, theType, (uchar*)theValue, theLength) == ERROR_SUCCESS)
			{
#else
		if (RegOpenKeyExA(theKey, aKeyName.c_str(), 0, KEY_READ, &aGameKey) == ERROR_SUCCESS)
		{
			if (RegQueryValueExA(aGameKey, aValueName.c_str(), 0, theType, (uchar*) theValue, theLength) == ERROR_SUCCESS)
			{
#endif
				if (mRecordingDemoBuffer)
				{
					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_REGISTRY_READ, 5);
					mDemoBuffer.WriteNumBits(1, 1);           
					mDemoBuffer.WriteLong(*theType);
					mDemoBuffer.WriteLong(*theLength);
					mDemoBuffer.WriteBytes(theValue, *theLength);
				}

				RegCloseKey(aGameKey);
				return true;	
			}

			RegCloseKey(aGameKey);
		}

#endif
		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_REGISTRY_READ, 5);
			mDemoBuffer.WriteNumBits(0, 1);           
		}
		
		return false;
	}
}

bool SexierAppBase::RegistryReadString(const SexierString& theKey, SexierString* theString)
{
	SexierChar aStr[1024];
	
	ulong aType;	
	ulong aLen = sizeof(aStr) - 1;
	if (!RegistryRead(theKey, &aType, (uchar*) aStr, &aLen))
		return false;

	if (aType != REG_SZ)
		return false;

	aStr[aLen] = 0;

	*theString = aStr;
	return true;
}

bool SexierAppBase::RegistryReadInteger(const SexierString& theKey, int* theValue)
{
	ulong aType;
	int aLong = 0;
	ulong aLen = 4;
	if (!RegistryRead(theKey, &aType, (uchar*) &aLong, &aLen))
		return false;

	if (aType != REG_DWORD || aLen != 4)
		return false;

	*theValue = aLong;
	return true;
}

bool SexierAppBase::RegistryReadBoolean(const SexierString& theKey, bool* theValue)
{
	int aValue;
	if (!RegistryReadInteger(theKey, &aValue))
		return false;
	
	*theValue = aValue != 0;
	return true;
}

bool SexierAppBase::RegistryReadData(const SexierString& theKey, uchar* theValue, ulong* theLength)
{		
	ulong aType;
	ulong aLen = *theLength;
	if (!RegistryRead(theKey, &aType, (uchar*) theValue, theLength))
		return false;

	if (aType != REG_BINARY)
		return false;
	
	return true;
}

void SexierAppBase::ReadFromRegistry()
{
	mReadFromRegistry = true;
	mRegKey = "ThomasDarkson\\openPVZ";                                                        

	if (mRegKey.length() == 0)
		return;				

	int anInt;
	if (RegistryReadInteger(_S("MusicVolume"), &anInt))
		mMusicVolume = anInt / 100.0;
	
	if (RegistryReadInteger(_S("SfxVolume"), &anInt))
		mSfxVolume = anInt / 100.0;

	if (RegistryReadInteger(_S("Muted"), &anInt))
		mMuteCount = anInt;

	if (RegistryReadInteger(_S("ScreenMode"), &anInt))
		mIsWindowed = anInt == 0;

	RegistryReadInteger(_S("PreferredX"), &mPreferredX);
	RegistryReadInteger(_S("PreferredY"), &mPreferredY);
	RegistryReadInteger(_S("PreferredWIDTH"), &mPreferredWIDTH);
	RegistryReadInteger(_S("PreferredHEIGHT"), &mPreferredHEIGHT);
	RegistryReadBoolean(_S("PreferredMAXIMIZED"), &mPreferredMAXIMIZED);

	const int widthIndex = mResolutionMode % Base_mNumWidths;
	const int heightIndex = mResolutionMode / Base_mNumWidths;

	mPreferredWIDTH = pvz_max(Base_mWidths[widthIndex], mPreferredWIDTH);
	mPreferredHEIGHT = pvz_max(Base_mHeights[heightIndex], mPreferredHEIGHT);

	if (RegistryReadInteger(_S("CustomCursors"), &anInt))
		EnableCustomCursors(anInt != 0);	
			
	RegistryReadBoolean(_S("WaitForVSync"), &mWaitForVSync);

	if (RegistryReadInteger(_S("InProgress"), &anInt))
		mLastShutdownWasGraceful = anInt == 0;
		
	if (!IsScreenSaver())
		RegistryWriteInteger(_S("InProgress"), 1);

	RegistryReadBoolean(_S("EnableVsync"), &mEnableVsync);
}

bool SexierAppBase::WriteBytesToFile(const SexierString& theFileName, const void *theData, unsigned long theDataLen)
{
	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return true;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;

		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_FILE_WRITE);		

		bool success = mDemoBuffer.ReadNumBits(1, false) != 0;
		if (!success)
			return false;

		return true;
	}	

	MkDir(GetFileDir(theFileName));
	#ifdef _WIN32
    FILE* aFP = sexierfopen(theFileName.c_str(), _S("w+b"));
#else
    FILE* aFP = PvzLinuxFS::Open(theFileName.c_str(), "w+b");
#endif

	if (aFP == NULL)
	{
		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_FILE_WRITE, 5);
			mDemoBuffer.WriteNumBits(0, 1);               
		}

		return false;
	}

	const bool wrote = fwrite(theData, 1, theDataLen, aFP) == theDataLen;
    const bool closed = fclose(aFP) == 0;

	if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_FILE_WRITE, 5);
		mDemoBuffer.WriteNumBits(wrote && closed ? 1 : 0, 1);           
	}

	return wrote && closed;
}

bool SexierAppBase::WriteBufferToFile(const SexierString& theFileName, const Buffer* theBuffer)
{
	return WriteBytesToFile(theFileName,theBuffer->GetDataPtr(),theBuffer->GetDataLen());
}


bool SexierAppBase::ReadBufferFromFile(const SexierString& theFileName, Buffer* theBuffer, bool dontWriteToDemo)
{
	if ((mPlayingDemoBuffer) && (!dontWriteToDemo))
	{
		if (mManualShutdown)
			return false;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_FILE_READ);

		bool success = mDemoBuffer.ReadNumBits(1, false) != 0;
		if (!success)
			return false;

		ulong aLen = mDemoBuffer.ReadLong();		
				
		theBuffer->Clear();
		for (int i = 0; i < (int) aLen; i++)
			theBuffer->WriteByte(mDemoBuffer.ReadByte());

		return true;		
	}
	else
	{
		PFILE* aFP = p_fopen(theFileName.c_str(), _S("rb"));

		if (aFP == NULL)
		{
			if ((mRecordingDemoBuffer) && (!dontWriteToDemo))
			{
				WriteDemoTimingBlock();
				mDemoBuffer.WriteNumBits(0, 1);
				mDemoBuffer.WriteNumBits(DEMO_FILE_READ, 5);
				mDemoBuffer.WriteNumBits(0, 1);               
			}

			return false;
		}
		
		p_fseek(aFP, 0, SEEK_END);
		int aFileSize = p_ftell(aFP);
		p_fseek(aFP, 0, SEEK_SET);
		
		uchar* aData = new uchar[aFileSize];

		p_fread(aData, 1, aFileSize, aFP);
		p_fclose(aFP);

		theBuffer->Clear();
		theBuffer->SetData(aData, aFileSize);

		if ((mRecordingDemoBuffer) && (!dontWriteToDemo))
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_FILE_READ, 5);
			mDemoBuffer.WriteNumBits(1, 1);              
			mDemoBuffer.WriteLong(aFileSize);
			mDemoBuffer.WriteBytes(aData, aFileSize);
		}

		delete [] aData;

		return true;
	}
}

bool SexierAppBase::FileExists(const SexierString& theFileName)
{
	if (mPlayingDemoBuffer)
	{
		if (mManualShutdown)
			return true;

		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);		
		DBG_ASSERTE(mDemoCmdNum == DEMO_FILE_EXISTS);		

		bool success = mDemoBuffer.ReadNumBits(1, false) != 0;		
		return success;
	}
	else
	{
		PFILE* aFP = p_fopen(theFileName.c_str(), _S("rb"));

		if (mRecordingDemoBuffer)
		{
			WriteDemoTimingBlock();
			mDemoBuffer.WriteNumBits(0, 1);
			mDemoBuffer.WriteNumBits(DEMO_FILE_EXISTS, 5);
			mDemoBuffer.WriteNumBits((aFP != NULL) ? 1 : 0, 1); 
		}

		if (aFP == NULL)		
			return false;		
		
		p_fclose(aFP);
		return true;
	}
}

bool SexierAppBase::EraseFile(const SexierString& theFileName)
{
	if (mPlayingDemoBuffer)
		return true;
#ifndef _WIN32
    std::error_code error;
    const auto path = PvzLinuxFS::Resolve(theFileName);
    if (path.empty()) return false;
    if (std::filesystem::is_directory(std::filesystem::symlink_status(path, error)) || error) return false;
    return std::filesystem::remove(path, error) && !error;
#elif defined(_USE_WIDE_STRING)
	return DeleteFileW(theFileName.c_str()) != 0;
#else
	return DeleteFileA(theFileName.c_str()) != 0;
#endif
}

void SexierAppBase::SEHOccured()
{
	SetMusicVolume(0);
#ifdef _WIN32
	::ShowWindow(mHWnd, SW_HIDE);
#endif
	mSEHOccured = true;
	EnforceCursor();
}

SexierString SexierAppBase::GetGameSEHInfo()
{
	int aSecLoaded = (GetTickCount() - mTimeLoaded) / 1000;

	SexierChar aTimeStr[16];
	sexiersprintf(aTimeStr, _S("%02d:%02d:%02d"), (aSecLoaded/60/60), (aSecLoaded/60)%60, aSecLoaded%60);
	
	SexierChar aThreadIdStr[16];
	sexiersprintf(aThreadIdStr, _S("%X"), mPrimaryThreadId);

	SexierString anInfoString = 
		_S("Product: ") + mProdName + _S("\r\n") +
		_S("Version: ") + mProductVersion + _S("\r\n");

	anInfoString +=
		_S("Time Loaded: ") + SexierString(aTimeStr) + _S("\r\n")
		_S("Fullscreen: ") + (mIsWindowed ? SexierString(_S("No")) : SexierString(_S("Yes"))) + _S("\r\n")
		_S("Primary ThreadId: ") + aThreadIdStr + _S("\r\n");

	return anInfoString;						
}

void SexierAppBase::GetSEHWebParams(DefinesMap* theDefinesMap)
{
}

void SexierAppBase::ShutdownHook()
{
}

void SexierAppBase::Shutdown()
{
	if ((mPrimaryThreadId != 0) && (GetCurrentThreadId() != mPrimaryThreadId))
	{
		mLoadingFailed = true;
	}
	else if (!mShutdown)
	{
		mExitToTop = true;
		mShutdown = true;

		ShutdownHook();

		if (mPlayingDemoBuffer)
		{
			                                                              
			                                                          
			                                                                   
			                                                                 
			SetMusicVolume(mDemoMusicVolume);
			SetSfxVolume(mDemoSfxVolume);
		}

		       
		while (mCursorThreadRunning)
		{
			Sleep(10);
		}
		
		if (mMusicInterface != NULL)
			mMusicInterface->StopAllMusic();		
		
#ifdef _WIN32
		if ((!mIsPhysWindowed) && (mDDInterface != NULL) && (mDDInterface->mDD != NULL))
		{
			mDDInterface->mDD->RestoreDisplayMode();
		}

		if (mHWnd != NULL) 
		{
			ShowWindow(mHWnd, SW_HIDE);			
		}

#endif
		RestoreScreenResolution();

		if (mReadFromRegistry)
			WriteToRegistry();

#ifndef _WIN32
		WaitForLoadingThread();
#endif
		ImageLib::CloseJPEG2000();
	}
}

void SexierAppBase::RestoreScreenResolution()
{
#ifdef _WIN32
	if (mFullScreenWindow)
	{
		EnumWindows(ChangeDisplayWindowEnumProc,0);                                                       
		ChangeDisplaySettings(NULL,0);
		EnumWindows(ChangeDisplayWindowEnumProc,1);                      
		mFullScreenWindow = false;
	}
#else
	mFullScreenWindow = false;
#endif
}
	
void SexierAppBase::DoExit(int theCode)
{
	RestoreScreenResolution();
	throw std::runtime_error("PVZ requested exit " + std::to_string(theCode));
}

void SexierAppBase::UpdateFrames()
{
	mUpdateCount++;	

	if (!mMinimized)
	{		
		if (mWidgetManager->UpdateFrame())
			++mFPSDirtyCount;
	}

	mMusicInterface->Update();	
	CleanSharedImages();
}

void SexierAppBase::DoUpdateFramesF(float theFrac)
{
	if ((mVSyncUpdates) && (!mMinimized))
		mWidgetManager->UpdateFrameF(theFrac);	
}

bool SexierAppBase::DoUpdateFrames()
{
	SEXIER_AUTO_PERF("SexierAppBase::DoUpdateFrames");

	if (gScreenSaverActive)
		return false;

	if (mPlayingDemoBuffer)
	{
		if ((mLoadingThreadCompleted) && (!mLoaded) && (mDemoLoadingComplete))
		{			
			mLoaded = true;
#ifdef _WIN32
			::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_NORMAL);
#endif
			mYieldMainThread = false;
			LoadingThreadCompleted();
		}

		                                                                       
		if ((mLoaded == mDemoLoadingComplete) && (mUpdateCount != mLastDemoUpdateCnt))		
		{
			UpdateFrames();		
			return true;
		}

		return false;
	}
	else
	{
		if ((mLoadingThreadCompleted) && (!mLoaded))
		{
#ifdef _WIN32
			::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_NORMAL);
#endif
			mLoaded = true;
			mYieldMainThread = false;
			LoadingThreadCompleted();

			if (mRecordingDemoBuffer)
			{
				WriteDemoTimingBlock();
				mDemoBuffer.WriteNumBits(0, 1);
				mDemoBuffer.WriteNumBits(DEMO_LOADING_COMPLETE, 5);	
			}
		}
				
		UpdateFrames();		
		return true;
	}
}

bool gIsFailing = false;

void SexierAppBase::Redraw(Rect* theClipRect)
{
	SEXIER_AUTO_PERF("SexierAppBase::Redraw");

	                                                                                        
	                                            
	if ((mIsDrawing) || (mShutdown))
		return;

	if (gScreenSaverActive)
		return;

#ifdef _WIN32
	static DWORD aRetryTick = 0;
	if (!mDDInterface->Redraw(theClipRect))
	{
		
		gD3DInterfacePreDrawError = false;                                                              
		if (!gIsFailing)
		{
			                                                                   
			gIsFailing = true;
		}

		WINDOWPLACEMENT aWindowPlacement;
		ZeroMemory(&aWindowPlacement, sizeof(aWindowPlacement));
		aWindowPlacement.length = sizeof(aWindowPlacement);
		::GetWindowPlacement(mHWnd, &aWindowPlacement);
		
		DWORD aTick = GetTickCount();
		if ((mActive || (aTick-aRetryTick>1000 && mIsPhysWindowed)) && (aWindowPlacement.showCmd != SW_SHOWMINIMIZED) && (!mMinimized))
		{
			aRetryTick = aTick;

			mWidgetManager->mImage = NULL;

			                                                                                          
			if (((mWidth >= GetSystemMetrics(SM_CXFULLSCREEN)) || (mHeight >= GetSystemMetrics(SM_CYFULLSCREEN))) && (mIsWindowed))
			{
				if (mForceWindowed)
				{
					Popup(GetString(_S("PLEASE_SET_COLOR_DEPTH"), _S("Please set your desktop color depth to 16 bit."))); 
					Shutdown();
					return;
				}
				mForceFullscreen = true;

				SwitchScreenMode(false);
				return;
			}


			int aResult = InitDDInterface();

			                                                              
			
			if ((mIsWindowed) && (aResult == DDInterface::RESULT_INVALID_COLORDEPTH))
			{
				                                                                             
				if (!mActive)                                                 
					return;

				SwitchScreenMode(false);
				mForceFullscreen = true;
				return;
			}
			else if (aResult == DDInterface::RESULT_3D_FAIL)
			{
				Set3DAcclerated(false);
				return;
			}
			else if (aResult != DDInterface::RESULT_OK)
			{
				                                                                  
				                                          
				                  
				
				return;
			}						

			ReInitImages();

			mWidgetManager->mImage = mDDInterface->GetScreenImage();
			mWidgetManager->MarkAllDirty();

			mLastTime = timeGetTime();
		}
	}
	else
	{
		if (gIsFailing)
		{
			                                                                     
			gIsFailing = false;
			aRetryTick = 0;
		}
	}

#else
	(void)theClipRect;
	if (mWidgetManager) mWidgetManager->MarkAllDirty();
#endif

	mFPSFlipCount++;
}

                                       
static PerfTimer gFPSTimer;
static int gFrameCount;
static int gFPSDisplay;
static bool gForceDisplay = false;

#include "SDL3Font.h"
static SDL3Font* gFPSFont;
static void CalculateFPS()
{
	gFrameCount++;
	
	if (gFPSImage==NULL)
	{
		gFPSFont = new SDL3Font("C:\\Windows\\Fonts\\Tahoma.ttf", 12);

		gFPSImage = new SDL3Image(LawnApp::mSDLRenderer);
		gFPSImage->mWidth = 55;
		gFPSImage->mHeight = gFPSFont->GetHeight() + 4;
		gFPSImage->mD3DData = SDL_CreateTexture(LawnApp::mSDLRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, gFPSImage->mWidth, gFPSImage->mHeight);
		SDL_SetTextureBlendMode((SDL_Texture*)gFPSImage->mD3DData, SDL_BLENDMODE_BLEND);
	}

	SDL_SetRenderTarget(LawnApp::mSDLRenderer, (SDL_Texture*)gFPSImage->mD3DData);

	if (gFPSTimer.GetDuration() >= 1000 || gForceDisplay)
	{
		gFPSTimer.Stop();

		if (!gForceDisplay)
		{
			gFPSDisplay = (int)(gFrameCount * 1000 / gFPSTimer.GetDuration() + 0.5f);
		}
		else
		{
			gForceDisplay = false;
			gFPSDisplay = 0;
		}

		gFPSTimer.Start();
		gFrameCount = 0;

		Graphics aDrawG(gFPSImage);
		aDrawG.SetFont(gFPSFont);
		aDrawG.SetPixelArtBlend(true);
		SexierString aFPS = StrFormat(_S("FPS: %d"), gFPSDisplay);
		aDrawG.SetColor(0x000000);
		aDrawG.FillRect(0,0,gFPSImage->GetWidth(),gFPSImage->GetHeight());
		aDrawG.SetColor(0xFFFFFF);
		aDrawG.DrawString(aFPS,2, gFPSFont->GetAscent());
	}	

	Graphics aDrawG(gFPSImage);
	aDrawG.SetColor(gFrameCount % 2 == 1 ? Color(0xff00) : Color(0xff0000));
	aDrawG.FillRect(0, gFPSImage->GetHeight() - 2, gSexierAppBase->mLoadingThreadCompleted ? gFPSImage->GetWidth() : gFPSImage->GetWidth() / 2, 2);

	SDL_SetRenderTarget(LawnApp::mSDLRenderer, nullptr);
}

                                                            
static void FPSDrawCoords(int theX, int theY)
{
	if (gFPSImage==NULL)
	{
		gFPSFont = new SDL3Font("C:\\Windows\\Fonts\\Tahoma.ttf", 12);

		gFPSImage = new SDL3Image(LawnApp::mSDLRenderer);
		gFPSImage->mWidth = 55;
		gFPSImage->mHeight = gFPSFont->GetHeight() + 4;
		gFPSImage->mD3DData = SDL_CreateTexture(LawnApp::mSDLRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, gFPSImage->mWidth, gFPSImage->mHeight);
		SDL_SetTextureBlendMode((SDL_Texture*)gFPSImage->mD3DData, SDL_BLENDMODE_BLEND);
	}

	SDL_SetRenderTarget(LawnApp::mSDLRenderer, (SDL_Texture*)gFPSImage->mD3DData);

	Graphics aDrawG(gFPSImage);
	aDrawG.SetFont(gFPSFont);
	aDrawG.SetPixelArtBlend(true);
	SexierString aFPS = StrFormat(_S("%d,%d"),theX,theY);
	aDrawG.SetColor(0x000000);
	aDrawG.FillRect(0,0,gFPSImage->GetWidth(),gFPSImage->GetHeight());
	aDrawG.SetColor(0xFFFFFF);
	aDrawG.DrawString(aFPS,2, gFPSFont->GetAscent());

	SDL_SetRenderTarget(LawnApp::mSDLRenderer, nullptr);
}

                                                 
#ifdef _WIN32
static DDImage* gDemoTimeLeftImage = NULL;
static void CalculateDemoTimeLeft()
{
	static SysFont aFont(gSexierAppBase,"Tahoma",8);
	static DWORD aLastTick = 0;

	if (gDemoTimeLeftImage==NULL)
	{
		gDemoTimeLeftImage = new DDImage(gSexierAppBase->mDDInterface);
		gDemoTimeLeftImage->Create(50,aFont.GetHeight()+4);
		gDemoTimeLeftImage->SetImageMode(false,false);
		gDemoTimeLeftImage->SetVolatile(true);
		gDemoTimeLeftImage->mPurgeBits = false;
		gDemoTimeLeftImage->mWantDDSurface = true;
		gDemoTimeLeftImage->PurgeBits();
	}

	DWORD aTick = GetTickCount();
	if (aTick - aLastTick < 1000/gSexierAppBase->mUpdateMultiplier)
		return;

	aLastTick = aTick;

	int aNumUpdatesLeft = gSexierAppBase->mDemoLength - gSexierAppBase->mUpdateCount;
	Graphics aDrawG(gDemoTimeLeftImage);
	aDrawG.SetFont(&aFont);

	int aTotalSeconds = aNumUpdatesLeft*gSexierAppBase->mFrameTime/1000;
	int aSeconds = aTotalSeconds%60;
	int aMinutes = (aTotalSeconds/60)%60;
	int anHours = (aTotalSeconds/3600);

	SexierString aFPS = StrFormat(_S("%02d:%02d:%02d"), anHours,aMinutes,aSeconds);
	aDrawG.SetColor(0x000000);
	aDrawG.FillRect(0,0,gDemoTimeLeftImage->GetWidth(),gDemoTimeLeftImage->GetHeight());
	aDrawG.SetColor(0xFFFFFF);
	aDrawG.DrawString(aFPS,2,aFont.GetAscent());	
	gDemoTimeLeftImage->mBitsChangedCount++;
}

#endif

static void UpdateScreenSaverInfo(DWORD theTick)
{
#ifdef _WIN32
	if (gSexierAppBase->IsScreenSaver() || !gSexierAppBase->mIsPhysWindowed)
		return;

	                             
	static DWORD aPeriodicTick = 0;
	static DWORD aScreenSaverTimeout = 60000;
	static BOOL aScreenSaverEnabled = TRUE;
	static BOOL aHasScreenSaver = TRUE;

	if (theTick-aPeriodicTick > 10000)
	{
		aPeriodicTick = theTick;

		int aTimeout = 0;

		SystemParametersInfo(SPI_GETSCREENSAVETIMEOUT,0,&aTimeout,0);
		SystemParametersInfo(SPI_GETSCREENSAVEACTIVE,0,&aScreenSaverEnabled,0);
		aTimeout-=2;

		if (aTimeout < 1)
			aTimeout = 1;

		aScreenSaverTimeout = aTimeout*1000;

		HKEY hKey;
		aHasScreenSaver = FALSE;
		if (RegOpenKeyEx(HKEY_CURRENT_USER, TEXT("Control Panel\\Desktop"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
		{
			TCHAR szValue[MAX_PATH] = { 0 };
			DWORD dwSize = sizeof(szValue);
			if (RegQueryValueEx(hKey, TEXT("SCRNSAVE.EXE"), NULL, NULL, (LPBYTE)szValue, &dwSize) == ERROR_SUCCESS)
			{
				if (szValue[0] != 0)                  
					aHasScreenSaver = TRUE;
			}
			RegCloseKey(hKey);
		}

		if (!aScreenSaverEnabled)
			gScreenSaverActive = false;
	}

	                                         
	if (gGetLastInputInfoFunc)
	{
		LASTINPUTINFO anInfo;
		anInfo.cbSize = sizeof(anInfo);
		if (gGetLastInputInfoFunc(&anInfo))
		{
			if (anInfo.dwTime > theTick)
				anInfo.dwTime = theTick;

			gSexierAppBase->mLastUserInputTick = anInfo.dwTime;
		}
	}

	if (!aScreenSaverEnabled || !aHasScreenSaver)
		return;

	DWORD anIdleTime = theTick - gSexierAppBase->mLastUserInputTick;
	if (gScreenSaverActive)
	{
		BOOL aBool = FALSE;
		if (SystemParametersInfo(SPI_GETSCREENSAVERRUNNING, 0, &aBool, 0))
		{
			if (aBool)                            
				return;
		}

		if (anIdleTime < aScreenSaverTimeout)
		{
			gScreenSaverActive = false;
			gSexierAppBase->mWidgetManager->MarkAllDirty();
		}
	}
	else if (anIdleTime > aScreenSaverTimeout)
		gScreenSaverActive = true;
#else
	(void)theTick;
#endif
}

bool SexierAppBase::DrawDirtyStuff()
{
	SEXIER_AUTO_PERF("SexierAppBase::DrawDirtyStuff");
	MTAutoDisallowRand aDisallowRand;

	if (gIsFailing)                      
	{
		Redraw(NULL);
		mHasPendingDraw = false;
		mLastDrawWasEmpty = true;		
		return false;
	}	

	if (gFPSFont) 
		gFPSFont->SetActive(mShowFPS);

	if (mShowFPS)
	{
		switch(mShowFPSMode)
		{
			case FPS_ShowFPS: CalculateFPS(); break;
			case FPS_ShowCoords:
				if (mWidgetManager!=NULL)
					FPSDrawCoords(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY); 
				break;
		}

		#ifdef _WIN32
        if (mPlayingDemoBuffer)
            CalculateDemoTimeLeft();
#endif
	}

	DWORD aStartTime = timeGetTime();

	                                          
	static DWORD aPeriodicTick = 0;
	if (aStartTime-aPeriodicTick > 1000)
	{
		aPeriodicTick = aStartTime;
		UpdateScreenSaverInfo(aStartTime);
	}

	if (gScreenSaverActive)
	{
		mHasPendingDraw = false;
		mLastDrawWasEmpty = true;		
		return false;
	}

	mIsDrawing = true;
	bool drewScreen = mWidgetManager->DrawScreen();
	mIsDrawing = false;

	if ((drewScreen || (aStartTime - mLastDrawTick >= 1000) || (mCustomCursorDirty)) &&
		((int) (aStartTime - mNextDrawTick) >= 0))
	{
		mLastDrawWasEmpty = false;

		mDrawCount++;		

		DWORD aMidTime = timeGetTime();

		mFPSCount++;
		mFPSTime += aMidTime - aStartTime;

		mDrawTime += aMidTime - aStartTime;

		if (mShowFPS)
		{
			Graphics g(mWidgetManager->mImage);
			g.DrawImage(gFPSImage, mWidth-gFPSImage->GetWidth()-10, mHeight-gFPSImage->GetHeight()-10);
			                                                                                                                                                   
                                                                                                    
		
			                         
                                                                                                                                                                                
		}

#ifdef _WIN32
		if (mWaitForVSync && mIsPhysWindowed && mSoftVSyncWait)
		{
			DWORD aTick = timeGetTime();
			if (aTick-mLastDrawTick < mDDInterface->mMillisecondsPerFrame)
				Sleep(mDDInterface->mMillisecondsPerFrame - (aTick-mLastDrawTick));
		}

#endif

		DWORD aPreScreenBltTime = timeGetTime();
		mLastDrawTick = aPreScreenBltTime;

		Redraw(NULL);		

		                                                    
		UpdateFTimeAcc(); 

		DWORD aEndTime = timeGetTime();

		mScreenBltTime = aEndTime - aPreScreenBltTime;

		                                                         
   
                                   

                                                                                                            
                                                                                                                                        
                                                                                                                                         

                
                 
                     
                            
                      
     

		if ((mLoadingThreadStarted) && (!mLoadingThreadCompleted))
		{
			int aTotalTime = aEndTime - aStartTime;

			mNextDrawTick += 35 + pvz_max(aTotalTime, 15);

			if ((int) (aEndTime - mNextDrawTick) >= 0)			
				mNextDrawTick = aEndTime;			

			                 
                                                          
                    
		}
		else
			mNextDrawTick = aEndTime;

		mHasPendingDraw = false;		
		mCustomCursorDirty = false;

		return true;
	}
	else
	{		
		mHasPendingDraw = false;
		mLastDrawWasEmpty = true;		
		return false;
	}
}

void SexierAppBase::LogScreenSaverError(const SexierString &theError)
{
	static bool firstTime = true;
	SexierChar aBuf[512];

	const SexierChar*aFlag = firstTime?_S("w"):_S("a+");
	firstTime = false;

	FILE *aFile = sexierfopen(_S("ScrError.txt"),aFlag);
	if (aFile != NULL)
	{
		
		#ifdef _WIN32
		sexierfprintf(aFile,_S("%s %s %u\n"),theError.c_str(),sexier_strtime(aBuf),GetTickCount());
#else
		std::fprintf(aFile,"%s %u\n", SexierStringToString(theError).c_str(), GetTickCount());
#endif
		fclose(aFile);
	}
}

void SexierAppBase::BeginPopup()
{
#ifdef _WIN32
	if (!mIsPhysWindowed)
	{
		if (mDDInterface && mDDInterface->mDD)
		{
			mDDInterface->mDD->FlipToGDISurface();
			mNoDefer = true;
		}
	}
#endif
}

void SexierAppBase::EndPopup()
{
	if (!mIsPhysWindowed)
		mNoDefer = false;

	ClearUpdateBacklog();
	ClearKeysDown();

	if (mWidgetManager && mWidgetManager->mDownButtons)
	{
		mWidgetManager->DoMouseUps();
		#ifdef _WIN32
		ReleaseCapture();
		#endif
	}
}

int SexierAppBase::MsgBox(const SexierString& theText, const SexierString& theTitle, int theFlags)
{
                                         
                                          
	if (IsScreenSaver())
	{
		LogScreenSaverError(theText);
		return 1;
	}

	BeginPopup();
	#ifdef _WIN32
	int aResult = MessageBox(mHWnd, theText.c_str(), theTitle.c_str(), theFlags);
#else
	int aResult = LinuxHostServices::Message(SexierStringToString(theText), SexierStringToString(theTitle), theFlags);
#endif
	EndPopup();

	return aResult;
}

int SexierAppBase::MsgBox(const std::wstring& theText, const std::wstring& theTitle, int theFlags)
{
                                         
                                          
	if (IsScreenSaver())
	{
#ifdef _USE_WIDE_STRING
		LogScreenSaverError(theText);
#else
		LogScreenSaverError(WStringToSexierString(theText));
#endif
		return 1;
	}

	BeginPopup();
	#ifdef _WIN32
	int aResult = MessageBoxW(mHWnd, theText.c_str(), theTitle.c_str(), theFlags);
#else
	int aResult = LinuxHostServices::Message(WStringToString(theText), WStringToString(theTitle), theFlags);
#endif
	EndPopup();

	return aResult;
}

void SexierAppBase::Popup(const SexierString& theString)
{
	if (IsScreenSaver())
	{
		LogScreenSaverError(theString);
		return;
	}

#ifdef _WIN32
	BeginPopup();
	if (!mShutdown)
		::MessageBox(mHWnd, theString.c_str(), GetString(_S("FATAL_ERROR"), _S("FATAL ERROR")).c_str(), MB_APPLMODAL | MB_ICONSTOP);
	EndPopup();
#else
    if (!mShutdown) MsgBox(theString, GetString(_S("FATAL_ERROR"), _S("FATAL ERROR")), 0x10);
#endif
}

void SexierAppBase::Popup(const std::wstring& theString)
{
	if (IsScreenSaver())
	{
#ifdef _USE_WIDE_STRING
		LogScreenSaverError(theString);
#else
		LogScreenSaverError(WStringToSexierString(theString));
#endif
		return;
	}

#ifdef _WIN32
	BeginPopup();
	if (!mShutdown)
	{
#ifdef _USE_WIDE_STRING
		SexierString err = GetString(_S("FATAL_ERROR"), _S("FATAL ERROR")).c_str();
		::MessageBoxW(mHWnd, theString.c_str(), err, MB_APPLMODAL | MB_ICONSTOP);
#else
		SexierString err = GetString(_S("FATAL_ERROR"), _S("FATAL ERROR"));
		::MessageBoxA(mHWnd, WStringToSexierStringFast(theString).c_str(), SexierStringToStringFast(err).c_str(), MB_APPLMODAL | MB_ICONSTOP);
#endif
	}
	EndPopup();
#else
    if (!mShutdown) MsgBox(theString, L"FATAL ERROR", 0x10);
#endif
}

void SexierAppBase::SafeDeleteWidget(Widget* theWidget)
{
	WidgetSafeDeleteInfo aWidgetSafeDeleteInfo;
	aWidgetSafeDeleteInfo.mUpdateAppDepth = mUpdateAppDepth;
	aWidgetSafeDeleteInfo.mWidget = theWidget;
	mSafeDeleteList.push_back(aWidgetSafeDeleteInfo);
}

#ifdef _WIN32
BOOL CALLBACK EnumCloseThing2(HWND hwnd, LPARAM lParam)
{
	                    
	SexierChar aClassName[256];
#ifdef _USE_WIDE_STRING
	if (GetClassNameW(hwnd, aClassName, 256) != 0)
#else
	if (GetClassNameA(hwnd, aClassName, 256) != 0)
#endif
	{
		if (sexierstrcmp(aClassName, _S("Internet Explorer_Server")) == 0)
		{
			DestroyWindow(hwnd);			
		}
		else
		{
			EnumChildWindows(hwnd, EnumCloseThing2, lParam);
		}
	}

	return TRUE;
}

BOOL CALLBACK EnumCloseThing(HWND hwnd, LPARAM lParam)
{
	                    
	SexierChar aClassName[256];
#ifdef _USE_WIDE_STRING
	if (GetClassNameW(hwnd, aClassName, 256) != 0)
#else
	if (GetClassNameA(hwnd, aClassName, 256) != 0)
#endif
	{
		if (sexierstrcmp(aClassName, _S("AmWBC_WClass")) == 0)
		{
			EnumChildWindows(hwnd, EnumCloseThing2, lParam);
		}
	}

	return TRUE;
}

static INT_PTR CALLBACK MarkerListDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
		case WM_INITDIALOG:
		{
			HWND aListBox = GetDlgItem(hwnd,100);

			DWORD       dwExtent = 0;
			HDC         hDCListBox;
			HFONT       hFontOld, hFontNew;
			TEXTMETRIC  tm; 
			RECT aRect;
			SIZE aSize;

			hDCListBox = GetDC(aListBox); 
			hFontNew = (HFONT)SendMessage(aListBox, WM_GETFONT, NULL, NULL); 
			hFontOld = (HFONT)SelectObject(hDCListBox, hFontNew); 
			GetTextMetrics(hDCListBox, (LPTEXTMETRIC)&tm); 
			GetClientRect(hwnd, &aRect);
			MoveWindow(aListBox,10,10,aRect.right-aRect.left-20,aRect.bottom-aRect.top-20,FALSE);
			for (SexierAppBase::DemoMarkerList::iterator anItr = gSexierAppBase->mDemoMarkerList.begin(); anItr != gSexierAppBase->mDemoMarkerList.end(); ++anItr)
			{
				if (anItr->second <= gSexierAppBase->mUpdateCount)
					continue;

				int aTotalSeconds = (gSexierAppBase->mDemoLength - anItr->second)*gSexierAppBase->mFrameTime/1000;
				int aSeconds = aTotalSeconds%60;
				int aMinutes = (aTotalSeconds/60)%60;
				int anHours = (aTotalSeconds/3600);

				SexierString aStr = StrFormat(_S("%s (%02d:%02d:%02d)"), anItr->first.c_str(),anHours,aMinutes,aSeconds);				
				GetTextExtentPoint32(hDCListBox, aStr.c_str(), aStr.length(), &aSize);
				dwExtent = pvz_max(aSize.cx + tm.tmAveCharWidth, (int)dwExtent);
				SendMessage(aListBox, LB_SETHORIZONTALEXTENT, dwExtent, 0);
				LRESULT anIndex = SendMessage(aListBox, LB_ADDSTRING, 0, (LPARAM)aStr.c_str());
				SendMessage(aListBox, LB_SETITEMDATA, anIndex, anItr->second);
			}
	
			SelectObject(hDCListBox, hFontOld);
			ReleaseDC(aListBox, hDCListBox); 

			return TRUE;
		}

		case WM_CLOSE:
			EndDialog(hwnd,0);
			return TRUE;

		case WM_COMMAND:
			if (HIWORD(wParam)==LBN_DBLCLK)
			{
				HWND aListBox = GetDlgItem(hwnd,100);

				int anIndex = SendMessage(aListBox,LB_GETCURSEL,0,0);
				if (anIndex >= 0)
				{
					int anUpdateTime = SendMessage(aListBox,LB_GETITEMDATA,anIndex,0);
					if (anUpdateTime > gSexierAppBase->mUpdateCount)
					{
						gSexierAppBase->mFastForwardToUpdateNum = anUpdateTime;
						EndDialog(hwnd,0);
					}
				}
				return TRUE;
			}
			break;

	}

	return FALSE;
}

static LPWORD lpdwAlign ( LPWORD lpIn)
{
    ULONG ul;

    ul = (ULONG) lpIn;
    ul +=3;
    ul >>=2;
    ul <<=2;
    return (LPWORD) ul;
}

static int ListDemoMarkers()
{
	HGLOBAL hgbl;
    LPDLGTEMPLATE lpdt;
    LPDLGITEMTEMPLATE lpdit;
    LPWORD lpw;
    LPWSTR lpwsz;
    LRESULT ret;
    int nchar;

    hgbl = GlobalAlloc(GMEM_ZEROINIT, 1024);
    if (!hgbl)
        return -1;
 
    lpdt = (LPDLGTEMPLATE)GlobalLock(hgbl);
 
                            
    lpdt->style = WS_POPUP | WS_BORDER | WS_SYSMENU | DS_MODALFRAME | WS_CAPTION | DS_SETFONT;
    lpdt->cdit = 1;                       
    lpdt->x  = 10;  lpdt->y  = 10;
    lpdt->cx = 200; lpdt->cy = 200;

    lpw = (LPWORD) (lpdt + 1);
    *lpw++ = 0;             
    *lpw++ = 0;                                              

    lpwsz = (LPWSTR) lpw;
    nchar = MultiByteToWideChar (CP_ACP, 0, "Marker List", -1, lpwsz, 50);
    lpw   += nchar;
	*lpw++ = 8;
	lpwsz = (LPWSTR) lpw;
    nchar = MultiByteToWideChar (CP_ACP, 0, "Tahoma", -1, lpwsz, 50);
	lpw += nchar;

	                 
    lpw = lpdwAlign (lpw);                                           
    lpdit = (LPDLGITEMTEMPLATE) lpw;
    lpdit->x  = 5; lpdit->y  = 5;
    lpdit->cx = 190; lpdit->cy = 195;
    lpdit->id = 100;  
	lpdit->style = WS_VISIBLE | WS_CHILD | WS_VSCROLL | WS_HSCROLL | LBS_NOTIFY;
	lpdit->dwExtendedStyle = WS_EX_CLIENTEDGE;
    lpw = (LPWORD) (lpdit + 1);
    *lpw++ = 0xFFFF;
    *lpw++ = 0x0083;                    
	*lpw++ = 0;			                 
    *lpw++ = 0;			                   


    GlobalUnlock(hgbl); 
    ret = DialogBoxIndirect(gHInstance, (LPDLGTEMPLATE) hgbl, gSexierAppBase->mHWnd, (DLGPROC) MarkerListDialogProc); 
    GlobalFree(hgbl); 

	gSexierAppBase->mLastTime = timeGetTime();

    return ret; 
}

static INT_PTR CALLBACK JumpToTimeDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
		case WM_INITDIALOG:
		{
			HWND anEdit = GetDlgItem(hwnd,100);
			HKEY aGameKey;
			std::string aKeyName = RemoveTrailingSlash("SOFTWARE\\" + gSexierAppBase->mRegKey);
			if (RegOpenKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_READ | KEY_WRITE, &aGameKey) == ERROR_SUCCESS)
			{
				char aBuf[1024];
				DWORD aLength = 1000;
				DWORD aType = REG_SZ;
				if (RegQueryValueExA(aGameKey, "DemoJumpTime", 0, &aType, (uchar*) aBuf, &aLength) == ERROR_SUCCESS)
				{
					aBuf[aLength] = 0;
					SetWindowTextA(anEdit,aBuf);
					SendMessage(anEdit,EM_SETSEL,0,-1);
				}
				RegCloseKey(aGameKey);
			}
			return TRUE;
		}
		break;

		case WM_CLOSE:
			EndDialog(hwnd,0);
			return TRUE;

		case WM_COMMAND:
			if (HIWORD(wParam)==BN_CLICKED)
			{
				if (LOWORD(wParam)==IDOK)
				{
					char aBuf[512];
					HWND anEdit = GetDlgItem(hwnd,100);
					GetWindowTextA(anEdit,aBuf,500);

					HKEY aGameKey;
					SexierString aKeyName = RemoveTrailingSlash(_S("SOFTWARE\\") + gSexierAppBase->mRegKey);
#ifdef _USE_WIDE_STRING
					if (RegOpenKeyExW(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_READ | KEY_WRITE, &aGameKey) == ERROR_SUCCESS)
					{
						RegSetValueExW(aGameKey, _S("DemoJumpTime"), 0, REG_SZ, (const BYTE*)aBuf, strlen(aBuf) + 1);
#else
					if (RegOpenKeyExA(HKEY_CURRENT_USER, aKeyName.c_str(), 0, KEY_READ | KEY_WRITE, &aGameKey) == ERROR_SUCCESS)
					{
						RegSetValueExA(aGameKey, "DemoJumpTime", 0, REG_SZ, (const BYTE*)aBuf, strlen(aBuf)+1);
#endif
						RegCloseKey(aGameKey);
					}

					int aTime = 0;
					char *aPtr = strtok(aBuf,":");
					while (aPtr != NULL)
					{
						aTime *= 60;
						aTime += atoi(aPtr);
						aPtr = strtok(NULL,":");
					}
					aTime++;

					int aNumFrames = aTime*1000/gSexierAppBase->mFrameTime;
					gSexierAppBase->mFastForwardToUpdateNum = gSexierAppBase->mDemoLength - aNumFrames;					
				}
					
				EndDialog(hwnd,0);
				return TRUE;
			}
			break;
	}

	return FALSE;
}

static int DemoJumpToTime()
{
	HGLOBAL hgbl;
    LPDLGTEMPLATE lpdt;
    LPDLGITEMTEMPLATE lpdit;
    LPWORD lpw;
    LPWSTR lpwsz;
    LRESULT ret;
    int nchar;

    hgbl = GlobalAlloc(GMEM_ZEROINIT, 1024);
    if (!hgbl)
        return -1;
 
    lpdt = (LPDLGTEMPLATE)GlobalLock(hgbl);
 
                            
    lpdt->style = WS_POPUP | WS_BORDER | WS_SYSMENU | DS_MODALFRAME | WS_CAPTION | DS_SETFONT;
    lpdt->cdit = 3;                       
    lpdt->x  = 10;  lpdt->y  = 10;
    lpdt->cx = 200; lpdt->cy = 50;

    lpw = (LPWORD) (lpdt + 1);
    *lpw++ = 0;             
    *lpw++ = 0;                                              

    lpwsz = (LPWSTR) lpw;
    nchar = MultiByteToWideChar (CP_ACP, 0, "Jump To Time", -1, lpwsz, 50);
    lpw   += nchar;
	*lpw++ = 8;
	lpwsz = (LPWSTR) lpw;
    nchar = MultiByteToWideChar (CP_ACP, 0, "Tahoma", -1, lpwsz, 50);
	lpw += nchar;

	              
    lpw = lpdwAlign (lpw);                                           
    lpdit = (LPDLGITEMTEMPLATE) lpw;
    lpdit->x  = 5; lpdit->y  = 5;
    lpdit->cx = 190; lpdit->cy = 15;
    lpdit->id = 100;  
	lpdit->style = WS_VISIBLE | WS_CHILD;
	lpdit->dwExtendedStyle = WS_EX_CLIENTEDGE;
    lpw = (LPWORD) (lpdit + 1);
    *lpw++ = 0xFFFF;
    *lpw++ = 0x0081;                 
	*lpw++ = 0;			                 
    *lpw++ = 0;			                   

	                
    lpw = lpdwAlign (lpw);                                           
    lpdit = (LPDLGITEMTEMPLATE) lpw;
    lpdit->x  = 30; lpdit->y  = 25;
    lpdit->cx = 60; lpdit->cy = 15;
    lpdit->id = IDOK;  
	lpdit->style = WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON;
                                             
    lpw = (LPWORD) (lpdit + 1);
    *lpw++ = 0xFFFF;
    *lpw++ = 0x0080;                   
	lpwsz = (LPWSTR) lpw;
	nchar = MultiByteToWideChar (CP_ACP, 0, "Ok", -1, lpwsz, 50);
    lpw   += nchar;
    lpw = lpdwAlign (lpw);                                         
    *lpw++ = 0;			                   


	                
    lpw = lpdwAlign (lpw);                                           
    lpdit = (LPDLGITEMTEMPLATE) lpw;
    lpdit->x  = 100; lpdit->y  = 25;
    lpdit->cx = 60; lpdit->cy = 15;
    lpdit->id = IDCANCEL;  
	lpdit->style = WS_VISIBLE | WS_CHILD;
                                             
    lpw = (LPWORD) (lpdit + 1);
    *lpw++ = 0xFFFF;
    *lpw++ = 0x0080;                   
	lpwsz = (LPWSTR) lpw;
	nchar = MultiByteToWideChar (CP_ACP, 0, "Cancel", -1, lpwsz, 50);
    lpw   += nchar;
    lpw = lpdwAlign (lpw);                                         
    *lpw++ = 0;			                   




    GlobalUnlock(hgbl); 
    ret = DialogBoxIndirect(gHInstance, (LPDLGTEMPLATE) hgbl, gSexierAppBase->mHWnd, (DLGPROC) JumpToTimeDialogProc); 
    GlobalFree(hgbl); 

	gSexierAppBase->mLastTime = timeGetTime();

    return ret; 
}

static void ToggleDemoSoundVolume()
{
	if (gSexierAppBase->GetMusicVolume() == 0.0)
		gSexierAppBase->SetMusicVolume(gSexierAppBase->mDemoMusicVolume);
	else
	{
		gSexierAppBase->mDemoMusicVolume = gSexierAppBase->mMusicVolume;
		gSexierAppBase->SetMusicVolume(0.0);
	}

	if (gSexierAppBase->GetSfxVolume() == 0.0)
		gSexierAppBase->SetSfxVolume(gSexierAppBase->mDemoSfxVolume);
	else
	{
		gSexierAppBase->mDemoSfxVolume = gSexierAppBase->mSfxVolume;
		gSexierAppBase->SetSfxVolume(0.0);
	}
}

static DWORD gPowerSaveTick = 0;
static bool ScreenSaverWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &theResult)
{
	static bool gCreated = false;
	static int gMouseMoveCount = 0;
	static int gLastMouseX = 0, gLastMouseY = 0;
	static bool gClosed = false;
	typedef BOOL (WINAPI *VERIFYPWDPROC)(HWND);
	static VERIFYPWDPROC aPasswordFunc = NULL;
	HMODULE aPasswordLib = NULL;

	if (gClosed)
		return false;

	switch (uMsg)
	{
		case WM_CREATE:
		{
			if (gCreated)
				return false;

			gCreated = true;
			POINT aMousePoint;
			GetCursorPos(&aMousePoint);
			gLastMouseX = aMousePoint.x;
			gLastMouseY = aMousePoint.y;

			                                       
			OSVERSIONINFO aVersion;
			aVersion.dwOSVersionInfoSize = sizeof(aVersion);
			GetVersionEx(&aVersion);
			if (aVersion.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
			{
				HKEY hKey;
				if (RegOpenKey(HKEY_CURRENT_USER, REGSTR_PATH_SCREENSAVE ,&hKey) == ERROR_SUCCESS)
				{
					DWORD aCheckPwd = 0;
					DWORD aSize = sizeof(DWORD);
					DWORD aType;
					LONG aResult = RegQueryValueEx(hKey, REGSTR_VALUE_USESCRPASSWORD, NULL, &aType, (PBYTE) &aCheckPwd, &aSize);
					if (aResult==ERROR_SUCCESS && aCheckPwd)
					{
						aPasswordLib = LoadLibrary(TEXT("PASSWORD.CPL"));
						if (aPasswordLib)
						{
							aPasswordFunc = (VERIFYPWDPROC)GetProcAddress(aPasswordLib, "VerifyScreenSavePwd");
							                                                                                         
							int aPrev;
							SystemParametersInfo(SPI_SCREENSAVERRUNNING, TRUE, &aPrev, 0); 
						}

					}
					RegCloseKey(hKey);
				}
			}
			return false;
		}
		break;

		case WM_SYSCOMMAND:
		{
			switch (wParam)
			{
				case SC_CLOSE:
				case SC_SCREENSAVE:
				case SC_NEXTWINDOW:
				case SC_PREVWINDOW:
					theResult = FALSE;
					return true;

				default:
					return false;
			}
		}
		break;

		case WM_MOUSEMOVE:
		{
			int aMouseX = LOWORD(lParam);
			int aMouseY = HIWORD(lParam);
                                                                           
			if (aMouseX!=gLastMouseX || aMouseY!=gLastMouseY)
			{
				gLastMouseX = aMouseX;
				gLastMouseY = aMouseY;
				gMouseMoveCount++;
			}

			if (gMouseMoveCount < 4)
			{
				theResult = 0;
				return true;
			}
		}
		break;

		case WM_NCACTIVATE:
		case WM_ACTIVATE:
		case WM_ACTIVATEAPP:
		{
			if (wParam != FALSE)
				return false;
		}
		break;

		case WM_CLOSE:
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
			break;

		default:
			return false;
	}

	if (gSexierAppBase!=NULL && gSexierAppBase->mHWnd!=hWnd)                
		return false;

	if (GetTickCount()-gPowerSaveTick < 1000)                                                                                                    
	{
		switch (uMsg)
		{
			case WM_MOUSEMOVE: 
			case WM_NCACTIVATE:
			case WM_ACTIVATE: 
			case WM_ACTIVATEAPP:
			case WM_CLOSE: 
				return false;
		}
	}

	if (aPasswordFunc && gSexierAppBase!=NULL && gSexierAppBase->mInitialized)                                          
	{
		if (gSexierAppBase!=NULL && gSexierAppBase->mDDInterface!=NULL && gSexierAppBase->mDDInterface->mDD!=NULL)
		{
			gSexierAppBase->mDDInterface->mDD->FlipToGDISurface();	                                    
			gSexierAppBase->mNoDefer = true;							                                                   
		}
	    
		gClosed = true;                                                                          
		BOOL aPasswordResult = aPasswordFunc(hWnd);
		gClosed = false;                                

		if (gSexierAppBase!=NULL)
		{
			gSexierAppBase->mNoDefer = false;
			gSexierAppBase->ClearUpdateBacklog();
		}

		if (!aPasswordResult)                
		{
			                           
			POINT aMousePoint;
			GetCursorPos(&aMousePoint);
			gLastMouseX = aMousePoint.x;
			gLastMouseY = aMousePoint.y;
			gMouseMoveCount = 0;

			return false;
		}


		                                                                                  
		int aPrev;
		SystemParametersInfo(SPI_SCREENSAVERRUNNING, FALSE, &aPrev, 0); 

		                                        
		FreeLibrary(aPasswordLib);
		aPasswordLib = NULL;
		aPasswordFunc = NULL;
	}
	
	                               
	gClosed = true;
	PostMessage(hWnd, WM_CLOSE, 0, 0);

                        
              
  
                                         
                                                 
                                               
                                                 
                                             
                                                   
                                       
                                                   
                                                   
                                                   
                                           
                                                 
  

                                                         
	return false;
}

LRESULT CALLBACK SexierAppBase::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (gSexierAppBase != NULL && gSexierAppBase->IsPreviewSaver())
	{
		gSexierAppBase->DoExit(0);
		return TRUE;
	}
	else if (gSexierAppBase!=NULL && gSexierAppBase->IsScreenSaver())
	{
		LRESULT aResult;
		if (ScreenSaverWindowProc(hWnd,uMsg,wParam,lParam,aResult))
			return aResult;
	}

#ifdef _WIN64
	SexierAppBase* aSexierApp = (SexierAppBase*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
#else
	SexierAppBase* aSexierApp = (SexierAppBase*)GetWindowLong(hWnd, GWL_USERDATA);
#endif
	switch (uMsg)
	{		
                                                    
                     
                    
                                                             
    
                                
                                           
    
                
	case WM_ACTIVATEAPP:
		if ((aSexierApp != NULL) && (aSexierApp->mHWnd != NULL) && (!aSexierApp->mPlayingDemoBuffer))
		{
			if (hWnd == aSexierApp->mHWnd)
			{
				aSexierApp->mActive = wParam != 0;
			}
		}
	case WM_SIZE:
	case WM_MOVE:
	case WM_TIMER:
	case WM_LBUTTONDOWN:		
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_LBUTTONDBLCLK:
	case WM_RBUTTONDBLCLK:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:		
	case WM_MBUTTONUP:		
	case WM_MOUSEMOVE:			
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
	case WM_KEYUP:
	case WM_SYSKEYUP:
	case WM_CHAR:	
	case WM_CLOSE:
	case WM_MOUSEWHEEL:
	case WM_DISPLAYCHANGE:
	case WM_SYSCOLORCHANGE:
		{
                                                                                                   
    
                                      
     
                            
      
                                              
             

                                    
             
      
     
     
          
      

			                                                 
    
                                            
                                     
                                                       
                                                               
     
                                                      
      
                             
      
     
      

			if ((aSexierApp != NULL) && (!aSexierApp->mNoDefer))
			{
				bool keyDown = (uMsg==WM_KEYDOWN) || (uMsg==WM_SYSKEYDOWN);

				if ((keyDown) || (uMsg==WM_KEYUP) || (uMsg == WM_SYSKEYUP))
				{	
					if (wParam == VK_CONTROL)
						aSexierApp->mCtrlDown = keyDown;
					if (wParam == VK_MENU)
						aSexierApp->mAltDown = keyDown;
				}

				if ((keyDown) && (aSexierApp->DebugKeyDownAsync(wParam, aSexierApp->mCtrlDown, aSexierApp->mAltDown)))
					return 0;
				
				if (aSexierApp->mPlayingDemoBuffer)
				{
					if (uMsg==WM_CHAR)
					{
						switch (wParam)
						{
						case '+':
							aSexierApp->mUpdateMultiplier *= 1.5;
							break;
						case '-':
							aSexierApp->mUpdateMultiplier /= 1.5;
							break;
						case '=':
							aSexierApp->mUpdateMultiplier = 1;
							break;
						case 'p':
						case 'P':
							aSexierApp->mPaused = !aSexierApp->mPaused;
							aSexierApp->mLastTimeCheck = timeGetTime();
							aSexierApp->mUpdateFTimeAcc = 0.0;
							break;

						case 'n':
						case 'N':
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mUpdateCount+1;
							aSexierApp->mFastForwardStep = true;
							break;

						case 'm':
						case 'M':
							aSexierApp->mFastForwardToMarker = true;
							break;

						case 'l':
						case 'L':
							ListDemoMarkers();
							break;

						case 'j':
						case 'J':
							DemoJumpToTime();
							break;

						case 's':
						case 'S':
							ToggleDemoSoundVolume();
							break;

						case '4':
							                                            
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (120000 / aSexierApp->mFrameTime);
							break;
						case '5':
							                                           
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (90000 / aSexierApp->mFrameTime);
							break;
						case '6':
							                                           
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (60000 / aSexierApp->mFrameTime);
							break;
						case '7':
							                                           
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (30000 / aSexierApp->mFrameTime);
							break;
						case '8':
							                                           
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (10000 / aSexierApp->mFrameTime);
							break;
						case '9':
							                                          
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength - (5000 / aSexierApp->mFrameTime);
							break;
						case '0':						
							                          
							aSexierApp->mFastForwardToUpdateNum = aSexierApp->mDemoLength;
							break;

						}
					}
					else if (uMsg==WM_KEYDOWN)
						aSexierApp->DebugKeyDown(wParam);
				}

				bool pushMessage = true;

				if (aSexierApp->mDeferredMessages.size() > 0)
				{
					                                             
					MSG* aMsg = &aSexierApp->mDeferredMessages.back();

					if (aMsg->message == WM_CLOSE)
						pushMessage = false;
					if ((uMsg == WM_TIMER) && (uMsg == aMsg->message))
						pushMessage = false;                                  


					if (pushMessage && (uMsg==WM_SYSCOLORCHANGE || uMsg==WM_DISPLAYCHANGE))                                           
					{ 
						WindowsMessageList::iterator aMsgListItr = aSexierApp->mDeferredMessages.begin();
						while (pushMessage && aMsgListItr != aSexierApp->mDeferredMessages.end())
						{
							MSG& aMsg = *aMsgListItr;

							if (aMsg.message == WM_SYSCOLORCHANGE || aMsg.message == WM_DISPLAYCHANGE)
								pushMessage = false;

							++aMsgListItr;
						}
					}
				}

				if (pushMessage)
				{
					MSG msg;
					msg.hwnd = hWnd;
					msg.message = uMsg;
					msg.lParam = lParam;
					msg.wParam = wParam;	
					
					aSexierApp->mDeferredMessages.push_back(msg);
				}


				if (uMsg == WM_SIZE)
				{
					aSexierApp->mPhysMinimized = wParam == SIZE_MINIMIZED;

					if (aSexierApp->mIsWindowed && !aSexierApp->mFullScreenWindow)
					{
						const int newWidth = LOWORD(lParam);
						const int newHeight = HIWORD(lParam);

						int adjustedWidth = newWidth;
						int adjustedHeight = newHeight;

						const int widthIndex = aSexierApp->mResolutionMode % Base_mNumWidths;
						const int heightIndex = aSexierApp->mResolutionMode / Base_mNumWidths;

						const float WRatio = Base_mWidths[widthIndex] / (float)Base_mHeights[heightIndex];
						const float HRatio = Base_mHeights[heightIndex] / (float)Base_mWidths[widthIndex];

						if (newWidth >= newHeight * WRatio) 
						{
							adjustedWidth = (int)(newHeight * WRatio);
						}
						else if (newHeight >= newWidth * HRatio) 
						{
							adjustedHeight = (int)(newWidth * HRatio);
						}

						gSexierAppBase->mDDInterface->mPresentationRect.mWidth = adjustedWidth;
						gSexierAppBase->mDDInterface->mPresentationRect.mHeight = adjustedHeight;
						gSexierAppBase->mDDInterface->mPresentationRect.mX = (newWidth - adjustedWidth) / 2;
						gSexierAppBase->mDDInterface->mPresentationRect.mY = (newHeight - adjustedHeight) / 2;
						

						gSexierAppBase->mScreenBounds.mX = (gSexierAppBase->mWidth - gSexierAppBase->mDDInterface->mWidth) / 2;
						gSexierAppBase->mScreenBounds.mY = (gSexierAppBase->mHeight - gSexierAppBase->mDDInterface->mHeight) / 2;
						gSexierAppBase->mScreenBounds.mWidth = gSexierAppBase->mDDInterface->mWidth;
						gSexierAppBase->mScreenBounds.mHeight = gSexierAppBase->mDDInterface->mHeight;
						gSexierAppBase->mWidgetManager->Resize(gSexierAppBase->mScreenBounds, gSexierAppBase->mDDInterface->mPresentationRect);

						HDC hdc = GetDC(gSexierAppBase->mHWnd);
						RECT rect;
						GetClientRect(gSexierAppBase->mHWnd, &rect);

						PAINTSTRUCT ps;
						BeginPaint(hWnd, &ps);

						HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
						FillRect(hdc, &rect, blackBrush);
						DeleteObject(blackBrush);
						ReleaseDC(gSexierAppBase->mHWnd, hdc);

						if (aSexierApp->mRunning)
							aSexierApp->Redraw(NULL);

						EndPaint(hWnd, &ps);

						gSexierAppBase->mPreferredWIDTH = newWidth;
						gSexierAppBase->mPreferredHEIGHT = newHeight;
					}

					if (wParam == SIZE_MAXIMIZED) {
						gSexierAppBase->mPreferredMAXIMIZED = true;
					}
					else if (wParam == SIZE_RESTORED || wParam == SIZE_MINIMIZED) {
						gSexierAppBase->mPreferredMAXIMIZED = false;
					}
				}
				else if (uMsg == WM_SYSKEYDOWN)
				{
					if (wParam != VK_F4)
						return 0;		
				}
				else if (uMsg == WM_CLOSE)
				{
					char aStr[256];
					sprintf(aStr, "CLOSED HWND: %d\r\n", hWnd);
					TodTrace(aStr);
					
					aSexierApp->CloseRequestAsync();
					return 0;
				}
			}			
		}
		break;

	case WM_ENABLE:
		if (aSexierApp != NULL)
		{
			aSexierApp->mIsDisabled = wParam == 0;
		}
		break;

	case WM_QUERYOPEN:
		if ((aSexierApp != NULL) && (!aSexierApp->AppCanRestore()))
			return 0;
		break;

	case WM_SYSCHAR:
		if ((aSexierApp != NULL) && (aSexierApp->IsAltKeyUsed(wParam)))
			return 0;
		break;

	case WM_NCLBUTTONDOWN:
		if (aSexierApp!=NULL)
		{
                                      
			LRESULT aResult = DefWindowProc(hWnd, uMsg, wParam, lParam);
                                       
			aSexierApp->ClearUpdateBacklog();
			return aResult;
		}
		break;

	case WM_GETMINMAXINFO: 
	{
		if (aSexierApp!=NULL)
		{
			const int widthIndex = aSexierApp->mResolutionMode % Base_mNumWidths;
			const int heightIndex = aSexierApp->mResolutionMode / Base_mNumWidths;

			MINMAXINFO* pMinMax = (MINMAXINFO*)lParam;
			pMinMax->ptMinTrackSize.x = Base_mWidths[widthIndex] + 16;
			pMinMax->ptMinTrackSize.y = Base_mHeights[heightIndex] + 39;
		}
		break;
	}

	case WM_SYSCOMMAND:
		if (wParam==SC_MONITORPOWER)
		{
			gPowerSaveTick = GetTickCount();
			if (aSexierApp!=NULL && (!aSexierApp->mAllowMonitorPowersave || !aSexierApp->mLoaded))
				return FALSE;
		}

		if (wParam==SC_SCREENSAVE && aSexierApp!=NULL && (!aSexierApp->mLoaded || !aSexierApp->mIsPhysWindowed))
			return FALSE;

		  
                            
   
                                                              
                                                                
                                                    
                                                    

                                                                                                        

                                     
                                       

                                
                                  

                                                                      
                                                                       

                                                                                     
                                                                                     

                                        
                                              
    
                                             
                                              
    

                                      
    
                                                  
                                                    
                                                                      

                                                                    
                                                                      
                                                         
                                                         
    
       
    

                                                                         
                                                                           
                                                                                      
                                                                                        
    

                                                                                                    
                                                                                                      
                                                                           
                                                                             
                                                                                                                    

                                        
             
                                             

                  
                         

                                                      
                                    
                            
                                       
                          
                           

                       

                                             
                                               

              
     
		break;

                         
                                   
                                                                                                                            
   
                                    
                                                                       
                                                                               
                                            
   
          

	case WM_DESTROY:
		{
			char aStr[256];
			sprintf(aStr, "DESTROYED HWND: %d\r\n", hWnd);
			TodTrace(aStr);
		}
		break;	
	case WM_SETCURSOR:
		if (!aSexierApp->mSEHOccured)
		{
			LRESULT hitTest = SendMessage(hWnd, WM_NCHITTEST, 0, MAKELPARAM(GET_X_LPARAM(GetMessagePos()), GET_Y_LPARAM(GetMessagePos())));
			if (hitTest == HTCLIENT)
			{
				aSexierApp->EnforceCursor();
				return TRUE; 
			}
		}
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	case WM_ERASEBKGND:
		return TRUE;		
	case WM_ENDSESSION:
		aSexierApp->Shutdown();
		break;
	case WM_PAINT:
		if ((aSexierApp->mInitialized) && (!gInAssert) && (!aSexierApp->mSEHOccured))
		{
			RECT aClientRect;
			GetClientRect(hWnd, &aClientRect);			

			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hWnd, &ps);

			HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
			FillRect(hdc, &aClientRect, blackBrush);
			DeleteObject(blackBrush);
			ReleaseDC(gSexierAppBase->mHWnd, hdc);
			
			if (aSexierApp->mRunning)
				aSexierApp->Redraw(NULL);


			EndPaint(hWnd, &ps);



			return 0;
		}
		break;
	}

	if ((aSexierApp != NULL) && (uMsg == aSexierApp->mNotifyGameMessage) && (hWnd == aSexierApp->mHWnd))
	{
		                                                           
		                                       
		aSexierApp->HandleNotifyGameMessage(wParam,lParam);		
		return 0;
	}

	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

#endif

void SexierAppBase::HandleNotifyGameMessage(int theType, int theParam)
{
#ifdef _WIN32
	if (theType==0)                          
	{
		WINDOWPLACEMENT aWindowPlacement;
		aWindowPlacement.length = sizeof(WINDOWPLACEMENT);
		GetWindowPlacement(mHWnd, &aWindowPlacement);		

		if (aWindowPlacement.showCmd == SW_SHOWMINIMIZED)
			ShowWindow(mHWnd, SW_RESTORE);

		::SetForegroundWindow(mHWnd);
	}
#else
    if (theType == 0) mHasPendingDraw = true;
    (void)theParam;
#endif
}

void SexierAppBase::RehupFocus()
{
	bool wantHasFocus = mActive && !mMinimized;

	if (wantHasFocus != mHasFocus)
	{					
		mHasFocus = wantHasFocus;

		if (mHasFocus)
		{
			if (mMuteOnLostFocus)
				Unmute(true);
	
			mWidgetManager->GotFocus();
			GotFocus();
		}
		else
		{
			if (mMuteOnLostFocus)
				Mute(true);
	
			mWidgetManager->LostFocus();
			LostFocus();

#ifdef _WIN32
			ReleaseCapture();
#endif
			mWidgetManager->DoMouseUps();
		}
	}
}

void SexierAppBase::ClearKeysDown()
{
	if (mWidgetManager != NULL)                             
	{
		for (int aKeyNum = 0; aKeyNum < 0xFF; aKeyNum++)
			mWidgetManager->mKeyDown[aKeyNum] = false;
	}
	mCtrlDown = false;
	mAltDown = false;
}

void SexierAppBase::WriteDemoTimingBlock()
{
	                                                                                             
	DBG_ASSERTE(GetCurrentThreadId() == mPrimaryThreadId);

	while (mUpdateCount - mLastDemoUpdateCnt > 15)
	{
		mDemoBuffer.WriteNumBits(15, 4);
		mLastDemoUpdateCnt += 15;

		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_IDLE, 5);
		mDemoCmdOrder++;
	}
	
	mDemoBuffer.WriteNumBits(mUpdateCount - mLastDemoUpdateCnt, 4);
	mLastDemoUpdateCnt = mUpdateCount;
	mDemoCmdOrder++;
}

int aNumBigMoveMessages = 0;
int aNumSmallMoveMessages = 0;
int aNumTimerMessages = 0;

bool SexierAppBase::PrepareDemoCommand(bool required)
{
	if (mDemoNeedsCommand)
	{
		mDemoCmdBitPos = mDemoBuffer.mReadBitPos;

		mLastDemoUpdateCnt += mDemoBuffer.ReadNumBits(4, false);

		mDemoIsShortCmd = mDemoBuffer.ReadNumBits(1, false) == 1;

		if (mDemoIsShortCmd)		
			mDemoCmdNum = mDemoBuffer.ReadNumBits(1, false);
		else
			mDemoCmdNum = mDemoBuffer.ReadNumBits(5, false);

		mDemoNeedsCommand = false;

		mDemoCmdOrder++;
	}

	DBG_ASSERTE((mUpdateCount == mLastDemoUpdateCnt) || (!required));

	return mUpdateCount == mLastDemoUpdateCnt;
}

void SexierAppBase::ProcessDemo()
{
	if (mPlayingDemoBuffer)
	{
		                                        
		DBG_ASSERTE(!mDemoBuffer.AtEnd());

		while ((!mShutdown) && (mUpdateCount == mLastDemoUpdateCnt) && (!mDemoBuffer.AtEnd()))
		{
			if (PrepareDemoCommand(false))
			{
				mDemoNeedsCommand = true;
				
				if (mDemoIsShortCmd)
				{
					switch (mDemoCmdNum)
					{
					case 0:
						{
							int aDeltaX = mDemoBuffer.ReadNumBits(6, true);
							int aDeltaY = mDemoBuffer.ReadNumBits(6, true);
							mLastDemoMouseX += aDeltaX;
							mLastDemoMouseY += aDeltaY;

							mWidgetManager->MouseMove(mLastDemoMouseX, mLastDemoMouseY);
						}
						break;
					case 1:
						{
							bool down = mDemoBuffer.ReadNumBits(1, false) != 0;
							int aBtnCount = mDemoBuffer.ReadNumBits(3, true);							
		
							if (down)
								mWidgetManager->MouseDown(mLastDemoMouseX, mLastDemoMouseY, aBtnCount);
							else
								mWidgetManager->MouseUp(mLastDemoMouseX, mLastDemoMouseY, aBtnCount);
						}
						break;
					}
				}
				else
				{				
					switch (mDemoCmdNum)
					{
					case DEMO_MOUSE_POSITION:
						{
							mLastDemoMouseX = mDemoBuffer.ReadNumBits(12, false);
							mLastDemoMouseY = mDemoBuffer.ReadNumBits(12, false);

							mWidgetManager->MouseMove(mLastDemoMouseX, mLastDemoMouseY);						
						}
						break;
					case DEMO_ACTIVATE_APP:
						{
							mActive = mDemoBuffer.ReadNumBits(1, false) != 0;

							RehupFocus();
							
							if ((mActive) && (!mIsWindowed))
								mWidgetManager->MarkAllDirty();

							if ((mIsOpeningURL) && (!mActive))
								URLOpenSucceeded(mOpeningURL);
						}
						break;
					case DEMO_SIZE:
						{
							bool isMinimized = mDemoBuffer.ReadBoolean();

							if ((!mShutdown) && (isMinimized != mMinimized))
							{
								mMinimized = isMinimized;

								                                                                  
								if (mMinimized)
									Mute(true);
								else
								{
									Unmute(true);
									mWidgetManager->MarkAllDirty();
								}
							}

							RehupFocus();
						}
						break;
					case DEMO_MOUSE_WHEEL:
						{
							int aScroll = mDemoBuffer.ReadNumBits(8, true);
							mWidgetManager->MouseWheel(aScroll);
						}
						break;
					case DEMO_KEY_DOWN:
						{
							KeyCode aKeyCode = (KeyCode) mDemoBuffer.ReadNumBits(8, false);
							mWidgetManager->KeyDown(aKeyCode);
						}
						break;
					case DEMO_KEY_UP:
						{
							KeyCode aKeyCode = (KeyCode) mDemoBuffer.ReadNumBits(8, false);
							mWidgetManager->KeyUp(aKeyCode);
						}
						break;
					case DEMO_KEY_CHAR:
						{
							int sizeMult = (int)mDemoBuffer.ReadNumBits(1, false) + 1;                                      
							SexierChar aChar = (SexierChar) mDemoBuffer.ReadNumBits(8*sizeMult, false);
							mWidgetManager->KeyChar(aChar);
						}
						break;
					case DEMO_CLOSE:
						Shutdown();
						break;
					case DEMO_MOUSE_ENTER:
						mMouseIn = true;
						EnforceCursor();
						break;
					case DEMO_MOUSE_EXIT:
						mWidgetManager->MouseExit(mLastDemoMouseX, mLastDemoMouseY);
						mMouseIn = false;
						EnforceCursor();
						break;
					case DEMO_LOADING_COMPLETE:
						mDemoLoadingComplete = true;
						break;
					case DEMO_VIDEO_DATA:
						mIsWindowed = mDemoBuffer.ReadBoolean();
						mSyncRefreshRate = mDemoBuffer.ReadByte();
						break;
					case DEMO_IDLE:
						break;
					default:
						DBG_ASSERTE("Invalid Demo Command" == 0);
						break;
					}
				}
			}
		}
	}
}

void SexierAppBase::ShowMemoryUsage()
{
#ifdef _WIN32
	DWORD aTotal = 0;
	DWORD aFree = 0;

	                                 
  
                 
                                   
                                      
                                                                
    

	MemoryImageSet::iterator anItr = mMemoryImageSet.begin();
	typedef std::pair<int,int> FormatUsage;
	typedef std::map<PixelFormat,FormatUsage> FormatMap;
	FormatMap aFormatMap;
	int aTextureMemory = 0;
	                                        
  
                                         
                                     
   
                                                             
                                        

                                                         
                  
                                       
   

          
    

#endif
	std::string aStr = "";

	int major = SDL_MAJOR_VERSION;
	int minor = SDL_MINOR_VERSION;
	int patch = SDL_MICRO_VERSION;

	aStr += StrFormat("SDL %d.%d.%d\n", major, minor, patch);
	aStr += StrFormat("Renderer: %s\n\n", LawnApp::mSDLRenderer ? SDL_GetRendererName(LawnApp::mSDLRenderer) : "not initialized");

	                                                                      
                                                                       
                                                                                                                                                                         
                                                                                             

	                                                        
	                                                                                                                           
	                                            
	                                                                                                                           
	                                          
	                                                                                                                         
	                                            
	                                                                                                                           
	
	MsgBox(aStr,"Video Stats",AppMessageOK);
	mLastTime = timeGetTime();
}

bool SexierAppBase::IsAltKeyUsed(AppKeyParam wParam)
{
	int aChar = tolower(wParam);
	switch (aChar)
	{
		case 13:             
		case 'r': 
			return true;		
		default: 
			return false;
	}
}

bool SexierAppBase::DebugKeyDown(int theKey)
{
	if ((theKey == 'R') && (mWidgetManager->mKeyDown[KEYCODE_MENU]))
	{	
#ifndef RELEASEFINAL
		if (ReparseModValues())
        {
#ifdef _WIN32
            PlaySoundA("c:\\windows\\media\\Windows XP Menu Command.wav", NULL, SND_ASYNC);
#endif
        }				
		else
		{
			for (int aKeyNum = 0; aKeyNum < 0xFF; aKeyNum++)                                  
				mWidgetManager->mKeyDown[aKeyNum] = false;
		}
#endif
	}
	else if (theKey == KEYCODE_F3)
	{
		if(mWidgetManager->mKeyDown[KEYCODE_SHIFT])
		{
			mShowFPS = true;
			if (++mShowFPSMode >= Num_FPS_Types)
				mShowFPSMode = 0;
		}
		else
			mShowFPS = !mShowFPS;

		mWidgetManager->MarkAllDirty();

		if (mShowFPS)
		{
			gFPSTimer.Start();
			gFrameCount = 0;
			gFPSDisplay = 0;
			gForceDisplay = true;
		}
	}
	else if (theKey == KEYCODE_F8)
	{
		                                             
   
                                       

                  
                                                            
                                    
                             
   
        
		ShowMemoryUsage();

		return true;
	}
	else if (theKey == KEYCODE_F10)
	{
		if (mWidgetManager->mKeyDown[KEYCODE_CONTROL])
		{
			if (mUpdateMultiplier==0.25)
				mUpdateMultiplier = 1.0;
			else
				mUpdateMultiplier = 0.25;
		}
		else if(mWidgetManager->mKeyDown[KEYCODE_SHIFT])
		{
			mStepMode = 0;
			ClearUpdateBacklog();
		}
		else
			mStepMode = 1;
		return true;
	}
	else if (theKey == KeyCode::KEYCODE_F11)
	{
		if (mWidgetManager->mKeyDown[KEYCODE_SHIFT])
			DumpProgramInfo();
		else
			TakeScreenshot();
		return true;
	}
	else if (theKey == KEYCODE_F2)
	{
		bool isPerfOn = !SexierPerf::IsPerfOn();
		if (isPerfOn)
		{
                                                             
			ClearUpdateBacklog();
			SexierPerf::BeginPerf();
		}
		else
		{
			SexierPerf::EndPerf();
			MsgBox(SexierPerf::GetResults().c_str(), "Perf Results", AppMessageOK);
			ClearUpdateBacklog();
		}
	}
	else
		return false;

	return false;
}

bool SexierAppBase::DebugKeyDownAsync(int theKey, bool ctrlDown, bool altDown)
{
	return false;
}

void SexierAppBase::CloseRequestAsync()
{
}

                                                                          
                                    
bool SexierAppBase::ProcessDeferredMessages(bool singleMessage)
{
#ifdef _WIN32
	while (mDeferredMessages.size() > 0)
	{
		MSG aMsg = mDeferredMessages.front();
		mDeferredMessages.pop_front();

		UINT uMsg = aMsg.message;
		LPARAM lParam = aMsg.lParam;
		WPARAM wParam = aMsg.wParam;
		HWND hWnd = aMsg.hwnd;

		if ((mRecordingDemoBuffer) && (!mShutdown))
		{
			switch (uMsg)
			{
                                       
                      
                       
                        
            
                              
                                      
                                                      
                                                              
       
               
	
			case WM_ACTIVATEAPP:
				if (hWnd == mHWnd)
				{					
					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_ACTIVATE_APP, 5);
					mDemoBuffer.WriteNumBits((wParam != 0) ? 1 : 0, 1);
				}
				break;			
			case WM_SIZE:
				{
					bool isMinimized = wParam == SIZE_MINIMIZED;

					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_SIZE, 5);
					mDemoBuffer.WriteBoolean(isMinimized);		
				}
				break;
			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
			case WM_MBUTTONDOWN:
			case WM_LBUTTONDBLCLK:
			case WM_RBUTTONDBLCLK:
			case WM_LBUTTONUP:
			case WM_RBUTTONUP:
			case WM_MBUTTONUP:
			case WM_MOUSEMOVE:
				{
					int aCurX = (short) LOWORD(lParam);
					int aCurY = (short) HIWORD(lParam);

					int aDiffX = aCurX - mLastDemoMouseX;
					int aDiffY = aCurY - mLastDemoMouseY;

					if ((abs(aCurX - mLastDemoMouseX) < 32) && (abs(aCurY - mLastDemoMouseY) < 32))
					{
						if ((aDiffX != 0) || (aDiffY != 0))
						{
							WriteDemoTimingBlock();
							mDemoBuffer.WriteNumBits(1, 1);
							mDemoBuffer.WriteNumBits(0, 1);
							mDemoBuffer.WriteNumBits(aDiffX, 6);
							mDemoBuffer.WriteNumBits(aDiffY, 6);
						}						
					}
					else
					{
						WriteDemoTimingBlock();
						mDemoBuffer.WriteNumBits(0, 1);
						mDemoBuffer.WriteNumBits(DEMO_MOUSE_POSITION, 5);
						mDemoBuffer.WriteNumBits(aCurX, 12);
						mDemoBuffer.WriteNumBits(aCurY, 12);
					}

					bool down = true;
					int aBtnNum = 0;
					switch (uMsg)
					{
						case WM_LBUTTONDOWN:
							aBtnNum = 1;
							break;
						case WM_RBUTTONDOWN:
							aBtnNum = -1;
							break;
						case WM_MBUTTONDOWN:
							aBtnNum = 3;
							break;
						case WM_LBUTTONDBLCLK:
							aBtnNum = 2;
							break;
						case WM_RBUTTONDBLCLK:
							aBtnNum = -2;
							break;
						case WM_LBUTTONUP:
							aBtnNum = 1;
							down = false;
							break;
						case WM_RBUTTONUP:
							aBtnNum = -1;
							down = false;
							break;
						case WM_MBUTTONUP:
							aBtnNum = 3;
							down = false;
							break;
					}

					if (aBtnNum != 0)
					{
						WriteDemoTimingBlock();
						mDemoBuffer.WriteNumBits(1, 1);
						mDemoBuffer.WriteNumBits(1, 1);
						mDemoBuffer.WriteNumBits(down ? 1 : 0, 1);
						mDemoBuffer.WriteNumBits(aBtnNum, 3);
					}

					mLastDemoMouseX = aCurX;
					mLastDemoMouseY = aCurY;
				}
				break;
			case WM_MOUSEWHEEL:
				{
					int aZDelta = ((short)HIWORD(wParam)) / 120;

					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_MOUSE_WHEEL, 5);
					mDemoBuffer.WriteNumBits(aZDelta, 8);
				}
				break;
			case WM_KEYDOWN:
			case WM_SYSKEYDOWN:
				{
					KeyCode aKeyCode = (KeyCode) wParam;

					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_KEY_DOWN, 5);
					mDemoBuffer.WriteNumBits(aKeyCode, 8);
				}
				break;
			case WM_KEYUP:	
			case WM_SYSKEYUP:
				{
					KeyCode aKeyCode = (KeyCode) wParam;

					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_KEY_UP, 5);
					mDemoBuffer.WriteNumBits((int) aKeyCode, 8);
				}
				break;
			case WM_CHAR:
				{
					SexierChar aChar = (SexierChar) wParam;

					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_KEY_CHAR, 5);
					mDemoBuffer.WriteNumBits(sizeof(SexierChar) == 2, 1);
					mDemoBuffer.WriteNumBits(aChar, sizeof(SexierChar)*8);
				}				
				break;	
			case WM_CLOSE:
				if ((hWnd == mHWnd) || (hWnd == mInvisHWnd))
				{
					WriteDemoTimingBlock();
					mDemoBuffer.WriteNumBits(0, 1);
					mDemoBuffer.WriteNumBits(DEMO_CLOSE, 5);
				}
				break;
			}

			int aBufferSize = mDemoBuffer.GetDataLen();
		}

		if (!mPlayingDemoBuffer)
		{
			switch (uMsg)
			{	
                                       
                       
                      
			case WM_ACTIVATEAPP:
				if ((hWnd == mHWnd) && (!gInAssert) && (!mSEHOccured) && (!mShutdown))
				{
                                   

					RehupFocus();
					
					if ((mActive) && (!mIsWindowed))
						mWidgetManager->MarkAllDirty();

					if ((mIsOpeningURL) && (!mActive))			
						URLOpenSucceeded(mOpeningURL);
				}
				break;	
			case WM_LBUTTONDOWN:		
			case WM_RBUTTONDOWN:
			case WM_MBUTTONDOWN:
			case WM_LBUTTONDBLCLK:
			case WM_RBUTTONDBLCLK:
			case WM_LBUTTONUP:		
			case WM_RBUTTONUP:		
			case WM_MBUTTONUP:
			case WM_MOUSEMOVE:	
				if ((!gInAssert) && (!mSEHOccured) && !mIsTouch)
				{

					int x = (short) LOWORD(lParam);
					int y = (short) HIWORD(lParam);
					mWidgetManager->RemapMouse(x, y);

					mLastUserInputTick = mLastTimerTime;
					
					mWidgetManager->MouseMove(x, y);

					if (!mMouseIn)
					{
						if (mRecordingDemoBuffer)
						{
							WriteDemoTimingBlock();
							mDemoBuffer.WriteNumBits(0, 1);							
							mDemoBuffer.WriteNumBits(DEMO_MOUSE_ENTER, 5);
						}

						mMouseIn = true;
						EnforceCursor();
					}

					switch (uMsg)
					{
					case WM_LBUTTONDOWN:		
						SetCapture(hWnd);
						mWidgetManager->MouseDown(x, y, 1);						
						break;
					case WM_RBUTTONDOWN:
						SetCapture(hWnd);
						mWidgetManager->MouseDown(x, y, -1);						
						break;
					case WM_MBUTTONDOWN:
						SetCapture(hWnd);
						mWidgetManager->MouseDown(x, y, 3);						
						break;
					case WM_LBUTTONDBLCLK:
						SetCapture(hWnd);
						mWidgetManager->MouseDown(x, y, 2);						
						break;
					case WM_RBUTTONDBLCLK:
						SetCapture(hWnd);
						mWidgetManager->MouseDown(x, y, -2);						
						break;
					case WM_LBUTTONUP:		
						if ((mWidgetManager->mDownButtons & ~1) == 0)
							ReleaseCapture();
						mWidgetManager->MouseUp(x, y, 1);						
						break;
					case WM_RBUTTONUP:		
						if ((mWidgetManager->mDownButtons & ~2) == 0)
							ReleaseCapture();
						mWidgetManager->MouseUp(x, y, -1);								
						break;
					case WM_MBUTTONUP:		
						if ((mWidgetManager->mDownButtons & ~4) == 0)
							ReleaseCapture();
						mWidgetManager->MouseUp(x, y, 3);								
						break;
					}
				}
				break;		
			case WM_MOUSEWHEEL:
				{
					char aZDelta = ((short)HIWORD(wParam)) / 120;
					mWidgetManager->MouseWheel(aZDelta);
				}
				break;
			case WM_KEYDOWN:
			case WM_SYSKEYDOWN:
				mLastUserInputTick = mLastTimerTime;

#ifdef _DEBUG

				if (wParam==VK_RETURN && uMsg==WM_SYSKEYDOWN && !mForceFullscreen && !mForceWindowed)
				{
					SwitchScreenMode(!mIsWindowed);
					ClearKeysDown();
					break;
				} else
#endif

				if ((wParam == 'D') && (mWidgetManager != NULL) && (mWidgetManager->mKeyDown[KEYCODE_CONTROL]) && (mWidgetManager->mKeyDown[KEYCODE_MENU]))
				{
					PlaySoundA("c:\\windows\\media\\Windows XP Menu Command.wav", NULL, SND_ASYNC);
					mDebugKeysEnabled = !mDebugKeysEnabled;	
				}

				if (mDebugKeysEnabled)
				{
					if (DebugKeyDown(wParam))
						break;
				}


				mWidgetManager->KeyDown((KeyCode) wParam);
				break;

			case WM_KEYUP:
			case WM_SYSKEYUP:
				mLastUserInputTick = mLastTimerTime;
				mWidgetManager->KeyUp((KeyCode) wParam);
				break;
			case WM_CHAR:		
				mLastUserInputTick = mLastTimerTime;
				mWidgetManager->KeyChar((SexierChar) wParam);		
				break;
			case WM_MOVE:
				{
					if ((hWnd == mHWnd) && (mIsWindowed))
					{
						WINDOWPLACEMENT aWindowPlacment;
						aWindowPlacment.length = sizeof(aWindowPlacment);

						GetWindowPlacement(hWnd, &aWindowPlacment);
						if ((aWindowPlacment.showCmd == SW_SHOW) ||
							(aWindowPlacment.showCmd == SW_SHOWNORMAL))
						{										
							mPreferredX = aWindowPlacment.rcNormalPosition.left;
							mPreferredY = aWindowPlacment.rcNormalPosition.top;
						}
					}
				}
				break;
			case WM_SIZE:
				{	
					bool isMinimized = wParam == SIZE_MINIMIZED;
					
					if ((hWnd == mHWnd) && (!mShutdown) && (isMinimized != mMinimized))
					{
						mMinimized = isMinimized;

						                                                                  
						if (mMinimized)
						{
							if (mMuteOnLostFocus)
								Mute(true);
						}
						else
						{
							if (mMuteOnLostFocus)
								Unmute(true);

							mWidgetManager->MarkAllDirty();
						}
					}

					RehupFocus();
					                             
                                
				}
				break;
			case WM_TIMER:
				if ((!gInAssert) && (!mSEHOccured) && (mRunning))
				{
					DWORD aTimeNow = GetTickCount();
					if (aTimeNow - mLastTimerTime > 500)
						mLastBigDelayTime = aTimeNow;

					mLastTimerTime = aTimeNow;

					if ((mIsOpeningURL) &&
						(aTimeNow - mLastBigDelayTime > 5000))
					{
						if ((aTimeNow - mOpeningURLTime > 8000) && (!mActive))
						{
							                                    
							URLOpenSucceeded(mOpeningURL);
						}
						else if ((aTimeNow - mOpeningURLTime > 12000) && (mActive))
						{
							URLOpenFailed(mOpeningURL);
						}
					}

					RECT clientRect;
					::GetClientRect(hWnd, &clientRect);

					POINT topLeft = { clientRect.left, clientRect.top };
					POINT bottomRight = { clientRect.right, clientRect.bottom };
					::MapWindowPoints(hWnd, nullptr, &topLeft, 1);
					::MapWindowPoints(hWnd, nullptr, &bottomRight, 1);

					POINT aPoint;
					::GetCursorPos(&aPoint);

					HWND aWindow = ::WindowFromPoint(aPoint);
					bool isMouseIn = (aWindow == hWnd || ::IsChild(hWnd, aWindow)) &&
						(aPoint.x >= topLeft.x) && (aPoint.y >= topLeft.y) &&
						(aPoint.x < bottomRight.x) && (aPoint.y < bottomRight.y);

					if (mMouseIn != isMouseIn)
					{
						if ((mRecordingDemoBuffer) && (!mShutdown))
						{
							WriteDemoTimingBlock();
							mDemoBuffer.WriteNumBits(0, 1);

							if (isMouseIn)
								mDemoBuffer.WriteNumBits(DEMO_MOUSE_ENTER, 5);
							else
								mDemoBuffer.WriteNumBits(DEMO_MOUSE_EXIT, 5);
						}

						if (!isMouseIn)
						{
							int x = aPoint.x - topLeft.x;
							int y = aPoint.y - topLeft.y;
							mWidgetManager->RemapMouse(x, y);
							mWidgetManager->MouseExit(x, y);
						}

						mMouseIn = isMouseIn;
						EnforceCursor();
					}

				}
				break;

			case WM_SYSCOLORCHANGE:
			case WM_DISPLAYCHANGE:
				mWidgetManager->SysColorChangedAll();
				mWidgetManager->MarkAllDirty();
				break;
			}
		}

		switch (uMsg)
		{
		case WM_CLOSE:
			if ((hWnd == mHWnd) || (hWnd == mInvisHWnd))
			{
				                                                                  
				                                                      
				                
				mManualShutdown = true;

				Shutdown();
			}
			break;
		}

		if (singleMessage)
			break;
	}

	return (mDeferredMessages.size() > 0);
#else
    (void)singleMessage;
    return false;
#endif
}

void SexierAppBase::Done3dTesting()
{
}

                                           
std::string	SexierAppBase::NotifyCrashHook()
{
	return "";
}

void SexierAppBase::MakeWindow()
{
#ifdef _WIN32
	TodTrace("MAKING WINDOW\r\n");

	if (mHWnd != NULL)
	{
#ifdef _WIN64
		SetWindowLongPtr(mHWnd, GWLP_USERDATA, (LONG_PTR)NULL);
#else
		SetWindowLong(mHWnd, GWL_USERDATA, NULL);
#endif
		HWND anOldWindow = mHWnd;
		mHWnd = NULL;		
		DestroyWindow(anOldWindow);	
		mWidgetManager->mImage = NULL;
	}

	if (IsScreenSaver())
	{
		mTitle = _S("Zen Garden");
		mIsWindowed = false;
		mFullScreenWindow = true;
	}
	else if (IsPreviewSaver())
	{
		mTitle = _S("Zen Garden Preview");
		mIsWindowed = true;
		mFullScreenWindow = false;
	}
	else if (IsParticleEditor()) 
	{
		mTitle = _S("Particle Editor");
		mIsWindowed = true;
		mFullScreenWindow = false;
	}

	if ((mPlayingDemoBuffer) || (mIsWindowed && !mFullScreenWindow))
	{
		DWORD aWindowStyle = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;

		if (mEnableMaximizeButton)
		{
			aWindowStyle |= WS_MAXIMIZEBOX;
		}

		bool isMaximized = false;
		RegistryReadBoolean("PreferredMAXIMIZED", &isMaximized);
		if (isMaximized)
		{
			aWindowStyle |= WS_MAXIMIZE;
		}

		RECT aRect;
		aRect.left = 0;
		aRect.top = 0;
		aRect.right = mWidth;
		aRect.bottom = mHeight;

		BOOL worked = AdjustWindowRect(&aRect, aWindowStyle, FALSE);

		int aWidth = aRect.right - aRect.left;
		int aHeight = aRect.bottom - aRect.top;

		                                                         
		RECT aDesktopRect;
		::SystemParametersInfo(SPI_GETWORKAREA, NULL, &aDesktopRect, NULL);

		int aPlaceX = 64;
		int aPlaceY = 64;

		if (isMaximized)
		{
			aPlaceX = 0;
			aPlaceY = 0;
		}
		else if (mPreferredX != -1 && mIsWindowed && !mFullScreenWindow)
		{
			aPlaceX = mPreferredX;
			aPlaceY = mPreferredY;

			int aSpacing = 4;

			if (aPlaceX < aDesktopRect.left + aSpacing)
				aPlaceX = aDesktopRect.left + aSpacing;

			if (aPlaceY < aDesktopRect.top + aSpacing)
				aPlaceY = aDesktopRect.top + aSpacing;

			if (aPlaceX + aWidth >= aDesktopRect.right - aSpacing)
				aPlaceX = aDesktopRect.right - aWidth - aSpacing;

			if (aPlaceY + aHeight >= aDesktopRect.bottom - aSpacing)
				aPlaceY = aDesktopRect.bottom - aHeight - aSpacing;
		}

		if (!isMaximized && mIsWindowed && !mFullScreenWindow)
		{
			const int widthIndex = mResolutionMode % Base_mNumWidths;
			const int heightIndex = mResolutionMode / Base_mNumWidths;

			RECT aRect2;
			aRect2.left = 0;
			aRect2.top = 0;
			aRect2.right = mPreferredWIDTH != -1 ? mPreferredWIDTH : Base_mWidths[widthIndex];
			aRect2.bottom = mPreferredHEIGHT != -1 ? mPreferredHEIGHT : Base_mHeights[heightIndex];

			BOOL worked2 = AdjustWindowRect(&aRect2, aWindowStyle, FALSE);

			aWidth = aRect2.right - aRect2.left;
			aHeight = aRect2.bottom - aRect2.top;
		}

		if (CheckFor98Mill())
		{
			mHWnd = CreateWindowExA(
				0,
				"MainWindow",
				SexierStringToStringFast(mTitle).c_str(),
				aWindowStyle,
				aPlaceX,
				aPlaceY,
				aWidth,
				aHeight,
				NULL,
				NULL,
				gHInstance,
				0);
		}
		else
		{
			mHWnd = CreateWindowEx(
				0,
				_S("MainWindow"),
				mTitle.c_str(),
				aWindowStyle,
				aPlaceX,
				aPlaceY,
				aWidth,
				aHeight,
				NULL,
				NULL,
				gHInstance,
				0);
		}

		if (!isMaximized && mPreferredX == -1 && mIsWindowed && !mFullScreenWindow)
		{
			::MoveWindow(mHWnd,
				aDesktopRect.left + ((aDesktopRect.right - aDesktopRect.left) - aWidth) / 2,
				aDesktopRect.top + (int)(((aDesktopRect.bottom - aDesktopRect.top) - aHeight) * 0.382),
				aWidth, aHeight, FALSE);
		}

		mIsPhysWindowed = true;
	}
	else
	{
		if (CheckFor98Mill())
		{
			mHWnd = CreateWindowExA(
				WS_EX_TOPMOST,
				"MainWindow",
				SexierStringToStringFast(mTitle).c_str(),
				WS_POPUP | WS_VISIBLE,
				0,
				0,
				mWidth,
				mHeight,
				NULL,
				NULL,
				gHInstance,
				0);
		}
		else
		{
			mHWnd = CreateWindowEx(
				WS_EX_TOPMOST,
				_S("MainWindow"),
				mTitle.c_str(),
				WS_POPUP | WS_VISIBLE,
				0,
				0,
				mWidth,
				mHeight,
				NULL,
				NULL,
				gHInstance,
				0);
		}

		mIsPhysWindowed = false;
	}
	
	char aStr[256];
	sprintf(aStr, "HWND: %d\r\n", mHWnd);
	TodTrace(aStr);
#ifdef _WIN64
	SetWindowLongPtr(mHWnd, GWLP_USERDATA, (LONG_PTR)this);
#else
	SetWindowLongW(mHWnd, GWL_USERDATA, (LONG)this);
#endif

	if (IsPreviewSaver()) {
		SetParent(mHWnd, (HWND)mPreviewHWnd);
		SetWindowLong(mHWnd, GWL_STYLE, WS_VISIBLE | WS_CHILD);
		RECT rc;
		GetClientRect((HWND)mPreviewHWnd, &rc);
		MoveWindow(mHWnd, 0, 0, rc.right, rc.bottom, TRUE);
	}

	if (mDDInterface == NULL)
	{
		mDDInterface = new DDInterface(this);

		                    
		bool is3D = false;
		bool is3DOptionSet = RegistryReadBoolean("Is3D", &is3D);
		if (is3DOptionSet)
		{
			if (mAutoEnable3D)
			{
				mAutoEnable3D = false;
				mTest3D = true;
			}

			if (is3D)
				mTest3D = true;

			mDDInterface->mIs3D = is3D;
		}
	}

	int aResult = InitDDInterface();

	if (mDDInterface->mD3DTester!=NULL && mDDInterface->mD3DTester->ResultsChanged())
		RegistryEraseValue("Is3D");

	if ((mIsWindowed) && (aResult == DDInterface::RESULT_INVALID_COLORDEPTH))
	{
		if (mForceWindowed)
		{
			Popup(GetString("PLEASE_SET_COLOR_DEPTH", _S("Please set your desktop color depth to 16 bit.")));
			DoExit(1);
		}
		else
		{
			mForceFullscreen = true;
			SwitchScreenMode(false);
		}
		return;
	}
	else if ((!mIsWindowed) &&
		((aResult == DDInterface::RESULT_EXCLUSIVE_FAIL) ||
		 (aResult == DDInterface::RESULT_DISPCHANGE_FAIL)))
	{
	     mForceWindowed = true;
		 SwitchScreenMode(true);
	}
	else if (aResult == DDInterface::RESULT_3D_FAIL)
	{
		Set3DAcclerated(false);
		return;
	}
	else if (aResult != DDInterface::RESULT_OK)
	{
		if (Is3DAccelerated())
		{
			Set3DAcclerated(false);
			return;
		}
		else
		{
			Popup(GetString("FAILED_INIT_DIRECTDRAW", _S("Failed to initialize DirectDraw: ")) + StringToSexierString(DDInterface::ResultToString(aResult) + " " + mDDInterface->mErrorString));
			DoExit(1);
		}
	}

	if (mIsWindowed && !mFullScreenWindow)
	{
		const int widthIndex = mResolutionMode % Base_mNumWidths;
		const int heightIndex = mResolutionMode / Base_mNumWidths;

		int adjustedWidth = mPreferredWIDTH != -1 ? mPreferredWIDTH : Base_mWidths[widthIndex];
		int adjustedHeight = mPreferredHEIGHT != -1 ? mPreferredHEIGHT : Base_mHeights[heightIndex];

		int originWidth = adjustedWidth;
		int originHeight = adjustedHeight;

		const float WRatio = Base_mWidths[widthIndex] / (float)Base_mHeights[heightIndex];
		const float HRatio = Base_mHeights[heightIndex] / (float)Base_mWidths[widthIndex];

		if (originWidth >= originHeight * WRatio) 
		{
			adjustedWidth = (int)(originHeight * WRatio);
		}
		else if (originHeight >= originWidth * HRatio) 
		{
			adjustedHeight = (int)(originWidth * HRatio);
		}

		gSexierAppBase->mDDInterface->mPresentationRect.mWidth = adjustedWidth;
		gSexierAppBase->mDDInterface->mPresentationRect.mHeight = adjustedHeight;
		gSexierAppBase->mDDInterface->mPresentationRect.mX = (originWidth - adjustedWidth) / 2;
		gSexierAppBase->mDDInterface->mPresentationRect.mY = (originHeight - adjustedHeight) / 2;

		gSexierAppBase->mScreenBounds.mX = (gSexierAppBase->mWidth - gSexierAppBase->mDDInterface->mWidth) / 2;
		gSexierAppBase->mScreenBounds.mY = (gSexierAppBase->mHeight - gSexierAppBase->mDDInterface->mHeight) / 2;
		gSexierAppBase->mScreenBounds.mWidth = gSexierAppBase->mDDInterface->mWidth;
		gSexierAppBase->mScreenBounds.mHeight = gSexierAppBase->mDDInterface->mHeight;

		gSexierAppBase->mWidgetManager->Resize(gSexierAppBase->mScreenBounds, gSexierAppBase->mDDInterface->mPresentationRect);

		                                       
            
                                            

                 
                         

                                                     
                                   
                           
                                      
               
                

                         
	}

	bool isActive = mActive;
	mActive = GetActiveWindow() == mHWnd;

	mPhysMinimized = false;
	if (mMinimized)
	{
		if (mMuteOnLostFocus)
			Unmute(true);

		mMinimized = false;
		isActive = mActive;                                                    
		RehupFocus();
	}
	
	if (isActive != mActive)
		RehupFocus();

	ReInitImages();

	mWidgetManager->mImage = mDDInterface->GetScreenImage();
	mWidgetManager->MarkAllDirty();

	SetTimer(mHWnd, 100, mFrameTime, NULL);
#else
    throw std::logic_error("Linux requires the OpenFL hosted MakeWindow override");
#endif
}

void SexierAppBase::DeleteNativeImageData()
{
	MemoryImageSet::iterator anItr = mMemoryImageSet.begin();
	while (anItr != mMemoryImageSet.end())
	{
		MemoryImage* aMemoryImage = *anItr;		
		aMemoryImage->DeleteNativeData();			
		++anItr;
	}
}

void SexierAppBase::DeleteExtraImageData()
{
	AutoCrit anAutoCrit(mDDInterface->mCritSect);
	MemoryImageSet::iterator anItr = mMemoryImageSet.begin();
	while (anItr != mMemoryImageSet.end())
	{
		MemoryImage* aMemoryImage = *anItr;
		aMemoryImage->DeleteExtraBuffers();
		++anItr;
	}
}

void SexierAppBase::ReInitImages()
{
	MemoryImageSet::iterator anItr = mMemoryImageSet.begin();
	while (anItr != mMemoryImageSet.end())
	{
		MemoryImage* aMemoryImage = *anItr;				
		aMemoryImage->ReInit();
		++anItr;
	}
}


void SexierAppBase::LoadingThreadProc()
{
}

void SexierAppBase::LoadingThreadCompleted()
{
}

void SexierAppBase::LoadingThreadProcStub(void *theArg)
{
	SexierAppBase* aSexierApp = (SexierAppBase*) theArg;
	
	aSexierApp->LoadingThreadProc();		

	char aStr[256];
	sprintf(aStr, "Resource Loading Time: %d\r\n", (GetTickCount() - aSexierApp->mTimeLoaded));
	TodTrace(aStr);

	aSexierApp->mLoadingThreadCompleted = true;
}

void SexierAppBase::StartLoadingThread()
{	
	if (!mLoadingThreadStarted)
	{
		mYieldMainThread = true; 
#ifdef _WIN32
		::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
#endif		
		mLoadingThreadStarted = true;
		LoadingThreadProcStub(this);                                                       
	}
}
void SexierAppBase::CursorThreadProc()
{
#ifdef _WIN32
	::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

	POINT aLastCursorPos = {0, 0};
	int aLastDrawCount = 0;

	while (!mShutdown)
	{
                        
                                       

		POINT aCursorPos;

		if (mPlayingDemoBuffer)
		{
			aCursorPos.x = mLastDemoMouseX;
			aCursorPos.y = mLastDemoMouseY;
		}
		else
		{
			::GetCursorPos(&aCursorPos);
			::ScreenToClient(mHWnd, &aCursorPos);
		}

		if (aLastDrawCount != mDrawCount)
		{
			                                                                   
			aLastCursorPos.x = mDDInterface->mCursorX;
			aLastCursorPos.y = mDDInterface->mCursorY;
		}

		if ((aCursorPos.x != aLastCursorPos.x) ||
			(aCursorPos.y != aLastCursorPos.y))
		{	
			DWORD aTimeNow = timeGetTime();
			if (aTimeNow - mNextDrawTick > mDDInterface->mMillisecondsPerFrame + 5)
			{
				                                                                             
				mDDInterface->SetCursorPos(aCursorPos.x, aCursorPos.y);
				aLastCursorPos = aCursorPos;
			}
			else
			{
				                                                        
				mDDInterface->mNextCursorX = aCursorPos.x;
				mDDInterface->mNextCursorY = aCursorPos.y;
			}			
		}		

		Sleep(10);
	}
	
	mCursorThreadRunning = false;
#else
    mCursorThreadRunning = false;
#endif
}

void SexierAppBase::CursorThreadProcStub(void *theArg)
{
#ifdef _WIN32
	CoInitialize(NULL);
	SexierAppBase* aSexierApp = (SexierAppBase*) theArg;
	aSexierApp->CursorThreadProc();
#else
    static_cast<SexierAppBase*>(theArg)->CursorThreadProc();
#endif
}

void SexierAppBase::StartCursorThread()
{
#ifdef _WIN32
	if (!mCursorThreadRunning)
	{
		mCursorThreadRunning = true;
		::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
		_beginthread(CursorThreadProcStub, 0, this);
	}
#else
    mCursorThreadRunning = false;
#endif
}

void SexierAppBase::SwitchScreenMode(bool wantWindowed, bool is3d, bool force)
{
#ifdef _WIN32
	if (mForceFullscreen)
		wantWindowed = false;

	if (mIsWindowed == wantWindowed && !force)
	{
		Set3DAcclerated(is3d);
		return;
	}

	                                 
	Set3DAcclerated(is3d,false);

	                                                               
	                                                               
	                                                            
	                         
	                       

	mIsWindowed = wantWindowed;	

	MakeWindow();
	
	                                                               
	                                  
	if (!mIsOpeningURL)
	{
		::ShowWindow(mHWnd, SW_NORMAL);
		::SetForegroundWindow(mHWnd);
	}
	else
	{
		                                
		::ShowWindow(mHWnd, SW_SHOWNOACTIVATE);
	}

	if (mSoundManager!=NULL)
	{
		mSoundManager->SetCooperativeWindow(mHWnd,mIsWindowed);
	}	

	mLastTime = timeGetTime();
#else
    mIsWindowed = mIsPhysWindowed = true;
    mLastTime = timeGetTime();
    if (mWidgetManager) mWidgetManager->MarkAllDirty();
#endif
}

void SexierAppBase::SwitchScreenMode(bool wantWindowed)
{
	SwitchScreenMode(wantWindowed, Is3DAccelerated());
}

void SexierAppBase::SwitchScreenMode()
{
	SwitchScreenMode(mIsWindowed, Is3DAccelerated(), true);
}

void SexierAppBase::SetAlphaDisabled(bool isDisabled)
{
#ifdef _WIN32
	if (mAlphaDisabled != isDisabled)
	{
		mAlphaDisabled = isDisabled;
		mDDInterface->SetVideoOnlyDraw(mAlphaDisabled);		
		mWidgetManager->mImage = mDDInterface->GetScreenImage();
		mWidgetManager->MarkAllDirty();
	}
#else
    mAlphaDisabled = isDisabled;
    if (mWidgetManager) mWidgetManager->MarkAllDirty();
#endif
}

void SexierAppBase::EnforceCursor()
{
#ifdef _WIN32
	bool wantSysCursor = true;

	if (mDDInterface == NULL)
		return;

	if ((mSEHOccured) || (!mMouseIn))
	{
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
		
		if (mDDInterface->SetCursorImage(NULL))
			mCustomCursorDirty = true;
	}
	else
	{
		LRESULT hitTest = SendMessage(mHWnd, WM_NCHITTEST, 0, MAKELPARAM(GET_X_LPARAM(GetMessagePos()), GET_Y_LPARAM(GetMessagePos())));
		if (hitTest != HTCLIENT)
			return;

		if ((mCursorImages[mCursorNum] == NULL) || 
			((!mPlayingDemoBuffer) && (!mCustomCursorsEnabled) && (mCursorNum != CURSOR_CUSTOM)))
		{
			if (mOverrideCursor != NULL)
				::SetCursor(mOverrideCursor);
			else if (mCursorNum == CURSOR_POINTER)
				::SetCursor(::LoadCursor(NULL, IDC_ARROW));
			else if (mCursorNum == CURSOR_HAND)
				::SetCursor(mHandCursor);
			else if (mCursorNum == CURSOR_TEXT)
				::SetCursor(::LoadCursor(NULL, IDC_IBEAM));
			else if (mCursorNum == CURSOR_DRAGGING)
				::SetCursor(mDraggingCursor);
			else if (mCursorNum == CURSOR_CIRCLE_SLASH)
				::SetCursor(::LoadCursor(NULL, IDC_NO));
			else if (mCursorNum == CURSOR_SIZEALL)
				::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			else if (mCursorNum == CURSOR_SIZENESW)
				::SetCursor(::LoadCursor(NULL, IDC_SIZENESW));
			else if (mCursorNum == CURSOR_SIZENS)
				::SetCursor(::LoadCursor(NULL, IDC_SIZENS));
			else if (mCursorNum == CURSOR_SIZENWSE)
				::SetCursor(::LoadCursor(NULL, IDC_SIZENWSE));
			else if (mCursorNum == CURSOR_SIZEWE)
				::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
			else if (mCursorNum == CURSOR_WAIT)
				::SetCursor(::LoadCursor(NULL, IDC_WAIT));
			else if (mCursorNum == CURSOR_CUSTOM) 
				::SetCursor(NULL);                                   
			else if (mCursorNum == CURSOR_NONE)
				::SetCursor(NULL);			
			else
				::SetCursor(::LoadCursor(NULL, IDC_ARROW));

			if (mDDInterface->SetCursorImage(NULL))
				mCustomCursorDirty = true;
		}
		else
		{
			if (mDDInterface->SetCursorImage(mCursorImages[mCursorNum]))
				mCustomCursorDirty = true;

			if (!mPlayingDemoBuffer)
			{
				::SetCursor(NULL);
			}
			else
			{
				                                                                      

				POINT aULCorner = {0, 0};
				::ClientToScreen(mHWnd, &aULCorner);

				POINT aBRCorner = {mWidth, mHeight};
				::ClientToScreen(mHWnd, &aBRCorner);

				POINT aPoint;
				::GetCursorPos(&aPoint);

				RECT aWindowRect;
				::GetWindowRect(mHWnd, &aWindowRect);

				const bool LEFT = aPoint.x == aWindowRect.left + 5 &&
					aPoint.y >= aWindowRect.top && aPoint.y <= aWindowRect.bottom;
				const bool RIGHT = aPoint.x == aWindowRect.right - 5 &&
					aPoint.y >= aWindowRect.top && aPoint.y <= aWindowRect.bottom;

				const bool UP = aPoint.y == aWindowRect.top + 5 &&
					aPoint.x >= aWindowRect.left && aPoint.x <= aWindowRect.right;
				const bool DOWN = aPoint.y == aWindowRect.bottom - 5 &&
					aPoint.x >= aWindowRect.left && aPoint.x <= aWindowRect.right;

				if (LEFT || RIGHT || UP || DOWN)
				{

				}
				else
				{
					if ((aPoint.x >= aULCorner.x) && (aPoint.y >= aULCorner.y) &&
						(aPoint.x < aBRCorner.x) && (aPoint.y < aBRCorner.y))
					{
						::SetCursor(::LoadCursor(NULL, IDC_NO));
					}
					else
					{
						::SetCursor(::LoadCursor(NULL, IDC_ARROW));
					}
				}
			}

			wantSysCursor = false;
		}
	}

	if (wantSysCursor != mSysCursor)
	{
		mSysCursor = wantSysCursor;

		                                                                 
                            
                              
	}
#else
#endif
}

void SexierAppBase::ProcessSafeDeleteList()
{
	MTAutoDisallowRand aDisallowRand;

	WidgetSafeDeleteList::iterator anItr = mSafeDeleteList.begin();
	while (anItr != mSafeDeleteList.end())
	{
		WidgetSafeDeleteInfo* aWidgetSafeDeleteInfo = &(*anItr);
		if (mUpdateAppDepth <= aWidgetSafeDeleteInfo->mUpdateAppDepth) 
		{
			delete aWidgetSafeDeleteInfo->mWidget;
			anItr = mSafeDeleteList.erase(anItr);
		}
		else
			++anItr;
	}	
}

void SexierAppBase::UpdateFTimeAcc()
{
	DWORD aCurTime = timeGetTime();

	if (mLastTimeCheck != 0)
	{				
		int aDeltaTime = aCurTime - mLastTimeCheck;		

		mUpdateFTimeAcc = pvz_min(mUpdateFTimeAcc + aDeltaTime, 200.0);

		if (mRelaxUpdateBacklogCount > 0)				
			mRelaxUpdateBacklogCount = pvz_max(mRelaxUpdateBacklogCount - aDeltaTime, 0);				
	}

	mLastTimeCheck = aCurTime;
}

                    
                       

bool SexierAppBase::Process(bool allowSleep)
{
	                                  
                                    
  
                                                                        
                        
                
    

	if (mLoadingFailed)
		Shutdown();
	
	bool isVSynched = (!mPlayingDemoBuffer) && (mVSyncUpdates) && (!mLastDrawWasEmpty) && (!mVSyncBroken) &&
		((!mIsPhysWindowed) || (mIsPhysWindowed && mWaitForVSync && !mSoftVSyncWait));
	double aFrameFTime;
	double anUpdatesPerUpdateF;

	if (mVSyncUpdates)
	{
		aFrameFTime = (1000.0 / mSyncRefreshRate) / mUpdateMultiplier;
		anUpdatesPerUpdateF = (float) (1000.0 / (mFrameTime * mSyncRefreshRate));
	}
	else
	{
		aFrameFTime = mFrameTime / mUpdateMultiplier;
		anUpdatesPerUpdateF = 1.0;
	}

	                              
	if (mPlayingDemoBuffer)
	{
		if (mUpdateCount < mFastForwardToUpdateNum || mFastForwardToMarker)
		{
			if (!mDemoMute && !mFastForwardStep)
			{
				mDemoMute = true;
				Mute(true);
			}

			static DWORD aTick = GetTickCount();
			while (mUpdateCount < mFastForwardToUpdateNum || mFastForwardToMarker)
			{
				ClearUpdateBacklog();
				int aLastUpdateCount = mUpdateCount;
								
				                             
				                                                                          
				
				bool hadRealUpdate = DoUpdateFrames();

				if (hadRealUpdate)
				{					
					mPendingUpdatesAcc += anUpdatesPerUpdateF;
					mPendingUpdatesAcc -= 1.0;
					ProcessSafeDeleteList();

					                            
					while (mPendingUpdatesAcc >= 1.0)
					{						
						                                                          
						ProcessDemo();												

						bool hasRealUpdate = DoUpdateFrames();
						DBG_ASSERTE(hasRealUpdate);

						if (!hasRealUpdate)
							break;
												
						ProcessSafeDeleteList();
						mPendingUpdatesAcc -= 1.0;
					}
										
					DoUpdateFramesF((float) anUpdatesPerUpdateF);					
					ProcessSafeDeleteList();
				}

				                                                                              

				                                                         
				                                             
				if (aLastUpdateCount == mUpdateCount)
					return true;

				DWORD aNewTick = GetTickCount();
				if (aNewTick - aTick >= 1000 || mFastForwardStep)                         
				{
					mFastForwardStep = false;
					aTick = GetTickCount();
					DrawDirtyStuff();			
					return true;
				}
			}
		}

		if (mDemoMute)
		{
			mDemoMute = false;
			mSoundManager->StopAllSounds();
			Unmute(true);
		}
	}

	                             
	if ((!mPaused) && (mUpdateMultiplier > 0))
	{
		ulong aStartTime = timeGetTime();
		
		ulong aCurTime = aStartTime;		
		int aCumSleepTime = 0;
		
		                                                                          
		
		if (!isVSynched)		
			UpdateFTimeAcc();					

		                                                                 
		                                                             
		                                                                 
		
		bool didUpdate = false;
		
		if (mUpdateAppState == UPDATESTATE_PROCESS_1)
		{
			if ((++mNonDrawCount < (int) ceil(10*mUpdateMultiplier)) || (!mLoaded))
			{
				bool doUpdate = false;
				
				if (isVSynched)
				{
					                                                                         
					doUpdate = (!mHasPendingDraw) || (mUpdateFTimeAcc >= (int) (aFrameFTime * 0.75));
				}
				else if (mUpdateFTimeAcc >= aFrameFTime)
				{
					doUpdate = true;
				}

				if (doUpdate)
				{
					                                                                   
					                                                                           
					if ((!mPlayingDemoBuffer) && (mUpdateMultiplier == 1.0))
					{
						mVSyncBrokenTestUpdates++;
						if (mVSyncBrokenTestUpdates >= (DWORD) ((1000+mFrameTime-1)/mFrameTime))
						{
							                                                               
							if (aStartTime - mVSyncBrokenTestStartTick <= 800)
							{
								                                                              
								                           
								mVSyncBrokenCount++;
								if (mVSyncBrokenCount >= 3)
									mVSyncBroken = true;
							}
							else
								mVSyncBrokenCount = 0;

							mVSyncBrokenTestStartTick = aStartTime;
							mVSyncBrokenTestUpdates = 0;
						}
					}
					
					bool hadRealUpdate = DoUpdateFrames();
					if (hadRealUpdate)
						mUpdateAppState = UPDATESTATE_PROCESS_2;					

					mHasPendingDraw = true;
					didUpdate = true;
				}
			}
		}
		else if (mUpdateAppState == UPDATESTATE_PROCESS_2)
		{
			mUpdateAppState = UPDATESTATE_PROCESS_DONE;
			
			mPendingUpdatesAcc += anUpdatesPerUpdateF;

			mPendingUpdatesAcc -= 1.0;
			ProcessSafeDeleteList();

			                            
			while (mPendingUpdatesAcc >= 1.0)
			{	
				                                                          
				ProcessDemo();												

				++mNonDrawCount;
				bool hasRealUpdate = DoUpdateFrames();
				DBG_ASSERTE(hasRealUpdate);

				if (!hasRealUpdate)
					break;
										
				ProcessSafeDeleteList();
				mPendingUpdatesAcc -= 1.0;
			}					

			              
			DoUpdateFramesF((float) anUpdatesPerUpdateF);
			ProcessSafeDeleteList();		
		
			                                        
			                                                                      
			                                                                         
			                                                                    
			           
			if (isVSynched)
				mUpdateFTimeAcc = pvz_max(mUpdateFTimeAcc - aFrameFTime - 0.2f, 0.0);
			else
				mUpdateFTimeAcc -= aFrameFTime;

			if (mRelaxUpdateBacklogCount > 0)
				mUpdateFTimeAcc = 0;

			didUpdate = true;
		}
		
		if (!didUpdate)
		{			
			mUpdateAppState = UPDATESTATE_PROCESS_DONE;

			mNonDrawCount = 0;
			
			if (mHasPendingDraw)
			{
				DrawDirtyStuff();
			}
			else
			{
				                                                                   
				int aTimeToNextFrame = (int) (aFrameFTime - mUpdateFTimeAcc);
				if (aTimeToNextFrame > 0)
				{
					if (!allowSleep)
						return false;

					                                  
					++mSleepCount;
					Sleep(aTimeToNextFrame);

					aCumSleepTime += aTimeToNextFrame;					
				}
			}
		}

		if (mYieldMainThread)
		{
			                                                                            
			                            

			ulong anEndTime = timeGetTime();
			int anElapsedTime = (anEndTime - aStartTime) - aCumSleepTime;
			int aLoadingYieldSleepTime = pvz_min(250, (anElapsedTime * 2) - aCumSleepTime);

			if (aLoadingYieldSleepTime >= 0)
			{
				if (!allowSleep)
					return false;

				Sleep(aLoadingYieldSleepTime);
			}
		}
	}

	ProcessSafeDeleteList();	
	return true;
}

                                
 
                        
                            
  
                                        
                               
                      
          
  

                   
    
          
                                                                    
   
                          
                         
   

                  
                            

                                                    
          

                 
   
              
             
     
  
   

void SexierAppBase::DoMainLoop()
{
	while (!mShutdown)
	{
		if (mExitToTop)
			mExitToTop = false;
		UpdateApp();
	}
}

bool SexierAppBase::UpdateAppStep(bool* updated)
{
	if (updated != NULL)
		*updated = false;

	if (mExitToTop)
		return false;

	if (mUpdateAppState == UPDATESTATE_PROCESS_DONE)
		mUpdateAppState = UPDATESTATE_MESSAGES;

	mUpdateAppDepth++;

	                                                                           
	                                                                   
	if (mUpdateAppState == UPDATESTATE_MESSAGES)
	{		
		#ifdef _WIN32
		MSG msg;
		while ((PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) && (!mShutdown))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		#endif

		ProcessDemo();
		if (!ProcessDeferredMessages(true))
		{			
			mUpdateAppState = UPDATESTATE_PROCESS_1;
		}
	}
	else
	{
		                                  
		if (mStepMode)
		{
			if (mStepMode==2)
			{
				Sleep(mFrameTime);
				mUpdateAppState = UPDATESTATE_PROCESS_DONE;                                      
			}
			else
			{
				mStepMode = 2;
				DoUpdateFrames();
				DoUpdateFramesF(1.0f);
				DrawDirtyStuff();
			}
		}
		else
		{
			int anOldUpdateCnt = mUpdateCount;
			Process();		
			if (updated != NULL)
				*updated = mUpdateCount != anOldUpdateCnt;			
		}
	}

	mUpdateAppDepth--;

	return true;
}

bool SexierAppBase::UpdateApp()
{
	bool updated;
	for (;;)
	{
		if (!UpdateAppStep(&updated))
			return false;
		if (updated)
			return true;
	}
}

int SexierAppBase::InitDDInterface()
{
#ifdef _WIN32
	PreDDInterfaceInitHook();
	DeleteNativeImageData();
	int aResult = mDDInterface->Init(mHWnd, mIsPhysWindowed);
	DemoSyncRefreshRate();
	if ( DDInterface::RESULT_OK == aResult )
	{
		if (mIsWindowed && !mFullScreenWindow)
		{
			const int widthIndex = mResolutionMode % Base_mNumWidths;
			const int heightIndex = mResolutionMode / Base_mNumWidths;

			int aWidth = mIsWindowed && !mFullScreenWindow && mPreferredWIDTH != -1 ? mPreferredWIDTH : Base_mWidths[widthIndex];
			int aHeight = mIsWindowed && !mFullScreenWindow && mPreferredHEIGHT != -1 ? mPreferredHEIGHT : Base_mHeights[heightIndex];

			int adjustedWidth = aWidth;
			int adjustedHeight = aHeight;

			const float WRatio = Base_mWidths[widthIndex] / (float)Base_mHeights[heightIndex];
			const float HRatio = Base_mHeights[heightIndex] / (float)Base_mWidths[widthIndex];

			if (aWidth >= aHeight * WRatio)
			{
				adjustedWidth = (int)(aHeight * WRatio);
			}
			else if (aHeight >= aWidth * HRatio)
			{
				adjustedHeight = (int)(aWidth * HRatio);
			}

			mDDInterface->mPresentationRect.mWidth = adjustedWidth;
			mDDInterface->mPresentationRect.mHeight = adjustedHeight;
			mDDInterface->mPresentationRect.mX = (aWidth - adjustedWidth) / 2;
			mDDInterface->mPresentationRect.mY = (aHeight - adjustedHeight) / 2;
		}
		
		mScreenBounds.mX = ( mWidth - mDDInterface->mWidth ) / 2;
		mScreenBounds.mY = ( mHeight - mDDInterface->mHeight ) / 2;
		mScreenBounds.mWidth = mDDInterface->mWidth;
		mScreenBounds.mHeight = mDDInterface->mHeight;
		mWidgetManager->Resize(mScreenBounds, mDDInterface->mPresentationRect);
		PostDDInterfaceInitHook();
	}
	gLawnApp->gBoardBounds = Rect{0, 0, mDDInterface->mWidth, mDDInterface->mHeight};
	return aResult;
#else
    if (!mDDInterface || !mDDInterface->GetScreenImage()) return 1;
    PreDDInterfaceInitHook();
    mScreenBounds = Rect(0, 0, mDDInterface->mWidth, mDDInterface->mHeight);
    mWidgetManager->Resize(mScreenBounds, mDDInterface->mPresentationRect);
    mWidgetManager->mImage = mDDInterface->GetScreenImage();
    DemoSyncRefreshRate();
    PostDDInterfaceInitHook();
    gLawnApp->gBoardBounds = mScreenBounds;
    return 0;
#endif
}

void SexierAppBase::PreTerminate()
{
}

void SexierAppBase::Start()
{
#ifdef _WIN32
	if (mShutdown)
		return;

	StartCursorThread();

	if (mAutoStartLoadingThread)
		StartLoadingThread();

	::ShowWindow(mHWnd, SW_SHOW);	
	::SetFocus(mHWnd);

	timeBeginPeriod(1);

	int aCount = 0;
	int aSleepCount = 0;

	DWORD aStartTime = timeGetTime();		

	mRunning = true;
	mLastTime = aStartTime;
	mLastUserInputTick = aStartTime;
	mLastTimerTime = aStartTime;

	DoMainLoop();
	ProcessSafeDeleteList();

	mRunning = false;

	WaitForLoadingThread();

	char aString[256];
	sprintf(aString, "Seconds       = %g\r\n", (timeGetTime() - aStartTime) / 1000.0);
	TodTrace(aString);
	sprintf(aString, "Count         = %d\r\n", aCount);
	TodTrace(aString);
	sprintf(aString, "Sleep Count   = %d\r\n", mSleepCount);
	TodTrace(aString);
	sprintf(aString, "Update Count  = %d\r\n", mUpdateCount);
	TodTrace(aString);
	sprintf(aString, "Draw Count    = %d\r\n", mDrawCount);
	TodTrace(aString);
	sprintf(aString, "Draw Time     = %d\r\n", mDrawTime);
	TodTrace(aString);
	sprintf(aString, "Screen Blt    = %d\r\n", mScreenBltTime);
	TodTrace(aString);
	if (mDrawTime+mScreenBltTime > 0)
	{
		sprintf(aString, "Avg FPS       = %d\r\n", (mDrawCount*1000)/(mDrawTime+mScreenBltTime));
		TodTrace(aString);
	}

	timeEndPeriod(1);	

	PreTerminate();

	WriteToRegistry();
#else
    throw std::logic_error("Linux application updates must be driven by the OpenFL host");
#endif
}

bool SexierAppBase::CheckSignature(const Buffer& theBuffer, const SexierString& theFileName)
{
	                                            
	return false;
}

bool SexierAppBase::LoadProperties(const SexierString& theFileName, bool required, bool checkSig)
{
	Buffer aBuffer;
	if (!ReadBufferFromFile(theFileName, &aBuffer))
	{
		if (!required)
			return true;
		else
		{
			Popup(GetString("UNABLE_OPEN_PROPERTIES", _S("Unable to open properties file ")) + theFileName);
			return false;
		}
	}
	if (checkSig)
	{
		if (!CheckSignature(aBuffer, theFileName))
		{
			Popup(GetString("PROPERTIES_SIG_FAILED", _S("Signature check failed on ")) + theFileName + _S("'"));
			return false;
		}
	}

	PropertiesParser aPropertiesParser(this);

	                                         
		if (!aPropertiesParser.ParsePropertiesBuffer(aBuffer))
		{
			Popup(aPropertiesParser.GetErrorText());		
			return false;
		}
		else
			return true;
}

bool SexierAppBase::LoadProperties()
{
	                                         
	return LoadProperties("properties\\default.xml", true, false);
}

void SexierAppBase::LoadResourceManifest()
{
	if (!mResourceManager->ParseResourcesFile("properties\\resources.xml"))
		ShowResourceError(true);
}

void SexierAppBase::ShowResourceError(bool doExit)
{
	Popup(mResourceManager->GetErrorText());	
	if (doExit)
		DoExit(0);
	}

bool SexierAppBase::GetBoolean(const std::string& theId)
{
	StringBoolMap::iterator anItr = mBoolProperties.find(theId);
	DBG_ASSERTE(anItr != mBoolProperties.end());
	
	if (anItr != mBoolProperties.end())	
		return anItr->second;
	else
		return false;
}

bool SexierAppBase::GetBoolean(const std::string& theId, bool theDefault)
{
	StringBoolMap::iterator anItr = mBoolProperties.find(theId);	
	
	if (anItr != mBoolProperties.end())	
		return anItr->second;
	else
		return theDefault;	
}

int SexierAppBase::GetInteger(const std::string& theId)
{
	StringIntMap::iterator anItr = mIntProperties.find(theId);
	DBG_ASSERTE(anItr != mIntProperties.end());
	
	if (anItr != mIntProperties.end())	
		return anItr->second;
	else
		return false;
}

int SexierAppBase::GetInteger(const std::string& theId, int theDefault)
{
	StringIntMap::iterator anItr = mIntProperties.find(theId);	
	
	if (anItr != mIntProperties.end())	
		return anItr->second;
	else
		return theDefault;	
}

double SexierAppBase::GetDouble(const std::string& theId)
{
	StringDoubleMap::iterator anItr = mDoubleProperties.find(theId);
	DBG_ASSERTE(anItr != mDoubleProperties.end());
	
	if (anItr != mDoubleProperties.end())	
		return anItr->second;
	else
		return false;
}

double SexierAppBase::GetDouble(const std::string& theId, double theDefault)
{
	StringDoubleMap::iterator anItr = mDoubleProperties.find(theId);	
	
	if (anItr != mDoubleProperties.end())	
		return anItr->second;
	else
		return theDefault;	
}

SexierString SexierAppBase::GetString(const std::string& theId)
{
	StringWStringMap::iterator anItr = mStringProperties.find(theId);
	DBG_ASSERTE(anItr != mStringProperties.end());
	
	if (anItr != mStringProperties.end())	
		return WStringToSexierString(anItr->second);
	else
		return _S("");
}

SexierString SexierAppBase::GetString(const std::string& theId, const SexierString& theDefault)
{
	StringWStringMap::iterator anItr = mStringProperties.find(theId);	
	
	if (anItr != mStringProperties.end())	
		return WStringToSexierString(anItr->second);
	else
		return theDefault;	
}

StringVector SexierAppBase::GetStringVector(const std::string& theId)
{
	StringStringVectorMap::iterator anItr = mStringVectorProperties.find(theId);
	DBG_ASSERTE(anItr != mStringVectorProperties.end());
	
	if (anItr != mStringVectorProperties.end())	
		return anItr->second;
	else
		return StringVector();
}

void SexierAppBase::SetString(const std::string& theId, const std::wstring& theValue)
{
	std::pair<StringWStringMap::iterator, bool> aPair = mStringProperties.insert(StringWStringMap::value_type(theId, theValue));
	if (!aPair.second)                          
		aPair.first->second = theValue;
}


void SexierAppBase::SetBoolean(const std::string& theId, bool theValue)
{
	std::pair<StringBoolMap::iterator, bool> aPair = mBoolProperties.insert(StringBoolMap::value_type(theId, theValue));
	if (!aPair.second)                          
		aPair.first->second = theValue;
}

void SexierAppBase::SetInteger(const std::string& theId, int theValue)
{
	std::pair<StringIntMap::iterator, bool> aPair = mIntProperties.insert(StringIntMap::value_type(theId, theValue));
	if (!aPair.second)                          
		aPair.first->second = theValue;
}

void SexierAppBase::SetDouble(const std::string& theId, double theValue)
{
	std::pair<StringDoubleMap::iterator, bool> aPair = mDoubleProperties.insert(StringDoubleMap::value_type(theId, theValue));
	if (!aPair.second)                          
		aPair.first->second = theValue;
}

void SexierAppBase::DoParseCmdLine()
{
#ifdef _WIN32

	char* aCmdLine = GetCommandLineA();	
	char* aCmdLinePtr = aCmdLine;
	if (aCmdLinePtr[0] == '"')
	{
		aCmdLinePtr = strchr(aCmdLinePtr + 1, '"');
		if (aCmdLinePtr != NULL)
			aCmdLinePtr++;
	}
	
	if (aCmdLinePtr != NULL)
	{
		aCmdLinePtr = strchr(aCmdLinePtr, ' ');
		if (aCmdLinePtr != NULL)
			ParseCmdLine(aCmdLinePtr+1);	
	}

#endif

	mCmdLineParsed = true;
}

void SexierAppBase::ParseCmdLine(const std::string& theCmdLine)
{
	                                                         
	                                                                                                
	std::string aCurParamName;
	std::string aCurParamValue;

	int aSpacePos = 0;
	bool inQuote = false;
	bool onValue = false;

	for (int i = 0; i < (int) theCmdLine.length(); i++)
	{
		char c = theCmdLine[i];
		bool atEnd = false;
		
		if (c == '"')
		{
			inQuote = !inQuote;

			if (!inQuote)
				atEnd = true;
		}
		else if ((c == ' ') && (!inQuote))
			atEnd = true;
		else if (c == '=')
			onValue = true;
		else if (onValue)
			aCurParamValue += c;
		else
			aCurParamName += c;
		
		if (i == theCmdLine.length() - 1)
			atEnd = true;
		
		if (atEnd && !aCurParamName.empty())
		{
			HandleCmdLineParam(aCurParamName, aCurParamValue);
			aCurParamName = "";
			aCurParamValue = "";
			onValue = false;
		}	
	}
}

static int GetMaxDemoFileNum(const std::string& theDemoPrefix, int theMaxToKeep, bool doErase)
{
#ifndef _WIN32
	return LinuxAppLifecycle::MaxDemoNumber(LinuxAppLifecycle::DemoPath(GetAppDataFolder(), theDemoPrefix), theMaxToKeep, doErase);
#else

	WIN32_FIND_DATAA aData;
	HANDLE aHandle = FindFirstFileA((theDemoPrefix + "*.dmo").c_str(), &aData);
	if (aHandle==INVALID_HANDLE_VALUE)
		return 0;

	typedef std::set<int> IntSet;
	IntSet aSet;

	do {
		int aNum = 0;
		if (sscanf(aData.cFileName,(theDemoPrefix + "%d.dmo").c_str(), &aNum)==1)
			aSet.insert(aNum);

	} while(FindNextFileA(aHandle,&aData));
	FindClose(aHandle);

	IntSet::iterator anItr = aSet.begin();
	if ((int)aSet.size()>theMaxToKeep-1 && doErase)
		DeleteFile(StrFormat((theDemoPrefix + "%d.dmo").c_str(),*anItr).c_str());

	if (aSet.empty())
		return 0;

	anItr = aSet.end();
	--anItr;
	return (*anItr);
#endif
}

void SexierAppBase::HandleCmdLineParam(const std::string& theParamName, const std::string& theParamValue)
{
	const bool aIsPreviewParameter = theParamName.rfind("/p", 0) == 0 || theParamName.rfind("/P", 0) == 0 || !theParamName.empty() && std::all_of(theParamName.begin(), theParamName.end(), ::isdigit);

	if (theParamName == "-play")
	{
		mPlayingDemoBuffer = true;
		mRecordingDemoBuffer = false;
	}
	else 
	if (theParamName == "-recnum")
	{
		int aNum = atoi(theParamValue.c_str());
		if (aNum<=0)
			aNum=5;

#ifndef _WIN32
		if (GetMaxDemoFileNum(mDemoPrefix, aNum, false) == std::numeric_limits<int>::max())
			throw std::runtime_error("Demo numbering exhausted");
#endif
		int aDemoFileNum = GetMaxDemoFileNum(mDemoPrefix, aNum, true) + 1;
		mDemoFileName = SexierStringToString(StrFormat(StringToSexierString(mDemoPrefix + "%d.dmo").c_str(),aDemoFileNum));
#ifndef _WIN32
		mDemoFileName = LinuxAppLifecycle::DemoPath(GetAppDataFolder(), mDemoFileName).string();
#else
		if (mDemoFileName.length() < 2 || (mDemoFileName[1] != ':' && mDemoFileName[2] != '\\'))
		{
			mDemoFileName = GetAppDataFolder() + mDemoFileName;
		}
#endif
		mRecordingDemoBuffer = true;
		mPlayingDemoBuffer = false;
	}
	else if (theParamName == "-playnum")
	{
		int aNum = atoi(theParamValue.c_str())-1;
		if (aNum<0)
			aNum=0;

		int aDemoFileNum = GetMaxDemoFileNum(mDemoPrefix, aNum, false)-aNum;
		mDemoFileName = SexierStringToString(StrFormat(StringToSexierString(mDemoPrefix + "%d.dmo").c_str(),aDemoFileNum));
#ifndef _WIN32
		mDemoFileName = LinuxAppLifecycle::DemoPath(GetAppDataFolder(), mDemoFileName).string();
#endif
		mRecordingDemoBuffer = false;
		mPlayingDemoBuffer = true;
	}
	else if (theParamName == "-record")
	{
		mRecordingDemoBuffer = true;
		mPlayingDemoBuffer = false;
	}
	else if (theParamName == "-demofile")
	{
		mDemoFileName = theParamValue;
#ifndef _WIN32
		mDemoFileName = LinuxAppLifecycle::DemoPath(GetAppDataFolder(), mDemoFileName).string();
#else
		if (mDemoFileName.length() < 2 || (mDemoFileName[1] != ':' && mDemoFileName[2] != '\\'))
		{
			mDemoFileName = GetAppDataFolder() + mDemoFileName;
		}
#endif
	}	
	else if (theParamName == "-crash")
	{
		                     
		char* a = 0;
		*a = '!';		
	}
	else if (theParamName == "-screensaver" || 
		theParamName.rfind("/s") == 0 || theParamName.rfind("/S") == 0 ||
		aIsPreviewParameter ||
		theParamName.rfind("/c") == 0 || theParamName.rfind("/C") == 0)
	{
		mIsScreenSaver = true;
		mNoSoundNeeded = true;
		
		if (aIsPreviewParameter)
		{
			mIsPreviewSaver = true;

			try {
				std::string winCode = theParamName;
				if (theParamName.rfind("/p", 0) == 0 || theParamName.rfind("/P", 0) == 0) {
					winCode = winCode.substr(2);
					size_t nSpace = winCode.find_first_not_of(" \t");
					if (nSpace != std::string::npos)
						winCode = winCode.substr(nSpace);
				}
				                                                       
			}
			catch (...) {}

		}
	}
	else if (theParamName == "-particleeditor")
	{
		mIsParticleEditor = true;
	}
	else if (theParamName == "-changedir")
	{
		mChangeDirTo = theParamValue;
	}
	else
	{
		Popup(GetString("INVALID_COMMANDLINE_PARAM", _S("Invalid command line parameter: ")) + StringToSexierString(theParamName));
		DoExit(0);
	}
}

void SexierAppBase::PreDisplayHook()
{
}

void SexierAppBase::PreDDInterfaceInitHook()
{
}

void SexierAppBase::PostDDInterfaceInitHook()
{
}

bool SexierAppBase::ChangeDirHook(const char *theIntendedPath)
{
	return false;
}

MusicInterface* SexierAppBase::CreateMusicInterface(AppWindow theWindow)
{
	if (mNoSoundNeeded)
		return new MusicInterface;
#ifdef _WIN32
	else if (mWantFMod)
		return new FModMusicInterface(mInvisHWnd);
#endif
	else 
		return new BassMusicInterface(mInvisHWnd);
}

void SexierAppBase::InitPropertiesHook()
{
}

void SexierAppBase::InitHook()
{
}

void SexierAppBase::Init()
{
	mPrimaryThreadId = GetCurrentThreadId();	
	
	if (mShutdown)
		return;

#ifdef _WIN32
	if (                       gDSoundDLL==NULL)
	{
		MessageBox(NULL, 
						GetString(_S("APP_REQUIRES_DIRECTX"), _S("This application requires DirectX to run.  You can get DirectX at http://www.microsoft.com/directx")).c_str(),
						GetString(_S("YOU_NEED_DIRECTX"), _S("You need DirectX")).c_str(), 
						MB_OK | MB_ICONERROR);
		DoExit(0);
	}	

#endif
	InitPropertiesHook();
	ReadFromRegistry();	

#ifdef _WIN32
	if (CheckForVista())
	{
		HMODULE aMod;
		SHGetFolderPathFunc aFunc = (SHGetFolderPathFunc)GetSHGetFolderPath(_S("shell32.dll"), &aMod);
		if (aFunc == NULL || aMod == NULL)
			SHGetFolderPathFunc aFunc = (SHGetFolderPathFunc)GetSHGetFolderPath(_S("shfolder.dll"), &aMod);

		if (aMod != NULL)
		{
			SexierChar aPath[MAX_PATH];
			aFunc(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_CURRENT, aPath);

			SexierString aDataPath = RemoveTrailingSlash(aPath) + _S("\\") + mFullCompanyName + _S("\\") + mProdName;
			SetAppDataFolder(aDataPath + _S("\\"));
			                   
			                            
			if (mDemoFileName.length() < 2 || (mDemoFileName[1] != ':' && mDemoFileName[2] != '\\'))
			{
				mDemoFileName = GetAppDataFolder() + mDemoFileName;
			}

			FreeLibrary(aMod);
		}
	}
	
#endif
	if (!mCmdLineParsed)
		DoParseCmdLine();

	if (IsScreenSaver())	
	{
		mOnlyAllowOneCopyToRun = false;
	}

#ifdef _WIN32
	if(gHInstance==NULL)
		gHInstance = (HINSTANCE)GetModuleHandle(NULL);

#endif
	                   
#ifdef _WIN32
	if (!ChangeDirHook(mChangeDirTo.c_str()))
		sexierchdir(mChangeDirTo.c_str());

	WIN32_FILE_ATTRIBUTE_DATA fileInfo;
#ifdef _ALLOW_RESOURCE_PACKS
	if (GetFileAttributesExA("resourcepack.pak", GetFileExInfoStandard, &fileInfo) != 0)
		gPakInterface->AddPakFile(_S("resourcepack.pak"));
#endif

	if (GetFileAttributesExA("extension.pak", GetFileExInfoStandard, &fileInfo) != 0)
		gPakInterface->AddPakFile(_S("extension.pak"));

	gPakInterface->AddPakFile(_S("dependency.pak"));
	gPakInterface->AddPakFile(_S("main.pak"));

	                                                                 
	mNotifyGameMessage = RegisterWindowMessage((_S("Notify") + mProdName).c_str());

	                                 
	mMutex = CreateMutex(NULL, TRUE, (mProdName + _S("Mutex")).c_str());
	if (::GetLastError() == ERROR_ALREADY_EXISTS)
		HandleGameAlreadyRunning();

#else
	if (mOnlyAllowOneCopyToRun)
		throw std::runtime_error("Linux single-instance enforcement is not implemented");
	if (!ChangeDirHook(mChangeDirTo.c_str()))
		std::filesystem::current_path(mChangeDirTo);
#ifdef _ALLOW_RESOURCE_PACKS
	if (Sexier::FileExists("resourcepack.pak")) gPakInterface->AddPakFile(_S("resourcepack.pak"));
#endif
	if (Sexier::FileExists("extension.pak")) gPakInterface->AddPakFile(_S("extension.pak"));
	gPakInterface->AddPakFile(_S("dependency.pak"));
	gPakInterface->AddPakFile(_S("main.pak"));
#endif

	mRandSeed = GetTickCount();
	SRand(mRandSeed);	

	                              
	if (mPlayingDemoBuffer)
	{
		SexierString anError;
		if (!ReadDemoBuffer(anError))
		{
			mPlayingDemoBuffer = false;
			Popup(anError);
			DoExit(0);
		}
	}

	 
	srand(GetTickCount());

#ifdef _WIN32
	if (CheckFor98Mill())
	{
		mIsWideWindow = false;

		WNDCLASSA wc;
		wc.style = CS_DBLCLKS;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hbrBackground = NULL;
		wc.hCursor = NULL;
		wc.hIcon = ::LoadIconA(gHInstance, "IDI_MAIN_ICON");
		wc.hInstance = gHInstance;
		wc.lpfnWndProc = WindowProc;
		wc.lpszClassName = "MainWindow";
		wc.lpszMenuName = NULL;	
		bool success = RegisterClassA(&wc) != 0;
		DBG_ASSERTE(success);
		
		wc.style = 0;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hbrBackground = NULL;
		wc.hCursor = NULL;
		wc.hIcon = NULL;
		wc.hInstance = gHInstance;
		wc.lpfnWndProc = WindowProc;
		wc.lpszClassName = "InvisWindow";
		wc.lpszMenuName = NULL;	
		success = RegisterClassA(&wc) != 0;
		DBG_ASSERTE(success);

		mInvisHWnd = CreateWindowExA(
				0,
				"InvisWindow",
				SexierStringToStringFast(mTitle).c_str(),
				0,
				0,
				0,
				0,
				0,
				NULL,
				NULL,
				gHInstance,
				0);	
#if defined(_WIN32)
		SetWindowLongPtr(mInvisHWnd, GWLP_USERDATA, (LONG_PTR)this);
#elif defined(_WIN64)
		SetWindowLong(mInvisHWnd, GWL_USERDATA, (LONG) this);
#endif
	}
	else
	{
		mIsWideWindow = sizeof(SexierChar) == sizeof(wchar_t);

		WNDCLASS wc;
		wc.style = CS_DBLCLKS;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hbrBackground = NULL;
		wc.hCursor = NULL;
#ifdef _USE_WIDE_STRING
		wc.hIcon = ::LoadIconW(gHInstance, _S("IDI_MAIN_ICON"));
#else 
		wc.hIcon = ::LoadIconA(gHInstance, "IDI_MAIN_ICON");
#endif
		wc.hInstance = gHInstance;
		wc.lpfnWndProc = WindowProc;
		wc.lpszClassName = _S("MainWindow");
		wc.lpszMenuName = NULL;	
		bool success = RegisterClass(&wc) != 0;
		DBG_ASSERTE(success);
		
		wc.style = 0;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hbrBackground = NULL;
		wc.hCursor = NULL;
		wc.hIcon = NULL;
		wc.hInstance = gHInstance;
		wc.lpfnWndProc = WindowProc;
		wc.lpszClassName = _S("InvisWindow");
		wc.lpszMenuName = NULL;	
		success = RegisterClass(&wc) != 0;
		DBG_ASSERTE(success);

		mInvisHWnd = CreateWindowEx(
				0,
				_S("InvisWindow"),
				mTitle.c_str(),
				0,
				0,
				0,
				0,
				0,
				NULL,
				NULL,
				gHInstance,
				0);	
#if defined(WIN32)
		SetWindowLongPtr(mInvisHWnd, GWLP_USERDATA, (LONG_PTR)this);
#elif defined(WIN64)
		SetWindowLong(mInvisHWnd, GWL_USERDATA, (LONG) this);
#endif
	}
		
	                                                                                                                           
	                                                                                                                                      
		
	                                                                              
	                                                                             
	                                                                                  
	                                                                                   
#endif
	PreDisplayHook();

	mWidgetManager->Resize(Rect(0, 0, mWidth, mHeight), Rect(0, 0, mWidth, mHeight));

	                                                
#ifdef _WIN32
	if (mIsWindowed && !mFullScreenWindow)
	{
		                                                              
		if ((mWidth >= GetSystemMetrics(SM_CXFULLSCREEN)) ||
			(mHeight >= GetSystemMetrics(SM_CYFULLSCREEN)))
		{
			mIsWindowed = false;
			mForceFullscreen = true;
		}
	}

	if (mFullScreenWindow)                                                 
	{
		EnumWindows(ChangeDisplayWindowEnumProc,0);                     
		DEVMODE dm;
		EnumDisplaySettings(NULL, ENUM_CURRENT_SETTINGS, &dm );

		                     
		if (dm.dmPelsWidth!=mWidth || dm.dmPelsHeight!=mHeight || (dm.dmBitsPerPel!=16 && dm.dmBitsPerPel!=32))
		{
			dm.dmPelsWidth = mWidth;
			dm.dmPelsHeight = mHeight;
			dm.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | DM_DISPLAYFREQUENCY;

			if (dm.dmBitsPerPel!=16 && dm.dmBitsPerPel!=32)                                
			{
				dm.dmBitsPerPel = 16;
				dm.dmFields |= DM_BITSPERPEL;
			}

			if (ChangeDisplaySettings(&dm,CDS_FULLSCREEN)!=DISP_CHANGE_SUCCESSFUL)
			{
				mFullScreenWindow = false;
				mIsWindowed = false;
			}
		}
	}

#endif
	MakeWindow();
		
	if (mPlayingDemoBuffer)
	{
		                 
		
		PrepareDemoCommand(true);
		mDemoNeedsCommand = true;
		
		DBG_ASSERTE(!mDemoIsShortCmd);
		DBG_ASSERTE(mDemoCmdNum == DEMO_VIDEO_DATA);

		mIsWindowed = mDemoBuffer.ReadBoolean();
		mSyncRefreshRate = mDemoBuffer.ReadByte();
	}

#ifdef OPENFL_HOST
	pvz_host_trace("BEGIN DirectSound manager setup");
#endif
	if (mSoundManager == NULL)		
#ifdef _WIN32
		mSoundManager = new DSoundManager(mNoSoundNeeded?NULL:mHWnd, mWantFMod);
#else
		mSoundManager = new LinuxSoundManager(mNoSoundNeeded ? 0 : -1);
#endif

	SetSfxVolume(mSfxVolume);
	
#ifdef OPENFL_HOST
	pvz_host_trace("END DirectSound manager setup; BEGIN music interface setup");
#endif
	mMusicInterface = CreateMusicInterface(mInvisHWnd);	

	SetMusicVolume(mMusicVolume);	
#ifdef OPENFL_HOST
	pvz_host_trace("END music interface setup");
#endif

	if (IsScreenSaver())
	{
		SetCursor(CURSOR_NONE);
	}

#ifdef OPENFL_HOST
	pvz_host_trace("BEGIN LawnApp InitHook");
#endif
	InitHook();
#ifdef OPENFL_HOST
	pvz_host_trace("END LawnApp InitHook; base initialization complete");
#endif

	mInitialized = true;
}

void SexierAppBase::HandleGameAlreadyRunning()
{
	if(mOnlyAllowOneCopyToRun)
	{
		                                                       
		if (mNotifyGameMessage != 0)
	#ifdef _WIN32
			PostMessage(HWND_BROADCAST, mNotifyGameMessage, 0, 0);
#else
			TodTrace("Another game instance is running");
#endif

		DoExit(0);
	}
}

void SexierAppBase::CopyToClipboard(const SexierString& theString)
{
	if (mPlayingDemoBuffer)
		return;

#ifndef _WIN32
    LinuxHostServices::SetClipboard(SexierStringToString(theString));
#else
	HGLOBAL				aGlobalHandle;
	SexierChar*				theData;	
	WCHAR*				theWData;

	if (OpenClipboard(mHWnd))
	{
		EmptyClipboard();

		aGlobalHandle = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, theString.length()+1);
		theData = (SexierChar*) GlobalLock(aGlobalHandle);
		sexierstrcpy(theData, theString.c_str());
		GlobalUnlock(aGlobalHandle);
		SetClipboardData(CF_TEXT, aGlobalHandle);
		SetClipboardData(CF_OEMTEXT, aGlobalHandle);		
		SetClipboardData(CF_LOCALE, aGlobalHandle);

#ifdef _USE_WIDE_STRING
		int sizeInBytes = (theString.length() + 1) * sizeof(WCHAR);
		HGLOBAL aGlobalHandle = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, sizeInBytes);
		WCHAR* theWData = (WCHAR*)GlobalLock(aGlobalHandle);
		memcpy(theWData, theString.c_str(), sizeInBytes);
		GlobalUnlock(aGlobalHandle);
		SetClipboardData(CF_UNICODETEXT, aGlobalHandle);
#else
		int aSize = MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, theString.c_str(), theString.length(), NULL, 0);
		aGlobalHandle = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, (aSize + 1) * sizeof(WCHAR));
		theWData = (WCHAR*)GlobalLock(aGlobalHandle);
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, theString.c_str(), theString.length(), theWData, aSize);
		theWData[aSize] = '\0';
		GlobalUnlock(aGlobalHandle);
		SetClipboardData(CF_UNICODETEXT, aGlobalHandle);
#endif                      
		CloseClipboard();
	}
#endif
}

SexierString	SexierAppBase::GetClipboard()
{
#ifndef _WIN32
    SexierString aString;
    if (!mPlayingDemoBuffer) aString = StringToSexierString(LinuxHostServices::GetClipboard());
#else
	HGLOBAL				aGlobalHandle;	
	SexierString		aString;

	if (!mPlayingDemoBuffer)
	{
		if (OpenClipboard(mHWnd))
		{
			aGlobalHandle = GetClipboardData(CF_TEXT);	
			if (aGlobalHandle != NULL)
			{
				char* theData = (char*) GlobalLock(aGlobalHandle);
				if (theData != NULL)
				{
					aString = theData;		
					GlobalUnlock(aGlobalHandle);
				}
			}
			
			CloseClipboard();
		}
	}

#endif

	DemoSyncString(&aString);

	return aString;
}

void SexierAppBase::SetCursor(int theCursorNum)
{
	mCursorNum = theCursorNum;
	EnforceCursor();
}

int SexierAppBase::GetCursor()
{
	return mCursorNum;
}

void SexierAppBase::EnableCustomCursors(bool enabled)
{
	mCustomCursorsEnabled = enabled;
	EnforceCursor();
}

Sexier::DDImage* SexierAppBase::GetImage(const SexierString& theFileName, bool commitBits)
{	
	ImageLib::Image* aLoadedImage = ImageLib::GetImage(theFileName, true);
	
	if (aLoadedImage == NULL)
		return NULL;	

	DDImage* anImage = new DDImage(mDDInterface);
	anImage->mFilePath = theFileName;
#ifdef __linux__
    if (Pixel32* bits = aLoadedImage->ReleasePaddedDecodedBits(MEMORYCHECK_ID))
    {
        anImage->mBits = bits;
        anImage->mWidth = aLoadedImage->GetWidth();
        anImage->mHeight = aLoadedImage->GetHeight();
        anImage->BitsChanged();
        if (commitBits)
            anImage->CommitBits();
    }
    else
#endif
        anImage->SetBits(aLoadedImage->GetBits(), aLoadedImage->GetWidth(), aLoadedImage->GetHeight(), commitBits);	
	anImage->mFilePath = theFileName;
	delete aLoadedImage;
	
	return anImage;
}

Sexier::DDImage* SexierAppBase::CreateCrossfadeImage(Sexier::Image* theImage1, const Rect& theRect1, Sexier::Image* theImage2, const Rect& theRect2, double theFadeFactor)
{
	MemoryImage* aMemoryImage1 = dynamic_cast<MemoryImage*>(theImage1);
	MemoryImage* aMemoryImage2 = dynamic_cast<MemoryImage*>(theImage2);

	if ((aMemoryImage1 == NULL) || (aMemoryImage2 == NULL))
		return NULL;

	if ((theRect1.mX < 0) || (theRect1.mY < 0) || 
		(theRect1.mX + theRect1.mWidth > theImage1->GetWidth()) ||
		(theRect1.mY + theRect1.mHeight > theImage1->GetHeight()))
	{
		DBG_ASSERTE("Crossfade Rect1 out of bounds");
		return NULL;
	}

	if ((theRect2.mX < 0) || (theRect2.mY < 0) || 
		(theRect2.mX + theRect2.mWidth > theImage2->GetWidth()) ||
		(theRect2.mY + theRect2.mHeight > theImage2->GetHeight()))
	{
		DBG_ASSERTE("Crossfade Rect2 out of bounds");
		return NULL;
	}

	int aWidth = theRect1.mWidth;
	int aHeight = theRect1.mHeight;

	DDImage* anImage = new DDImage(mDDInterface);
	anImage->Create(aWidth, aHeight);

	Pixel32* aDestBits = anImage->GetBits();
	Pixel32* aSrcBits1 = aMemoryImage1->GetBits();
	Pixel32* aSrcBits2 = aMemoryImage2->GetBits();

	int aSrc1Width = aMemoryImage1->GetWidth();
	int aSrc2Width = aMemoryImage2->GetWidth();
	ulong aMult = (int) (theFadeFactor*256);
	ulong aOMM = (256 - aMult);

	for (int y = 0; y < aHeight; y++)
	{
		Pixel32* s1 = &aSrcBits1[(y+theRect1.mY)*aSrc1Width+theRect1.mX];
		Pixel32* s2 = &aSrcBits2[(y+theRect2.mY)*aSrc2Width+theRect2.mX];
		Pixel32* d = &aDestBits[y*aWidth];

		for (int x = 0; x < aWidth; x++)
		{
			ulong p1 = *s1++;
			ulong p2 = *s2++;

			         
			                  

			*d++ = 
				((((p1 & 0x000000FF)*aOMM + (p2 & 0x000000FF)*aMult)>>8) & 0x000000FF) |
				((((p1 & 0x0000FF00)*aOMM + (p2 & 0x0000FF00)*aMult)>>8) & 0x0000FF00) |
				((((p1 & 0x00FF0000)*aOMM + (p2 & 0x00FF0000)*aMult)>>8) & 0x00FF0000) |
				((((p1 >> 24)*aOMM + (p2 >> 24)*aMult)<<16) & 0xFF000000);
		}
	}

	anImage->BitsChanged();
	
	return anImage;
}

void SexierAppBase::ColorizeImage(Image* theImage, const Color& theColor)
{
	MemoryImage* aSrcMemoryImage = dynamic_cast<MemoryImage*>(theImage);

	if (aSrcMemoryImage == NULL)
		return;

	Pixel32* aBits;	
	int aNumColors;

	if (aSrcMemoryImage->mColorTable == NULL)
	{
		aBits = aSrcMemoryImage->GetBits();		
		aNumColors = theImage->GetWidth()*theImage->GetHeight();				
	}
	else
	{
		aBits = aSrcMemoryImage->mColorTable;		
		aNumColors = 256;				
	}
						
	if ((theColor.mAlpha <= 255) && (theColor.mRed <= 255) && 
		(theColor.mGreen <= 255) && (theColor.mBlue <= 255))
	{
		for (int i = 0; i < aNumColors; i++)
		{
			ulong aColor = aBits[i];

			aBits[i] = 
				((((aColor & 0xFF000000) >> 8) * theColor.mAlpha) & 0xFF000000) |
				((((aColor & 0x00FF0000) * theColor.mRed) >> 8) & 0x00FF0000) |
				((((aColor & 0x0000FF00) * theColor.mGreen) >> 8) & 0x0000FF00)|
				((((aColor & 0x000000FF) * theColor.mBlue) >> 8) & 0x000000FF);
		}
	}
	else
	{
		for (int i = 0; i < aNumColors; i++)
		{
			ulong aColor = aBits[i];

			int aAlpha = ((aColor >> 24) * theColor.mAlpha) / 255;
			int aRed = (((aColor >> 16) & 0xFF) * theColor.mRed) / 255;
			int aGreen = (((aColor >> 8) & 0xFF) * theColor.mGreen) / 255;
			int aBlue = ((aColor & 0xFF) * theColor.mBlue) / 255;

			if (aAlpha > 255)
				aAlpha = 255;
			if (aRed > 255)
				aRed = 255;
			if (aGreen > 255)
				aGreen = 255;
			if (aBlue > 255)
				aBlue = 255;

			aBits[i] = (aAlpha << 24) | (aRed << 16) | (aGreen << 8) | (aBlue);
		}
	}	

	aSrcMemoryImage->BitsChanged();
}

DDImage* SexierAppBase::CreateColorizedImage(Image* theImage, const Color& theColor)
{
	MemoryImage* aSrcMemoryImage = dynamic_cast<MemoryImage*>(theImage);

	if (aSrcMemoryImage == NULL)
		return NULL;

	DDImage* anImage = new DDImage(mDDInterface);
	
	anImage->Create(theImage->GetWidth(), theImage->GetHeight());
	
	Pixel32* aSrcBits;
	Pixel32* aDestBits;
	int aNumColors;

	if (aSrcMemoryImage->mColorTable == NULL)
	{
		aSrcBits = aSrcMemoryImage->GetBits();
		aDestBits = anImage->GetBits();
		aNumColors = theImage->GetWidth()*theImage->GetHeight();				
	}
	else
	{
		aSrcBits = aSrcMemoryImage->mColorTable;
		aDestBits = anImage->mColorTable = new Pixel32[256];
		aNumColors = 256;
		
		anImage->mColorIndices = new uchar[anImage->mWidth*theImage->mHeight];
		memcpy(anImage->mColorIndices, aSrcMemoryImage->mColorIndices, anImage->mWidth*theImage->mHeight);
	}
						
	if ((theColor.mAlpha <= 255) && (theColor.mRed <= 255) && 
		(theColor.mGreen <= 255) && (theColor.mBlue <= 255))
	{
		for (int i = 0; i < aNumColors; i++)
		{
			ulong aColor = aSrcBits[i];

			aDestBits[i] = 
				((((aColor & 0xFF000000) >> 8) * theColor.mAlpha) & 0xFF000000) |
				((((aColor & 0x00FF0000) * theColor.mRed) >> 8) & 0x00FF0000) |
				((((aColor & 0x0000FF00) * theColor.mGreen) >> 8) & 0x0000FF00)|
				((((aColor & 0x000000FF) * theColor.mBlue) >> 8) & 0x000000FF);
		}
	}
	else
	{
		for (int i = 0; i < aNumColors; i++)
		{
			ulong aColor = aSrcBits[i];

			int aAlpha = ((aColor >> 24) * theColor.mAlpha) / 255;
			int aRed = (((aColor >> 16) & 0xFF) * theColor.mRed) / 255;
			int aGreen = (((aColor >> 8) & 0xFF) * theColor.mGreen) / 255;
			int aBlue = ((aColor & 0xFF) * theColor.mBlue) / 255;

			if (aAlpha > 255)
				aAlpha = 255;
			if (aRed > 255)
				aRed = 255;
			if (aGreen > 255)
				aGreen = 255;
			if (aBlue > 255)
				aBlue = 255;

			aDestBits[i] = (aAlpha << 24) | (aRed << 16) | (aGreen << 8) | (aBlue);
		}
	}	

	anImage->BitsChanged();

	return anImage;
}

DDImage* SexierAppBase::CopyImage(Image* theImage, const Rect& theRect)
{
	DDImage* anImage = new DDImage(mDDInterface);

	anImage->Create(theRect.mWidth, theRect.mHeight);
	
	Graphics g(anImage);
	g.DrawImage(theImage, -theRect.mX, -theRect.mY);

	anImage->CopyAttributes(theImage);

	return anImage;
}

DDImage* SexierAppBase::CopyImage(Image* theImage)
{
	return CopyImage(theImage, Rect(0, 0, theImage->GetWidth(), theImage->GetHeight()));
}

void SexierAppBase::MirrorImage(Image* theImage)
{
	MemoryImage* aSrcMemoryImage = dynamic_cast<MemoryImage*>(theImage);	

	Pixel32* aSrcBits = aSrcMemoryImage->GetBits();

	int aPhysSrcWidth = aSrcMemoryImage->mWidth;
	for (int y = 0; y < aSrcMemoryImage->mHeight; y++)
	{
		Pixel32* aLeftBits = aSrcBits + (y * aPhysSrcWidth);		
		Pixel32* aRightBits = aLeftBits + (aPhysSrcWidth - 1);

		for (int x = 0; x < (aPhysSrcWidth >> 1); x++)
		{
			ulong aSwap = *aLeftBits;

			*(aLeftBits++) = *aRightBits;
			*(aRightBits--) = aSwap;
		}
	}

	aSrcMemoryImage->BitsChanged();	
}

void SexierAppBase::FlipImage(Image* theImage)
{
	MemoryImage* aSrcMemoryImage = dynamic_cast<MemoryImage*>(theImage);

	Pixel32* aSrcBits = aSrcMemoryImage->GetBits();

	int aPhysSrcHeight = aSrcMemoryImage->mHeight;
	int aPhysSrcWidth = aSrcMemoryImage->mWidth;
	for (int x = 0; x < aPhysSrcWidth; x++)
	{
		Pixel32* aTopBits    = aSrcBits + x;
		Pixel32* aBottomBits = aTopBits + (aPhysSrcWidth * (aPhysSrcHeight - 1));

		for (int y = 0; y < (aPhysSrcHeight >> 1); y++)
		{
			ulong aSwap = *aTopBits;

			*aTopBits = *aBottomBits;
			aTopBits += aPhysSrcWidth;
			*aBottomBits = aSwap;
			aBottomBits -= aPhysSrcWidth;
		}
	}

	aSrcMemoryImage->BitsChanged();	
}

void SexierAppBase::RotateImageHue(Sexier::MemoryImage *theImage, int theDelta)
{
	while (theDelta < 0)
		theDelta += 256;

	int aSize = theImage->mWidth * theImage->mHeight;
	auto* aPtr = theImage->GetBits();
	for (int i=0; i<aSize; i++)
	{
		DWORD aPixel = *aPtr;
		int alpha = aPixel&0xff000000;
		int r = (aPixel>>16)&0xff;
		int g = (aPixel>>8) &0xff;
		int b = aPixel&0xff;

		int maxval = pvz_max(r, pvz_max(g, b));
		int minval = pvz_min(r, pvz_min(g, b));
		int h = 0;
		int s = 0;
		int l = (minval+maxval)/2;
		int delta = maxval - minval;

		if (delta != 0)
		{			
			s = (delta * 256) / ((l <= 128) ? (minval + maxval) : (512 - maxval - minval));
			
			if (r == maxval)
				h = (g == minval ? 1280 + (((maxval-b) * 256) / delta) :  256 - (((maxval - g) * 256) / delta));
			else if (g == maxval)
				h = (b == minval ?  256 + (((maxval-r) * 256) / delta) :  768 - (((maxval - b) * 256) / delta));
			else
				h = (r == minval ?  768 + (((maxval-g) * 256) / delta) : 1280 - (((maxval - r) * 256) / delta));
			
			h /= 6;
		}

		h += theDelta;
		if (h >= 256)
			h -= 256;

		double v= (l < 128) ? (l * (255+s))/255 :
				(l+s-l*s/255);
		
		int y = (int) (2*l-v);

		int aColorDiv = (6 * h) / 256;
		int x = (int)(y+(v-y)*((h - (aColorDiv * 256 / 6)) * 6)/255);
		if (x > 255)
			x = 255;

		int z = (int) (v-(v-y)*((h - (aColorDiv * 256 / 6)) * 6)/255);
		if (z < 0)
			z = 0;
		
		switch (aColorDiv)
		{
			case 0: r = (int) v; g = x; b = y; break;
			case 1: r = z; g= (int) v; b = y; break;
			case 2: r = y; g= (int) v; b = x; break;
			case 3: r = y; g = z; b = (int) v; break;
			case 4: r = x; g = y; b = (int) v; break;
			case 5: r = (int) v; g = y; b = z; break;
			default: r = (int) v; g = x; b = y; break;
		}

		*aPtr++ = alpha | (r<<16) | (g << 8) | (b);	 

	}

	theImage->BitsChanged();
}

ulong SexierAppBase::HSLToRGB(int h, int s, int l)
{
	int r;
	int g;
	int b;

	double v= (l < 128) ? (l * (255+s))/255 :
			(l+s-l*s/255);
	
	int y = (int) (2*l-v);

	int aColorDiv = (6 * h) / 256;
	int x = (int)(y+(v-y)*((h - (aColorDiv * 256 / 6)) * 6)/255);
	if (x > 255)
		x = 255;

	int z = (int) (v-(v-y)*((h - (aColorDiv * 256 / 6)) * 6)/255);
	if (z < 0)
		z = 0;
	
	switch (aColorDiv)
	{
		case 0: r = (int) v; g = x; b = y; break;
		case 1: r = z; g= (int) v; b = y; break;
		case 2: r = y; g= (int) v; b = x; break;
		case 3: r = y; g = z; b = (int) v; break;
		case 4: r = x; g = y; b = (int) v; break;
		case 5: r = (int) v; g = y; b = z; break;
		default: r = (int) v; g = x; b = y; break;
	}

	return 0xFF000000 | (r << 16) | (g << 8) | (b);
}

ulong SexierAppBase::RGBToHSL(int r, int g, int b)
{					
	int maxval = pvz_max(r, pvz_max(g, b));
	int minval = pvz_min(r, pvz_min(g, b));
	int hue = 0;
	int saturation = 0;
	int luminosity = (minval+maxval)/2;
	int delta = maxval - minval;

	if (delta != 0)
	{			
		saturation = (delta * 256) / ((luminosity <= 128) ? (minval + maxval) : (512 - maxval - minval));
		
		if (r == maxval)
			hue = (g == minval ? 1280 + (((maxval-b) * 256) / delta) :  256 - (((maxval - g) * 256) / delta));
		else if (g == maxval)
			hue = (b == minval ?  256 + (((maxval-r) * 256) / delta) :  768 - (((maxval - b) * 256) / delta));
		else
			hue = (r == minval ?  768 + (((maxval-g) * 256) / delta) : 1280 - (((maxval - r) * 256) / delta));
		
		hue /= 6;
	}

	return 0xFF000000 | (hue) | (saturation << 8) | (luminosity << 16);	 
}

void SexierAppBase::HSLToRGB(const Pixel32* theSource, Pixel32* theDest, int theSize)
{
	for (int i = 0; i < theSize; i++)
	{
		ulong src = theSource[i];
		theDest[i] = (src & 0xFF000000) | (HSLToRGB((src & 0xFF), (src >> 8) & 0xFF, (src >> 16) & 0xFF) & 0x00FFFFFF);
	}
}

void SexierAppBase::RGBToHSL(const Pixel32* theSource, Pixel32* theDest, int theSize)
{
	for (int i = 0; i < theSize; i++)
	{
		ulong src = theSource[i];
		theDest[i] = (src & 0xFF000000) | (RGBToHSL(((src >> 16) & 0xFF), (src >> 8) & 0xFF, (src & 0xFF)) & 0x00FFFFFF);
	}
}

void SexierAppBase::PrecacheAdditive(MemoryImage* theImage)
{
	theImage->GetRLAdditiveData(mDDInterface);
}

void SexierAppBase::PrecacheAlpha(MemoryImage* theImage)
{
	theImage->GetRLAlphaData();
}

void SexierAppBase::PrecacheNative(MemoryImage* theImage)
{
	theImage->GetNativeAlphaData(mDDInterface);
}


void SexierAppBase::PlaySample(int theSoundNum)
{
	if (!mSoundManager)
		return;

	SoundInstance* aSoundInstance = mSoundManager->GetSoundInstance(theSoundNum);
	if (aSoundInstance != NULL)
	{
		aSoundInstance->Play(false, true);
	}
}


void SexierAppBase::PlaySample(int theSoundNum, int thePan)
{
	if (!mSoundManager)
		return;

	SoundInstance* aSoundInstance = mSoundManager->GetSoundInstance(theSoundNum);
	if (aSoundInstance != NULL)
	{
		aSoundInstance->SetPan(thePan);
		aSoundInstance->Play(false, true);
	}
}

bool SexierAppBase::IsMuted()
{
	return mMuteCount > 0;
}

void SexierAppBase::Mute(bool autoMute)
{	
	mMuteCount++;
	if (autoMute)
		mAutoMuteCount++;

	SetMusicVolume(mMusicVolume);
	SetSfxVolume(mSfxVolume);
}

void SexierAppBase::Unmute(bool autoMute)
{	
	if (mMuteCount > 0)
	{
		mMuteCount--;
		if (autoMute)
			mAutoMuteCount--;
	}

	SetMusicVolume(mMusicVolume);
	SetSfxVolume(mSfxVolume);
}


double SexierAppBase::GetMusicVolume()
{
	return mMusicVolume;
}

void SexierAppBase::SetMusicVolume(double theVolume)
{
	mMusicVolume = theVolume;

	if (mMusicInterface != NULL)
		mMusicInterface->SetVolume((mMuteCount > 0) ? 0.0 : mMusicVolume);
}

double SexierAppBase::GetSfxVolume()
{
	return mSfxVolume;
}

void SexierAppBase::SetSfxVolume(double theVolume)
{
	mSfxVolume = theVolume;

	if (mSoundManager != NULL)
		mSoundManager->SetVolume((mMuteCount > 0) ? 0.0 : mSfxVolume);
}

double SexierAppBase::GetMasterVolume()
{
	return mSoundManager->GetMasterVolume();
}

void SexierAppBase::SetMasterVolume(double theMasterVolume)
{
	mSfxVolume = theMasterVolume;
	mSoundManager->SetMasterVolume(mSfxVolume);
}

void SexierAppBase::AddMemoryImage(MemoryImage* theMemoryImage)
{
	AutoCrit anAutoCrit(mDDInterface->mCritSect);
	mMemoryImageSet.insert(theMemoryImage);
}

void SexierAppBase::RemoveMemoryImage(MemoryImage* theMemoryImage)
{
	AutoCrit anAutoCrit(mDDInterface->mCritSect);
	MemoryImageSet::iterator anItr = mMemoryImageSet.find(theMemoryImage);
	if (anItr != mMemoryImageSet.end())
		mMemoryImageSet.erase(anItr);

	Remove3DData(theMemoryImage);
}

void SexierAppBase::Remove3DData(MemoryImage* theMemoryImage)
{
	                   
                                               
	if (theMemoryImage->mD3DData != nullptr)
	{
		SDL_DestroyTexture((SDL_Texture*)theMemoryImage->mD3DData);
		theMemoryImage->mD3DData = nullptr;
	}
}


bool SexierAppBase::Is3DAccelerated()
{
	                             
	return true;
}

bool SexierAppBase::Is3DAccelerationSupported()
{
#ifdef _WIN32
	if (mDDInterface->mD3DTester)
		return mDDInterface->mD3DTester->Is3DSupported();
	else
		return false;
#else
    return mDDInterface != nullptr && mDDInterface->mIs3D;
#endif
}

bool SexierAppBase::Is3DAccelerationRecommended()
{
#ifdef _WIN32
	if (mDDInterface->mD3DTester)
		return mDDInterface->mD3DTester->Is3DRecommended();
	else
		return false;
#else
    return Is3DAccelerationSupported();
#endif
}

void SexierAppBase::DemoSyncRefreshRate()
{
	#ifdef _WIN32
	mSyncRefreshRate = mDDInterface->mRefreshRate;
#else
    const SDL_DisplayMode* mode = mHWnd ? SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(mHWnd)) : nullptr;
    mSyncRefreshRate = mode && mode->refresh_rate > 0 && mode->refresh_rate <= 255 ? static_cast<int>(mode->refresh_rate + 0.5f) : 60;
#endif

	if (mRecordingDemoBuffer)
	{
		WriteDemoTimingBlock();
		mDemoBuffer.WriteNumBits(0, 1);
		mDemoBuffer.WriteNumBits(DEMO_VIDEO_DATA, 5);
		mDemoBuffer.WriteBoolean(mIsWindowed);
		uchar aByte = (uchar) mSyncRefreshRate;
		mDemoBuffer.WriteByte(aByte);		
	}
}

void SexierAppBase::Set3DAcclerated(bool is3D, bool reinit)
{
#ifdef _WIN32
	if (mDDInterface->mIs3D == is3D)
		return;

	mUserChanged3DSetting = true;
	mDDInterface->mIs3D = is3D;
	
	if (reinit)
	{
		int aResult = InitDDInterface();

		if (is3D && aResult != DDInterface::RESULT_OK)
		{
			Set3DAcclerated(false, reinit);
			return;
		}
		else if (aResult != DDInterface::RESULT_OK)
		{
			Popup(GetString(_S("FAILED_INIT_DIRECTDRAW"), _S("Failed to initialize DirectDraw: ")) + StringToSexierString(DDInterface::ResultToString(aResult) + " " + mDDInterface->mErrorString));
			DoExit(1);
		}

		ReInitImages();

		mWidgetManager->mImage = mDDInterface->GetScreenImage();
		mWidgetManager->MarkAllDirty();

		if (mIsWindowed && !mFullScreenWindow && mPreferredWIDTH != -1)
		{
			int adjustedWidth = mPreferredWIDTH;
			int adjustedHeight = mPreferredHEIGHT;

			const int widthIndex = mResolutionMode % Base_mNumWidths;
			const int heightIndex = mResolutionMode / Base_mNumWidths;

			const float WRatio = Base_mWidths[widthIndex] / (float)Base_mHeights[heightIndex];
			const float HRatio = Base_mHeights[heightIndex] / (float)Base_mWidths[widthIndex];

			if (mPreferredWIDTH >= mPreferredHEIGHT * WRatio)
			{
				adjustedWidth = (int)(mPreferredHEIGHT * WRatio);
			}
			else if (mPreferredHEIGHT >= mPreferredWIDTH * HRatio)
			{
				adjustedHeight = (int)(mPreferredWIDTH * HRatio);
			}

			gSexierAppBase->mDDInterface->mPresentationRect.mWidth = adjustedWidth;
			gSexierAppBase->mDDInterface->mPresentationRect.mHeight = adjustedHeight;
			gSexierAppBase->mDDInterface->mPresentationRect.mX = (mPreferredWIDTH - adjustedWidth) / 2;
			gSexierAppBase->mDDInterface->mPresentationRect.mY = (mPreferredHEIGHT - adjustedHeight) / 2;
			

			gSexierAppBase->mScreenBounds.mX = (gSexierAppBase->mWidth - gSexierAppBase->mDDInterface->mWidth) / 2;
			gSexierAppBase->mScreenBounds.mY = (gSexierAppBase->mHeight - gSexierAppBase->mDDInterface->mHeight) / 2;
			gSexierAppBase->mScreenBounds.mWidth = gSexierAppBase->mDDInterface->mWidth;
			gSexierAppBase->mScreenBounds.mHeight = gSexierAppBase->mDDInterface->mHeight;
			gSexierAppBase->mWidgetManager->Resize(gSexierAppBase->mScreenBounds, gSexierAppBase->mDDInterface->mPresentationRect);

			HDC hdc = GetDC(gSexierAppBase->mHWnd);
			RECT rect;
			GetClientRect(gSexierAppBase->mHWnd, &rect);

			PAINTSTRUCT ps;
			BeginPaint(mHWnd, &ps);

			HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
			FillRect(hdc, &rect, blackBrush);
			DeleteObject(blackBrush);
			ReleaseDC(gSexierAppBase->mHWnd, hdc);
			if (mRunning)
				Redraw(NULL);

			EndPaint(mHWnd, &ps);
		}
	}
#else
    if (mWidgetManager && reinit) mWidgetManager->MarkAllDirty();
#endif
}

SharedImageRef SexierAppBase::GetSharedImage(const SexierString& theFileName, const SexierString& theVariant, bool* isNew)
{	
	SexierString anUpperFileName = StringToUpper(theFileName);
	SexierString anUpperVariant = StringToUpper(theVariant);

	std::pair<SharedImageMap::iterator, bool> aResultPair;
	SharedImageRef aSharedImageRef;

	{
		AutoCrit anAutoCrit(mDDInterface->mCritSect);	
		aResultPair = mSharedImageMap.insert(SharedImageMap::value_type(SharedImageMap::key_type(anUpperFileName, anUpperVariant), SharedImage()));
		aSharedImageRef = &aResultPair.first->second;
	}

	if (isNew != NULL)
		*isNew = aResultPair.second;

	if (aResultPair.second)
	{
		                                                                         
		if ((theFileName.length() > 0) && (theFileName[0] == _S('!')))
			aSharedImageRef.mSharedImage->mImage = new DDImage(mDDInterface);
		else
			aSharedImageRef.mSharedImage->mImage = GetImage(theFileName,false);
	}

	return aSharedImageRef;
}

void SexierAppBase::CleanSharedImages()
{
	AutoCrit anAutoCrit(mDDInterface->mCritSect);	

	if (mCleanupSharedImages)
	{
		                                                  
		                                                                                           
		                                                                                             
		                                                                                           
		                                                             
		SharedImageMap::iterator aSharedImageItr = mSharedImageMap.begin();
		while (aSharedImageItr != mSharedImageMap.end())
		{
			SharedImage* aSharedImage = &aSharedImageItr->second;
			if (aSharedImage->mRefCount == 0)
			{
				delete aSharedImage->mImage;
				mSharedImageMap.erase(aSharedImageItr++);
			}
			else
				++aSharedImageItr;
		}

		mCleanupSharedImages = false;
	}
}

bool SexierAppBase::IsPreviewSaver()
{
	return IsScreenSaver() && mIsPreviewSaver;
}

bool SexierAppBase::IsParticleEditor()
{
	return mIsParticleEditor;
}
