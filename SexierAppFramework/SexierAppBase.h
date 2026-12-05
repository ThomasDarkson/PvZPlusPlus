#ifndef __SEXIERAPPBASE_H__
#define __SEXIERAPPBASE_H__

#include "Common.h"
#include "Rect.h"
#include "Color.h"
#include "ButtonListener.h"
#include "DialogListener.h"
#include "Buffer.h"
#include "CritSect.h"
#include "SharedImage.h"
#include "Ratio.h"
#include <ImageLib.h>

#ifndef _WIN32
struct SDL_Window;
struct SDL_Cursor;
#endif

namespace ImageLib
{
	class Image;
};

namespace Sexier
{

class WidgetManager;
class DDInterface;
class Image;
class DDImage;
class Widget;
class SoundManager;
class MusicInterface;
class MemoryImage;
class HTTPTransfer;
class Dialog;

class ResourceManager;

class WidgetSafeDeleteInfo
{
public:
	int						mUpdateAppDepth;
	Widget*					mWidget;
};


typedef std::list<WidgetSafeDeleteInfo> WidgetSafeDeleteList;
typedef std::set<MemoryImage*> MemoryImageSet;
typedef std::map<int, Dialog*> DialogMap;
typedef std::list<Dialog*> DialogList;
#ifdef _WIN32
typedef std::list<MSG> WindowsMessageList;
using AppWindow = HWND;
using AppCursor = HCURSOR;
using AppKeyParam = WPARAM;
constexpr int AppMessageOK = MB_OK;
#else
using AppWindow = SDL_Window*;
using AppCursor = SDL_Cursor*;
using AppKeyParam = std::uintptr_t;
constexpr int AppMessageOK = 0;
#endif
typedef std::vector<SexierString> StringVector;
                                                               

typedef std::map<std::string, SexierString> StringSexierStringMap;
typedef std::map<std::string, std::string> StringStringMap;
typedef std::map<std::string, std::wstring> StringWStringMap;
typedef std::map<SexierString, bool> StringBoolMap;
typedef std::map<SexierString, int> StringIntMap;
typedef std::map<SexierString, double> StringDoubleMap;
typedef std::map<SexierString, StringVector> StringStringVectorMap;

enum
{
	CURSOR_POINTER,
	CURSOR_HAND,
	CURSOR_DRAGGING,
	CURSOR_TEXT,
	CURSOR_CIRCLE_SLASH,
	CURSOR_SIZEALL,
	CURSOR_SIZENESW,
	CURSOR_SIZENS,
	CURSOR_SIZENWSE,
	CURSOR_SIZEWE,	
	CURSOR_WAIT,
	CURSOR_NONE,
	CURSOR_CUSTOM,
	NUM_CURSORS
};

enum
{
	DEMO_MOUSE_POSITION,	
	DEMO_ACTIVATE_APP,
	DEMO_SIZE,
	DEMO_KEY_DOWN,
	DEMO_KEY_UP,
	DEMO_KEY_CHAR,
	DEMO_CLOSE,
	DEMO_MOUSE_ENTER,
	DEMO_MOUSE_EXIT,
	DEMO_LOADING_COMPLETE,
	DEMO_REGISTRY_GETSUBKEYS,
	DEMO_REGISTRY_READ,
	DEMO_REGISTRY_WRITE,
	DEMO_REGISTRY_ERASE,	
	DEMO_FILE_EXISTS,
	DEMO_FILE_READ,
	DEMO_FILE_WRITE,
	DEMO_HTTP_RESULT,
	DEMO_SYNC,
	DEMO_ASSERT_STRING_EQUAL,
	DEMO_ASSERT_INT_EQUAL,
	DEMO_MOUSE_WHEEL,
	DEMO_HANDLE_COMPLETE,
	DEMO_VIDEO_DATA,
	DEMO_IDLE = 31
};

enum {
	FPS_ShowFPS,
	FPS_ShowCoords,
	Num_FPS_Types
};

enum
{
	UPDATESTATE_MESSAGES,
	UPDATESTATE_PROCESS_1,
	UPDATESTATE_PROCESS_2,
	UPDATESTATE_PROCESS_DONE
};

#ifdef _WIN32
using DemoHandle = HANDLE;
#else
class LinuxDemoEvent;
using DemoHandle = LinuxDemoEvent*;
#endif
typedef std::map<DemoHandle, int> HandleToIntMap;

class SexierAppBase : public ButtonListener, public DialogListener
{
public:
	
	ulong					mRandSeed;
		
	SexierString				mCompanyName;
	SexierString				mFullCompanyName;
	SexierString				mProdName;
	SexierString				mTitle;
	SexierString				mRegKey;
	SexierString				mChangeDirTo;
	
	int						mRelaxUpdateBacklogCount;                                                    
	int						mPreferredX;
	int						mPreferredY;
	int						mPreferredWIDTH;
	int						mPreferredHEIGHT;
	bool					mPreferredMAXIMIZED;
	int						mWidth;
	int						mHeight;
	int						mFullscreenBits;
	double					mMusicVolume;
	double					mSfxVolume;
	double					mDemoMusicVolume;
	double					mDemoSfxVolume;
	bool					mNoSoundNeeded;
	bool					mWantFMod;
	bool					mCmdLineParsed;
	bool					mSkipSignatureChecks;
	bool					mStandardWordWrap;
	bool					mbAllowExtendedChars;

#ifdef _WIN32
	HANDLE					mMutex;
#endif
	bool					mOnlyAllowOneCopyToRun;
	UINT					mNotifyGameMessage;
	CritSect				mCritSect;	
	bool					mBetaValidate;
	uchar					mAdd8BitMaxTable[512];
	WidgetManager*			mWidgetManager;
	DialogMap				mDialogMap;
	DialogList				mDialogList;
	DWORD					mPrimaryThreadId;
	bool					mSEHOccured;
	bool					mShutdown;
	bool					mExitToTop;
	bool					mIsWindowed;
	bool					mIsPhysWindowed;
	bool					mFullScreenWindow;                                                                      
	bool					mForceFullscreen;
	bool					mForceWindowed;	
	bool					mInitialized;	
	bool					mProcessInTimer;
	DWORD					mTimeLoaded;
	AppWindow					mHWnd;
	AppWindow					mInvisHWnd;
	bool					mIsScreenSaver;
	bool					mAllowMonitorPowersave;
#ifdef _WIN32
	WindowsMessageList		mDeferredMessages;
#endif
	bool					mNoDefer;	
	bool					mFullScreenPageFlip;	
	bool					mTabletPC;
	DDInterface*			mDDInterface;
	bool					mAlphaDisabled;
	MusicInterface*			mMusicInterface;	
	bool					mReadFromRegistry;
	SexierString				mRegisterLink;
	SexierString				mProductVersion;
	Image*					mCursorImages[NUM_CURSORS];
	AppCursor					mOverrideCursor;
	bool					mIsOpeningURL;
	bool					mShutdownOnURLOpen;
	SexierString				mOpeningURL;
	DWORD					mOpeningURLTime;
	DWORD					mLastTimerTime;
	DWORD					mLastBigDelayTime;	
	double					mUnmutedMusicVolume;
	double					mUnmutedSfxVolume;	
	int						mMuteCount;
	int						mAutoMuteCount;
	bool					mDemoMute;
	bool					mMuteOnLostFocus;
	MemoryImageSet			mMemoryImageSet;
	SharedImageMap			mSharedImageMap;
	bool					mCleanupSharedImages;
	
	int						mNonDrawCount;
	int						mFrameTime;

	bool					mIsDrawing;
	bool					mLastDrawWasEmpty;
	bool					mHasPendingDraw;
	double					mPendingUpdatesAcc;
	double					mUpdateFTimeAcc;
	DWORD					mLastTimeCheck;
	DWORD					mLastTime;
	DWORD					mLastUserInputTick;

	int						mSleepCount;
	int						mDrawCount;
	int						mUpdateCount;
	int						mUpdateAppState;
	int						mUpdateAppDepth;
	double					mUpdateMultiplier;		
	bool					mPaused;
	int						mFastForwardToUpdateNum;
	bool					mFastForwardToMarker;
	bool					mFastForwardStep;
	DWORD					mLastDrawTick;
	DWORD					mNextDrawTick;
	int						mStepMode;                                            

	int						mCursorNum;
	SoundManager*			mSoundManager;
	AppCursor					mHandCursor;
	AppCursor					mDraggingCursor;
	WidgetSafeDeleteList	mSafeDeleteList;
	bool					mMouseIn;	
	bool					mRunning;
	bool					mActive;
	bool					mMinimized;
	bool					mPhysMinimized;
	bool					mIsDisabled;
	bool					mHasFocus;
	int						mDrawTime;
	ulong					mFPSStartTick;
	int						mFPSFlipCount;
	int						mFPSDirtyCount;
	int						mFPSTime;
	int						mFPSCount;
	bool					mShowFPS;
	int						mShowFPSMode;
	int						mScreenBltTime;
	bool					mAutoStartLoadingThread;
	bool					mLoadingThreadStarted;
	bool					mLoadingThreadCompleted;
	bool					mLoaded;
	bool					mYieldMainThread;
	bool					mLoadingFailed;
	bool					mCursorThreadRunning;
	bool					mSysCursor;	
	bool					mCustomCursorsEnabled;
	bool					mCustomCursorDirty;	
	bool					mLastShutdownWasGraceful;
	bool					mIsWideWindow;

	int						mNumLoadingThreadTasks;
	int						mCompletedLoadingThreadTasks;

	                                            
	bool					mRecordingDemoBuffer;
	bool					mPlayingDemoBuffer;
	bool					mManualShutdown;
	SexierString 			    mDemoPrefix;
	SexierString				mDemoFileName;
	Buffer					mDemoBuffer;
	int						mDemoLength;
	int						mLastDemoMouseX;
	int						mLastDemoMouseY;
	int						mLastDemoUpdateCnt;
	bool					mDemoNeedsCommand;
	bool					mDemoIsShortCmd;
	int						mDemoCmdNum;
	int						mDemoCmdOrder;
	int						mDemoCmdBitPos;
	bool					mDemoLoadingComplete;
	HandleToIntMap			mHandleToIntMap;
	int						mCurHandleNum;

	typedef std::pair<SexierString, int> DemoMarker;
	typedef std::list<DemoMarker> DemoMarkerList;
	DemoMarkerList			mDemoMarkerList;

	bool					mDebugKeysEnabled;
	bool					mEnableMaximizeButton;
	bool					mCtrlDown;
	bool					mAltDown;
	
	int						mSyncRefreshRate;
	bool					mVSyncUpdates;
	bool					mVSyncBroken;
	int						mVSyncBrokenCount;
	DWORD					mVSyncBrokenTestStartTick;
	DWORD					mVSyncBrokenTestUpdates;
	bool					mWaitForVSync;
	bool					mSoftVSyncWait;
	bool					mUserChanged3DSetting;
	bool					mAutoEnable3D;
	bool					mTest3D;
	DWORD					mMinVidMemory3D;
	DWORD					mRecommendedVidMemory3D;

	bool					mWidescreenAware;
	Rect					mScreenBounds;
	bool					mEnableWindowAspect;
	Ratio					mWindowAspect;

	StringWStringMap		mStringProperties;
	StringBoolMap			mBoolProperties;
	StringIntMap			mIntProperties;
	StringDoubleMap			mDoubleProperties;
	StringStringVectorMap	mStringVectorProperties;
	ResourceManager*		mResourceManager;

#ifdef ZYLOM
	uint					mZylomGameId;
#endif

#ifdef _WIN32
	LONG					mOldWndProc;
#endif
	bool					mIsPreviewSaver;
	AppWindow					mPreviewHWnd;

	bool					mIsParticleEditor;
	bool					mIsTouch;
	int						mResolutionMode;

	bool					mEnableVsync;

protected:	
	void					RehupFocus();
	void					ClearKeysDown();
	bool					ProcessDeferredMessages(bool singleMessage);
	void					UpdateFTimeAcc();
	virtual bool			Process(bool allowSleep = true);		
	virtual void			UpdateFrames();
	virtual bool			DoUpdateFrames();
	virtual void			DoUpdateFramesF(float theFrac);
	virtual void			MakeWindow();
	virtual void			EnforceCursor();
	virtual void			ReInitImages();
	virtual void			DeleteNativeImageData();	
	virtual void			DeleteExtraImageData();
	
	                          
	virtual void			LoadingThreadCompleted();
	static void				LoadingThreadProcStub(void *theArg);	

	                        
	void					CursorThreadProc();
	static void				CursorThreadProcStub(void *theArg);
	void					StartCursorThread();
	
	void					WaitForLoadingThread();				
	void					ProcessSafeDeleteList();	
	void					RestoreScreenResolution();
	void					DoExit(int theCode);

	void					TakeScreenshot();
	void					DumpProgramInfo();	
	void					ShowMemoryUsage();			

	                   
	bool					RegistryRead(const SexierString& theValueName, ulong* theType, uchar* theValue, ulong* theLength);
	bool					RegistryReadKey(const SexierString& theValueName, ulong* theType, uchar* theValue, ulong* theLength
#ifdef _WIN32
, HKEY theMainKey = HKEY_CURRENT_USER
#endif
);
	bool					RegistryWrite(const SexierString& theValueName, ulong theType, const uchar* theValue, ulong theLength);

	                          
	void					ProcessDemo();

public:
	SexierAppBase();
	virtual ~SexierAppBase();

	                    
	virtual MusicInterface*	CreateMusicInterface(AppWindow theHWnd);
	virtual void			InitHook();
	virtual void			ShutdownHook();	
	virtual void			PreTerminate();
	virtual void			LoadingThreadProc();
	virtual void			WriteToRegistry();
	virtual void			ReadFromRegistry();
	virtual Dialog*			NewDialog(int theDialogId, bool isModal, const SexierString& theDialogHeader, const SexierString& theDialogLines, const SexierString& theDialogFooter, int theButtonMode);		
	virtual void			PreDisplayHook();

	                 
	virtual void			BeginPopup();
	virtual void			EndPopup();
	virtual int				MsgBox(const std::string &theText, const std::string &theTitle = "Message", int theFlags = AppMessageOK);
	virtual int				MsgBox(const std::wstring &theText, const std::wstring &theTitle = L"Message", int theFlags = AppMessageOK);
	virtual void			Popup(const std::string& theString);
	virtual void			Popup(const std::wstring& theString);
	virtual void			LogScreenSaverError(const SexierString&theError);
	virtual void			SafeDeleteWidget(Widget* theWidget);	

	virtual void			URLOpenFailed(const SexierString& theURL);
	virtual void			URLOpenSucceeded(const SexierString& theURL);
	virtual bool			OpenURL(const SexierString& theURL, bool shutdownOnOpen = false);
	virtual SexierString		GetProductVersion(const SexierString& thePath);

	virtual void			SEHOccured();
	virtual SexierString		GetGameSEHInfo();
	virtual void			GetSEHWebParams(DefinesMap* theDefinesMap);
	virtual void			Shutdown();	

	virtual void			DoParseCmdLine();
	virtual void			ParseCmdLine(const SexierString& theCmdLine);
	virtual void			HandleCmdLineParam(const SexierString& theParamName, const SexierString& theParamValue);
	virtual void			HandleNotifyGameMessage(int theType, int theParam);                                                                                              
	virtual void			HandleGameAlreadyRunning(); 

	virtual void			Start();	
	virtual void			Init();	
	virtual void			PreDDInterfaceInitHook();
	virtual void			PostDDInterfaceInitHook();
	virtual bool			ChangeDirHook(const char *theIntendedPath);
	virtual void			PlaySample(int theSoundNum);
	virtual void			PlaySample(int theSoundNum, int thePan);

	virtual double			GetMasterVolume();
	virtual double			GetMusicVolume();
	virtual double			GetSfxVolume();
	virtual bool			IsMuted();

	virtual void			SetMasterVolume(double theVolume);
	virtual void			SetMusicVolume(double theVolume);
	virtual void			SetSfxVolume(double theVolume);	
	virtual void			Mute(bool autoMute = false);
	virtual void			Unmute(bool autoMute = false);

	void					StartLoadingThread();
	virtual double			GetLoadingThreadProgress();	

	void					CopyToClipboard(const SexierString& theString);
	SexierString				GetClipboard();

	void					SetCursor(int theCursorNum);
	int						GetCursor();
	void					EnableCustomCursors(bool enabled);	
	virtual DDImage*		GetImage(const SexierString& theFileName, bool commitBits = true);
	virtual SharedImageRef	GetSharedImage(const SexierString& theFileName, const SexierString& theVariant = _S(""), bool* isNew = NULL);

	void					CleanSharedImages();
	void					PrecacheAdditive(MemoryImage* theImage);
	void					PrecacheAlpha(MemoryImage* theImage);
	void					PrecacheNative(MemoryImage* theImage);
	void					SetCursorImage(int theCursorNum, Image* theImage);

	DDImage*				CreateCrossfadeImage(Image* theImage1, const Rect& theRect1, Image* theImage2, const Rect& theRect2, double theFadeFactor);
	void					ColorizeImage(Image* theImage, const Color& theColor);
	DDImage*				CreateColorizedImage(Image* theImage, const Color& theColor);
	DDImage*				CopyImage(Image* theImage, const Rect& theRect);
	DDImage*				CopyImage(Image* theImage);
	void					MirrorImage(Image* theImage);
	void					FlipImage(Image* theImage);
	void					RotateImageHue(Sexier::MemoryImage *theImage, int theDelta);
	ulong					HSLToRGB(int h, int s, int l);
	ulong					RGBToHSL(int r, int g, int b);
	void					HSLToRGB(const Pixel32* theSource, Pixel32* theDest, int theSize);
	void					RGBToHSL(const Pixel32* theSource, Pixel32* theDest, int theSize);

	void					AddMemoryImage(MemoryImage* theMemoryImage);
	void					RemoveMemoryImage(MemoryImage* theMemoryImage);
	void					Remove3DData(MemoryImage* theMemoryImage);
	virtual void			SwitchScreenMode();
	virtual void			SwitchScreenMode(bool wantWindowed);
	virtual void			SwitchScreenMode(bool wantWindowed, bool is3d, bool force = false);
	virtual void			SetAlphaDisabled(bool isDisabled);
	
	virtual Dialog*			DoDialog(int theDialogId, bool isModal, const SexierString& theDialogHeader, const SexierString& theDialogLines, const SexierString& theDialogFooter, int theButtonMode);
	virtual Dialog*			GetDialog(int theDialogId);
	virtual void			AddDialog(int theDialogId, Dialog* theDialog);
	virtual void			AddDialog(Dialog* theDialog);
	virtual bool			KillDialog(int theDialogId, bool removeWidget, bool deleteWidget);
	virtual bool			KillDialog(int theDialogId);
	virtual bool			KillDialog(Dialog* theDialog);
	virtual int				GetDialogCount();
	virtual void			ModalOpen();
	virtual void			ModalClose();	
	virtual void			DialogButtonPress(int theDialogId, int theButtonId);
	virtual void			DialogButtonDepress(int theDialogId, int theButtonId);

	virtual void			GotFocus();
	virtual void			LostFocus();	
	virtual bool			IsAltKeyUsed(AppKeyParam wParam);
	virtual bool			DebugKeyDown(int theKey);	
	virtual bool			DebugKeyDownAsync(int theKey, bool ctrlDown, bool altDown);
	virtual void			CloseRequestAsync();
	bool					Is3DAccelerated();
	bool					Is3DAccelerationSupported();
	bool					Is3DAccelerationRecommended();
	void					DemoSyncRefreshRate();
	void					Set3DAcclerated(bool is3D, bool reinit = true);
	virtual void			Done3dTesting();
	virtual SexierString		NotifyCrashHook();                                            
	
	virtual bool			CheckSignature(const Buffer& theBuffer, const SexierString& theFileName);
	virtual bool			DrawDirtyStuff();
	virtual void			Redraw(Rect* theClipRect);

	                            
	bool					LoadProperties(const SexierString& theFileName, bool required, bool checkSig);
	bool					LoadProperties();
	virtual void			InitPropertiesHook();

	                          
	void					LoadResourceManifest();
	void					ShowResourceError(bool doExit = false);
	
	bool					GetBoolean(const SexierString& theId);
	bool					GetBoolean(const SexierString& theId, bool theDefault);
	int						GetInteger(const SexierString& theId);
	int						GetInteger(const SexierString& theId, int theDefault);
	double					GetDouble(const SexierString& theId);
	double					GetDouble(const SexierString& theId, double theDefault);
	SexierString				GetString(const SexierString& theId);
	SexierString				GetString(const SexierString& theId, const SexierString& theDefault);

	StringVector			GetStringVector(const SexierString& theId);

	void					SetBoolean(const SexierString& theId, bool theValue);
	void					SetInteger(const SexierString& theId, int theValue);
	void					SetDouble(const SexierString& theId, double theValue);
	void					SetString(const SexierString& theId, const std::wstring& theValue);
	
	                      
	bool					PrepareDemoCommand(bool required);
	void					WriteDemoTimingBlock();
	void					WriteDemoBuffer();
	bool					ReadDemoBuffer(SexierString&theError);         
	void					DemoSyncBuffer(Buffer* theBuffer);
	void					DemoSyncString(SexierString* theString);
	void					DemoSyncInt(int* theInt);
	void					DemoSyncBool(bool* theBool);
	void					DemoAssertStringEqual(const SexierString& theString);
	void					DemoAssertIntEqual(int theInt);
	void					DemoAddMarker(const SexierString& theString);
	void					DemoRegisterHandle(DemoHandle theHandle);
	void					DemoWaitForHandle(DemoHandle theHandle);
	bool					DemoCheckHandle(DemoHandle theHandle);
	

	                          
	bool					RegistryGetSubKeys(const SexierString& theKeyName, StringVector* theSubKeys);
	bool					RegistryReadString(const SexierString& theValueName, SexierString* theString);
	bool					RegistryReadInteger(const SexierString& theValueName, int* theValue);
	bool					RegistryReadBoolean(const SexierString& theValueName, bool* theValue);
	bool					RegistryReadData(const SexierString& theValueName, uchar* theValue, ulong* theLength);
	bool					RegistryWriteString(const SexierString& theValueName, const SexierString& theString);
	bool					RegistryWriteInteger(const SexierString& theValueName, int theValue);
	bool					RegistryWriteBoolean(const SexierString& theValueName, bool theValue);
	bool					RegistryWriteData(const SexierString& theValueName, const uchar* theValue, ulong theLength);
	bool					RegistryEraseKey(const SexierString& theKeyName);
	void					RegistryEraseValue(const SexierString& theValueName);

	                      
	bool					WriteBufferToFile(const SexierString& theFileName, const Buffer* theBuffer);
	bool					ReadBufferFromFile(const SexierString& theFileName, Buffer* theBuffer, bool dontWriteToDemo = false);         
	bool					WriteBytesToFile(const SexierString& theFileName, const void *theData, unsigned long theDataLen);
	bool					FileExists(const SexierString& theFileName);
	bool					EraseFile(const SexierString& theFileName);

	               
	virtual void			DoMainLoop();
	virtual bool			UpdateAppStep(bool* updated);
	virtual bool			UpdateApp();
	int						InitDDInterface();
	void					ClearUpdateBacklog(bool relaxForASecond = false);
	bool					IsScreenSaver();
	virtual bool			AppCanRestore();
#ifdef _WIN32
	static LRESULT CALLBACK	WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);	
#endif

	bool					IsPreviewSaver();
	bool					IsParticleEditor();
};

extern SexierAppBase* gSexierAppBase;

};

#endif                    
