#include "../CustomContent.h"
#include "../Board.h"
#include "../CloudyDay.h"
#include "../Zombie.h"
#include "GameButton.h"
#include "StoreScreen.h"
#include "../Cutscene.h"
#include "../SeedPacket.h"
#include "../../LawnApp.h"
#include "AlmanacDialog.h"
#include "ImitaterDialog.h"
#include "LawnDialog.h"
#include "../System/Music.h"
#include "../../Resources.h"
#include "../Plant.h"
#include "../ToolTipWidget.h"
#include "SeedChooserScreen.h"
#include "../../GameConstants.h"
#include "../System/PlayerInfo.h"
#include "../System/PopDRMComm.h"
#include "../../SexierAppFramework/Debug.h"
#include "../../SexierAppFramework/Dialog.h"
#include "../../SexierAppFramework/MTRand.h"
#include "../../Sexier.TodLib/TodStringFile.h"
#include "../../SexierAppFramework/WidgetManager.h"
static int ChooserSeedCount()
{
    return NUM_SEEDS_IN_CHOOSER + static_cast<int>(CustomContent::Plants.size());
}

static SeedType ChooserSeedAt(int index)
{
    return index < NUM_SEEDS_IN_CHOOSER ? static_cast<SeedType>(index) :
        CustomContent::Plants[index - NUM_SEEDS_IN_CHOOSER];
}

static bool ChooserSeedOnPage(SeedType seed, std::size_t page)
{
    const int slot = CustomContent::PlantSlot(seed);
    return page == (slot < 0 ? 0u : 1u + slot / CUSTOM_PLANTS_PER_PAGE);
}

          
SeedChooserScreen::SeedChooserScreen() : mContentPages(this, 529, 534)
{
	mApp = (LawnApp*)gSexierAppBase;
	mBoard = mApp->mBoard;
	mClip = false;
	mSeedChooserAge = 0;
	mSeedsInFlight = 0;
	mSeedsInBank = 0;
	mLastMouseX = -1;
	mLastMouseY = -1;
	mChooseState = CHOOSE_NORMAL;
	mViewLawnTime = 0;
	mToolTip = new ToolTipWidget();
	mToolTipSeed = -1;
	mIsSwiping = false;
	mSwipeStartY = -1;
	mScrollAmount = 0;
	mSwipeVelocityY = 0.0f;
	mSwipeJustReleased = false;
	mAllowBetaSeedpackets = (mApp->HasFinishedAdventure() || mApp->mPlayerInfo->mLevel > FINAL_LEVEL) && (mApp->mTodCheatKeys || mApp->mDebugKeysEnabled);

	mStartButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Start);
	mStartButton->mParentWidget = this;
	mStartButton->SetLabel(_S("[LETS_ROCK_BUTTON]"));
	mStartButton->mButtonImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON;
	mStartButton->mOverImage = nullptr;
	mStartButton->mDownImage = nullptr;
	mStartButton->mDisabledImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_DISABLED;
	mStartButton->mOverOverlayImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON_GLOW;
	mStartButton->SetFont(Sexier::FONT_DWARVENTODCRAFT18YELLOW);
	mStartButton->Resize(154, 545, 156, 42);
	mStartButton->mTextOffsetY = -1;
	EnableStartButton(false);

	mMenuButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Menu);
	mMenuButton->SetLabel(_S("[MENU_BUTTON]"));
	mMenuButton->Resize(
            mApp->mLocalCoop ? COOP_MENU_MARGIN : 681 + mApp->mDDInterface->mWideScreenOffsetX,
            mApp->mLocalCoop ? COOP_MENU_MARGIN : BOARD_MENU_Y + mApp->mDDInterface->mWideScreenOffsetY, 117, 46);
	mMenuButton->mDrawStoneButton = true;

	mRandomButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Random);
	mRandomButton->mParentWidget = this;
	mRandomButton->SetLabel(_S("[DEBUG_PLAY]"));
	mRandomButton->mButtonImage = Sexier::IMAGE_BLANK;
	mRandomButton->mOverImage = Sexier::IMAGE_BLANK;
	mRandomButton->mDownImage = Sexier::IMAGE_BLANK;
	mRandomButton->SetFont(Sexier::FONT_BRIANNETOD12);
	mRandomButton->mColors[0] = Color(255, 240, 0);
	mRandomButton->mColors[1] = Color(200, 200, 255);
	mRandomButton->Resize(332, 546, 100, 30);
	if (!mApp->mTodCheatKeys)
	{
		mRandomButton->mBtnNoDraw = true;
	}
	mRandomButton->mDisabled = true;

	Color aBtnColor = Color(42, 42, 90);
	Image* aBtnImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON2;
	Image* aOverImage = Sexier::IMAGE_SEEDCHOOSER_BUTTON2_GLOW;
	int aImageWidth = aBtnImage->GetWidth();
	int aImageHeight = aOverImage->GetHeight();

	mViewLawnButton = new GameButton(SeedChooserScreen::SeedChooserScreen_ViewLawn);
	mViewLawnButton->SetLabel(_S("[VIEW_LAWN]"));
	mViewLawnButton->mButtonImage = aBtnImage;
	mViewLawnButton->mOverImage = aOverImage;
	mViewLawnButton->mDownImage = nullptr;
	mViewLawnButton->SetFont(Sexier::FONT_BRIANNETOD12);
	mViewLawnButton->mColors[0] = aBtnColor;
	mViewLawnButton->mColors[1] = aBtnColor;
	mViewLawnButton->Resize(22, 561, aImageWidth, aImageHeight);
	mViewLawnButton->mParentWidget = this;
	mViewLawnButton->mTextOffsetY = 1;
	if (!mBoard->mCutScene->IsSurvivalRepick())
	{
		mViewLawnButton->mBtnNoDraw = true;
		mViewLawnButton->mDisabled = true;
	}

	mAlmanacButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Almanac);
	mAlmanacButton->SetLabel(_S("[ALMANAC_BUTTON]"));
	mAlmanacButton->mButtonImage = aBtnImage;
	mAlmanacButton->mOverImage = aOverImage;
	mAlmanacButton->mDownImage = nullptr;
	mAlmanacButton->SetFont(Sexier::FONT_BRIANNETOD12);
	mAlmanacButton->mColors[0] = aBtnColor;
	mAlmanacButton->mColors[1] = aBtnColor;
	mAlmanacButton->Resize(560, 572, aImageWidth, aImageHeight);
	mAlmanacButton->mParentWidget = this;
	mAlmanacButton->mTextOffsetY = 1;

	mStoreButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Store);
	mStoreButton->SetLabel(_S("[SHOP_BUTTON]"));
	mStoreButton->mButtonImage = aBtnImage;
	mStoreButton->mOverImage = aOverImage;
	mStoreButton->mDownImage = nullptr;
	mStoreButton->SetFont(Sexier::FONT_BRIANNETOD12);
	mStoreButton->mColors[0] = aBtnColor;
	mStoreButton->mColors[1] = aBtnColor;
	mStoreButton->Resize(680, 572, aImageWidth, aImageHeight);
	mStoreButton->mParentWidget = this;
	mStoreButton->mTextOffsetY = 1;

	mImitaterButton = new GameButton(SeedChooserScreen::SeedChooserScreen_Imitater);
	mImitaterButton->mButtonImage = Sexier::IMAGE_BLANK;
	mImitaterButton->mOverImage = Sexier::IMAGE_BLANK;
	mImitaterButton->mDownImage = Sexier::IMAGE_BLANK;
	mImitaterButton->mDisabledImage = Sexier::IMAGE_BLANK;
	mImitaterButton->Resize(464, 515, Sexier::IMAGE_IMITATERSEED->mWidth, Sexier::IMAGE_IMITATERSEED->mHeight);
	mImitaterButton->mParentWidget = this;

	mScrollbar = new LawnScrollbarWidget(mApp, ScrollbarMode::VERTICAL);
	mScrollbar->mScrollRange = 70 * pvz_max(0, ceil((mApp->GetSeedsAvailable() - 49) / 8.0f));
	mScrollbar->Resize(445, 123, 8, 420);
	int offsetY = Has7Rows() || mAllowBetaSeedpackets ? 0 : 40;
	int startY = 123 + offsetY;
	mScrollbar->mViewport = Rect(22, startY, 443, 528);
	mScrollbar->mButtonNoDraw = mScrollbar->mScrollRange == 0;
	mScrollbar->mDisabled = mScrollbar->mButtonNoDraw;

	if (!mApp->CanShowAlmanac())
	{
		mAlmanacButton->mBtnNoDraw = true;
		mAlmanacButton->mDisabled = true;
	}
	if (!mApp->CanShowStore())
	{
		mStoreButton->mBtnNoDraw = true;
		mStoreButton->mDisabled = true;
	}

	DBG_ASSERT(mApp->GetSeedsAvailable() <= NUM_SEED_TYPES);
	SetCustomPlantCount(CustomContent::Plants.size());
	mChosenSeeds.resize(NUM_SEEDS_IN_CHOOSER);
    for (SeedType seed : CustomContent::Plants)
        if (static_cast<std::size_t>(seed) >= mChosenSeeds.size())
            mChosenSeeds.resize(static_cast<std::size_t>(seed) + 1);
    memset(mChosenSeeds.data(), 0, mChosenSeeds.size() * sizeof(ChosenSeed));
	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		aChosenSeed.mSeedType = aSeedType;
		GetSeedPositionInChooser(aSeedType, aChosenSeed.mX, aChosenSeed.mY);
		aChosenSeed.mTimeStartMotion = 0;
		aChosenSeed.mTimeEndMotion = 0;
		aChosenSeed.mStartX = aChosenSeed.mX;
		aChosenSeed.mStartY = aChosenSeed.mY;
		aChosenSeed.mEndX = aChosenSeed.mX;
		aChosenSeed.mEndY = aChosenSeed.mY;
		aChosenSeed.mSeedState = aSeedType == SEED_IMITATER ? SEED_PACKET_HIDDEN : SEED_IN_CHOOSER;
		aChosenSeed.mSeedIndexInBank = 0;
		aChosenSeed.mRefreshCounter = 0;
		aChosenSeed.mRefreshing = false;
		aChosenSeed.mImitaterType = SEED_NONE;
		aChosenSeed.mCrazyDavePicked = false;
	}
	if (mBoard->mCutScene->IsSurvivalRepick())
	{
		for (int anIdx = 0; anIdx < mBoard->mSeedBank->mNumPackets; anIdx++)
		{
			SeedPacket* aSeedPacket = &mBoard->mSeedBank->mSeedPackets[anIdx];
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedPacket->mPacketType];
			aChosenSeed.mRefreshing = aSeedPacket->mRefreshing;
			aChosenSeed.mRefreshCounter = aSeedPacket->mRefreshCounter;
		}
		mBoard->mSeedBank->mNumPackets = 0;
	}
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_SEEING_STARS)
	{
		ChosenSeed& aStarFruit = mChosenSeeds[SEED_STARFRUIT];
		int aX = mBoard->GetSeedPacketPositionX(0);
		aStarFruit.mX = aX, aStarFruit.mY = 8;
		aStarFruit.mStartX = aX, aStarFruit.mStartY = 8;
		aStarFruit.mEndX = aX, aStarFruit.mEndY = 8;
		aStarFruit.mSeedState = SEED_IN_BANK;
		aStarFruit.mSeedIndexInBank = 0;
		mSeedsInBank++;
	}
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_ART_CHALLENGE_WALLNUT)
	{
		ChosenSeed& aWallnut = mChosenSeeds[SEED_WALLNUT];
		int aX = mBoard->GetSeedPacketPositionX(0);
		aWallnut.mX = aX, aWallnut.mY = 8;
		aWallnut.mStartX = aX, aWallnut.mStartY = 8;
		aWallnut.mEndX = aX, aWallnut.mEndY = 8;
		aWallnut.mSeedState = SEED_IN_BANK;
		aWallnut.mSeedIndexInBank = 0;
		mSeedsInBank++;
	}
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_ART_CHALLENGE_SUNFLOWER)
	{
		{
			ChosenSeed& aStarFruit = mChosenSeeds[SEED_STARFRUIT];
			int aX = mBoard->GetSeedPacketPositionX(0);
			aStarFruit.mX = aX, aStarFruit.mY = 8;
			aStarFruit.mStartX = aX, aStarFruit.mStartY = 8;
			aStarFruit.mEndX = aX, aStarFruit.mEndY = 8;
			aStarFruit.mSeedState = SEED_IN_BANK;
			aStarFruit.mSeedIndexInBank = 0;
			mSeedsInBank++;
		}

		{
			ChosenSeed& aWallnut = mChosenSeeds[SEED_WALLNUT];
			int aX = mBoard->GetSeedPacketPositionX(1);
			aWallnut.mX = aX, aWallnut.mY = 8;
			aWallnut.mStartX = aX, aWallnut.mStartY = 8;
			aWallnut.mEndX = aX, aWallnut.mEndY = 8;
			aWallnut.mSeedState = SEED_IN_BANK;
			aWallnut.mSeedIndexInBank = 1;
			mSeedsInBank++;
		}

		{
			ChosenSeed& aUmbrella = mChosenSeeds[SEED_UMBRELLA];
			int aX = mBoard->GetSeedPacketPositionX(2);
			aUmbrella.mX = aX, aUmbrella.mY = 8;
			aUmbrella.mStartX = aX, aUmbrella.mStartY = 8;
			aUmbrella.mEndX = aX, aUmbrella.mEndY = 8;
			aUmbrella.mSeedState = SEED_IN_BANK;
			aUmbrella.mSeedIndexInBank = 2;
			mSeedsInBank++;
		}
	}
	if (mApp->mGameMode != GAMEMODE_CLOUDY_DAY && mApp->IsAdventureMode() && !mApp->mRIPMode && (!mApp->IsFirstTimeAdventureMode() || mApp->mPlayerLevelRef > 4 && mBoard->mLevel < mApp->mPlayerLevelRef))
		CrazyDavePickSeeds();
	UpdateImitaterButton();
}

template <typename T>
T SeedChooserScreen::PickFromWeightedArrayUsingSpecialRandSeed(TodWeightedArray<T>* theArray, int theCount, MTRand& theLevelRNG)
{
	int aTotalWeight = 0;
	for (int i = 0; i < theCount; i++)
		aTotalWeight += theArray[i].mWeight;
	DBG_ASSERT(aTotalWeight > 0);

	int aRndResult = theLevelRNG.Next((unsigned long)aTotalWeight);
	int aWeight = 0;
	for (int j = 0; j < theCount; j++)
	{
		aWeight += theArray[j].mWeight;
		if (aWeight > aRndResult) return theArray[j].mItem;
	}
	return T{};
	                    
}

          
void SeedChooserScreen::CrazyDavePickSeeds()
{
    if (mApp->mLocalCoop) return;
	TodWeightedArray<SeedType> aSeedArray[NUM_SEED_TYPES];
	for (SeedType aSeedType = SEED_PEASHOOTER; aSeedType < NUM_SEEDS_IN_CHOOSER; aSeedType = (SeedType)(aSeedType + 1))
	{
		aSeedArray[aSeedType].mItem = aSeedType;
		uint aRecFlags = SeedNotRecommendedToPick(aSeedType);
		if ((aSeedType == SEED_GATLINGPEA && !mApp->mPlayerInfo->mPurchases[STORE_ITEM_PLANT_GATLINGPEA]) || !mApp->SeedTypeAvailable(aSeedType) ||
			SeedNotAllowedToPick(aSeedType) || Plant::IsUpgrade(aSeedType) || aSeedType == SEED_IMITATER || aSeedType == SEED_UMBRELLA || aSeedType == SEED_BLOVER ||
			TestBit(aRecFlags, NOT_RECOMMENDED_NEEDS_POOL) || Plant::IsNocturnal(aSeedType) && TestBit(aRecFlags, NOT_RECOMMENDED_NOCTURNAL))
		{
			aSeedArray[aSeedType].mWeight = 0;
		}
		else
		{
			aSeedArray[aSeedType].mWeight = 1;
		}
	}
	if (mBoard->mZombieAllowed[ZOMBIE_BUNGEE] || mBoard->mZombieAllowed[ZOMBIE_CATAPULT])
	{
		aSeedArray[SEED_UMBRELLA].mWeight = 1;
	}
	if (mBoard->mZombieAllowed[ZOMBIE_BALLOON] || mBoard->StageHasFog())
	{
		aSeedArray[SEED_BLOVER].mWeight = 1;
	}
	if (mBoard->StageHasRoof())
	{
		aSeedArray[SEED_TORCHWOOD].mWeight = 0;
	}
	
	MTRand aLevelRNG = MTRand(mBoard->GetLevelRandSeed());
	for (int i = 0; i < 3; i++)
	{
		SeedType aPickedSeed = (SeedType)PickFromWeightedArrayUsingSpecialRandSeed(aSeedArray, NUM_SEEDS_IN_CHOOSER, aLevelRNG);
		aSeedArray[aPickedSeed].mWeight = 0;
		ChosenSeed& aChosenSeed = mChosenSeeds[aPickedSeed];

		int aPosX = mBoard->GetSeedPacketPositionX(i);
		aChosenSeed.mX = aPosX;
		aChosenSeed.mY = 8;
		aChosenSeed.mStartX = aPosX;
		aChosenSeed.mStartY = 8;
		aChosenSeed.mEndX = aPosX;
		aChosenSeed.mEndY = 8;
		aChosenSeed.mSeedState = SEED_IN_BANK;
		aChosenSeed.mSeedIndexInBank = i;
		aChosenSeed.mCrazyDavePicked = true;
		mSeedsInBank++;
	}
}

          
bool SeedChooserScreen::Has7Rows()
{
	for (SeedType aSeedType = SEED_GATLINGPEA; aSeedType <= SEED_COBCANNON; aSeedType = (SeedType)(aSeedType + 1))
	{
		if (aSeedType != SEED_SPIKEROCK && mApp->SeedTypeAvailable(aSeedType))
		{
			return true;
		}
	}

	return false;
}

          
void SeedChooserScreen::GetSeedPositionInChooser(int theIndex, int& x, int& y)
{
	const int customSlot = CustomContent::PlantSlot(static_cast<SeedType>(theIndex));
	if (customSlot >= 0) theIndex = customSlot % CUSTOM_PLANTS_PER_PAGE;
	if (theIndex == SEED_IMITATER)
	{
		x = mImitaterButton->mX;
		y = mImitaterButton->mY;
	}
	else
	{
		if (theIndex > SeedType::SEED_IMITATER) theIndex--;

		int aRow = theIndex / 8;
		int aCol = theIndex % 8;

		x = aCol * 53 + 22;
		if (Has7Rows() || mAllowBetaSeedpackets)
		{
			y = aRow * 70 + 123;
		}
		else
		{
			y = aRow * 73 + 163;                                         
		}
	}
}

          
void SeedChooserScreen::GetSeedPositionInBank(int theIndex, int& x, int& y)
{
	x = mBoard->mSeedBank->mX - mX + mBoard->GetSeedPacketPositionX(theIndex) + mApp->mDDInterface->mWideScreenOffsetX;
	y = mBoard->mSeedBank->mY - mY + 8 + mApp->mDDInterface->mWideScreenOffsetY;
}

          
SeedChooserScreen::~SeedChooserScreen()
{
	if (mStartButton) delete mStartButton;
	if (mRandomButton) delete mRandomButton;
	if (mViewLawnButton) delete mViewLawnButton;
	if (mAlmanacButton) delete mAlmanacButton;
	if (mImitaterButton) delete mImitaterButton;
	if (mStoreButton) delete mStoreButton;
	if (mToolTip) delete mToolTip;
	if (mMenuButton) delete mMenuButton;
	if (mScrollbar) delete mScrollbar;
}

          
unsigned int SeedChooserScreen::SeedNotRecommendedToPick(SeedType theSeedType)
{
	uint aRecFlags = mBoard->SeedNotRecommendedForLevel(theSeedType);
	if (TestBit(aRecFlags, NOT_RECOMMENDED_NOCTURNAL) && PickedPlantType(SEED_INSTANT_COFFEE))
		SetBit(aRecFlags, NOT_RECOMMENDED_NOCTURNAL, false);
	return aRecFlags;
}

          
bool SeedChooserScreen::SeedNotAllowedToPick(SeedType theSeedType)
{
    if (CloudyDay::Active(mApp) && (theSeedType == SEED_SUNSHROOM || theSeedType == SEED_TWINSUNFLOWER)) return true;
	return mApp->IsLastStand() && (theSeedType == SEED_SUNFLOWER || theSeedType == SEED_SUNSHROOM ||
		theSeedType == SEED_TWINSUNFLOWER || theSeedType == SEED_SEASHROOM || theSeedType == SEED_PUFFSHROOM);
}

          
bool SeedChooserScreen::SeedNotAllowedDuringTrial(SeedType theSeedType)
{
	return mApp->IsTrialStageLocked() && (theSeedType == SEED_SQUASH || theSeedType == SEED_THREEPEATER);
}

          
void SeedChooserScreen::Draw(Graphics* g)
{
	if (mApp->GetDialog(DIALOG_STORE) || mApp->GetDialog(DIALOG_ALMANAC))
		return;

	g->SetLinearBlend(true);
	if (!mBoard->ChooseSeedsOnCurrentLevel() || (mBoard->mCutScene && mBoard->mCutScene->IsBeforePreloading()))
		return;

	g->DrawImage(Sexier::IMAGE_SEEDCHOOSER_BACKGROUND, 0, 87);
	if (mApp->SeedTypeAvailable(SEED_IMITATER))
		g->DrawImage(Sexier::IMAGE_SEEDCHOOSER_IMITATERADDON, 459, 503);
	TodDrawString(g, mContentPages.IsCustomPage() ? _S("Custom Plants") : _S("[CHOOSE_YOUR_PLANTS]"), 229, 110, Sexier::FONT_DWARVENTODCRAFT18YELLOW, Color::White, DS_ALIGN_CENTER);

	int aNumSeeds = Has7Rows() ? 49 : 41;
	if (mAllowBetaSeedpackets) 
	{
		aNumSeeds += NUM_SEEDS_IN_CHOOSER - SEED_IMITATER;
		if (!Has7Rows())	aNumSeeds += 8;
	}
	for (SeedType aSeedShadow = SEED_PEASHOOTER; !mContentPages.IsCustomPage() && aSeedShadow < aNumSeeds - 1; aSeedShadow = (SeedType)(aSeedShadow + 1))
	{
		int x, y;
		GetSeedPositionInChooser(aSeedShadow, x, y);
		y -= mScrollbar->mScrollValue;
		if (aSeedShadow == SEED_IMITATER)
		{
			continue;
		}

		if (mApp->SeedTypeAvailable(aSeedShadow))
		{
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedShadow];
			if (aChosenSeed.mSeedState != SEED_IN_CHOOSER)
			{
				Graphics aSeedGraphics(*g);
				const bool expandedRows = Has7Rows() || mAllowBetaSeedpackets;
				int offsetY = expandedRows ? 0 : 40;
				int seedHeight = expandedRows ? 73 : 70;
				int startY = 123 + offsetY;
				aSeedGraphics.SetClipRect(Rect(22, startY, 443, seedHeight * 5 - 68 + startY));
				
				DrawSeedPacket(&aSeedGraphics, x, y, aSeedShadow, SEED_NONE, 0, 55, true, false);
			}
		}
		else
		{
			Graphics aSeedGraphics(*g);
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedShadow];
			if (aChosenSeed.mSeedState == SEED_IN_CHOOSER)
			{
				const bool expandedRows = Has7Rows() || mAllowBetaSeedpackets;
				int offsetY = expandedRows ? 0 : 40;
				int seedHeight = expandedRows ? 73 : 70;
				int startY = 123 + offsetY;
				aSeedGraphics.SetClipRect(Rect(22, startY, 53 * 7 + 50 + 22, seedHeight * 5 - 68 + startY));
			}
			aSeedGraphics.DrawImage(Sexier::IMAGE_SEEDPACKETSILHOUETTE, x, y);
		}
	}

	int aNumSeedsInBank = pvz_min(mBoard->mSeedBank->mNumPackets, aNumSeeds);
	for (int anIndex = 0; anIndex < aNumSeedsInBank; anIndex++)
	{
		if (FindSeedInBank(anIndex) == SEED_NONE)
		{
			int x, y;
			GetSeedPositionInBank(anIndex, x, y);
			g->DrawImage(Sexier::IMAGE_SEEDPACKETSILHOUETTE, x, y);
		}
	}

	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		ChosenSeedState aSeedState = aChosenSeed.mSeedState;
		if (aSeedState == SEED_IN_CHOOSER && !ChooserSeedOnPage(aSeedType, mContentPages.GetPage())) continue;
		if (mApp->SeedTypeAvailable(aSeedType) && aSeedState != SEED_FLYING_TO_BANK && aSeedState != SEED_SHIFTING_IN_BANK && aSeedState != SEED_FLYING_TO_CHOOSER &&
			aSeedState != SEED_PACKET_HIDDEN && (aSeedState == SEED_IN_CHOOSER || mBoard->mCutScene->mSeedChoosing))
		{
			bool aGrayed = false;
			if (((SeedNotRecommendedToPick(aSeedType) || SeedNotAllowedToPick(aSeedType)) && aSeedState == SEED_IN_CHOOSER) ||
				SeedNotAllowedDuringTrial(aSeedType))
				aGrayed = true;
			
			int aPosX = aChosenSeed.mX;
			int aPosY = aChosenSeed.mY;
			if (aSeedState == SEED_IN_BANK)
			{
				GetSeedPositionInBank(aChosenSeed.mSeedIndexInBank, aPosX, aPosY);
			}
			else
			{
				if (CustomContent::PlantSlot(aSeedType) < 0) aPosY -= mScrollbar->mScrollValue;
			}

			Graphics aSeedGraphics(*g);
			if (aSeedState != SEED_IN_BANK)
			{
				const bool expandedRows = Has7Rows() || mAllowBetaSeedpackets;
				int offsetY = expandedRows ? 0 : 40;
				int seedHeight = expandedRows ? 73 : 70;
				int startY = 123 + offsetY;
				aSeedGraphics.SetClipRect(Rect(22, startY, 443, seedHeight * 5 - 68 + startY));
			}
			DrawSeedPacket(&aSeedGraphics, aPosX, aPosY, aChosenSeed.mSeedType, aChosenSeed.mImitaterType, 0, aGrayed ? 115 : 255, true, false);
		}
	}

	if (mApp->SeedTypeAvailable(SEED_IMITATER))
	{
		DrawSeedPacket(g, mImitaterButton->mX, mImitaterButton->mY, SeedType::SEED_IMITATER, SEED_NONE, 0, mImitaterButton->mDisabled ? 55 : 255, false, false);
	}

	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		ChosenSeedState aSeedState = aChosenSeed.mSeedState;
		if (mApp->SeedTypeAvailable(aSeedType) && (aSeedState == SEED_FLYING_TO_BANK || aSeedState == SEED_SHIFTING_IN_BANK || aSeedState == SEED_FLYING_TO_CHOOSER))
		{
			if (aSeedState == SEED_FLYING_TO_BANK)
			{
				GetSeedPositionInChooser(aSeedType, aChosenSeed.mStartX, aChosenSeed.mStartY);
				if (aChosenSeed.mSeedType != SeedType::SEED_IMITATER && CustomContent::PlantSlot(aChosenSeed.mSeedType) < 0)
					aChosenSeed.mStartY -= mScrollbar->mScrollValue;
			}
			else if (aSeedState == SEED_FLYING_TO_CHOOSER)
			{
				GetSeedPositionInChooser(aSeedType, aChosenSeed.mEndX, aChosenSeed.mEndY);
				if (aChosenSeed.mSeedType != SeedType::SEED_IMITATER && CustomContent::PlantSlot(aChosenSeed.mSeedType) < 0)
					aChosenSeed.mEndY -= mScrollbar->mScrollValue;
			}

			DrawSeedPacket(g, aChosenSeed.mX, aChosenSeed.mY, aChosenSeed.mSeedType, aChosenSeed.mImitaterType, 0, 255, true, false);
		}
	}

	if (!mContentPages.IsCustomPage() && !mScrollbar->mDisabled)
	{
		mScrollbar->mButtonNoDraw = false;
		Graphics mScrollG(*g);
		mScrollG.mTransX = g->mTransX + mScrollbar->mX;
		mScrollG.mTransY = g->mTransY + mScrollbar->mY;
		mScrollbar->Draw(&mScrollG);
		mScrollbar->mButtonNoDraw = true;
	}
	mContentPages.Draw(g, true);
	mStartButton->Draw(g);
	mRandomButton->Draw(g);
	mViewLawnButton->Draw(g);
	mAlmanacButton->Draw(g);
	mStoreButton->Draw(g);
	Graphics aBoardFrameG = Graphics(*g);
	aBoardFrameG.mTransX -= mX;
	aBoardFrameG.mTransY -= mY;
    if (mApp->mLocalCoop) aBoardFrameG.ClearClipRect();
	mMenuButton->Draw(&aBoardFrameG);
	mToolTip->Draw(g);
}

          
void SeedChooserScreen::UpdateViewLawn()
{
	if (mChooseState != CHOOSE_VIEW_LAWN) return;
	mViewLawnTime++;
	if (mViewLawnTime == 100) mBoard->DisplayAdviceAgain(_S("[CLICK_TO_CONTINUE]"), MESSAGE_STYLE_HINT_STAY, ADVICE_CLICK_TO_CONTINUE);
	else if (mViewLawnTime == 251) mViewLawnTime = 250;

	int aBoardX = BOARD_IMAGE_WIDTH_OFFSET - 800;
	int aSeedChooserY = SEED_CHOOSER_OPEN_Y;
	if (mViewLawnTime <= 100)
	{
		mBoard->Move(-TodAnimateCurve(0, 100, mViewLawnTime, aBoardX, 0, CURVE_EASE_IN_OUT), 0);
		Move(mApp->mDDInterface->mWideScreenOffsetX, TodAnimateCurve(0, 40, mViewLawnTime, aSeedChooserY, SEED_CHOOSER_OFFSET_Y - WIDESCREEN_OFFSETY, CURVE_EASE_IN_OUT) + mApp->mDDInterface->mWideScreenOffsetY);
	}
	else if (mViewLawnTime <= 250)
	{
		mBoard->Move(0, 0);
		Move(mApp->mDDInterface->mWideScreenOffsetX, SEED_CHOOSER_OFFSET_Y - WIDESCREEN_OFFSETY + mApp->mDDInterface->mWideScreenOffsetY);
	}
	else if (mViewLawnTime <= 350)
	{
		mBoard->ClearAdvice(ADVICE_CLICK_TO_CONTINUE);
		mBoard->Move(-TodAnimateCurve(250, 350, mViewLawnTime, 0, aBoardX, CURVE_EASE_IN_OUT), 0);
		Move(mApp->mDDInterface->mWideScreenOffsetX, TodAnimateCurve(310, 350, mViewLawnTime, SEED_CHOOSER_OFFSET_Y - WIDESCREEN_OFFSETY, aSeedChooserY, CURVE_EASE_IN_OUT) + mApp->mDDInterface->mWideScreenOffsetY);
	}
	else
	{
		mChooseState = CHOOSE_NORMAL;
		mViewLawnTime = 0;
		mMenuButton->mDisabled = false;
	}
}

          
void SeedChooserScreen::LandFlyingSeed(ChosenSeed& theChosenSeed)
{
	if (theChosenSeed.mSeedState == SEED_FLYING_TO_BANK || theChosenSeed.mSeedState == SEED_SHIFTING_IN_BANK)
	{
		theChosenSeed.mX = theChosenSeed.mEndX;
		theChosenSeed.mY = theChosenSeed.mEndY;
		theChosenSeed.mTimeStartMotion = 0;
		theChosenSeed.mTimeEndMotion = 0;
		theChosenSeed.mSeedState = SEED_IN_BANK;
		mSeedsInFlight--;
	}
	else if (theChosenSeed.mSeedState == SEED_FLYING_TO_CHOOSER)
	{
		GetSeedPositionInChooser(theChosenSeed.mSeedType, theChosenSeed.mEndX, theChosenSeed.mEndY);
		theChosenSeed.mX = theChosenSeed.mEndX;
		theChosenSeed.mY = theChosenSeed.mEndY;
		theChosenSeed.mTimeStartMotion = 0;
		theChosenSeed.mTimeEndMotion = 0;
		theChosenSeed.mSeedState = SEED_IN_CHOOSER;
		mSeedsInFlight--;
		if (theChosenSeed.mSeedType == SEED_IMITATER)
		{
			theChosenSeed.mSeedState = SEED_PACKET_HIDDEN;
			theChosenSeed.mImitaterType = SEED_NONE;
			UpdateImitaterButton();
		}
	}
}

          
void SeedChooserScreen::UpdateCursor()
{
	if (mApp->GetDialogCount() || mBoard->mCutScene->IsInShovelTutorial() || mApp->mGameMode == GAMEMODE_UPSELL || !mApp->mWidgetManager->mOverWidget) return;

	mApp->mWidgetManager->SetFocus(this);
	
	SeedType aMouseSeedType = SeedHitTest(mLastMouseX - mX, mLastMouseY - mY);
	if (aMouseSeedType != SEED_NONE)
	{
		ChosenSeed& aMouseChosenSeed = mChosenSeeds[aMouseSeedType];
		if (aMouseChosenSeed.mSeedState == SEED_IN_BANK && aMouseChosenSeed.mCrazyDavePicked)
			aMouseSeedType = SEED_NONE;
	}

	if (mMouseVisible && mChooseState != CHOOSE_VIEW_LAWN && (aMouseSeedType != SEED_NONE && !SeedNotAllowedToPick(aMouseSeedType)) ||
		mRandomButton->IsMouseOver() || mViewLawnButton->IsMouseOver() || mAlmanacButton->IsMouseOver() || mImitaterButton->IsMouseOver() ||
		mStoreButton->IsMouseOver() || mMenuButton->IsMouseOver() || mStartButton->IsMouseOver() || mContentPages.IsMouseOver() || (!mContentPages.IsCustomPage() && mScrollbar->isThumbOver()))
	{
		mApp->SetCursor(CURSOR_HAND);
	}
	else
	{
		mApp->SetCursor(CURSOR_POINTER);
	}
}

          
void SeedChooserScreen::Update()
{
	Widget::Update();
#ifdef OPENFL_HOST
	if (mHostedStoreClosed)
	{
		mHostedStoreClosed = false;
		if (mHostedStoreGoToTree)
		{
			mHostedStoreGoToTree = false;
			mApp->KillBoard();
			mApp->PreNewGame(GAMEMODE_TREE_OF_WISDOM, false);
			return;
		}
		mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_CHOOSE_YOUR_SEEDS);
	}
#endif

	float aScrollSpeed = 1 + abs(mScrollAmount) * 0.7f;
	mScrollbar->mScrollValue = ClampFloat(mScrollbar->mScrollValue += mScrollAmount * aScrollSpeed, 0, mScrollbar->mScrollRange);

	if (mScrollAmount != 0) {
		mWidgetManager->RehupMouse();
		RemoveToolTip();
		ShowToolTip();
	}

	mScrollAmount *= 0.9f;

	mLastMouseX = mApp->mWidgetManager->mLastMouseX;
	mLastMouseY = mApp->mWidgetManager->mLastMouseY;

	mSeedChooserAge++;
	mToolTip->Update();

	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		if (mApp->SeedTypeAvailable(aSeedType))
		{
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
			if (aChosenSeed.mSeedState == SEED_FLYING_TO_BANK || aChosenSeed.mSeedState == SEED_SHIFTING_IN_BANK || aChosenSeed.mSeedState == SEED_FLYING_TO_CHOOSER)
			{
				int aTimeStart = aChosenSeed.mTimeStartMotion;
				int aTimeEnd = aChosenSeed.mTimeEndMotion;
				aChosenSeed.mX = TodAnimateCurve(aTimeStart, aTimeEnd, mSeedChooserAge, aChosenSeed.mStartX, aChosenSeed.mEndX, CURVE_EASE_IN_OUT);
				aChosenSeed.mY = TodAnimateCurve(aTimeStart, aTimeEnd, mSeedChooserAge, aChosenSeed.mStartY, aChosenSeed.mEndY, CURVE_EASE_IN_OUT);
				if (mSeedChooserAge >= aChosenSeed.mTimeEndMotion)
				{
					LandFlyingSeed(aChosenSeed);
				}
			}
		}
	}

	ShowToolTip();
	mStartButton->Update();
	mRandomButton->Update();
	mViewLawnButton->Update();
	mAlmanacButton->Update();
	mImitaterButton->Update();
	mContentPages.Update(mMouseVisible && mChooseState != CHOOSE_VIEW_LAWN, mSeedsInFlight == 0);
	mStoreButton->Update();
	mMenuButton->Update();
	mScrollbar->Update();
	UpdateViewLawn();
	UpdateCursor();
	MarkDirty();
}

          
bool SeedChooserScreen::DisplayRepickWarningDialog(const SexierChar* theMessage)
{
#ifdef OPENFL_HOST
	mHostedRepickWarnings.emplace_back(theMessage);
	return true;
#else
	return mApp->LawnMessageBox(
		Dialogs::DIALOG_CHOOSER_WARNING, 
		_S("[DIALOG_WARNING]"), 
		theMessage, 
		_S("[DIALOG_BUTTON_YES]"), 
		_S("[REPICK_BUTTON]"), 
		Dialog::BUTTONS_YES_NO
	) == Dialog::ID_YES;
#endif
}

#ifdef OPENFL_HOST
void SeedChooserScreen::ShowNextHostedRepickWarning()
{
	auto* warning = static_cast<LawnDialog*>(mApp->DoDialog(Dialogs::DIALOG_CHOOSER_WARNING, true, _S("[DIALOG_WARNING]"),
		mHostedRepickWarnings.front(), _S("[DIALOG_BUTTON_YES]"), Dialog::BUTTONS_YES_NO));
	warning->mLawnYesButton->SetLabel(_S("[DIALOG_BUTTON_YES]"));
	warning->mLawnNoButton->SetLabel(_S("[REPICK_BUTTON]"));
	mApp->mWidgetManager->SetFocus(warning);
}

void SeedChooserScreen::UpdateHostedRepickWarning()
{
	if (mHostedRepickWarnings.empty()) return;

	auto* warning = mApp->GetDialog(Dialogs::DIALOG_CHOOSER_WARNING);
	if (warning && warning->mResult == 0x7fffffff) return;

	const bool accepted = warning && warning->mResult == Dialog::ID_YES;
	mApp->KillDialog(Dialogs::DIALOG_CHOOSER_WARNING);
	mApp->mWidgetManager->SetFocus(this);

	if (!accepted)
	{
		mHostedRepickWarnings.clear();
		return;
	}

	mHostedRepickWarnings.pop_front();
	if (mHostedRepickWarnings.empty())
		CloseSeedChooser();
	else
		ShowNextHostedRepickWarning();
}
#endif

          
bool SeedChooserScreen::FlyersAreComming()
{
	for (int aWave = 0; aWave < mBoard->mNumWaves; aWave++)
	{
		for (int anIndex = 0; anIndex < MAX_ZOMBIES_IN_WAVE; anIndex++)
		{
			ZombieType aZombieType = mBoard->mZombiesInWave[aWave][anIndex];
			if (aZombieType == ZOMBIE_INVALID)
				break;

			if (aZombieType == ZOMBIE_BALLOON)
				return true;
		}
	}
	return false;
}

          
bool SeedChooserScreen::FlyProtectionCurrentlyPlanted()
{
	Plant* aPlant = nullptr;
	while (mBoard->IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == SEED_CATTAIL || aPlant->mSeedType == SEED_CACTUS
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
			|| aPlant->mSeedType == SEED_STINGER || aPlant->mSeedType == SEED_BEEHIVE
#endif
			)
		{
			return true;
		}
	}
	return false;
}

          
bool SeedChooserScreen::CheckSeedUpgrade(SeedType theSeedTypeTo, SeedType theSeedTypeFrom)
{
	if (mApp->IsSurvivalMode() || !PickedPlantType(theSeedTypeTo) || PickedPlantType(theSeedTypeFrom))
		return true;

	SexierString aWarning = TodStringTranslate(_S("[SEED_CHOOSER_UPGRADE_WARNING]"));
	aWarning = TodReplaceString(aWarning, _S("{UPGRADE_TO}"), Plant::GetNameString(theSeedTypeTo));
	aWarning = TodReplaceString(aWarning, _S("{UPGRADE_FROM}"), Plant::GetNameString(theSeedTypeFrom));
	return DisplayRepickWarningDialog(aWarning.c_str());
}

          
void SeedChooserScreen::OnStartButton()
{
#ifdef OPENFL_HOST
	if (!mHostedRepickWarnings.empty()) return;
#endif
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_SEEING_STARS && !PickedPlantType(SEED_STARFRUIT))
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_SEEING_STARS_WARNING]")))
		{
			return;
		}
	}

	if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 11 && !PickedPlantType(SEED_PUFFSHROOM))
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_PUFFSHROOM_WARNING]")))
		{
			return;
		}
	}
	if (!PickedPlantType(SEED_SUNFLOWER) && !PickedPlantType(SEED_TWINSUNFLOWER) && !PickedPlantType(SEED_SUNSHROOM) &&
		!mBoard->mCutScene->IsSurvivalRepick() && !mApp->IsLastStand())
	{
		if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 11)
		{
			if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_NIGHT_SUN_WARNING]")))
			{
				return;
			}
		}
		else if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_SUN_WARNING]")))
		{
			return;
		}
	}
	if (mBoard->StageHasPool() && !PickedPlantType(SEED_LILYPAD) && !PickedPlantType(SEED_SEASHROOM) && !PickedPlantType(SEED_TANGLEKELP) && !mBoard->mCutScene->IsSurvivalRepick())
	{
		if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 21)
		{
			if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_LILY_WARNING]")))
			{
				return;
			}
		}
		else if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_POOL_WARNING]")))
		{
			return;
		}
	}
	if (mBoard->StageHasRoof() && !PickedPlantType(SEED_FLOWERPOT) &&
		mApp->SeedTypeAvailable(SEED_FLOWERPOT))
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_ROOF_WARNING]")))
		{
			return;
		}
	}

	if (mApp->mGameMode == GAMEMODE_CHALLENGE_ART_CHALLENGE_WALLNUT && !PickedPlantType(SEED_WALLNUT))
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_ART_WALLNUT_WARNING]")))
		{
			return;
		}
	}
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_ART_CHALLENGE_SUNFLOWER && 
		(!PickedPlantType(SEED_STARFRUIT) || !PickedPlantType(SEED_UMBRELLA) || !PickedPlantType(SEED_WALLNUT)))
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_ART_2_WARNING]")))
		{
			return;
		}
	}

	if (FlyersAreComming() && !FlyProtectionCurrentlyPlanted() && !PickedPlantType(SEED_CATTAIL) && !PickedPlantType(SEED_CACTUS) && !PickedPlantType(SEED_BLOVER) 
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
		&& !PickedPlantType(SEED_STINGER) && !PickedPlantType(SEED_BEEHIVE)
#endif
		)
	{
		if (!DisplayRepickWarningDialog(_S("[SEED_CHOOSER_FLYER_WARNING]")))
		{
			return;
		}
	}

	if (!CheckSeedUpgrade(SEED_GATLINGPEA, SEED_REPEATER) || 
		!CheckSeedUpgrade(SEED_WINTERMELON, SEED_MELONPULT) || 
		!CheckSeedUpgrade(SEED_TWINSUNFLOWER, SEED_SUNFLOWER) || 
		!CheckSeedUpgrade(SEED_SPIKEROCK, SEED_SPIKEWEED) || 
		!CheckSeedUpgrade(SEED_COBCANNON, SEED_KERNELPULT) || 
		!CheckSeedUpgrade(SEED_GOLD_MAGNET, SEED_MAGNETSHROOM) || 
		!CheckSeedUpgrade(SEED_GLOOMSHROOM, SEED_FUMESHROOM) || 
		!CheckSeedUpgrade(SEED_CATTAIL, SEED_LILYPAD))
		return;

#ifdef OPENFL_HOST
	if (!mHostedRepickWarnings.empty())
	{
		ShowNextHostedRepickWarning();
		return;
	}
#endif
	CloseSeedChooser();
}

          
void SeedChooserScreen::PickRandomSeeds()
{
    if (mApp->mLocalCoop) return;
	for (int anIndex = mSeedsInBank; anIndex < mBoard->mSeedBank->mNumPackets; anIndex++)
	{
		SeedType aSeedType;
		do aSeedType = (SeedType)Rand(mApp->GetSeedsAvailable());
		while (!mApp->SeedTypeAvailable(aSeedType) || SeedNotAllowedToPick(aSeedType) || aSeedType == SEED_IMITATER || mChosenSeeds[aSeedType].mSeedState != SEED_IN_CHOOSER);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		aChosenSeed.mTimeStartMotion = 0;
		aChosenSeed.mTimeEndMotion = 0;
		aChosenSeed.mStartX = aChosenSeed.mX;
		aChosenSeed.mStartY = aChosenSeed.mY;
		GetSeedPositionInBank(anIndex, aChosenSeed.mEndX, aChosenSeed.mEndY);
		aChosenSeed.mSeedState = SEED_IN_BANK;
		aChosenSeed.mSeedIndexInBank = anIndex;
		mSeedsInBank++;
	}
	for (SeedType aSeedFlying = SEED_PEASHOOTER; aSeedFlying < NUM_SEEDS_IN_CHOOSER; aSeedFlying = (SeedType)(aSeedFlying + 1))
		LandFlyingSeed(mChosenSeeds[aSeedFlying]);
	CloseSeedChooser();
}

void SeedChooserScreen::OpenAlmanac(SeedType seed, ZombieType zombie)
{
	auto* dialog = mApp->DoAlmanacDialog(seed, zombie);
#ifndef OPENFL_HOST
	dialog->WaitForResult(true);
	mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_CHOOSE_YOUR_SEEDS);
#else
	(void)dialog;
#endif
}

          
void SeedChooserScreen::ButtonDepress(int theId)
{
	if (mSeedsInFlight > 0 || mChooseState == CHOOSE_VIEW_LAWN || !mMouseVisible)
		return;

	if (theId == SeedChooserScreen::SeedChooserScreen_ViewLawn)
	{
		mChooseState = CHOOSE_VIEW_LAWN;
		mMenuButton->mDisabled = true;
		mViewLawnTime = 0;
	}
	else if (theId == SeedChooserScreen::SeedChooserScreen_Almanac)
	{
		OpenAlmanac();
	}
	else if (theId == SeedChooserScreen::SeedChooserScreen_Store)
	{
		StoreScreen* aStore = mApp->ShowStoreScreen();
		aStore->mBackButton->SetLabel(_S("[STORE_BACK_TO_GAME]"));
#ifdef OPENFL_HOST
		aStore->mHostedCloseCallback = [this](bool goToTree)
		{
			mHostedStoreGoToTree = goToTree;
			mHostedStoreClosed = true;
		};
#else
		aStore->WaitForResult();
		if (aStore->mGoToTreeNow)
		{
			mApp->KillBoard();
			mApp->PreNewGame(GAMEMODE_TREE_OF_WISDOM, false);
		}
		else mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_CHOOSE_YOUR_SEEDS);
#endif
	}
	else if (theId == SeedChooserScreen::SeedChooserScreen_Menu)
	{
		mMenuButton->mIsOver = false;
		mMenuButton->mIsDown = false;
		UpdateCursor();
		mApp->DoNewOptions(false);
	}
	else if (theId == SeedChooserScreen::SeedChooserScreen_Start && mSeedsInBank == mBoard->mSeedBank->mNumPackets)
		OnStartButton();
	else if (theId == SeedChooserScreen::SeedChooserScreen_Random && mApp->GetSeedsAvailable() >= mBoard->mSeedBank->mNumPackets)
		PickRandomSeeds();
}

          
SeedType SeedChooserScreen::SeedHitTest(int x, int y)
{
	if (mMouseVisible)
	{
		for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
		{
			const SeedType aSeedType = ChooserSeedAt(seedIndex);
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
			if (!mApp->SeedTypeAvailable(aSeedType) || aChosenSeed.mSeedState == SEED_PACKET_HIDDEN) continue;

			if (aChosenSeed.mSeedState != SEED_IN_BANK && !ChooserSeedOnPage(aSeedType, mContentPages.GetPage())) continue;
			Rect aRect = Rect(aChosenSeed.mX, aChosenSeed.mY, SEED_PACKET_WIDTH, SEED_PACKET_HEIGHT);
			if (aChosenSeed.mSeedState == SEED_IN_BANK)
				GetSeedPositionInBank(aChosenSeed.mSeedIndexInBank, aRect.mX, aRect.mY);
			else if (aChosenSeed.mSeedState == SEED_IN_CHOOSER)
			{
				if (CustomContent::PlantSlot(aSeedType) >= 0)
				{
					if (aRect.Contains(x, y)) return aSeedType;
					continue;
				}
				aRect.mY -= mScrollbar->mScrollValue;

				const bool expandedRows = Has7Rows() || mAllowBetaSeedpackets;

				int offsetY = expandedRows ? 0 : 40;
				int startY = 123 + offsetY;

				if (y < startY || y > 420 + startY)
					continue;
			}
			if (aRect.Contains(x, y)) return aSeedType;
		}
	}
	return SEED_NONE;
}

          
SeedType SeedChooserScreen::FindSeedInBank(int theIndexInBank)
{
	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		if (mApp->SeedTypeAvailable(aSeedType))
		{
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
			if (aChosenSeed.mSeedState == SEED_IN_BANK && aChosenSeed.mSeedIndexInBank == theIndexInBank) return aSeedType;
		}
	}
	return SEED_NONE;
}

void SeedChooserScreen::EnableStartButton(bool theEnabled)
{
	mStartButton->SetDisabled(!theEnabled);
	if (theEnabled) mStartButton->mColors[GameButton::COLOR_LABEL] = Color::White;
	else mStartButton->mColors[GameButton::COLOR_LABEL] = Color(64, 64, 64);
}

          
void SeedChooserScreen::ClickedSeedInBank(ChosenSeed& theChosenSeed)
{
    if (mApp->mLocalCoop)
    {
        if ((theChosenSeed.mSeedIndexInBank >= 4) != mApp->mCoopControllerInput) return;
        if (!mApp->mCoopControllerInput && mSeedsInBank > 4) return;
    }
	for (int anIndex = theChosenSeed.mSeedIndexInBank + 1; anIndex < mBoard->mSeedBank->mNumPackets; anIndex++)
	{
		SeedType aSeedType = FindSeedInBank(anIndex);
		if (aSeedType != SEED_NONE)
		{
			ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
			aChosenSeed.mTimeStartMotion = mSeedChooserAge;
			aChosenSeed.mTimeEndMotion = mSeedChooserAge + 15;
			GetSeedPositionInBank(anIndex, aChosenSeed.mStartX, aChosenSeed.mStartY);
			GetSeedPositionInBank(anIndex - 1, aChosenSeed.mEndX, aChosenSeed.mEndY);
			aChosenSeed.mSeedState = SEED_SHIFTING_IN_BANK;
			aChosenSeed.mSeedIndexInBank = anIndex - 1;
			mSeedsInFlight++;
		}
	}
	theChosenSeed.mTimeStartMotion = mSeedChooserAge;
	theChosenSeed.mTimeEndMotion = mSeedChooserAge + 25;
	GetSeedPositionInBank(theChosenSeed.mSeedIndexInBank, theChosenSeed.mStartX, theChosenSeed.mStartY);
	GetSeedPositionInChooser(theChosenSeed.mSeedType, theChosenSeed.mEndX, theChosenSeed.mEndY);
	theChosenSeed.mSeedState = SEED_FLYING_TO_CHOOSER;
	theChosenSeed.mSeedIndexInBank = 0;
	mSeedsInBank--;
	mSeedsInFlight++;
	RemoveToolTip();
	EnableStartButton(false);
	mApp->PlaySample(Sexier::SOUND_TAP);
}

          
void SeedChooserScreen::ClickedSeedInChooser(ChosenSeed& theChosenSeed)
{
    if (mApp->mLocalCoop && (mSeedsInBank >= 4) != mApp->mCoopControllerInput) return;
	if (mSeedsInBank == mBoard->mSeedBank->mNumPackets)
		return;

	theChosenSeed.mTimeStartMotion = mSeedChooserAge;
	theChosenSeed.mTimeEndMotion = mSeedChooserAge + 25;
	theChosenSeed.mStartX = theChosenSeed.mX;
	theChosenSeed.mStartY = theChosenSeed.mY;
	if (theChosenSeed.mSeedType != SeedType::SEED_IMITATER && CustomContent::PlantSlot(theChosenSeed.mSeedType) < 0)
		theChosenSeed.mStartY -= mScrollbar->mScrollValue;
	GetSeedPositionInBank(mSeedsInBank, theChosenSeed.mEndX, theChosenSeed.mEndY);
	theChosenSeed.mSeedState = SEED_FLYING_TO_BANK;
	theChosenSeed.mSeedIndexInBank = mSeedsInBank;
	mSeedsInFlight++;
	mSeedsInBank++;

	RemoveToolTip();
	mApp->PlaySample(Sexier::SOUND_TAP);
	if (mSeedsInBank == mBoard->mSeedBank->mNumPackets)
		EnableStartButton(true);
}

          
void SeedChooserScreen::ShowToolTip()
{
	if (!mApp->mWidgetManager->mMouseIn || !mApp->mActive || mApp->GetDialogCount() > 0 || mChooseState == CHOOSE_VIEW_LAWN)
	{
		RemoveToolTip();
	}
	else if (mSeedsInFlight <= 0)
	{
		if (mImitaterButton->IsMouseOver() && mMouseVisible)
		{
			mToolTip->SetLabel(Plant::GetToolTip(SEED_IMITATER));
			mToolTip->SetTitle(Plant::GetNameString(SEED_IMITATER));
			mToolTip->SetWarningText(_S(""));
			mToolTip->mX = (SEED_PACKET_WIDTH - mToolTip->mWidth) / 2 + mImitaterButton->mX;
			mToolTip->mY = mImitaterButton->mY - mToolTip->mHeight;
			mToolTip->mVisible = true;
		}
		else
		{
			SeedType aSeedType = SeedHitTest(mLastMouseX - mX, mLastMouseY - mY);
			if (aSeedType == SEED_NONE)
			{
				RemoveToolTip();
			}
			else if (aSeedType != mToolTipSeed)
			{
				RemoveToolTip();
				ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
				uint aRecFlags = SeedNotRecommendedToPick(aSeedType);
				if (SeedNotAllowedToPick(aSeedType))
				{
					mToolTip->SetWarningText(_S("[NOT_ALLOWED_ON_THIS_LEVEL]"));
				}
				else if (SeedNotAllowedDuringTrial(aSeedType))
				{
					mToolTip->SetWarningText(_S("[FULL_VERSION_ONLY]"));
				}
				else if (aChosenSeed.mSeedState == SEED_IN_BANK && aChosenSeed.mCrazyDavePicked)
				{
					mToolTip->SetWarningText(_S("[CRAZY_DAVE_WANTS]"));
				}
				else if (aRecFlags != 0U)
				{
					if (TestBit(aRecFlags, NOT_RECOMMENDED_NOCTURNAL))
					{
						mToolTip->SetWarningText(_S("[NOCTURNAL_WARNING]"));
					}
					else
					{
						mToolTip->SetWarningText(_S("[NOT_RECOMMENDED_FOR_LEVEL]"));
					}
				}
				else
				{
					mToolTip->SetWarningText(_S(""));
				}

				if (aSeedType == SEED_IMITATER)
				{
					mToolTip->SetTitle(Plant::GetNameString(aSeedType, aChosenSeed.mImitaterType));
					mToolTip->SetLabel(Plant::GetToolTip(aChosenSeed.mImitaterType));
				}
				else
				{
					mToolTip->SetTitle(Plant::GetNameString(aSeedType, SEED_NONE));
					mToolTip->SetLabel(Plant::GetToolTip(aSeedType));
				}

				int aSeedX, aSeedY;
				if (aChosenSeed.mSeedState == SEED_IN_BANK)
				{
					GetSeedPositionInBank(aChosenSeed.mSeedIndexInBank, aSeedX, aSeedY);
				}
				else
				{
					GetSeedPositionInChooser(aSeedType, aSeedX, aSeedY);
					if (CustomContent::PlantSlot(aSeedType) < 0) aSeedY -= mScrollbar->mScrollValue;
				}

				mToolTip->mX = ClampInt((SEED_PACKET_WIDTH - mToolTip->mWidth) / 2 + aSeedX, 0, mApp->mWidth - mToolTip->mWidth);
				mToolTip->mY = aSeedY + 70;
				mToolTip->mVisible = true;
				mToolTipSeed = aSeedType;
			}
		}
	}
}

void SeedChooserScreen::RemoveToolTip()
{
	mToolTip->mVisible = false;
	mToolTipSeed = SEED_NONE;
}

          
void SeedChooserScreen::CancelLawnView()
{
	if (mChooseState == CHOOSE_VIEW_LAWN && mViewLawnTime > 100 && mViewLawnTime <= 250) mViewLawnTime = 251;
}

void SeedChooserScreen::SetCustomPlantCount(std::size_t count)
{
	mContentPages.SetCustomEntryCount(count, CUSTOM_PLANTS_PER_PAGE);
}

          
void SeedChooserScreen::MouseUp(int x, int y, int theClickCount)
{
	Widget::MouseUp(x, y);

	if (theClickCount == 1)
	{
		if (mMouseVisible && mSeedsInFlight == 0 && mChooseState != CHOOSE_VIEW_LAWN && mContentPages.Click())
		{
			mScrollbar->SetDisabled(mContentPages.IsCustomPage() || mScrollbar->mScrollRange <= 0);
			mScrollAmount = 0;
			RemoveToolTip();
			mApp->PlaySample(Sexier::SOUND_TAP);
		}
		else if (mMenuButton->IsMouseOver()) ButtonDepress(SeedChooserScreen::SeedChooserScreen_Menu);
		else if (mStartButton->IsMouseOver()) ButtonDepress(SeedChooserScreen::SeedChooserScreen_Start);
		else if (mAlmanacButton->IsMouseOver()) ButtonDepress(SeedChooserScreen::SeedChooserScreen_Almanac);
		else if (mStoreButton->IsMouseOver()) ButtonDepress(SeedChooserScreen::SeedChooserScreen_Store);
	}
}

void SeedChooserScreen::MouseMove(int theX, int theY)
{
	Widget::MouseMove(theX, theY);
}

          
void SeedChooserScreen::UpdateImitaterButton()
{
	if (!mApp->SeedTypeAvailable(SEED_IMITATER))
	{
		mImitaterButton->mBtnNoDraw = true;
		mImitaterButton->mDisabled = true;
	}
	else
	{
		mImitaterButton->mBtnNoDraw = false;
		mImitaterButton->mDisabled = mChosenSeeds[SEED_IMITATER].mSeedState != SEED_PACKET_HIDDEN;
	}
}

          
void SeedChooserScreen::MouseDown(int x, int y, int theClickCount)
{
	Widget::MouseDown(x, y, theClickCount);

	if (mSeedsInFlight > 0)
	{
		for (int i = 0; i < ChooserSeedCount(); i++)
		{
			LandFlyingSeed(mChosenSeeds[ChooserSeedAt(i)]);
		}
	}

	if (mChooseState == CHOOSE_VIEW_LAWN)
	{
		CancelLawnView();
	}
	else if (mContentPages.IsMouseOver())
	{
		return;
	}
	else if (mRandomButton->IsMouseOver())
	{
		mApp->PlaySample(Sexier::SOUND_TAP);
		ButtonDepress(SeedChooserScreen::SeedChooserScreen_Random);
	}
	else if (mViewLawnButton->IsMouseOver())
	{
		mApp->PlaySample(Sexier::SOUND_TAP);
		ButtonDepress(SeedChooserScreen::SeedChooserScreen_ViewLawn);
	}
	else if (mMenuButton->IsMouseOver())
	{
		mApp->PlaySample(Sexier::SOUND_GRAVEBUTTON);
	}
	else if (mStartButton->IsMouseOver() || mAlmanacButton->IsMouseOver() || mStoreButton->IsMouseOver())
	{
		mApp->PlaySample(Sexier::SOUND_TAP);
	}
	else if (!mContentPages.IsCustomPage() && mScrollbar->isThumbOver())
	{
		mScrollbar->MouseDown(x, y, theClickCount);
	}
	else if (mImitaterButton->IsMouseOver())
	{
		if (mSeedsInBank != mBoard->mSeedBank->mNumPackets)
		{
			mApp->PlaySample(Sexier::SOUND_TAP);
			ImitaterDialog* aDialog = new ImitaterDialog();
			aDialog->Resize((mWidth - aDialog->mWidth) / 2, (mHeight - aDialog->mHeight) / 2, aDialog->mWidth, aDialog->mHeight);
            mApp->AddDialog(aDialog->mId, aDialog);
			mApp->mWidgetManager->SetFocus(aDialog);
		}
	}
	else
	{
		if (!mBoard->mSeedBank->ContainsPoint(x, y) && !mAlmanacButton->IsMouseOver() && !mStoreButton->IsMouseOver() && mApp->CanShowAlmanac())
		{
			Zombie* aZombie = mBoard->ZombieHitTest(x - mBoard->mX, y + mY - mApp->mDDInterface->mWideScreenOffsetY - mBoard->mY);
			if (aZombie && aZombie->mFromWave == Zombie::ZOMBIE_WAVE_CUTSCENE && aZombie->mZombieType < ZOMBIE_REDEYE_GARGANTUAR 
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
				&& aZombie->mZombieType != ZombieType::ZOMBIE_DOG_WALKER && aZombie->mZombieType != ZombieType::ZOMBIE_DOG && aZombie->mZombieType != ZombieType::ZOMBIE_PROPELLER
#endif
				)
			{
				mApp->PlaySample(SOUND_TAP);
				OpenAlmanac(SEED_NONE, aZombie->mZombieType);
				return;
			}
		}

		SeedType aSeedType = SeedHitTest(x, y);
		if (aSeedType != SEED_NONE && !SeedNotAllowedToPick(aSeedType))
		{
			if (SeedNotAllowedDuringTrial(aSeedType))
			{
				mApp->PlaySample(Sexier::SOUND_TAP);
				if (mApp->LawnMessageBox(
					DIALOG_MESSAGE, 
					_S("[GET_FULL_VERSION_TITLE]"), 
					_S("[GET_FULL_VERSION_BODY]"), 
					_S("[GET_FULL_VERSION_YES_BUTTON]"),
					_S("[GET_FULL_VERSION_NO_BUTTON]"), 
					Dialog::BUTTONS_YES_NO
				) == Dialog::ID_YES)
				{
					if (mApp->mDRM)
					{
						mApp->mDRM->BuyGame();
					}
					mApp->DoBackToMain();
				}
			}
			else
			{
				ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
				if (aChosenSeed.mSeedState == SEED_IN_BANK)
				{
					if (aChosenSeed.mCrazyDavePicked)
					{
						mApp->PlaySample(Sexier::SOUND_BUZZER);
						mToolTip->FlashWarning();
					}
					else ClickedSeedInBank(aChosenSeed);
				}
				else if (aChosenSeed.mSeedState == SEED_IN_CHOOSER)
				{
					if (theClickCount == 1)
					{
						ClickedSeedInChooser(aChosenSeed);
					}
					else if (theClickCount == -1)
					{
						mApp->PlaySample(SOUND_TAP);
						OpenAlmanac(aSeedType);
					}
				}
			}
		}
	}
}

          
bool SeedChooserScreen::PickedPlantType(SeedType theSeedType)
{
	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		if (aChosenSeed.mSeedState == SEED_IN_BANK)
		{
			if (aChosenSeed.mSeedType == theSeedType || (aChosenSeed.mSeedType == SEED_IMITATER && aChosenSeed.mImitaterType == theSeedType))
			{
				return true;
			}
		}
	}
	return false;
}

          
void SeedChooserScreen::CloseSeedChooser()
{
	DBG_ASSERT(mBoard->mSeedBank->mNumPackets == mBoard->GetNumSeedsInBank());
	for (int anIndex = 0; anIndex < mBoard->mSeedBank->mNumPackets; anIndex++)
	{
		SeedType aSeedType = FindSeedInBank(anIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		SeedPacket& aSeedPacket = mBoard->mSeedBank->mSeedPackets[anIndex];
		aSeedPacket.SetPacketType(aSeedType, aChosenSeed.mImitaterType);
		if (aChosenSeed.mRefreshing)
		{
			aSeedPacket.mRefreshCounter = aChosenSeed.mRefreshCounter;
			aSeedPacket.mRefreshTime = Plant::GetRefreshTime(aSeedPacket.mPacketType, aSeedPacket.mImitaterType);
			aSeedPacket.mRefreshing = true;
			aSeedPacket.mActive = false;
		}
	}

	mStartButton->SetDisabled(true);
	mImitaterButton->SetDisabled(true);
	mStoreButton->SetDisabled(true);
	mAlmanacButton->SetDisabled(true);
	mMenuButton->SetDisabled(true);
	mRandomButton->SetDisabled(true);
	mBoard->mCutScene->EndSeedChooser();
}

          
void SeedChooserScreen::KeyDown(KeyCode theKey)
{
	mBoard->DoTypingCheck(theKey);

	if (theKey == KeyCode::KEYCODE_ESCAPE && !mMenuButton->mDisabled && mBoard->mCutScene->mCutsceneTime >= 4250 + mBoard->mCutScene->mCrazyDaveTime)
	{
		mApp->DoNewOptions(false);
	}
}

          
void SeedChooserScreen::KeyChar(SexierChar theChar)
{
	if (mChooseState == CHOOSE_VIEW_LAWN && mViewLawnTime > 251 && (theChar == ' ' || theChar == '\r' || theChar == '\u001B'))
		CancelLawnView();
	else if (mApp->mTodCheatKeys && theChar == '\u001B' && mBoard->mCutScene->mSeedChoosing)
		PickRandomSeeds();
	else mBoard->KeyChar(theChar);
}

          
void SeedChooserScreen::UpdateAfterPurchase()
{
	for (int seedIndex = 0; seedIndex < ChooserSeedCount(); ++seedIndex)
	{
		const SeedType aSeedType = ChooserSeedAt(seedIndex);
		ChosenSeed& aChosenSeed = mChosenSeeds[aSeedType];
		if (aChosenSeed.mSeedState == SEED_IN_BANK)
			GetSeedPositionInBank(aChosenSeed.mSeedIndexInBank, aChosenSeed.mX, aChosenSeed.mY);
		else if (aChosenSeed.mSeedState == SEED_IN_CHOOSER)
			GetSeedPositionInChooser(aSeedType, aChosenSeed.mX, aChosenSeed.mY);
		else continue;
		aChosenSeed.mStartX = aChosenSeed.mX;
		aChosenSeed.mStartY = aChosenSeed.mY;
		aChosenSeed.mEndX = aChosenSeed.mX;
		aChosenSeed.mEndY = aChosenSeed.mY;
	}
	EnableStartButton(mSeedsInBank == mBoard->mSeedBank->mNumPackets);
	UpdateImitaterButton();
}

void SeedChooserScreen::MouseWheel(int theDelta)
{
	Widget::MouseWheel(theDelta);
	if (mContentPages.IsCustomPage()) return;

	mScrollAmount -= theDelta;
	mScrollAmount -= mScrollAmount * 0.1f;
}

void SeedChooserScreen::AddedToManager(WidgetManager* theWidgetManager) {
	Widget::AddedToManager(theWidgetManager);
	this->AddWidget(mScrollbar);
}

void SeedChooserScreen::RemovedFromManager(WidgetManager* theWidgetManager) {
	Widget::RemovedFromManager(theWidgetManager);
	this->RemoveWidget(mScrollbar);
}
