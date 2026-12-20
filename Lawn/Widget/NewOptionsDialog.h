#ifndef __NEWOPTIONSDIALOG_H__
#define __NEWOPTIONSDIALOG_H__

#include "../../SexierAppFramework/Dialog.h"
#include "../../SexierAppFramework/SliderListener.h"
#include "../../SexierAppFramework/CheckboxListener.h"

class LawnApp;
class LawnStoneButton;
class NewLawnButton;
namespace Sexier
{
	class Slider;
	class Checkbox;
};

class NewOptionsDialog : public Sexier::Dialog, public Sexier::SliderListener, public Sexier::CheckboxListener
{
protected:
	enum
	{
		NewOptionsDialog_Almanac,
		NewOptionsDialog_MainMenu,
		NewOptionsDialog_Restart,
		NewOptionsDialog_Update,
		NewOptionsDialog_MusicVolume,
		NewOptionsDialog_SoundVolume,
		NewOptionsDialog_Fullscreen,
		NewOptionsDialog_HardwareAcceleration,
		NewOptionsDialog_VideoGraphics,
		NewOptionsDialog_SoundSystem,
		NewOptionsDialog_Language,
#ifdef OPENFL_HOST
        NewOptionsDialog_WindowSize,
        NewOptionsDialog_FpsLimit,
        NewOptionsDialog_Sharpness,
        NewOptionsDialog_ScriptableCredits,
        NewOptionsDialog_WindowSizePrevious,
        NewOptionsDialog_ReportBug,
        NewOptionsDialog_GameplayModifiers,
        NewOptionsDialog_Controls
#endif
	};

public:
	#ifdef OPENFL_HOST
    LawnStoneButton* mWindowSizePreviousButton;
    LawnStoneButton* mWindowSizeNextButton;
    LawnStoneButton* mFpsLimitButton;
    Sexier::Slider* mSharpnessSlider;
    LawnStoneButton* mScriptableCreditsButton;
    LawnStoneButton* mReportBugButton;
    LawnStoneButton* mGameplayModifiersButton;
    LawnStoneButton* mControlsButton;
#endif
	LawnApp*				mApp;								        
	Sexier::Slider*			mMusicVolumeSlider;					        
	Sexier::Slider*			mSfxVolumeSlider;					        
	Sexier::Checkbox*			mFullscreenCheckbox;				        
	Sexier::Checkbox*			mHardwareAccelerationCheckbox;		        
	LawnStoneButton*		mAlmanacButton;						        
	LawnStoneButton*		mBackToMainButton;					        
	LawnStoneButton*		mRestartButton;						        
	NewLawnButton*			mBackToGameButton;					        
	LawnStoneButton*		mGameplayButton;
	LawnStoneButton*		mControllerButton;
	LawnStoneButton*		mLanguageButton;
	bool					mFromGameSelector;					        

public:
	NewOptionsDialog(LawnApp* theApp, bool theFromGameSelector);
	~NewOptionsDialog();

	int						GetPreferredHeight(int theWidth);
	void					AddedToManager(Sexier::WidgetManager* theWidgetManager);
	void					RemovedFromManager(Sexier::WidgetManager* theWidgetManager);
	void					Resize(int theX, int theY, int theWidth, int theHeight);
	void					Draw(Sexier::Graphics* g);
	void					SliderVal(int theId, double theVal);
	void					CheckboxChecked(int theId, bool checked);
	void					ButtonPress(int theId);
	void					ButtonDepress(int theId);
	void					KeyDown(Sexier::KeyCode theKey);
};

#endif
