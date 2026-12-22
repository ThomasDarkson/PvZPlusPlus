#include <map>
#include "../CloudyDay.h"
#include "../../openfl/jit/config.hpp"
#include "QuickplayScreen.h"
#include "../../Resources.h"
#include "../../LawnApp.h"
#include "../../Sexier.TodLib/TodCommon.h"
#include "../../SexierAppFramework/WidgetManager.h"
#include "GameSelector.h"
#include "GameButton.h"
#include "../../Sexier.TodLib/TodDebug.h"
#include "../../Sexier.TodLib/TodFoley.h"
#include "../../GameConstants.h"
#include "../../Sexier.TodLib/Reanimator.h"
#include "../System/PlayerInfo.h"
#include "../../Sexier.TodLib/TodStringFile.h"

const Rect aScrollArea = {10, 221, BOARD_WIDTH - 20, 5};

int slideDownCounter = 0;

                   
QuickplayWidget::QuickplayWidget(LawnApp* theApp) {
	TodLoadResources("DelayLoad_LevelSelector");
	mApp = theApp;
	mWidth = BOARD_WIDTH;
	mHeight = BOARD_HEIGHT;

	mIsScrollable = false;
	mScrollAmount = 0;
	mScrollPosition = 0;
	mScrollableDown = false;
	mIsDraggingThumb = false;
	mMouseIsDragging = false;
	mIsSwiping = false;
	mSwipeStartX = -1;
	mSwipeVelocityX = 0.0f;
	mTrackWidth = 780;
	mSwitchStagesCounter = -1;
	mHasFinishedSliding = false;
	mIsSlidingOut = false;
	mSlidingOutCounter = -1;
	mSwipeJustReleased = false;

	mPoolStageButton = MakeNewButton(
		QuickplayWidget::Quickplay_PoolStage,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON,
		Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT,
		Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED
	);
	mPoolStageButton->mClip = false;
	mPoolStageButton->Resize(251.6f, 340.5f, Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT->mWidth, Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT->mHeight);
	mPoolStageButton->mTranslateX = 0;
	mPoolStageButton->mTranslateY = 0;

	mNightStageButton = MakeNewButton(
		QuickplayWidget::Quickplay_NightStage,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON,
		Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT,
		Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED
	);
	mNightStageButton->mClip = false;
	mNightStageButton->Resize(104, 370.95f, Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT->mWidth, Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT->mHeight);
	mNightStageButton->mTranslateX = 0;
	mNightStageButton->mTranslateY = 0;

	mFogStageButton = MakeNewButton(
		QuickplayWidget::Quickplay_FogStage,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON,
		Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT,
		Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED
	);
	mFogStageButton->mClip = false;
	mFogStageButton->Resize(368.7f, 328.25f, Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT->mWidth, Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT->mHeight);
	mFogStageButton->mTranslateX = 0;
	mFogStageButton->mTranslateY = 0;

	mRoofStageButton = MakeNewButton(
		QuickplayWidget::Quickplay_RoofStage,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON,
		Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT,
		Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED
	);
	mRoofStageButton->mClip = false;
	mRoofStageButton->Resize(474, 389.15f, Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT->mWidth, Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT->mHeight);
	mRoofStageButton->mTranslateX = 0;
	mRoofStageButton->mTranslateY = 0;

	mDayStageButton = MakeNewButton(
		QuickplayWidget::Quickplay_DayStage,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON,
		Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT,
		Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED
	);
	mDayStageButton->mClip = false;
	mDayStageButton->Resize(8.55f, 432.05f, Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT->mWidth, Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT->mHeight);
	mDayStageButton->mTranslateX = 0;
	mDayStageButton->mTranslateY = 0;

    mCloudyButton = MakeNewButton(-100, this, _S(""), nullptr, IMAGE_BLANK, IMAGE_BLANK, IMAGE_BLANK);
    mCloudyButton->mBtnNoDraw = true;
    mCloudyButton->Resize(584, 291, 154, 197);
#ifdef OPENFL_HOST
    mCloudyButton->mHostedHitImage = pvz_host_dialog_image("cloudy_day_button");
#endif
    for (int index = 0; index < 13; ++index)
    {
        auto* button = new ButtonWidget(200 + index, this);
        button->mFrameNoDraw = true;
        button->mDoFinger = true;
        button->mVisible = button->mMouseVisible = false;
        button->Resize(10 + index * 186, 35, IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mWidth,
            IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight);
        mCloudyLevelButtons[index] = button;
    }
    mCloudyButton->SetDisabled(!CloudyDay::Unlocked(mApp));
    mCloudyButton->mVisible = true;
    mCloudyButton->mMouseVisible = CloudyDay::Unlocked(mApp);

	thePreviousId = -1;
	theCurrentId = 1;

	const int aPlayerLevel = mApp->mPlayerInfo
		? (mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->mLevel)
		: 1;

	for (int i = 0; i < FINAL_LEVEL; i++) {
		int aLevel = i + 1;
		int aStage = (int) (i / 10.0f);
		int aSubLevel = aLevel % 10;
		ButtonWidget* aLevelButton = new ButtonWidget(QuickplayWidget::Quickplay_RIP + aLevel, this);
		mLevelButtons[i] = aLevelButton;
		aLevelButton->mDoFinger = true;
		aLevelButton->mFrameNoDraw = true;
#ifdef OPENFL_HOST
        aLevelButton->mMouseVisible = false;
#endif
		aLevelButton->Resize(10 + 186 * aSubLevel, -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mWidth, IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight);
		if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
		{
			aLevelButton->mVisible = true;
		}
		else
		{
			aLevelButton->mVisible = i < aPlayerLevel;
		}
	}

	mPreviousScrollPosition = 0;

	if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
	{
		mMaxScrollPosition = 1069;
	}
	else
	{
		mMaxScrollPosition = 20 + 186 * pvz_min(aPlayerLevel - 1, 9) + 175 - BOARD_WIDTH;
	}

	if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
	{
		mNightStageButton->SetDisabled(false);
		mPoolStageButton->SetDisabled(false);
		mFogStageButton->SetDisabled(false);
		mRoofStageButton->SetDisabled(false);
	}
	else
	{
		mNightStageButton->SetDisabled(aPlayerLevel < 11);
		mPoolStageButton->SetDisabled(aPlayerLevel < 21);
		mFogStageButton->SetDisabled(aPlayerLevel < 31);
		mRoofStageButton->SetDisabled(aPlayerLevel < 41);
	}

	mNightStageButton->mVisible = !mNightStageButton->mDisabled;
	mPoolStageButton->mVisible = !mPoolStageButton->mDisabled;
	mFogStageButton->mVisible = !mFogStageButton->mDisabled;
	mRoofStageButton->mVisible = !mRoofStageButton->mDisabled;

	mBackButton = MakeNewButton(
		QuickplayWidget::Quickplay_Back,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_BLANK,
		Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT,
		Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED
	);
	mBackButton->mClip = false;
	mBackButton->Resize(278, 528.5f, Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT->mWidth, Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT->mHeight);
	mBackButton->mTranslateX = 0;
	mBackButton->mTranslateY = 0;

	mRIPButton = MakeNewButton(
		QuickplayWidget::Quickplay_RIP,
		this,
		_S(""),
		nullptr,
		Sexier::IMAGE_BLANK,
		Sexier::IMAGE_BLANK,
		Sexier::IMAGE_BLANK
	);
	mRIPButton->mClip = false;
	mRIPButton->Resize(11.85f, 311, 99, 96);
	mRIPButton->mTranslateX = 0;
	mRIPButton->mTranslateY = 0;
	mRIPButton->mVisible = mRIPButton->mMouseVisible = mApp->HasFinishedAdventure();
	mRIPButton->SetDisabled(!mApp->HasFinishedAdventure());
}

QuickplayWidget::~QuickplayWidget() {
    delete mCloudyButton;
    for (auto* button : mCloudyLevelButtons) delete button;
	if (mPoolStageButton)
		delete mPoolStageButton;
	if (mNightStageButton)
		delete mNightStageButton;
	if (mFogStageButton)
		delete mFogStageButton;
	if (mRoofStageButton)
		delete mRoofStageButton;
	if (mDayStageButton)
		delete mDayStageButton;
	for (ButtonWidget* aLevelButton : mLevelButtons) delete aLevelButton;
	if (mBackButton)
		delete mBackButton;
	if (mRIPButton)
		delete mRIPButton;
}

void QuickplayWidget::Update() {
	mPoolStageButton->MarkDirty();
	mNightStageButton->MarkDirty();
	mFogStageButton->MarkDirty();
	mRoofStageButton->MarkDirty();
	mDayStageButton->MarkDirty();
	for (ButtonWidget* aButton : mLevelButtons) aButton->MarkDirty();
	mBackButton->MarkDirty();

	if (mIsSlidingOut)
	{
		if (mSlidingOutCounter > 0)
		{
			mSlidingOutCounter--;
			{
				int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RoofStage)) - 1;
				for (int aLevel = 0; aLevel < 10; aLevel++) {
					ButtonWidget* aLevelButton = mLevelButtons[10 * aCurStage + aLevel];
					aLevelButton->MarkAllDirty();
					aLevelButton->mY = TodAnimateCurveFloatTime(50, 0, mSlidingOutCounter, 35, -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, TodCurves::CURVE_LINEAR);
					aLevelButton->MarkDirty();
#ifndef OPENFL_HOST
					mWidgetManager->RehupMouse();
#endif
				}
			}
		}
		else if (mSlidingOutCounter == 0)
		{
			mSlidingOutCounter = -1;
			mApp->mGameSelector->SlideTo(0, 0);
			mApp->mGameSelector->mWidgetManager->SetFocus(mApp->mGameSelector);
			mApp->mGameSelector->DisableButtons(false);
		}
	}

	if (mWidgetManager->mFocusWidget == this)
	{
		if (mIsScrollable)
		{
			const bool IS_DOWN = mWidgetManager->mFocusWidget->mIsDown;

			if (!mScrollableDown && IS_DOWN) {
				if (aScrollArea.Contains((mWidgetManager->mLastMouseX - mX), (mWidgetManager->mLastMouseY - mY)))
				{
					mScrollableDown = true;
					mIsDraggingThumb = true;
					float aThumbWidth = (mApp->mWidth / (mApp->mWidth + mMaxScrollPosition)) * mTrackWidth;
					float aScrollPosition = ((mWidgetManager->mLastMouseX - mX) - (aThumbWidth / 2.0f)) / (mTrackWidth - aThumbWidth) * mMaxScrollPosition;
					mScrollPosition = pvz_max(0, pvz_min(aScrollPosition, mMaxScrollPosition));
				}
			}
			else if (mScrollableDown && IS_DOWN) {
				if (mIsDraggingThumb)
				{
					float aThumbWidth = (mApp->mWidth / (mApp->mWidth + mMaxScrollPosition)) * mTrackWidth;
					float aScrollPosition = ((mWidgetManager->mLastMouseX - mX) - (aThumbWidth / 2.0f)) / (mTrackWidth - aThumbWidth) * mMaxScrollPosition;
					mScrollPosition = pvz_max(0, pvz_min(aScrollPosition, mMaxScrollPosition));
				}
			}
			else {
				mScrollableDown = false;
				mIsDraggingThumb = false;
			}

			if (IS_DOWN && !mIsDraggingThumb && !mIsSwiping)
			{
				if ((mWidgetManager->mLastMouseY - mY) < BOARD_HEIGHT / 2)
				{
					mSwipeStartX = (mWidgetManager->mLastMouseX - mX);
					mIsSwiping = true;
				}
			}

			if (!IS_DOWN)
			{
				mIsSwiping = false;
				mSwipeJustReleased = true;
			}

			if (mIsSwiping)
			{
				float deltaX = (mWidgetManager->mLastMouseX - mX) - mSwipeStartX;

				mSwipeVelocityX -= deltaX * 0.01f;
				mSwipeVelocityX -= mSwipeVelocityX * 0.1f;
				mScrollAmount += mSwipeVelocityX;

				mSwipeStartX = (mWidgetManager->mLastMouseX - mX);
			}

			if (mSwipeJustReleased)
			{
				mScrollAmount += mSwipeVelocityX * 0.1f;
				mSwipeVelocityX *= 0.95f;

				if (fabs(mSwipeVelocityX) < 0.1f)
				{
					mSwipeVelocityX = 0.0f;
					mSwipeJustReleased = false;
				}
			}
		}

		if (!mHasFinishedSliding && mApp->mGameSelector->mSlideCounter == 0)
		{
			mSwitchStagesCounter = 50;
			mHasFinishedSliding = true;

			const int aPlayerLevel = mApp->mPlayerInfo
				? (mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->mLevel)
				: 1;

			if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
			{
				mNightStageButton->SetDisabled(false);
				mPoolStageButton->SetDisabled(false);
				mFogStageButton->SetDisabled(false);
				mRoofStageButton->SetDisabled(false);
			}
			else 
			{
				mNightStageButton->SetDisabled(aPlayerLevel < 11);
				mPoolStageButton->SetDisabled(aPlayerLevel < 21);
				mFogStageButton->SetDisabled(aPlayerLevel < 31);
				mRoofStageButton->SetDisabled(aPlayerLevel < 41);
			}

			mNightStageButton->mVisible = !mNightStageButton->mDisabled;
			mPoolStageButton->mVisible = !mPoolStageButton->mDisabled;
			mFogStageButton->mVisible = !mFogStageButton->mDisabled;
			mRoofStageButton->mVisible = !mRoofStageButton->mDisabled;

			{
				int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RoofStage)) - 1;
				for (int aLevel = 0; aLevel < 10; aLevel++) {
					const int theLevel = 10 * aCurStage + aLevel;
					ButtonWidget* aLevelButton = mLevelButtons[theLevel];

					if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
					{
						aLevelButton->mVisible = true;
					}
					else
					{
						aLevelButton->mVisible = theLevel < aPlayerLevel;
					}
				}
			}
		}


		if (mHasFinishedSliding)
		{
			if (mSwitchStagesCounter > 0)
			{
				mSwitchStagesCounter--;

				if (!mIsSlidingOut)
				{
					{
						int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(thePreviousId, QuickplayWidget::Quickplay_RoofStage)) - 1;
						for (int aLevel = 0; aLevel < 10; aLevel++) {
							ButtonWidget* aLevelButton = mLevelButtons[10 * aCurStage + aLevel];
							aLevelButton->MarkAllDirty();
							aLevelButton->mY = TodAnimateCurveFloatTime(100, 50, mSwitchStagesCounter, 35, -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, TodCurves::CURVE_LINEAR);
							aLevelButton->MarkDirty();
#ifndef OPENFL_HOST
							mWidgetManager->RehupMouse();
#endif
						}
					}

					{
						int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RoofStage)) - 1;
						for (int aLevel = 0; aLevel < 10; aLevel++) {
							ButtonWidget* aLevelButton = mLevelButtons[10 * aCurStage + aLevel];
							aLevelButton->MarkAllDirty();
							aLevelButton->mY = TodAnimateCurveFloatTime(50, 0, mSwitchStagesCounter, -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, 35, TodCurves::CURVE_LINEAR);
							aLevelButton->MarkDirty();
#ifndef OPENFL_HOST
							mWidgetManager->RehupMouse();
#endif
						}
					}
				}

				if (mSwitchStagesCounter == 50)
				{
					mScrollPosition = 0;
					mScrollAmount = 0;
					mSwipeVelocityX = 0;
					mIsSwiping = false;
					mSwipeJustReleased = false;
				}

			}
			else if (mSwitchStagesCounter == 0)
			{
				mSwitchStagesCounter = -1;

				if (thePreviousId != theCurrentId && thePreviousId >= QuickplayWidget::Quickplay_DayStage && thePreviousId <= QuickplayWidget::Quickplay_RoofStage)
				{
					int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(thePreviousId, QuickplayWidget::Quickplay_RoofStage)) - 1;
					for (int aLevel = 0; aLevel < 10; aLevel++) {
						ButtonWidget* aLevelButton = mLevelButtons[10 * aCurStage + aLevel];
						aLevelButton->mVisible = false;
					}
				}

				DisableButtons(false);
				mIsScrollable = mMaxScrollPosition > 0;
			}
		}
	}


	Widget::Update();
	float aScrollSpeed = 1 + abs(mScrollAmount);
	mMaxScrollPosition = pvz_max(0.0f, mMaxScrollPosition);
	mScrollPosition = ClampFloat(mScrollPosition + mScrollAmount * aScrollSpeed, 0, mMaxScrollPosition);
	mScrollAmount *= 0.9f;
#ifdef OPENFL_HOST
    if (mCloudySelected && mHasFinishedSliding && !mIsSlidingOut && mCloudySlideInCounter > 0)
        --mCloudySlideInCounter;
    LayoutHostedLevels();
#endif
}

static Image* TryRIPImage(const char* theName)
{
	static std::map<std::string, Image*> aCache;
	auto aFound = aCache.find(theName);
	if (aFound != aCache.end()) return aFound->second;
	Image* anImage = nullptr;
#ifdef OPENFL_HOST
	anImage = gSexierAppBase->GetImage(std::string("../widescreen-assets/dialogs/") + theName, false);
#endif
	aCache[theName] = anImage;
	return anImage;
}

static void DrawRIPLever(Graphics* g, bool theOn)
{
	Image* aHolder = TryRIPImage("rip_lever_holder");
	Image* aStick = TryRIPImage(theOn ? "rip_lever_stick_pressed" : "rip_lever_stick");
	if (aHolder && aStick)
	{
		g->DrawImageF(aHolder, 11.85f, 311.0f);
		if (!theOn) g->DrawImage(aStick, 72, 318);
		else g->DrawImage(aStick, 69, 374);
		return;
	}
	g->SetColor(Color(40, 40, 40));
	g->FillRect(12, 311, 99, 96);
	g->SetColor(theOn ? Color(200, 40, 40) : Color(110, 110, 110));
	g->FillRect(16, 315, 91, 88);
	g->SetColor(Color::White);
	TodDrawString(g, _S("R.I.P."), 61, 355, FONT_DWARVENTODCRAFT18, Color::White, DS_ALIGN_CENTER);
	TodDrawString(g, theOn ? _S("ON") : _S("OFF"), 61, 377, FONT_DWARVENTODCRAFT18, Color::White, DS_ALIGN_CENTER);
}

void QuickplayWidget::Draw(Graphics* g) {
    const bool cloudyUnlocked = CloudyDay::Unlocked(mApp);
    mCloudyButton->SetDisabled(!cloudyUnlocked || mIsSlidingOut || !mHasFinishedSliding);
    mCloudyButton->mVisible = true;
    mCloudyButton->mMouseVisible = cloudyUnlocked && !mIsSlidingOut && mHasFinishedSliding;
	g->DrawImage(IMAGE_ZOMBATAR_MAIN_BG, 0, 0);
	if (mApp->HasFinishedAdventure()) DrawRIPLever(g, mApp->mRIPMode);

    if (mCloudyButton->mVisible)
    {
        const char* cloudyImage = !cloudyUnlocked ? "cloudy_day_button_blank" :
            (mCloudySelected || mCloudyButton->mIsDown) && !mIsSlidingOut ? "cloudy_day_button_pressed" :
            mCloudyButton->mIsOver && !mCloudyButton->mDisabled && !mIsSlidingOut ? "cloudy_day_button_hover" :
            "cloudy_day_button";
        const bool normalImage = std::string(cloudyImage) == "cloudy_day_button";
        const int drawWidth = normalImage ? 161 : mCloudyButton->mWidth;
        const int drawHeight = normalImage ? 203 : mCloudyButton->mHeight;
        const int drawX = normalImage ? mCloudyButton->mX - (drawWidth - mCloudyButton->mWidth) / 2 : mCloudyButton->mX;
        const int drawY = normalImage ? mCloudyButton->mY - (drawHeight - mCloudyButton->mHeight) / 2 : mCloudyButton->mY;
        g->DrawImage(pvz_host_dialog_image(cloudyImage), drawX, drawY, drawWidth, drawHeight);
    }


	Graphics leafG(*g);
	leafG.mTransX -= BOARD_WIDTH;
	for (int i = 0; i < 3; i++)
	{
		mApp->ReanimationGet(mApp->mGameSelector->mFlowerReanimID[i])->Draw(&leafG);
	}

    if (mCloudySelected) DrawCloudyLevels(g);
    else
    {
	if (thePreviousId != theCurrentId)
	{
		int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(thePreviousId, QuickplayWidget::Quickplay_RIP)) - 1;
		for (int aLevel = 0; aLevel < 10; aLevel++)
			DrawButton(g, 10 * aCurStage + aLevel);
	}

	{
		int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RIP)) - 1;
		for (int aLevel = 0; aLevel < 10; aLevel++)
			DrawButton(g, 10 * aCurStage + aLevel);
	}
    }

	if (mIsScrollable)
	{
		float aThumbWidth = (mApp->mWidth / (mApp->mWidth + mMaxScrollPosition)) * mTrackWidth;
		const float aThumbX = 10 + mScrollPosition / (float)mMaxScrollPosition * (mTrackWidth - aThumbWidth);
		const int aThumbAlpha = (int)(mScrollAmount * 10) != 0 || mIsDraggingThumb || aScrollArea.Contains((mWidgetManager->mLastMouseX - mX), (mWidgetManager->mLastMouseY - mY)) ? 255 : 128;

		Graphics gScrollBar(*g);
		gScrollBar.SetColorizeImages(true);

		gScrollBar.SetColor(Color(0x808080));
		gScrollBar.mColor.mAlpha = aThumbAlpha / 2;
		gScrollBar.FillRect(aScrollArea);

		gScrollBar.SetColor(Color::White);
		gScrollBar.mColor.mAlpha = aThumbAlpha;
		gScrollBar.FillRect(aThumbX, aScrollArea.mY, aThumbWidth, aScrollArea.mHeight);

		if (mApp->mWidgetManager->mFocusWidget == this)
		{
			bool onScroll = false;

			if (aScrollArea.Contains((mWidgetManager->mLastMouseX - mX), (mWidgetManager->mLastMouseY - mY)))
			{
				onScroll = true;
			}

			if (onScroll || mIsDraggingThumb)
			{
				mMouseIsDragging = true;
				if (mApp->mWidgetManager->mOverWidget)
					mApp->SetCursor(CURSOR_HAND);
			}
		}
	}
}

void QuickplayWidget::AddedToManager(WidgetManager* theWidgetManager)
{
	Widget::AddedToManager(theWidgetManager);
	this->AddWidget(mPoolStageButton);
	this->AddWidget(mNightStageButton);
	this->AddWidget(mFogStageButton);
	this->AddWidget(mRoofStageButton);
	this->AddWidget(mDayStageButton);
	for (ButtonWidget* aButton : mLevelButtons)	this->AddWidget(aButton);
	this->AddWidget(mBackButton);
	this->AddWidget(mRIPButton);
    AddWidget(mCloudyButton);
    PutBehind(mCloudyButton, mRoofStageButton);
    for (auto* button : mCloudyLevelButtons) AddWidget(button);
}

          
void QuickplayWidget::RemovedFromManager(WidgetManager* theWidgetManager)
{
	Widget::RemovedFromManager(theWidgetManager);
	this->RemoveWidget(mPoolStageButton);
	this->RemoveWidget(mNightStageButton);
	this->RemoveWidget(mFogStageButton);
	this->RemoveWidget(mRoofStageButton);
	this->RemoveWidget(mDayStageButton);
	for (ButtonWidget* aButton : mLevelButtons)	this->RemoveWidget(aButton);
	this->RemoveWidget(mBackButton);
	this->RemoveWidget(mRIPButton);
    RemoveWidget(mCloudyButton);
    for (auto* button : mCloudyLevelButtons) RemoveWidget(button);
}

          
void QuickplayWidget::OrderInManagerChanged()
{
	this->PutInfront(mPoolStageButton, this);
	this->PutInfront(mNightStageButton, this);
	this->PutInfront(mFogStageButton, this);
	this->PutInfront(mRoofStageButton, this);
	this->PutInfront(mDayStageButton, this);
	for (ButtonWidget* aButton : mLevelButtons)	this->PutInfront(aButton, this);
	this->PutInfront(mBackButton, this);
	this->PutInfront(mRIPButton, this);
    PutBehind(mCloudyButton, mRoofStageButton);
    for (auto* button : mCloudyLevelButtons) PutInfront(button, this);
	this->PutBehind(mApp->mGameSelector->mOverlayWidget, this);
}

void QuickplayWidget::ButtonDepress(int theId)
{
    if (theId == Quickplay_RIP && mCloudySelected) SelectStage(theCurrentId, false);
    if (theId >= 200 && theId < 213)
    {
        if (mCloudySlideInCounter == 0 && mHasFinishedSliding && !mIsSlidingOut)
            CloudyDay::Start(mApp, theId - 200);
        return;
    }
    if (theId == -100)
    {
        SelectCloudy();
        return;
    }
	if (theId == QuickplayWidget::Quickplay_RIP)
	{
		if (!mApp->HasFinishedAdventure()) return;
		if (!mApp->mRIPMode)
		{
			mApp->DoConfirmRIPMode();
			return;
		}
		else
		{
			mApp->mRIPMode = false;
		}
		mApp->mPlayerInfo->mRIPMode = mApp->mRIPMode;
		mApp->mPlayerInfo->SaveDetails();
		if (mApp->mGameSelector)
		{
			mApp->mGameSelector->mLevel = mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->GetLevel();
			mApp->mGameSelector->MarkDirty();
		}

#ifdef OPENFL_HOST
        RefreshModeSelection();
#else
		const int aPlayerLevel = mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->mLevel;

		if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
		{
			mNightStageButton->SetDisabled(false);
			mPoolStageButton->SetDisabled(false);
			mFogStageButton->SetDisabled(false);
			mRoofStageButton->SetDisabled(false);
		}
		else
		{
			mNightStageButton->SetDisabled(aPlayerLevel < 11);
			mPoolStageButton->SetDisabled(aPlayerLevel < 21);
			mFogStageButton->SetDisabled(aPlayerLevel < 31);
			mRoofStageButton->SetDisabled(aPlayerLevel < 41);
		}

		mNightStageButton->mVisible = !mNightStageButton->mDisabled;
		mPoolStageButton->mVisible = !mPoolStageButton->mDisabled;
		mFogStageButton->mVisible = !mFogStageButton->mDisabled;
		mRoofStageButton->mVisible = !mRoofStageButton->mDisabled;

		{
			int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RIP)) - 1;
			for (int aLevel = 0; aLevel < 10; aLevel++) {
				const int theLevel = 10 * aCurStage + aLevel;
				ButtonWidget* aLevelButton = mLevelButtons[theLevel];
				if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
				{
					aLevelButton->mVisible = true;
				}
				else
				{
					aLevelButton->mVisible = theLevel < aPlayerLevel;
				}
			}

			mPreviousScrollPosition = mScrollPosition;
			if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
			{
				mMaxScrollPosition = 1069;
			}
			else
			{
				mMaxScrollPosition = 20 + 186 * pvz_min(pvz_max(0, aPlayerLevel - 1 - (10 * aCurStage)), 9) + 175 - BOARD_WIDTH;
			}
		}

		mIsScrollable = mMaxScrollPosition > 0;

		int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min((aPlayerLevel + 10) / 10, QuickplayWidget::Quickplay_RoofStage));

		if (aCurStage > theCurrentId) aCurStage = theCurrentId;

		if (theCurrentId != thePreviousId)
			SelectStage(aCurStage, true);
#endif
	}
	if (theId > QuickplayWidget::Quickplay_RIP)
	{
		int level = theId - QuickplayWidget::Quickplay_RIP;
		mApp->KillGameSelector();
		mApp->PreNewGame(GameMode::GAMEMODE_ADVENTURE, false, level, true);
	}
}

void QuickplayWidget::ButtonMouseEnter(int theId)
{
	if (mApp->mGameSelector->mSlideCounter > 0)
		return;

	mApp->PlayFoley(FoleyType::FOLEY_BLEEP);
}

void QuickplayWidget::ButtonPress(int theId, int theClickCount)
{
    if (theId >= 200 && theId < 213)
    {
        mApp->PlaySample(SOUND_TAP);
        return;
    }
    if (theId == -100) return;
	if (theId < QuickplayWidget::Quickplay_RIP)
	{
		SelectStage(theId, true);
		return;
	}
	else if (theId == QuickplayWidget::Quickplay_RIP)
	{
		mApp->PlaySample(Sexier::SOUND_GRAVEBUTTON);
		return;
	}
	mApp->PlaySample(Sexier::SOUND_TAP);
}

void QuickplayWidget::SelectStage(int theId, bool doTransition)
{
	mCloudySelected = false;
	for (auto* button : mCloudyLevelButtons) button->mVisible = button->mMouseVisible = false;
	mIsScrollable = false;

	bool isStageButton = theId < QuickplayWidget::Quickplay_RIP;

	if (theId == QuickplayWidget::Quickplay_Back)
	{
		mIsSlidingOut = true;
		mSlidingOutCounter = 50;
		                                             
		mIsScrollable = false;
	}
	else
	{
		thePreviousId = theCurrentId;
		theCurrentId = theId;
	}

	if (doTransition)
	{
		mSwitchStagesCounter = 100;

		{
			const int aPlayerLevel = mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->mLevel;

			int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RIP)) - 1;
			for (int aLevel = 0; aLevel < 10; aLevel++) {
				const int theLevel = 10 * aCurStage + aLevel;
				ButtonWidget* aLevelButton = mLevelButtons[theLevel];
				if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
				{
					aLevelButton->mVisible = true;
				}
				else
				{
					aLevelButton->mVisible = theLevel < aPlayerLevel;
				}
			}

			mPreviousScrollPosition = mScrollPosition;
			if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
			{
				mMaxScrollPosition = 1069;
			}
			else
			{
				mMaxScrollPosition = 20 + 186 * pvz_min(pvz_max(0, aPlayerLevel - 1 - (10 * aCurStage)), 9) + 175 - BOARD_WIDTH;
			}
		}
	}
	else
	{
		mScrollPosition = 0;
		mScrollAmount = 0;
		mSwipeVelocityX = 0;
		mIsSwiping = false;
		mSwipeJustReleased = false;
	}

	if (isStageButton)
	{
		DisableButtons(true);
	}

	const bool ON_DAY = theId == QuickplayWidget::Quickplay_DayStage;
	const bool ON_NIGHT = theId == QuickplayWidget::Quickplay_NightStage;
	const bool ON_POOL = theId == QuickplayWidget::Quickplay_PoolStage;
	const bool ON_FOG = theId == QuickplayWidget::Quickplay_FogStage;
	const bool ON_ROOF = theId == QuickplayWidget::Quickplay_RoofStage;
	const bool ON_BACK = theId == QuickplayWidget::Quickplay_Back;

	mDayStageButton->mOverImage = ON_DAY ? IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT;
	mDayStageButton->mButtonImage = ON_DAY ? IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED: IMAGE_LEVELSELECTOR_DAY_BUTTON;
	mDayStageButton->mMouseVisible = !ON_DAY;
	mNightStageButton->mOverImage = ON_NIGHT ? IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT;
	mNightStageButton->mButtonImage = ON_NIGHT ? IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_NIGHT_BUTTON;
	mNightStageButton->mMouseVisible = !ON_NIGHT;
	mPoolStageButton->mOverImage = ON_POOL ? IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT;
	mPoolStageButton->mButtonImage = ON_POOL ? IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_POOL_BUTTON;
	mPoolStageButton->mMouseVisible = !ON_POOL;
	mFogStageButton->mOverImage = ON_FOG ? IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT;
	mFogStageButton->mButtonImage = ON_FOG ? IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_FOG_BUTTON;
	mFogStageButton->mMouseVisible = !ON_FOG;
	mRoofStageButton->mOverImage = ON_ROOF ? IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT;
	mRoofStageButton->mButtonImage = ON_ROOF ? IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED : IMAGE_LEVELSELECTOR_ROOF_BUTTON;
	mRoofStageButton->mMouseVisible = !ON_ROOF;
	mBackButton->mOverImage = ON_BACK ? IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED : IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT;
	mBackButton->mButtonImage = ON_BACK ? IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED : IMAGE_BLANK;
	                                        
}

void QuickplayWidget::DrawButton(Graphics* g, int theLevelIndex)
{
	ButtonWidget* aLevelButton = mLevelButtons[theLevelIndex];
	if (!aLevelButton->mVisible)	return;

	int aLevel = theLevelIndex;
	int aStage = theLevelIndex / 10;
	int aSubLevel = aLevel % 10;

	int theScrollPosition = mScrollPosition;
#ifndef OPENFL_HOST
	aLevelButton->mX = 10 + 186 * aSubLevel - theScrollPosition;
#endif

	if (aStage == 0)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_DAY_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}
	else if (aStage == 1)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_NIGHT_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}
	else if (aStage == 2)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_POOL_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}
	else if (aStage == 3)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_FOG_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}
	else if (aStage == 4 && aSubLevel == 9)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_BOSS_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}
	else if (aStage == 4)
	{
		g->DrawImage(IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL, aLevelButton->mX + 15, aLevelButton->mY + 20);
	}

	if (aLevelButton->mIsOver)
		g->DrawImage(IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT, aLevelButton->mX, aLevelButton->mY);
	else
		g->DrawImage(IMAGE_LEVELSELECTOR_LEVEL_BUTTON, aLevelButton->mX, aLevelButton->mY);

	SexierString aName = StrFormat(_S("Level %d-%d"), aStage + 1, aSubLevel + 1);
	Sexier::Font* theFont = aLevelButton->mIsOver ? Sexier::FONT_DWARVENTODCRAFT18 : Sexier::FONT_DWARVENTODCRAFT18YELLOW;
	Color theColor = aLevelButton->mIsOver ? Color(0x00FF00) : Color::White;
	TodDrawString(g, aName, aLevelButton->mX + 52 + 22 + 12.5f, aLevelButton->mY + 96 + 55, theFont, theColor, DS_ALIGN_CENTER);
}

void QuickplayWidget::MouseWheel(int theDelta)
{
	Widget::MouseWheel(theDelta);

	if (!mIsScrollable)	return;

#ifdef OPENFL_HOST
    LayoutHostedLevels();
#else
	mWidgetManager->RehupMouse();
#endif

	mScrollAmount -= theDelta;
	mScrollAmount -= mScrollAmount * 0.1f;
}

void QuickplayWidget::MouseUp(int theX, int theY)
{
	if (mMouseIsDragging && mApp->mWidgetManager->mFocusWidget == this && mApp->mWidgetManager->mOverWidget)
	{
		bool onScroll = false;

		if (aScrollArea.Contains((mWidgetManager->mLastMouseX - mX), (mWidgetManager->mLastMouseY - mY)))
		{
			onScroll = true;
		}

		if (!onScroll) mApp->SetCursor(CURSOR_POINTER);
	}

	Widget::MouseUp(theX, theY);
}

void QuickplayWidget::MouseMove(int theX, int theY)
{
	if (mMouseIsDragging && mApp->mWidgetManager->mFocusWidget == this && mApp->mWidgetManager->mOverWidget)
	{
		bool onScroll = false;

		if (aScrollArea.Contains((mWidgetManager->mLastMouseX - mX), (mWidgetManager->mLastMouseY - mY)))
		{
			onScroll = true;
		}

		if (!onScroll) mApp->SetCursor(CURSOR_POINTER);
	}

	Widget::MouseMove(theX, theY);
}

void QuickplayWidget::DisableButtons(bool isDisabled)
{
    mCloudyButton->SetDisabled(isDisabled || !CloudyDay::Unlocked(mApp));
    mCloudyButton->mVisible = true;
    mCloudyButton->mMouseVisible = CloudyDay::Unlocked(mApp) && !isDisabled;
	mPoolStageButton->SetDisabled(isDisabled);
	mNightStageButton->SetDisabled(isDisabled);
	mFogStageButton->SetDisabled(isDisabled);
	mRoofStageButton->SetDisabled(isDisabled);
	mDayStageButton->SetDisabled(isDisabled);
	mBackButton->SetDisabled(isDisabled);

	for (ButtonWidget* aLevelButton : mLevelButtons)	aLevelButton->SetDisabled(isDisabled);
}
#ifdef OPENFL_HOST
void QuickplayWidget::RefreshModeSelection()
{
		const int aPlayerLevel = mApp->mRIPMode ? mApp->mPlayerInfo->mRIPLevel : mApp->mPlayerInfo->mLevel;

    const int maxStage = mApp->HasFinishedAdventure() && !mApp->mRIPMode ? int(Quickplay_RoofStage) :
        pvz_min(int(Quickplay_RoofStage), (pvz_max(1, aPlayerLevel) - 1) / 10 + 1);
    const int stage = pvz_min(pvz_max(int(Quickplay_DayStage), theCurrentId), maxStage);
    if (stage != theCurrentId) SelectStage(stage, true);

		if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
		{
			mNightStageButton->SetDisabled(false);
			mPoolStageButton->SetDisabled(false);
			mFogStageButton->SetDisabled(false);
			mRoofStageButton->SetDisabled(false);
		}
		else
		{
			mNightStageButton->SetDisabled(aPlayerLevel < 11);
			mPoolStageButton->SetDisabled(aPlayerLevel < 21);
			mFogStageButton->SetDisabled(aPlayerLevel < 31);
			mRoofStageButton->SetDisabled(aPlayerLevel < 41);
		}

		mNightStageButton->mVisible = !mNightStageButton->mDisabled;
		mPoolStageButton->mVisible = !mPoolStageButton->mDisabled;
		mFogStageButton->mVisible = !mFogStageButton->mDisabled;
		mRoofStageButton->mVisible = !mRoofStageButton->mDisabled;

		{
			int aCurStage = pvz_max(QuickplayWidget::Quickplay_DayStage, pvz_min(theCurrentId, QuickplayWidget::Quickplay_RIP)) - 1;
			for (int aLevel = 0; aLevel < 10; aLevel++) {
				const int theLevel = 10 * aCurStage + aLevel;
				ButtonWidget* aLevelButton = mLevelButtons[theLevel];
				if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
				{
					aLevelButton->mVisible = true;
				}
				else
				{
					aLevelButton->mVisible = theLevel < aPlayerLevel;
				}
			}

			mPreviousScrollPosition = mScrollPosition;
			if (mApp->HasFinishedAdventure() && !mApp->mRIPMode)
			{
				mMaxScrollPosition = 1069;
			}
			else
			{
				mMaxScrollPosition = 20 + 186 * pvz_min(pvz_max(0, aPlayerLevel - 1 - (10 * aCurStage)), 9) + 175 - BOARD_WIDTH;
			}
		}

		mIsScrollable = mMaxScrollPosition > 0;

    mMaxScrollPosition = pvz_max(0.0f, mMaxScrollPosition);
    mScrollPosition = ClampFloat(mScrollPosition, 0, pvz_max(0.0f, mMaxScrollPosition));
    mScrollAmount = 0;
}
#endif

#ifdef OPENFL_HOST
void QuickplayWidget::LayoutHostedLevels()
{
    if (mCloudySelected)
    {
        for (auto* button : mLevelButtons) button->mVisible = button->mMouseVisible = false;
        LayoutCloudyLevels();
        return;
    }
    const int stage = pvz_max(Quickplay_DayStage, pvz_min(theCurrentId, Quickplay_RoofStage)) - 1;
    bool changed = false;
    for (int i = 0; i < FINAL_LEVEL; ++i)
    {
        ButtonWidget* button = mLevelButtons[i];
        const int x = 10 + 186 * (i % 10) - int(mScrollPosition);
        const int left = pvz_max(0, -x), top = pvz_max(0, -button->mY);
        const int right = pvz_max(0, x + button->mWidth - BOARD_WIDTH);
        const int bottom = pvz_max(0, button->mY + button->mHeight - BOARD_HEIGHT);
        const bool mouse = mVisible && !mIsSlidingOut && mHasFinishedSliding &&
            mSwitchStagesCounter < 0 && i / 10 == stage && button->mVisible && !button->mDisabled &&
            left + right < button->mWidth && top + bottom < button->mHeight;
        changed = changed || button->mX != x || button->mMouseVisible != mouse ||
            button->mMouseInsets.mLeft != left || button->mMouseInsets.mTop != top ||
            button->mMouseInsets.mRight != right || button->mMouseInsets.mBottom != bottom;
        button->mX = x;
        button->mMouseInsets = Insets(left, top, right, bottom);
        button->mMouseVisible = mouse;
    }
    if (changed && mWidgetManager) mWidgetManager->RehupMouse();
}
#endif

void QuickplayWidget::SelectCloudy()
{
    if (!CloudyDay::Unlocked(mApp) || mCloudySelected) return;
    mCloudySelected = true;
    mCloudySlideInCounter = 50;
    mIsSlidingOut = false;
    mSwitchStagesCounter = -1;
    mScrollPosition = mScrollAmount = mSwipeVelocityX = 0;
    mIsSwiping = mSwipeJustReleased = false;
    mMaxScrollPosition = 20 + 12 * 186 + mCloudyLevelButtons[12]->mWidth - BOARD_WIDTH;
    mIsScrollable = true;
    DisableButtons(false);
    for (auto* button : mLevelButtons) button->mVisible = button->mMouseVisible = false;
    for (auto* button : {mDayStageButton, mNightStageButton, mPoolStageButton, mFogStageButton, mRoofStageButton})
        button->mMouseVisible = true;
    mDayStageButton->mButtonImage = IMAGE_LEVELSELECTOR_DAY_BUTTON;
    mDayStageButton->mOverImage = IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT;
    mNightStageButton->mButtonImage = IMAGE_LEVELSELECTOR_NIGHT_BUTTON;
    mNightStageButton->mOverImage = IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT;
    mPoolStageButton->mButtonImage = IMAGE_LEVELSELECTOR_POOL_BUTTON;
    mPoolStageButton->mOverImage = IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT;
    mFogStageButton->mButtonImage = IMAGE_LEVELSELECTOR_FOG_BUTTON;
    mFogStageButton->mOverImage = IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT;
    mRoofStageButton->mButtonImage = IMAGE_LEVELSELECTOR_ROOF_BUTTON;
    mRoofStageButton->mOverImage = IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT;
    LayoutCloudyLevels();
    MarkDirty();
}

void QuickplayWidget::LayoutCloudyLevels()
{
    bool changed = false;
    for (int index = 0; index < 13; ++index)
    {
        auto* button = mCloudyLevelButtons[index];
        const int x = 10 + index * 186 - int(mScrollPosition);
        const int left = pvz_max(0, -x), right = pvz_max(0, x + button->mWidth - BOARD_WIDTH);
        const bool mouse = mVisible && !mIsSlidingOut && mHasFinishedSliding && mCloudySlideInCounter == 0 &&
            CloudyDay::LevelUnlocked(mApp, index) && left + right < button->mWidth;
        const int y = mIsSlidingOut ? TodAnimateCurveFloatTime(50, 0, mSlidingOutCounter, 35,
            -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, CURVE_LINEAR) :
            TodAnimateCurveFloatTime(50, 0, mCloudySlideInCounter,
                -IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT->mHeight, 35, CURVE_LINEAR);
        changed = changed || button->mX != x || button->mY != y || button->mMouseVisible != mouse;
        button->mX = x;
        button->mY = y;
        button->mVisible = true;
        button->SetDisabled(!CloudyDay::LevelUnlocked(mApp, index));
        button->mMouseVisible = mouse;
        button->mMouseInsets = Insets(left, 0, right, 0);
    }
    if (changed && mWidgetManager) mWidgetManager->RehupMouse();
}

void QuickplayWidget::DrawCloudyLevels(Graphics* g)
{
    for (int index = 0; index < 13; ++index)
    {
        auto* button = mCloudyLevelButtons[index];
        Image* thumbnail = index < 4 || index == 12 ? IMAGE_LEVELSELECTOR_DAY_THUMBNAIL :
            index < 8 ? IMAGE_LEVELSELECTOR_POOL_THUMBNAIL : IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL;
        g->DrawImage(thumbnail, button->mX + 15, button->mY + 20);
        g->DrawImage(button->mIsOver ? IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT : IMAGE_LEVELSELECTOR_LEVEL_BUTTON,
            button->mX, button->mY);
        const SexierString label = index == 12 ? _S("Endless") : _S("Cloudy Day ") + std::to_string(index + 1);
        TodDrawString(g, label, button->mX + 86, button->mY + 151,
            button->mIsOver ? FONT_DWARVENTODCRAFT18 : FONT_DWARVENTODCRAFT18YELLOW,
            button->mIsOver ? Color(0,255,0) : Color::White, DS_ALIGN_CENTER);
        if (!CloudyDay::LevelUnlocked(mApp, index))
        {
            g->SetColor(Color(0,0,0,155));
            g->FillRect(button->mX, button->mY, button->mWidth, button->mHeight);
        }
    }
    g->SetColor(Color::White);
}
