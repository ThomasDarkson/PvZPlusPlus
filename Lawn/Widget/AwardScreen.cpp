#include "../Plant.h"
#include "../Board.h"
#include "GameButton.h"
#include "StoreScreen.h"
#include "AwardScreen.h"
#include "../ZenGarden.h"
#include "../SeedPacket.h"
#include "../../LawnApp.h"
#include "AlmanacDialog.h"
#include "../System/Music.h"
#include "../../Resources.h"
#include "../../GameConstants.h"
#include "../System/PlayerInfo.h"
#include "../../Sexier.TodLib/TodFoley.h"
#include "../../Sexier.TodLib/TodCommon.h"
#include "../../Sexier.TodLib/TodStringFile.h"
#ifdef OPENFL_HOST
#include "../../openfl/jit/config.hpp"
#endif
#include "AchievementsScreen.h"
#include "../../SexierAppFramework/WidgetManager.h"

          
                         
AwardScreen::AwardScreen(LawnApp* theApp, AwardType theAwardType, bool theShowingAchievements)
{
	mApp = theApp;
	mClip = false;
	mFadeInCounter = 180;
	mAwardType = theAwardType;
	TodLoadResources("DelayLoad_AwardScreen");
	                                      
	mShowingAchievements = false;
	
	if (theShowingAchievements) {
		mAchievementAnimTime = 0;

		for (int i = 0; i < (int)MAX_ACHIEVEMENTS; i++) {
			if (mApp->mPlayerInfo->mEarnedAchievements[i] && !mApp->mPlayerInfo->mShownAchievements[i]) {
				mShowingAchievements = mApp->mPlayerInfo->mShownAchievements[i] = true;

				AchievementScreenItem aAchievementItem{};
				aAchievementItem.mId = i;
				aAchievementItem.mStartAnimTime = 100 * mAchievementItems.size() + 150;
				aAchievementItem.mEndAnimTime = aAchievementItem.mStartAnimTime + 100;
				aAchievementItem.mStartY = 750;
				aAchievementItem.mY = aAchievementItem.mStartY;
				mAchievementItems.push_back(aAchievementItem);
			}
		}

#ifdef OPENFL_HOST
		for (int aId : pvz_host_unshown_achievements(mApp)) {
			mShowingAchievements = true;

			AchievementScreenItem aAchievementItem{};
			aAchievementItem.mId = aId;
			aAchievementItem.mStartAnimTime = 100 * mAchievementItems.size() + 150;
			aAchievementItem.mEndAnimTime = aAchievementItem.mStartAnimTime + 100;
			aAchievementItem.mStartY = 750;
			aAchievementItem.mY = aAchievementItem.mStartY;
			mAchievementItems.push_back(aAchievementItem);
		}
		pvz_host_mark_achievements_shown(mApp);
#endif

		if (mShowingAchievements)
		{
			TodLoadResources("DelayLoad_ChallengeScreen");
		}

		if (!mAchievementItems.empty()) {
			                                                            
			int aStep = 76;
			if (mAchievementItems.size() > 6)
				aStep = 456 / (int)mAchievementItems.size();
			int aDestY = 284 - ((aStep * (int)mAchievementItems.size()) / 2);

			for (size_t j = 0; j < mAchievementItems.size(); j++) {
				mAchievementItems[j].mDestY = aDestY;
				aDestY += aStep;
			}
		}

		mApp->WriteCurrentUserConfig();
	}

	int aLevel = mApp->mPlayerInfo->GetLevel();
	if (mAwardType == AWARD_CREDITS_ZOMBIENOTE)
	{
		TodLoadResources("DelayLoad_Background6");
		TodLoadResources("DelayLoad_ZombieNote");
		TodLoadResources("DelayLoad_Credits");
	}
	else if (mAwardType == AWARD_HELP_ZOMBIENOTE)
	{
		TodLoadResources("DelayLoad_Background1");
		TodLoadResources("DelayLoad_ZombieNote");
		TodLoadResources("DelayLoad_ZombieNoteHelp");
	}
	else if (mApp->IsAdventureMode())
	{
		if (aLevel == 10)
		{
			TodLoadResources("DelayLoad_Background1");
			TodLoadResources("DelayLoad_ZombieNote");
			TodLoadResources("DelayLoad_ZombieNote1");
		}
		else if (aLevel == 20)
		{
			TodLoadResources("DelayLoad_Background2");
			TodLoadResources("DelayLoad_ZombieNote");
			TodLoadResources("DelayLoad_ZombieNote2");
		}
		else if (aLevel == 30)
		{
			TodLoadResources("DelayLoad_Background1");
			TodLoadResources("DelayLoad_ZombieNote");
			TodLoadResources("DelayLoad_ZombieNote3");
		}
		else if (aLevel == 40)
		{
			TodLoadResources("DelayLoad_Background2");
			TodLoadResources("DelayLoad_ZombieNote");
			TodLoadResources("DelayLoad_ZombieNote4");
		}
		else if (aLevel == 50)
		{
			TodLoadResources("DelayLoad_Background1");
			TodLoadResources("DelayLoad_ZombieNote");
			TodLoadResources("DelayLoad_ZombieFinalNote");
		}
	}

	mStartButton = new GameButton(AwardScreen::AwardScreen_Start);
	mStartButton->mParentWidget = this;
	mStartButton->mButtonImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON;
	mStartButton->mOverImage = nullptr;
	mStartButton->mDownImage = nullptr;
	mStartButton->mDisabledImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_DISABLED;
	mStartButton->mOverOverlayImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_GLOW;
	mStartButton->SetFont(Sexier::FONT_DWARVENTODCRAFT15);
	mStartButton->mColors[ButtonWidget::COLOR_LABEL] = Color(213, 159, 43);
	mStartButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(213, 159, 43);
	mStartButton->Resize(324, 500, 156, 42);
	mStartButton->mTextOffsetY = -1;

	                       
	mContinueButton = new GameButton(AwardScreen::AwardScreen_Start);
	mContinueButton->mButtonImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON;
	mContinueButton->mOverImage = nullptr;
	mContinueButton->mDownImage = nullptr;
	mContinueButton->mDisabledImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_DISABLED;
	mContinueButton->mOverOverlayImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_GLOW;
	mContinueButton->SetFont(Sexier::FONT_DWARVENTODCRAFT15);
	mContinueButton->mColors[ButtonWidget::COLOR_LABEL] = Color(213, 159, 43);
	mContinueButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(213, 159, 43);
	mContinueButton->Resize(324, 515, 156, 42);
	mContinueButton->mParentWidget = this;
	mContinueButton->mTextOffsetY = -1;
	mContinueButton->mBtnNoDraw = true;
	mContinueButton->mDisabled = true;

	mMenuButton = new GameButton(AwardScreen::AwardScreen_Menu);
	mMenuButton->SetLabel(_S("[AWARD_MAIN_MENU_BUTTON]"));
	mMenuButton->mButtonImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON2;
	mMenuButton->mOverImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON2_GLOW;
	mMenuButton->mDownImage = nullptr;
	mMenuButton->SetFont(Sexier::FONT_BRIANNETOD12);
	mMenuButton->mColors[ButtonWidget::COLOR_LABEL] = Color(42, 42, 90);
	mMenuButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(42, 42, 90);
	mMenuButton->mParentWidget = this;
	mMenuButton->Resize(677, 16, 111, 26);
	mMenuButton->mTextOffsetY = 1;
	if (!mApp->HasFinishedAdventure() && aLevel <= 3)
	{
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
	}

	if (mAwardType == AWARD_CREDITS_ZOMBIENOTE)
	{
		mStartButton->SetLabel(_S("[ROLL_CREDITS]"));
		mStartButton->mButtonImage = Sexier::IMAGE_CREDITS_PLAYBUTTON;
		mStartButton->mOverImage = nullptr;
		mStartButton->mDownImage = nullptr;
		mStartButton->mDisabledImage = nullptr;
		mStartButton->mOverOverlayImage = nullptr;
		mStartButton->SetFont(Sexier::FONT_HOUSEOFTERROR20);
		mStartButton->mColors[ButtonWidget::COLOR_LABEL] = Color(255, 255, 255);
		mStartButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(213, 159, 43);
		mStartButton->Resize(325, 505, 190, 73);
		mStartButton->mTextOffsetX = 33;
		mStartButton->mTextOffsetY = -2;
		mStartButton->mButtonOffsetX = -2;
		mStartButton->mButtonOffsetY = 8;
		mStartButton->mParentWidget = this;
	}
	else if (mAwardType == AWARD_HELP_ZOMBIENOTE)
	{
		mStartButton->SetLabel(_S("[MAIN_MENU_BUTTON]"));
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
	}
	else if (!mApp->IsAdventureMode())
	{
		mStartButton->SetLabel(_S("[MAIN_MENU_BUTTON]"));
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
	}
	else if (mApp->HasFinishedAdventure())                        
	{
		ReportAchievement::GiveAchievement(mApp, AchievementId::HomeSecurity, false);                            
		mStartButton->SetLabel(_S("[CONTINUE_BUTTON]"));
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
	}
	else if (aLevel == 15)
		mStartButton->SetLabel(_S("[VIEW_ALMANAC_BUTTON]"));
	else if (aLevel == 25 || aLevel == 35 || aLevel == 45)
		mStartButton->SetLabel(_S("[CONTINUE_BUTTON]"));
	else
		mStartButton->SetLabel(_S("[NEXT_LEVEL_BUTTON]"));

	if (mApp->EarnedGoldTrophy()) 
		ReportAchievement::GiveAchievement(mApp, AchievementId::NovelPeasPrize, false);

	if (mApp->IsFirstTimeAdventureMode() && aLevel == 25 && mApp->IsTrialStageLocked() && !mApp->mPlayerInfo->mHasSeenUpsell)
	{
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
	}

	                       
	if (mShowingAchievements) {
		mShowStartButtonAfterAchievements = !mStartButton->mBtnNoDraw;
		mShowMenuButtonAfterAchievements = !mMenuButton->mBtnNoDraw;
		mStartButton->mBtnNoDraw = true;
		mStartButton->mDisabled = true;
		mMenuButton->mBtnNoDraw = true;
		mMenuButton->mDisabled = true;
		mContinueButton->SetLabel(_S("[CONTINUE_BUTTON]"));
	}

	if (IsPaperNote())
	{
		mApp->mMusic->StopAllMusic();
		mStartButton->mY += 20;
		mApp->PlayFoley(FOLEY_PAPER);
	}
	else
		mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_ZEN_GARDEN);
}

                     
AwardScreen::~AwardScreen()
{
	if (mStartButton) delete mStartButton;
	if (mContinueButton) delete mContinueButton;                           
	if (mMenuButton) delete mMenuButton;
}

bool AwardScreen::IsPaperNote()
{
	if (mAwardType == AWARD_CREDITS_ZOMBIENOTE || mAwardType == AWARD_HELP_ZOMBIENOTE)
		return true;

	int aLevel = mApp->mPlayerInfo->GetLevel();
	return mApp->IsAdventureMode() && (aLevel == 10 || aLevel == 20 || aLevel == 30 || aLevel == 40 || aLevel == 50);
}

          
void AwardScreen::DrawBottom(Graphics* g, const SexierString& theTitle, const SexierString& theAward, const SexierString& theMessage)
{
	static Image* aWideBack = nullptr;
	static bool aWideBackTried = false;
	if (!aWideBackTried)
	{
		aWideBackTried = true;
		aWideBack = gSexierAppBase->GetImage(_S("../widescreen-assets/menu/awardscreen_back"), false);
	}
	if (aWideBack)
		g->DrawImage(aWideBack, (BOARD_WIDTH - aWideBack->mWidth) / 2, (BOARD_HEIGHT - aWideBack->mHeight) / 2);
	else
		g->DrawImage(Sexier::IMAGE_AWARDSCREEN_BACK, 0, 0);
	TodDrawString(g, theTitle, BOARD_WIDTH / 2, 58, Sexier::FONT_DWARVENTODCRAFT24, Color(213, 159, 43), DS_ALIGN_CENTER);
	TodDrawString(g, theAward, BOARD_WIDTH / 2, 326, Sexier::FONT_DWARVENTODCRAFT18YELLOW, Color::White, DS_ALIGN_CENTER);
	TodDrawStringWrapped(g, theMessage, Rect(285, 360, 230, 90), Sexier::FONT_BRIANNETOD16, Color(40, 50, 90), DS_ALIGN_CENTER_VERTICAL_MIDDLE);
}

          
void AwardScreen::DrawAwardSeed(Graphics* g)
{
	SeedType aSeedType = mApp->GetAwardSeedForLevel(mApp->mPlayerInfo->GetLevel() - 1);
	SexierString aAward = Plant::GetNameString(aSeedType, SEED_NONE);
	SexierString aMessage;
	if (mApp->IsTrialStageLocked() && aSeedType >= SEED_SQUASH && aSeedType != SEED_TANGLEKELP)
		aMessage = _S("[AVAILABLE_IN_FULL_VERSION]");
	else
		aMessage = Plant::GetToolTip(aSeedType);
	DrawBottom(g, _S("[NEW_PLANT]"), aAward, aMessage);

	g->SetScale(2, 2, 350, 129);
	DrawSeedPacket(g, 350, 129, aSeedType, SEED_NONE, 0, 255, true, false);
	g->SetScale(1, 1, 0, 0);
}

          
                         
void AwardScreen::Draw(Graphics* g)
{
	g->SetLinearBlend(true);

	int aLevel = mApp->mPlayerInfo->GetLevel();
	if (mShowingAchievements)                     
		DrawAchievements(g);
	else if (mAwardType == AWARD_CREDITS_ZOMBIENOTE)
	{
		g->SetColor(Color(125, 200, 255, 255));
		g->SetColorizeImages(true);
		g->DrawImage(Sexier::IMAGE_BACKGROUND6BOSS, -900, -400, 2800, 1200);
		g->SetColorizeImages(false);
		g->SetColor(Color(0, 0, 0, 64));
#ifdef OPENFL_HOST
        Graphics band(*g);
        band.ClearClipRect();
        const Point origin = GetAbsPos();
        band.FillRect(-origin.mX, 525 - origin.mY, mApp->mDDInterface->mWidth,
            pvz_max(0, mApp->mDDInterface->mHeight - 525));
#else
		g->FillRect(-gSexierAppBase->mDDInterface->mWideScreenOffsetX, 525 - gSexierAppBase->mDDInterface->mWideScreenOffsetY, 800, 600);
#endif
		g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 75, 60);
		g->DrawImage(Sexier::IMAGE_CREDITS_ZOMBIENOTE, 149, 103, 475, 325);
	}
	else if (mAwardType == AWARD_HELP_ZOMBIENOTE)
	{
		g->DrawImage(Sexier::IMAGE_BACKGROUND1, -700, -300, 2800, 1200);
		g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
		g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE_HELP, 131, 132);
	}
	else if (mAwardType != AWARD_ACHIEVEMENTONLY)                      
	{
		if (!mApp->IsAdventureMode())
		{
			if (mApp->EarnedGoldTrophy())
			{
				DrawBottom(g, _S("[BEAT_GAME_MESSAGE1]"), _S("[GOLD_SUNFLOWER_TROPHY]"), _S("[BEAT_GAME_MESSAGE2]"));
				TodDrawImageCelCenterScaledF(g, Sexier::IMAGE_SUNFLOWER_TROPHY, 330, 80, 1, 0.7f, 0.7f);
			}
			else
			{
				SexierString aMsgChar;
				if (mApp->IsSurvivalMode())
				{
					int aNumTrophies = mApp->GetNumTrophies(CHALLENGE_PAGE_SURVIVAL);
					aMsgChar =
						aNumTrophies <= 7 ? _S("[YOU_UNLOCKED_A_SURVIVAL]") :
						aNumTrophies == 10 ? _S("[YOU_UNLOCKED_ENDLESS_SURVIVAL]") : _S("[EARN_MORE_TROPHIES_FOR_ENDLESS_SURVIVAL]");

				}
				else if (mApp->IsScaryPotterLevel())
					aMsgChar = _S("[UNLOCKED_VASEBREAKER_LEVEL]");
				else if (mApp->IsPuzzleMode())
					aMsgChar = _S("[UNLOCKED_I_ZOMBIE_LEVEL]");
				else
					aMsgChar = mApp->GetNumTrophies(CHALLENGE_PAGE_CHALLENGE) <= 17 ? _S("[CHALLENGE_UNLOCKED]") : _S("[GET_MORE_TROPHIES]");

				DrawBottom(g, _S("[GOT_TROPHY]"), _S("[TROPHY]"), aMsgChar);
				g->DrawImage(Sexier::IMAGE_TROPHY_HI_RES, BOARD_WIDTH / 2 - Sexier::IMAGE_TROPHY_HI_RES->mWidth / 2, 137);
			}
		}
		else if (aLevel == 5)
		{
			DrawBottom(g, _S("[GOT_SHOVEL]"), _S("[SHOVEL]"), _S("[SHOVEL_DESCRIPTION]"));
			g->DrawImage(Sexier::IMAGE_SHOVEL_HI_RES, BOARD_WIDTH / 2 - Sexier::IMAGE_SHOVEL_HI_RES->mWidth / 2, 137);
		}
		else if (aLevel == 10)
		{
			g->DrawImage(Sexier::IMAGE_BACKGROUND1, -700, -300, 2800, 1200);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE1, 131, 132);
			TodDrawString(g, _S("[FOUND_NOTE]"), BOARD_WIDTH / 2, 70, Sexier::FONT_DWARVENTODCRAFT24, Color(255, 200, 0, 255), DS_ALIGN_CENTER);
		}
		else if (aLevel == 15)
		{
			DrawBottom(g, _S("[FOUND_SUBURBAN_ALMANAC]"), _S("[SUBURBAN_ALMANAC]"), _S("[SUBURBAN_ALMANAC_DESCRIPTION]"));
			g->DrawImage(Sexier::IMAGE_ALMANAC, BOARD_WIDTH / 2 - Sexier::IMAGE_ALMANAC->mWidth / 2, 160);
		}
		else if (aLevel == 20)
		{
			g->DrawImage(Sexier::IMAGE_BACKGROUND2, -700, -300, 2800, 1200);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE2, 133, 127);
			TodDrawString(g, _S("[FOUND_NOTE]"), BOARD_WIDTH / 2, 70, Sexier::FONT_DWARVENTODCRAFT24, Color(255, 200, 0, 255), DS_ALIGN_CENTER);
		}
		else if (aLevel == 25)
		{
			DrawBottom(g, _S("[FOUND_KEYS]"), _S("[KEYS]"), _S("[KEYS_DESCRIPTION]"));
			g->DrawImage(Sexier::IMAGE_CARKEYS, BOARD_WIDTH / 2 - Sexier::IMAGE_CARKEYS->mWidth / 2, 160);
		}
		else if (aLevel == 30)
		{
			g->DrawImage(Sexier::IMAGE_BACKGROUND1, -700, -300, 2800, 1200);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE3, 120, 117);
			TodDrawString(g, _S("[FOUND_NOTE]"), BOARD_WIDTH / 2, 70, Sexier::FONT_DWARVENTODCRAFT24, Color(255, 200, 0, 255), DS_ALIGN_CENTER);
		}
		else if (aLevel == 35)
		{
			DrawBottom(g, _S("[FOUND_TACO]"), _S("[TACO]"), _S("[TACO_DESCRIPTION]"));
			g->DrawImage(Sexier::IMAGE_TACO, BOARD_WIDTH / 2 - Sexier::IMAGE_TACO->mWidth / 2, 160);
		}
		else if (aLevel == 40)
		{
			g->DrawImage(Sexier::IMAGE_BACKGROUND2, -700, -300, 2800, 1200);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE4, 102, 117);
			TodDrawString(g, _S("[FOUND_NOTE]"), BOARD_WIDTH / 2, 70, Sexier::FONT_DWARVENTODCRAFT24, Color(255, 200, 0, 255), DS_ALIGN_CENTER);
		}
		else if (aLevel == 45)
		{
			DrawBottom(g, _S("[FOUND_WATERING_CAN]"), _S("[WATERING_CAN]"), _S("[WATERING_CAN_DESCRIPTION]"));
			g->DrawImage(Sexier::IMAGE_WATERINGCAN, BOARD_WIDTH / 2 - Sexier::IMAGE_WATERINGCAN->mWidth / 2, 160);
		}
		else if (aLevel == 50)
		{
			g->DrawImage(Sexier::IMAGE_BACKGROUND1, -700, -300, 2800, 1200);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_NOTE, 80, 80);
			g->DrawImage(Sexier::IMAGE_ZOMBIE_FINAL_NOTE, 114, 138);
			TodDrawString(g, _S("[FOUND_NOTE]"), BOARD_WIDTH / 2, 70, Sexier::FONT_DWARVENTODCRAFT24, Color(255, 200, 0, 255), DS_ALIGN_CENTER);
		}
		else if (aLevel == 51 && mApp->mPlayerInfo->mFinishedAdventure == 1)                                               
		{
			DrawBottom(g, _S("[WIN_MESSAGE1]"), _S("[SILVER_SUNFLOWER_TROPHY]"), _S("[WIN_MESSAGE2]"));
			TodDrawImageCelCenterScaledF(g, Sexier::IMAGE_SUNFLOWER_TROPHY, 325, 65, 0, 0.7f, 0.7f);
		}
		else
		{
			DrawAwardSeed(g);
		}
	}

	mStartButton->Draw(g);
	mMenuButton->Draw(g);
	mContinueButton->Draw(g);                     

	int aFadeInAlpha = TodAnimateCurve(180, 0, mFadeInCounter, 255, 0, CURVE_LINEAR);
	Graphics aFadeGraphics(*g);
    aFadeGraphics.ClearClipRect();
    aFadeGraphics.SetColor(IsPaperNote() ? Color(0, 0, 0, aFadeInAlpha) : Color(255, 255, 255, aFadeInAlpha));
    Point aScreenOrigin = GetAbsPos();
    aFadeGraphics.FillRect(-aScreenOrigin.mX, -aScreenOrigin.mY,
        mApp->mDDInterface->mWidth, mApp->mDDInterface->mHeight);
}

          
                         
void AwardScreen::Update()
{
	Widget::Update();
	                       
	if (mShowingAchievements) 
	{
		mAchievementAnimTime++;

		for (size_t i = 0; i < mAchievementItems.size(); i++) {
			if (mAchievementAnimTime >= mAchievementItems[i].mStartAnimTime) {
				mAchievementItems[i].mY = TodAnimateCurve(mAchievementItems[i].mStartAnimTime, mAchievementItems[i].mEndAnimTime, mAchievementAnimTime, mAchievementItems[i].mStartY, mAchievementItems[i].mDestY, CURVE_EASE_IN_OUT);
			}

			if (mAchievementItems[mAchievementItems.size() - 1].mY == mAchievementItems[mAchievementItems.size() - 1].mDestY) {
				mContinueButton->mBtnNoDraw = false;
				mContinueButton->mDisabled = false;
			}
		}
	}

	if (mApp->GetDialogCount() > 0) return;
	mStartButton->Update();
	mMenuButton->Update();
	mContinueButton->Update();                     
	if (mApp->mWidgetManager->mOverWidget)
		mApp->SetCursor(mStartButton->IsMouseOver() || mMenuButton->IsMouseOver() || mContinueButton->IsMouseOver() ? CURSOR_HAND : CURSOR_POINTER);
	MarkDirty();
	if (mFadeInCounter > 0) mFadeInCounter--;
}

          
void AwardScreen::KeyChar(char theChar)
{
	if (theChar == ' ' || theChar == '\r' || theChar == '\u001B')
		StartButtonPressed();
}

          
                         
void AwardScreen::StartButtonPressed()
{
	if (mApp->GetDialog(DIALOG_STORE))
		return;

	if (mAwardType == AWARD_CREDITS_ZOMBIENOTE)
	{
		mApp->KillAwardScreen();
		mApp->ShowCreditScreen();
	}
	else if (mAwardType == AWARD_HELP_ZOMBIENOTE)
	{
		mApp->KillAwardScreen();
		mApp->ShowGameSelector();
	}
	else if (mApp->IsSurvivalMode())
	{
		mApp->KillAwardScreen();
		mApp->ShowChallengeScreen(CHALLENGE_PAGE_SURVIVAL);
	}
	else if (mApp->IsPuzzleMode())
	{
		mApp->KillAwardScreen();
		mApp->ShowChallengeScreen(CHALLENGE_PAGE_PUZZLE);
	}
	else if (mApp->IsChallengeMode())
	{
		mApp->KillAwardScreen();
		mApp->ShowChallengeScreen(CHALLENGE_PAGE_CHALLENGE);
	}
	else
	{
		int aLevel = mApp->mPlayerInfo->GetLevel();
		if (aLevel == 1)
		{
			mApp->KillAwardScreen();
			if (mApp->HasFinishedAdventure())
			{
				mApp->ShowAwardScreen(AWARD_CREDITS_ZOMBIENOTE, false);
			}
			else
			{
				mApp->PreNewGame(GAMEMODE_ADVENTURE, false);
			}
		}
		else
		{
			if (aLevel == 15)
			{
				mApp->DoAlmanacDialog()->WaitForResult();
			}
			else if (aLevel == 25)
			{
				StoreScreen* aStore = mApp->ShowStoreScreen();
				aStore->SetupForIntro(301);
				aStore->WaitForResult(true);

				if (aStore->mPurchasedFullVersion)
				{
					mApp->KillAwardScreen();
					mApp->ShowGameSelector();
					return;
				}
				if (mApp->IsTrialStageLocked())
				{
					mApp->KillAwardScreen();
					mApp->PreNewGame(GAMEMODE_UPSELL, false);
					if (!mApp->mPlayerInfo->mHasSeenUpsell)
					{
						mApp->mBoard->mStoreButton->mBtnNoDraw = true;
						mApp->mPlayerInfo->mHasSeenUpsell = true;
					}
					return;
				}
			}
			else if (aLevel == 35)
			{
				StoreScreen* aStore = mApp->ShowStoreScreen();
				aStore->SetupForIntro(601);
#ifdef OPENFL_HOST
				LawnApp* app = mApp;
				aStore->mHostedCloseCallback = [app](bool)
				{
					app->KillAwardScreen();
					app->PreNewGame(GAMEMODE_ADVENTURE, false);
				};
				return;
#else
				aStore->WaitForResult(true);
#endif
			}
			else if (aLevel == 42)
			{
				StoreScreen* aStore = mApp->ShowStoreScreen();
				aStore->SetupForIntro(3100);
#ifdef OPENFL_HOST
				LawnApp* app = mApp;
				aStore->mHostedCloseCallback = [app](bool)
				{
					app->KillAwardScreen();
					app->PreNewGame(GAMEMODE_ADVENTURE, false);
				};
				return;
#else
				aStore->WaitForResult(true);
#endif
			}
			else if (aLevel == 45)
			{
				mApp->KillAwardScreen();
				mApp->PreNewGame(GAMEMODE_CHALLENGE_ZEN_GARDEN, false);
				mApp->mZenGarden->SetupForZenTutorial();
				return;
			}

			mApp->KillAwardScreen();
			mApp->PreNewGame(GAMEMODE_ADVENTURE, false);
		}
	}
}

          
                         
void AwardScreen::MouseDown(int x, int y, int theClickCount)
{
	(void)x;(void)y;
	if (theClickCount == 1) {
		mStartButton->Update();                        
		mMenuButton->Update();
		mContinueButton->Update();
		if (mStartButton->IsMouseOver() || mMenuButton->IsMouseOver() || mContinueButton->IsMouseOver())
			mApp->PlaySample(Sexier::SOUND_TAP);
	}
}

          
                         
void AwardScreen::MouseUp(int x, int y, int theClickCount)
{
	(void)x;(void)y;
	if (theClickCount == 1)
	{
        if (mApp->GetDialogCount() > 0) return;
        mStartButton->Update();
        mContinueButton->Update();
        mMenuButton->Update();
		if (mStartButton->IsMouseOver())
			StartButtonPressed();
		if (mContinueButton->IsMouseOver())                     
			AchievementsContinuePressed();
		if (mMenuButton->IsMouseOver())
		{
			mApp->KillAwardScreen();
			mApp->ShowGameSelector();
		}
	}
}

                               
                         
void AwardScreen::DrawAchievements(Graphics* g) {
	g->DrawImage(IMAGE_CHALLENGE_BACKGROUND, 0, 0);

	TodDrawString(g, _S("ACHIEVEMENTS"), BOARD_WIDTH / 2, 58, FONT_HOUSEOFTERROR28, Color(220, 220, 220), DS_ALIGN_CENTER);

	for (int i = 0; i < (int)mAchievementItems.size(); i++) {
		SexierString aAchievementName;
		SexierString aAchievementDesc;
		const int aId = mAchievementItems[i].mId;
#ifdef OPENFL_HOST
		if (aId >= (int)MAX_ACHIEVEMENTS) {
			const auto& aDef = pvz_host_achievement_definition(aId - (int)MAX_ACHIEVEMENTS);
			aAchievementName = StringToSexierString(aDef.title);
			aAchievementDesc = StringToSexierString(aDef.description);
			aAchievementName.append(_S(" Earned!"));
			pvz_host_draw_achievement_icon(mApp, g, aId, 240 + 7, mAchievementItems[i].mY + 17, true);
			TodDrawString(g, aAchievementName, BOARD_WIDTH / 2 + 50, mAchievementItems[i].mY + 25, FONT_DWARVENTODCRAFT15, Color(224, 187, 98), DS_ALIGN_CENTER);
			Rect aScriptRect = Rect(300, mAchievementItems[i].mY + 20, 300, 60);
			TodDrawStringWrapped(g, aAchievementDesc, aScriptRect, FONT_DWARVENTODCRAFT12, Color(255, 255, 255), DS_ALIGN_CENTER_VERTICAL_MIDDLE);
			continue;
		}
#endif
		aAchievementName = TodStringTranslate(gAchievementList[aId].name);
		aAchievementDesc = gAchievementList[aId].description;

		aAchievementName.append(_S(" Earned!"));
#ifdef _HAS_UNUSED_ACHIEVEMENTS
		if (i < (int)AchievementId::SultanOfSpin)
#endif
		{
			int spaceOffset = 0;

			if (mAchievementItems[i].mId % 7 == 1 && mAchievementItems[i].mId / 7 < 2 || mAchievementItems[i].mId % 7 < 2 && mAchievementItems[i].mId / 7 == 2)
				spaceOffset = 2;
			else if (mAchievementItems[i].mId % 7 > 0 || mAchievementItems[i].mId / 7 == 2)
				spaceOffset = 1;

			Rect aSrcRect = Rect(70 * (mAchievementItems[i].mId % 7) + spaceOffset, 70 * (mAchievementItems[i].mId / 7), 70, 70);
			Rect aDestRect = Rect(240, mAchievementItems[i].mY + 10, 70, 70);

			g->DrawImage(IMAGE_ACHEESEMENTS_ICONS, aDestRect, aSrcRect);
		}

		TodDrawString(g, aAchievementName, BOARD_WIDTH / 2 + 50, mAchievementItems[i].mY + 25, FONT_DWARVENTODCRAFT15, Color(224, 187, 98), DS_ALIGN_CENTER);

		Rect aTextRect = Rect(300, mAchievementItems[i].mY + 20, 300, 60);
		TodDrawStringWrapped(g, aAchievementDesc, aTextRect, FONT_DWARVENTODCRAFT12, Color(255, 255, 255), DS_ALIGN_CENTER_VERTICAL_MIDDLE);
	}
}

                         
void AwardScreen::AchievementsContinuePressed() {
	                       
	if (mAwardType == AWARD_ACHIEVEMENTONLY) {
		mApp->KillAwardScreen();
		mApp->PreNewGame(GAMEMODE_ADVENTURE, false);
	}
	else {
		mStartButton->mBtnNoDraw = !mShowStartButtonAfterAchievements;
		mStartButton->mDisabled = !mShowStartButtonAfterAchievements;
		mMenuButton->mBtnNoDraw = !mShowMenuButtonAfterAchievements;
		mMenuButton->mDisabled = !mShowMenuButtonAfterAchievements;
		mContinueButton->mDisabled = true;
		mContinueButton->mBtnNoDraw = true;
		mShowingAchievements = false;
		int level = mApp->mPlayerInfo->GetLevel();
		if (level == 1 && mApp->HasFinishedAdventure()) {
			mApp->KillAwardScreen();
			mApp->ShowAwardScreen(AWARD_CREDITS_ZOMBIENOTE, false);
		}
	}
}