#include <time.h>
#include <vector>
#include "../Coin.h"
#include "../Board.h"
#include "../Plant.h"
#include "LawnDialog.h"
#include "GameButton.h"
#include "StoreScreen.h"
#include "../ZenGarden.h"
#include "../SeedPacket.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../System/Music.h"
#include "SeedChooserScreen.h"
#include "../../GameConstants.h"
#include "../System/PopDRMComm.h"
#include "../../Sexier.TodLib/TodFoley.h"
#include "../../Sexier.TodLib/TodCommon.h"
#include "../../Sexier.TodLib/Reanimator.h"
#include "../../SexierAppFramework/Debug.h"
#include "../../Sexier.TodLib/TodStringFile.h"
#include "../../SexierAppFramework/ImageFont.h"
#include "../../SexierAppFramework/WidgetManager.h"
#include "AchievementsScreen.h"

static StoreItem gStoreItemSpots[NUM_STORE_PAGES][MAX_PAGE_SPOTS] =
{
    { STORE_ITEM_PACKET_UPGRADE,    STORE_ITEM_POOL_CLEANER,        STORE_ITEM_RAKE,                STORE_ITEM_ROOF_CLEANER,
      STORE_ITEM_PLANT_GATLINGPEA,  STORE_ITEM_PLANT_TWINSUNFLOWER, STORE_ITEM_PLANT_GLOOMSHROOM,   STORE_ITEM_PLANT_CATTAIL },
    { STORE_ITEM_PLANT_SPIKEROCK,   STORE_ITEM_PLANT_GOLD_MAGNET,   STORE_ITEM_PLANT_WINTERMELON,   STORE_ITEM_PLANT_COBCANNON,
      STORE_ITEM_PLANT_IMITATER,    STORE_ITEM_FIRSTAID,            STORE_ITEM_INVALID,             STORE_ITEM_INVALID },
    { STORE_ITEM_POTTED_MARIGOLD_1, STORE_ITEM_POTTED_MARIGOLD_2,   STORE_ITEM_POTTED_MARIGOLD_3,   STORE_ITEM_GOLD_WATERINGCAN,
      STORE_ITEM_FERTILIZER,        STORE_ITEM_BUG_SPRAY,           STORE_ITEM_PHONOGRAPH,          STORE_ITEM_GARDENING_GLOVE },
    { STORE_ITEM_MUSHROOM_GARDEN,   STORE_ITEM_AQUARIUM_GARDEN,     STORE_ITEM_WHEEL_BARROW,        STORE_ITEM_STINKY_THE_SNAIL,
      STORE_ITEM_TREE_OF_WISDOM,    STORE_ITEM_TREE_FOOD,           STORE_ITEM_INVALID,             STORE_ITEM_INVALID },
    { STORE_ITEM_MYSTERY_SPROUT,    STORE_ITEM_BRONZE_SPROUT,        STORE_ITEM_SILVER_SPROUT,       STORE_ITEM_GOLD_SPROUT,
      STORE_ITEM_INVALID,           STORE_ITEM_INVALID,              STORE_ITEM_INVALID,             STORE_ITEM_INVALID }
};

StoreScreenOverlay::StoreScreenOverlay(StoreScreen* theParent)
{
    mParent = theParent;
    mMouseVisible = false;
    mHasAlpha = true;
}

void StoreScreenOverlay::Draw(Graphics* g)
{
    mParent->DrawOverlay(g);
}

          
StoreScreen::StoreScreen(LawnApp* theApp) : Dialog(nullptr, nullptr, DIALOG_STORE, true, _S("Store"), _S(""), _S(""), BUTTONS_NONE)
{
	mApp = theApp;
    mClip = false;
    mStoreTime = 0;
    mBubbleCountDown = 0;
    mBubbleClickToContinue = false;
    mAmbientSpeechCountDown = 200;
    mPreviousAmbientSpeechIndex = -1;
    mPage = STORE_PAGE_SLOT_UPGRADES;
    mMouseOverItem = STORE_ITEM_INVALID;
    mHatchTimer = 0;
    mShakeX = 0;
    mShakeY = 0;
    mStartDialog = -1;
    mHatchOpen = true;
    mEasyBuyingCheat = false;
    mWaitForDialog = false;
    mCoins.DataArrayInitialize(1024U, "coins");
    TodLoadResources("DelayLoad_Store");
    Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    mPottedPlantSpecs.InitializePottedPlant(SEED_MARIGOLD);
    mPottedPlantSpecs.mDrawVariation = (DrawVariation)RandRangeInt(VARIATION_MARIGOLD_WHITE, VARIATION_MARIGOLD_LIGHT_GREEN);
    mCrazyDaveLastTalkIndex = -1;

    mBackButton = new NewLawnButton(nullptr, StoreScreen::StoreScreen_Back, this);
    mBackButton->mDoFinger = true;
    mBackButton->SetLabel(_S("[STORE_MAIN_MENU_BUTTON]"));
    Image* aMenuImage = Sexier::IMAGE_STORE_MAINMENUBUTTON;
    mBackButton->mButtonImage = aMenuImage;
    mBackButton->mOverImage = Sexier::IMAGE_STORE_MAINMENUBUTTONHIGHLIGHT;
    mBackButton->mDownImage = Sexier::IMAGE_STORE_MAINMENUBUTTONDOWN;
    mBackButton->SetFont(Sexier::FONT_HOUSEOFTERROR20);
    mBackButton->mColors[ButtonWidget::COLOR_LABEL] = Color(98, 153, 235);
    mBackButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(167, 192, 235);
    mBackButton->Resize(366, 512, aMenuImage->mWidth, aMenuImage->mHeight);
    mBackButton->mTextOffsetX = -7;
    mBackButton->mTextOffsetY = 1;
    mBackButton->mTextDownOffsetX = 2;
    mBackButton->mTextDownOffsetY = 1;
    mBackButton->mBtnNoDraw = true;

    mPrevButton = new NewLawnButton(nullptr, StoreScreen::StoreScreen_Prev, this);
    mPrevButton->mDoFinger = true;
    mPrevButton->SetLabel(_S(""));
    Image* aPrevImage = Sexier::IMAGE_STORE_PREVBUTTON;
    mPrevButton->mButtonImage = aPrevImage;
    mPrevButton->mOverImage = Sexier::IMAGE_STORE_PREVBUTTONHIGHLIGHT;
    mPrevButton->mDownImage = Sexier::IMAGE_STORE_PREVBUTTONHIGHLIGHT;
    mPrevButton->mColors[ButtonWidget::COLOR_LABEL] = Color(255, 240, 0);
    mPrevButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(200, 200, 255);
    mPrevButton->Resize(252, 402, aPrevImage->mWidth, aPrevImage->mHeight);
    mPrevButton->mBtnNoDraw = true;

    mNextButton = new NewLawnButton(nullptr, StoreScreen::StoreScreen_Next, this);
    mNextButton->mDoFinger = true;
    mNextButton->SetLabel(_S(""));
    Image* aNextImage = Sexier::IMAGE_STORE_NEXTBUTTON;
    mNextButton->mButtonImage = aNextImage;
    mNextButton->mOverImage = Sexier::IMAGE_STORE_NEXTBUTTONHIGHLIGHT;
    mNextButton->mDownImage = Sexier::IMAGE_STORE_NEXTBUTTONHIGHLIGHT;
    mNextButton->mColors[ButtonWidget::COLOR_LABEL] = Color(255, 240, 0);
    mNextButton->mColors[ButtonWidget::COLOR_LABEL_HILITE] = Color(200, 200, 255);
    mNextButton->Resize(596, 402, aNextImage->mWidth, aNextImage->mHeight);
    mNextButton->mBtnNoDraw = true;

    mOverlayWidget = new StoreScreenOverlay(this);
    mOverlayWidget->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);

    if (!IsPageShown(STORE_PAGE_PLANT_UPGRADES))
    {
        mPrevButton->mDisabledImage = Sexier::IMAGE_STORE_PREVBUTTONDISABLED;
        mPrevButton->SetDisabled(true);
        mNextButton->mDisabledImage = Sexier::IMAGE_STORE_NEXTBUTTONDISABLED;
        mNextButton->SetDisabled(true);
    }
    mDrawnOnce = false;
    mGoToTreeNow = false;
    mPurchasedFullVersion = false;
    mTrialLockedWhenStoreOpened = mApp->IsTrialStageLocked();
}

                     
StoreScreen::~StoreScreen()
{
    mCoins.DataArrayDispose();
    if (mBackButton) delete mBackButton;
    if (mPrevButton) delete mPrevButton;
    if (mNextButton) delete mNextButton;
    if (mOverlayWidget) delete mOverlayWidget;
}

          
StoreItem StoreScreen::GetStoreItemType(int theSpotIndex)
{
                                                                      

    if (mPage < NUM_STORE_PAGES && theSpotIndex < MAX_PAGE_SPOTS)
    {
        if (mPage == STORE_PAGE_SLOT_UPGRADES && theSpotIndex == 6 && mApp->IsTrialStageLocked())
        {
            return STORE_ITEM_PVZ;
        }
        return gStoreItemSpots[mPage][theSpotIndex];
    }

    TOD_ASSERT();
    return STORE_ITEM_INVALID;
}

          
bool StoreScreen::IsFullVersionOnly(StoreItem theStoreItem)
{
    if (!mApp->IsTrialStageLocked())
        return false;

    if (theStoreItem == STORE_ITEM_PACKET_UPGRADE && mApp->mPlayerInfo->mPurchases[STORE_ITEM_PACKET_UPGRADE] >= 2)
        return true;
    
    return theStoreItem == STORE_ITEM_PLANT_TWINSUNFLOWER;
}

bool StoreScreen::IsPottedPlant(StoreItem theStoreItem)
{
    return theStoreItem == STORE_ITEM_POTTED_MARIGOLD_1 || theStoreItem == STORE_ITEM_POTTED_MARIGOLD_2 || theStoreItem == STORE_ITEM_POTTED_MARIGOLD_3;
}

          
bool StoreScreen::IsComingSoon(StoreItem theStoreItem)
{
    if (IsFullVersionOnly(theStoreItem))
        return true;
    else if (theStoreItem == STORE_ITEM_WHEEL_BARROW)
        return !mApp->mPlayerInfo->mPurchases[STORE_ITEM_MUSHROOM_GARDEN] && !mApp->mPlayerInfo->mPurchases[STORE_ITEM_AQUARIUM_GARDEN];
    else if (IsPottedPlant(theStoreItem))
        return !mApp->HasFinishedAdventure();
    else if (theStoreItem == STORE_ITEM_TREE_FOOD)
        return !mApp->mPlayerInfo->mPurchases[STORE_ITEM_TREE_OF_WISDOM] || mApp->mPlayerInfo->mPurchases[STORE_ITEM_TREE_FOOD] < PURCHASE_COUNT_OFFSET;
    return false;
}

static bool IsSproutRewardEligible(int theSeed)
{
    return theSeed >= SEED_PEASHOOTER && theSeed <= SEED_MELONPULT &&
        theSeed != SEED_MARIGOLD && theSeed != SEED_FLOWERPOT;
}

bool StoreScreen::IsItemSoldOut(StoreItem theStoreItem)
{
    PlayerInfo* aPlayer = mApp->mPlayerInfo;
    if (theStoreItem == STORE_ITEM_INVALID)
        return false;
    else if (theStoreItem == STORE_ITEM_PACKET_UPGRADE)
        return aPlayer->mPurchases[STORE_ITEM_PACKET_UPGRADE] >= 4;
    else if (theStoreItem == STORE_ITEM_FERTILIZER || theStoreItem == STORE_ITEM_BUG_SPRAY)
        return aPlayer->mPurchases[theStoreItem] - PURCHASE_COUNT_OFFSET > 15;
    else if (theStoreItem == STORE_ITEM_TREE_FOOD)
        return aPlayer->mPurchases[STORE_ITEM_TREE_FOOD] - PURCHASE_COUNT_OFFSET >= 10;                        
    else if (theStoreItem == STORE_ITEM_BONUS_LAWN_MOWER)
        return aPlayer->mPurchases[STORE_ITEM_BONUS_LAWN_MOWER] >= 2;
    else if (IsPottedPlant(theStoreItem))
        return mApp->mZenGarden->IsZenGardenFull(true) || aPlayer->mPurchases[theStoreItem] == GetCurrentDaysSince2000();
    else if (theStoreItem >= STORE_ITEM_MYSTERY_SPROUT && theStoreItem <= STORE_ITEM_GOLD_SPROUT)
    {
        const bool aMainGardenHasRoom = !mApp->mZenGarden->IsZenGardenFull(true);
        const bool aMushroomGardenHasRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_MUSHROOM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_MUSHROOM);
        const bool anAquariumHasRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_AQUARIUM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_AQUARIUM);
        if (!aMainGardenHasRoom && !aMushroomGardenHasRoom && !anAquariumHasRoom)
            return true;
        if (theStoreItem == STORE_ITEM_GOLD_SPROUT)
        {
            bool hasUnownedPlant = false;
            for (int aSeed = SEED_PEASHOOTER; aSeed <= SEED_MELONPULT; ++aSeed)
            {
                if (!IsSproutRewardEligible(aSeed))
                    continue;
                const SeedType aType = (SeedType)aSeed;
                bool alreadyInGarden = false;
                for (int aPlantIndex = 0; aPlantIndex < mApp->mPlayerInfo->mNumPottedPlants; ++aPlantIndex)
                {
                    const SeedType aOwnedType = mApp->mPlayerInfo->mPottedPlant[aPlantIndex].mSeedType;
                    if (aOwnedType == aType ||
                        (aType == SEED_REPEATER && aOwnedType == SEED_LEFTPEATER) ||
                        (aType == SEED_LEFTPEATER && aOwnedType == SEED_REPEATER))
                    {
                        alreadyInGarden = true;
                        break;
                    }
                }
                if (!alreadyInGarden)
                {
                    hasUnownedPlant = true;
                    break;
                }
            }
            if (!hasUnownedPlant)
                return true;
        }
        return false;
    }
    else return aPlayer->mPurchases[theStoreItem];
}

          
bool StoreScreen::IsItemUnavailable(StoreItem theStoreItem)
{
    if (mEasyBuyingCheat)
        return false;

      
                                     
                    

                                                        
                                                  
                                                
     
                                                       
     
                                                                                                      
     
                                                       
     
                                                                                                        
     
                                  
     

           
                                                        
                                                     
                                                     
                                            
      

    if (theStoreItem >= STORE_ITEM_MYSTERY_SPROUT && theStoreItem <= STORE_ITEM_GOLD_SPROUT)
    {
        const bool aMainGardenHasRoom = !mApp->mZenGarden->IsZenGardenFull(true);
        const bool aMushroomGardenHasRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_MUSHROOM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_MUSHROOM);
        const bool anAquariumHasRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_AQUARIUM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_AQUARIUM);
        return !aMainGardenHasRoom && !aMushroomGardenHasRoom && !anAquariumHasRoom;
    }

    if (theStoreItem == STORE_ITEM_ROOF_CLEANER)
    {
        return mApp->IsTrialStageLocked() || (!mApp->HasFinishedAdventure() && mApp->mPlayerInfo->GetLevel() < 42);
    }
    if (theStoreItem == STORE_ITEM_PLANT_GLOOMSHROOM)
    {
        return mApp->IsTrialStageLocked() || (!mApp->HasFinishedAdventure() && mApp->mPlayerInfo->GetLevel() < 35);
    }
    if (theStoreItem == STORE_ITEM_PLANT_CATTAIL)
    {
        return mApp->IsTrialStageLocked() || (!mApp->HasFinishedAdventure() && mApp->mPlayerInfo->GetLevel() < 35);
    }
    if (theStoreItem == STORE_ITEM_PLANT_SPIKEROCK)
    {
        return !mApp->HasFinishedAdventure() && mApp->mPlayerInfo->GetLevel() < 41;
    }
    if (theStoreItem == STORE_ITEM_PLANT_GOLD_MAGNET)
    {
        return !mApp->HasFinishedAdventure() && mApp->mPlayerInfo->GetLevel() < 41;
    }
    if (theStoreItem == STORE_ITEM_PLANT_WINTERMELON || theStoreItem == STORE_ITEM_PLANT_COBCANNON ||
        theStoreItem == STORE_ITEM_PLANT_IMITATER || theStoreItem == STORE_ITEM_FIRSTAID)
    {
        return !mApp->HasFinishedAdventure();
    }
    return false;
}

void StoreScreen::GetStorePosition(int theSpotIndex, int& thePosX, int& thePosY)
{
    if (theSpotIndex <= 3)
    {
        thePosX = STORESCREEN_ITEMOFFSET_1_X + STORESCREEN_ITEMSIZE * theSpotIndex;
        thePosY = STORESCREEN_ITEMOFFSET_1_Y;
    }
    else
    {
        thePosX = STORESCREEN_ITEMOFFSET_2_X + STORESCREEN_ITEMSIZE * (theSpotIndex - 4);
        thePosY = STORESCREEN_ITEMOFFSET_2_Y;
    }
}

          
void StoreScreen::DrawItemIcon(Graphics* g, int theItemPosition, StoreItem theItemType, bool theIsForHighlight)
{
    if (theIsForHighlight)
    {
        g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        g->SetColor(Color(255, 255, 255, 96));
        g->SetColorizeImages(true);
    }

    int aPosX, aPosY;
    GetStorePosition(theItemPosition, aPosX, aPosY);
    if (theItemType == STORE_ITEM_PACKET_UPGRADE)
    {
        g->SetColor(Color(255, 255, 255, 32));
        g->DrawImage(Sexier::IMAGE_STORE_PACKETUPGRADE, aPosX - 7, aPosY + 7);
        if (theIsForHighlight)
        {
            g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
            g->SetColorizeImages(false);
        }

        SexierString aSlotText = TodReplaceNumberString(_S("[STORE_UPGRADE_SLOTS]"), _S("{SLOTS}"), pvz_min(mApp->mPlayerInfo->mPurchases[STORE_ITEM_PACKET_UPGRADE] + 7, 10));
        Rect aRect(aPosX, aPosY + 6, 55, 70);
        TodDrawStringWrapped(g, aSlotText, aRect, Sexier::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_CENTER_VERTICAL_MIDDLE);
    }
    else if (theItemType == STORE_ITEM_POOL_CLEANER)
    {
        g->DrawImage(Sexier::IMAGE_ICON_POOLCLEANER, aPosX + 1, aPosY + 7);
    }
    else if (theItemType == STORE_ITEM_RAKE)
    {
        g->DrawImage(Sexier::IMAGE_ICON_RAKE, aPosX - 5, aPosY + 10);
    }
    else if (theItemType == STORE_ITEM_ROOF_CLEANER)
    {
        g->DrawImage(Sexier::IMAGE_ICON_ROOFCLEANER, aPosX, aPosY + 28);
    }
    else if (theItemType == STORE_ITEM_PLANT_IMITATER)
    {
        g->DrawImage(Sexier::IMAGE_IMITATERSEED, aPosX, aPosY);
    }
    else if (theItemType == STORE_ITEM_MUSHROOM_GARDEN)
    {
        g->DrawImage(Sexier::IMAGE_STORE_MUSHROOMGARDENICON, aPosX - 8, aPosY + 2);
    }
    else if (theItemType == STORE_ITEM_AQUARIUM_GARDEN)
    {
        g->DrawImage(Sexier::IMAGE_STORE_AQUARIUMGARDENICON, aPosX - 8, aPosY + 2);
    }
    else if (theItemType == STORE_ITEM_TREE_OF_WISDOM)
    {
        g->DrawImage(Sexier::IMAGE_STORE_TREEOFWISDOMICON, aPosX - 8, aPosY + 2);
    }
    else if (theItemType == STORE_ITEM_FIRSTAID)
    {
        g->DrawImage(Sexier::IMAGE_STORE_FIRSTAIDWALLNUTICON, aPosX - 1, aPosY + 13);
    }
    else if (theItemType == STORE_ITEM_PVZ)
    {
        g->DrawImage(Sexier::IMAGE_STORE_PVZICON, aPosX, aPosY - 9);
    }
    else if (theItemType == STORE_ITEM_TREE_FOOD)
    {
        g->DrawImage(Sexier::IMAGE_TREEFOOD, aPosX - 8, aPosY - 2);
    }
    else if (theItemType == STORE_ITEM_STINKY_THE_SNAIL)
    {
        g->DrawImage(Sexier::IMAGE_REANIM_STINKY_TURN3, aPosX - 24, aPosY + 14);
    }
    else if (theItemType == STORE_ITEM_GOLD_WATERINGCAN)
    {
        g->DrawImage(Sexier::IMAGE_WATERINGCANGOLD, aPosX - 14, aPosY - 4);
    }
    else if (theItemType == STORE_ITEM_FERTILIZER)
    {
        g->DrawImage(Sexier::IMAGE_FERTILIZER, aPosX - 11, aPosY - 2);
        TodDrawString(g, _S("x5"), aPosX + 56, aPosY + 62, Sexier::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
    }
    else if (theItemType == STORE_ITEM_PHONOGRAPH)
    {
        g->DrawImage(Sexier::IMAGE_PHONOGRAPH, aPosX - 12, aPosY + 3);
    }
    else if (theItemType == STORE_ITEM_BUG_SPRAY)
    {
        g->DrawImage(Sexier::IMAGE_BUG_SPRAY, aPosX - 12, aPosY + 3);
        TodDrawString(g, _S("x5"), aPosX + 56, aPosY + 62, Sexier::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
    }
    else if (theItemType == STORE_ITEM_GARDENING_GLOVE)
    {
        g->DrawImage(Sexier::IMAGE_ZEN_GARDENGLOVE, aPosX - 12, aPosY + 3);
    }
    else if (theItemType == STORE_ITEM_WHEEL_BARROW)
    {
        g->DrawImage(Sexier::IMAGE_ZEN_WHEELBARROW, aPosX - 12, aPosY + 3);
    }
    else if (theItemType >= STORE_ITEM_MYSTERY_SPROUT && theItemType <= STORE_ITEM_GOLD_SPROUT)
    {
        Image* aPresentImage = Sexier::IMAGE_PRESENT;
        if (theItemType == STORE_ITEM_BRONZE_SPROUT)
        {
            static Image* aBronzePresent = nullptr;
            if (!aBronzePresent)
                aBronzePresent = mApp->GetImage(_S("../widescreen-assets/menu/bronze_present"), false);
            if (aBronzePresent) aPresentImage = aBronzePresent;
        }
        else if (theItemType == STORE_ITEM_SILVER_SPROUT)
        {
            static Image* aSilverPresent = nullptr;
            if (!aSilverPresent)
                aSilverPresent = mApp->GetImage(_S("../widescreen-assets/menu/silver_present"), false);
            if (aSilverPresent) aPresentImage = aSilverPresent;
        }
        else if (theItemType == STORE_ITEM_GOLD_SPROUT)
        {
            static Image* aGoldenPresent = nullptr;
            if (!aGoldenPresent)
                aGoldenPresent = mApp->GetImage(_S("../widescreen-assets/menu/golden_present"), false);
            if (aGoldenPresent) aPresentImage = aGoldenPresent;
        }
        g->DrawImage(aPresentImage, aPosX - 12, aPosY + 3);
    }
    else if (IsPottedPlant(theItemType))
    {
        mApp->mZenGarden->DrawPottedPlantIcon(g, aPosX, aPosY, &mPottedPlantSpecs);
    }
    else
    {
        DrawSeedPacket(g, aPosX, aPosY, (SeedType)(theItemType + 40), SEED_NONE, 0, 255, false, false);
    }

    g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
    g->SetColorizeImages(false);
}

          
void StoreScreen::DrawItem(Graphics* g, int theItemPosition, StoreItem theItemType)
{
    if (IsItemUnavailable(theItemType))
        return;

    DrawItemIcon(g, theItemPosition, theItemType, false);

    int aPosX, aPosY;
    GetStorePosition(theItemPosition, aPosX, aPosY);
    if (theItemType != STORE_ITEM_PVZ)
    {
        g->DrawImage(Sexier::IMAGE_STORE_PRICETAG, aPosX - 3, aPosY + 70);
        SexierString aCostString = LawnApp::GetMoneyString(GetItemCost(theItemType));
        TodDrawString(g, aCostString, aPosX + 23, aPosY + 85, Sexier::FONT_BRIANNETOD12, Color::Black, DS_ALIGN_CENTER);
    }
    if (IsComingSoon(theItemType))
    {
        Rect aRect(aPosX, aPosY, 60, 70);
        if (theItemType == STORE_ITEM_PLANT_TWINSUNFLOWER || theItemType == STORE_ITEM_PACKET_UPGRADE)
        {
            aRect.mX -= 4;
        }
        TodDrawStringWrapped(g, _S("[COMING_SOON]"), aRect, Sexier::FONT_HOUSEOFTERROR16, Color(255, 0, 0), DS_ALIGN_CENTER_VERTICAL_MIDDLE);
    }
    else if (IsItemSoldOut(theItemType))
    {
        Rect aRect(aPosX, aPosY, 50, 70);
        TodDrawStringWrapped(g, _S("[SOLD_OUT]"), aRect, Sexier::FONT_HOUSEOFTERROR16, Color(255, 0, 0), DS_ALIGN_CENTER_VERTICAL_MIDDLE);
    }
    else if (mMouseOverItem == theItemType)
    {
        if (theItemType >= 0 && theItemType <= 8)
        {
            g->DrawImage(Sexier::IMAGE_SEEDPACKETFLASH, aPosX, aPosY);
        }
        else
        {
            DrawItemIcon(g, theItemPosition, theItemType, true);
        }
    }
}

          
void StoreScreen::Draw(Graphics* g)
{
    g->SetLinearBlend(true);
    mDrawnOnce = true;

    int aStoreSignPosY = TodAnimateCurve(50, 110, mStoreTime, -150, 0, CURVE_EASE_IN_OUT);
    if (mApp->IsNight())
    {
#ifdef OPENFL_HOST
        pvz_host_draw_background(g, "Store_BackgroundNight");
#else
        g->DrawImage(Sexier::IMAGE_STORE_BACKGROUNDNIGHT, 0, 0);
#endif
    }
    else
    {
#ifdef OPENFL_HOST
        pvz_host_draw_background(g, "Store_Background");
#else
        g->DrawImage(Sexier::IMAGE_STORE_BACKGROUND, 0, 0);
#endif
    }

#ifdef OPENFL_HOST
    g->DrawImage(pvz_host_dialog_image(mApp->IsNight() ? "Store_Car_night" : "Store_Car"), mShakeX + 196, mShakeY + 138);
    if (!mHatchTimer && mHatchOpen)
        g->DrawImage(pvz_host_dialog_image("Store_HatchbackOpen"), mShakeX + 299, mShakeY);
    else
    {
        g->DrawImage(pvz_host_dialog_image("Store_CarClosed"), mShakeX + 196, mShakeY + 138);
        if (mApp->IsNight())
            g->DrawImage(pvz_host_dialog_image("Store_CarClosed_night"), mShakeX + 196, mShakeY + 138);
    }
    g->DrawImage(pvz_host_dialog_image("Store_Sign"), 285, aStoreSignPosY);
#else
    if (!mHatchTimer && mHatchOpen)
    {
        g->DrawImage(Sexier::IMAGE_STORE_CAR, mShakeX + 196, mShakeY + 138);
        g->DrawImage(Sexier::IMAGE_STORE_HATCHBACKOPEN, mShakeX + 299, mShakeY);
        if (mApp->IsNight())
        {
            g->DrawImage(Sexier::IMAGE_STORE_CAR_NIGHT, mShakeX + 688 - 20, mShakeY + 193);
        }
    }
    else
    {
        g->DrawImage(Sexier::IMAGE_STORE_CARCLOSED, mShakeX + 196, mShakeY + 138);
        if (mApp->IsNight())
        {
            g->DrawImage(Sexier::IMAGE_STORE_CAR_NIGHT, mShakeX + 688 - 20, mShakeY + 193);
            g->DrawImage(Sexier::IMAGE_STORE_CARCLOSED_NIGHT, mShakeX + 337, mShakeY + 187);
        }
    }
    g->DrawImage(Sexier::IMAGE_STORE_SIGN, 285, aStoreSignPosY);

#endif

    Graphics gBackButton(*g);
    gBackButton.mTransX = mBackButton->mX + g->mTransX;
    gBackButton.mTransY = mBackButton->mY + g->mTransY;
    mBackButton->Render(&gBackButton);

    Graphics gPrevButton(*g);
    gPrevButton.mTransX = mPrevButton->mX + g->mTransX;
    gPrevButton.mTransY = mPrevButton->mY + g->mTransY;
    mPrevButton->Render(&gPrevButton);

    Graphics gNextButton(*g);
    gNextButton.mTransX = mNextButton->mX + g->mTransX;
    gNextButton.mTransY = mNextButton->mY + g->mTransY;
    mNextButton->Render(&gNextButton);

    if (!mHatchTimer && mHatchOpen)
    {
        for (int i = 0; i < MAX_PAGE_SPOTS; i++)
        {
            StoreItem aStoreItem = GetStoreItemType(i);
            if (aStoreItem != STORE_ITEM_INVALID)
            {
                DrawItem(g, i, aStoreItem);
            }
        }
    }

    g->DrawImage(Sexier::IMAGE_COINBANK, STORESCREEN_COINBANK_X, STORESCREEN_COINBANK_Y);
    g->SetColor(Color(180, 255, 90));
    g->SetFont(Sexier::FONT_CONTINUUMBOLD14);
    SexierString aCoinLabel = mApp->GetMoneyString(mApp->mPlayerInfo->mCoins);
    g->DrawString(aCoinLabel, STORESCREEN_COINBANK_X + 7 + 111 - Sexier::FONT_CONTINUUMBOLD14->StringWidth(aCoinLabel), STORESCREEN_COINBANK_Y + 24);

    if (!mPrevButton->mDisabled)
    {
        int aNumPages = 0;
        int aCurrentPageNumber = 0;
        for (StorePages aPage = STORE_PAGE_SLOT_UPGRADES; aPage < NUM_STORE_PAGES; aPage = (StorePages)(aPage + 1))
        {
            if (IsPageShown(aPage))
            {
                aNumPages++;
                if (aPage <= mPage)
                {
                    aCurrentPageNumber = aNumPages;
                }
            }
        }

        SexierString aPageString = TodReplaceNumberString(TodReplaceNumberString(_S("[STORE_PAGE]"), _S("{PAGE}"), aCurrentPageNumber), _S("{NUM_PAGES}"), aNumPages);
        TodDrawString(g, aPageString, STORESCREEN_PAGESTRING_X, STORESCREEN_COINBANK_Y - 60, Sexier::FONT_BRIANNETOD12, Color(125, 125, 125), DS_ALIGN_CENTER);
    }

    Graphics gCrazyDave = Graphics(*g);
    gCrazyDave.mTransX -= 42.0f;
    gCrazyDave.mTransY += 68.0f;
    mApp->DrawCrazyDave(&gCrazyDave);
}

          
void StoreScreen::DrawOverlay(Graphics* g)
{
    Coin* aCoin = nullptr;
    while (mCoins.IterateNext(aCoin))
    {
        if (!aCoin->mDead)
        {
            aCoin->Draw(g);
        }
    }
}

          
                         
void StoreScreen::SetBubbleText(int theCrazyDaveMessage, int theTime, bool theClickToContinue)
{
    mApp->CrazyDaveTalkIndex(theCrazyDaveMessage);
    mBubbleCountDown = theTime;
    mBubbleClickToContinue = theClickToContinue;
}


          
void StoreScreen::UpdateMouse()
{
    mMouseOverItem = STORE_ITEM_INVALID;
    if (mStoreTime < 120 || mHatchTimer > 0 || mWaitForDialog) return;
    int aMouseX = mApp->mWidgetManager->mLastMouseX - mX, aMouseY = mApp->mWidgetManager->mLastMouseY - mY;

    if (mBubbleClickToContinue)
    {
        bool hoveringSprout = false;
        for (int aItemPos = 0; aItemPos < MAX_PAGE_SPOTS; ++aItemPos)
        {
            StoreItem aItemType = GetStoreItemType(aItemPos);
            if (aItemType < STORE_ITEM_MYSTERY_SPROUT || aItemType > STORE_ITEM_GOLD_SPROUT)
                continue;
            int aItemX, aItemY;
            GetStorePosition(aItemPos, aItemX, aItemY);
            if (Rect(aItemX, aItemY, 50, 87).Contains(aMouseX, aMouseY))
            {
                hoveringSprout = true;
                break;
            }
        }
        if (!hoveringSprout)
            return;
        mBubbleClickToContinue = false;
        mCrazyDaveLastTalkIndex = -1;
    }
    if (mCrazyDaveLastTalkIndex != -1) return;
    bool aShowFinger = false;
    for (int aItemPos = 0; aItemPos < MAX_PAGE_SPOTS; aItemPos++)
    {
        StoreItem aItemType = GetStoreItemType(aItemPos);
        if (aItemType != STORE_ITEM_INVALID && !IsItemUnavailable(aItemType))
        {
            int aItemX, aItemY;
            GetStorePosition(aItemPos, aItemX, aItemY);
            if (Rect(aItemX, aItemY, 50, 87).Contains(aMouseX, aMouseY))
            {
                mMouseOverItem = aItemType;
                int aMessageIndex = -1;
                switch (aItemType)
                {
                case STORE_ITEM_PLANT_GATLINGPEA:       aMessageIndex = 2000;                           break;
                case STORE_ITEM_PLANT_TWINSUNFLOWER:    aMessageIndex = 2001;                           break;
                case STORE_ITEM_PLANT_GLOOMSHROOM:      aMessageIndex = 2002;                           break;
                case STORE_ITEM_PLANT_CATTAIL:          aMessageIndex = 2003;                           break;
                case STORE_ITEM_PLANT_WINTERMELON:      aMessageIndex = 2004;                           break;
                case STORE_ITEM_PLANT_GOLD_MAGNET:      aMessageIndex = 2005;                           break;
                case STORE_ITEM_PLANT_SPIKEROCK:        aMessageIndex = 2006;                           break;
                case STORE_ITEM_PLANT_COBCANNON:        aMessageIndex = 2007;                           break;
                case STORE_ITEM_PLANT_IMITATER:         aMessageIndex = 2008;                           break;
                case STORE_ITEM_BONUS_LAWN_MOWER:       aMessageIndex = 2009;                           break;
                case STORE_ITEM_POTTED_MARIGOLD_1:
                case STORE_ITEM_POTTED_MARIGOLD_2:
                case STORE_ITEM_POTTED_MARIGOLD_3:      aMessageIndex = 2010;                           break;
                case STORE_ITEM_GOLD_WATERINGCAN:       aMessageIndex = 2019;                           break;
                case STORE_ITEM_FERTILIZER:             aMessageIndex = 2020;                           break;
                case STORE_ITEM_BUG_SPRAY:              aMessageIndex = 2022;                           break;
                case STORE_ITEM_PHONOGRAPH:             aMessageIndex = 2021;                           break;
                case STORE_ITEM_GARDENING_GLOVE:        aMessageIndex = 2023;                           break;
                case STORE_ITEM_MUSHROOM_GARDEN:        aMessageIndex = 2032;                           break;
                case STORE_ITEM_WHEEL_BARROW:           aMessageIndex = 2024;                           break;
                case STORE_ITEM_STINKY_THE_SNAIL:       aMessageIndex = 2025;                           break;
                case STORE_ITEM_PACKET_UPGRADE:
                    if (mApp->mPlayerInfo->mPurchases[STORE_ITEM_PACKET_UPGRADE] < 4)
                        aMessageIndex = mApp->mPlayerInfo->mPurchases[STORE_ITEM_PACKET_UPGRADE] + 2011;
                    else
                        aMessageIndex = 2014;                                                           break;
                case STORE_ITEM_POOL_CLEANER:           aMessageIndex = 2026;                           break;
                case STORE_ITEM_ROOF_CLEANER:           aMessageIndex = 2027;                           break;
                case STORE_ITEM_RAKE:                   aMessageIndex = 2028;                           break;
                case STORE_ITEM_AQUARIUM_GARDEN:        aMessageIndex = 2029;                           break;
                case STORE_ITEM_CHOCOLATE:                                                              break;
                case STORE_ITEM_TREE_OF_WISDOM:         aMessageIndex = 2030;                           break;
                case STORE_ITEM_TREE_FOOD:              aMessageIndex = 2031;                           break;
                case STORE_ITEM_FIRSTAID:               aMessageIndex = 2033;                           break;
                case STORE_ITEM_PVZ:                    aMessageIndex = 2034;                           break;
                case STORE_ITEM_MYSTERY_SPROUT:         aMessageIndex = 2035;                           break;
                case STORE_ITEM_BRONZE_SPROUT:          aMessageIndex = 2036;                           break;
                case STORE_ITEM_SILVER_SPROUT:          aMessageIndex = 2037;                           break;
                case STORE_ITEM_GOLD_SPROUT:            aMessageIndex = 2038;                           break;
                default:                                TOD_ASSERT();                                   break;
                }
                if (mApp->mCrazyDaveMessageIndex != aMessageIndex)
                    SetBubbleText(aMessageIndex, 100, false);
                else
                {
                    mBubbleCountDown = 100;
                    mBubbleClickToContinue = false;
                }
                if (IsFullVersionOnly(aItemType) || (!IsItemSoldOut(aItemType) && !IsItemUnavailable(aItemType) && !IsComingSoon(aItemType)))
                    aShowFinger = true;
                break;
            }
        }
    }

    if (mApp->mWidgetManager->mOverWidget)
        mApp->SetCursor(mBackButton->mIsOver || mPrevButton->mIsOver || mNextButton->mIsOver || aShowFinger ? CURSOR_HAND : CURSOR_POINTER);
}

          
void StoreScreen::StorePreload()
{
    ReanimatorEnsureDefinitionLoaded(REANIM_CRAZY_DAVE, true);
    ReanimatorEnsureDefinitionLoaded(REANIM_ZENGARDEN_FERTILIZER, true);
    mApp->CrazyDaveEnter();

    Plant::PreloadPlantResources(SeedType::SEED_GATLINGPEA);                                
    Plant::PreloadPlantResources(SeedType::SEED_TWINSUNFLOWER);

    if (mApp->HasFinishedAdventure())
    {
        Plant::PreloadPlantResources(SeedType::SEED_GLOOMSHROOM);
        Plant::PreloadPlantResources(SeedType::SEED_CATTAIL);
        Plant::PreloadPlantResources(SeedType::SEED_WINTERMELON);
        Plant::PreloadPlantResources(SeedType::SEED_GOLD_MAGNET);
        Plant::PreloadPlantResources(SeedType::SEED_SPIKEROCK);
        Plant::PreloadPlantResources(SeedType::SEED_COBCANNON);
        Plant::PreloadPlantResources(SeedType::SEED_IMITATER);
    }
}

bool StoreScreen::CanInteractWithButtons()
{
    return mStoreTime >= 120 && !mBubbleClickToContinue && mHatchTimer <= 0 && !mWaitForDialog;
}

          
void StoreScreen::Update()
{
#ifdef OPENFL_HOST
    UpdateHostedDialog();
    if (mResult != 0x7fffffff)
    {
        mApp->KillDialog(mId);
        return;
    }
#endif
    mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_TITLE_CRAZY_DAVE_MAIN_THEME);
    mApp->UpdateCrazyDave();

                                               
    Coin* aCoin = nullptr;
    while (mCoins.IterateNext(aCoin))
    {
        if (!aCoin->mDead)
        {
            aCoin->Update();
        }
    }

    if (mWaitForDialog)
        return;

    if (mApp->mCrazyDaveState == CRAZY_DAVE_OFF)
    {
        if (mDrawnOnce)
        {
            StorePreload();
        }
        return;
    }

    mStoreTime++;
    if (mApp->mCrazyDaveState != CRAZY_DAVE_OFF && mApp->mCrazyDaveState != CRAZY_DAVE_ENTERING)
    {
        if (mHatchTimer > 0)
        {
            mHatchTimer--;
            mBackButton->mX -= mShakeX;
            mBackButton->mY -= mShakeY;
            mPrevButton->mX -= mShakeX;
            mPrevButton->mY -= mShakeY;
            mNextButton->mX -= mShakeX;
            mNextButton->mY -= mShakeY;

              
                                  
             
                                     
                 
                                        
                 
                            
             
                
             
                                             
             
                        
              

            if (mHatchTimer == 0)
            {
                EnableButtons(true);
                mShakeX = 0;
                mShakeY = 0;
            }
            else
            {
                mShakeX = 0;
                if (mHatchTimer > 35)
                {
                    mShakeY = RandRangeInt(1, 3);
                }
                else
                {
                    mShakeY = 0;
                }
            }
            
            mBackButton->mX += mShakeX;
            mBackButton->mY += mShakeY;
            mPrevButton->mX += mShakeX;
            mPrevButton->mY += mShakeY;
            mNextButton->mX += mShakeX;
            mNextButton->mY += mShakeY;
        }
        else if (mStartDialog != -1)
        {
            SetBubbleText(mStartDialog, 0, true);
            mStartDialog = -1;
        }
        else if (!mBubbleClickToContinue)
        {
            if (mBubbleCountDown > 0)
            {
                mBubbleCountDown--;
                if (mBubbleCountDown == 0)
                {
                    if (mCrazyDaveLastTalkIndex >= 4000 && mCrazyDaveLastTalkIndex < 4004)
                    {
                        mCrazyDaveLastTalkIndex++;
                        SetBubbleText(mCrazyDaveLastTalkIndex, 0, true);
                    }
                    else if (mApp->mSoundSystem->IsFoleyPlaying(FOLEY_CRAZY_DAVE_SHORT) || 
                        mApp->mSoundSystem->IsFoleyPlaying(FOLEY_CRAZY_DAVE_LONG) ||
                        mApp->mSoundSystem->IsFoleyPlaying(FOLEY_CRAZY_DAVE_EXTRA_LONG))
                    {
                        mBubbleCountDown = 1;
                        mCrazyDaveLastTalkIndex = -1;
                    }
                    else
                    {
                        mApp->CrazyDaveStopTalking();
                        mCrazyDaveLastTalkIndex = -1;
                    }
                }
            }
            else
            {
                mAmbientSpeechCountDown--;
                if (mAmbientSpeechCountDown <= 0)
                {
                    TodWeightedArray<int> aPickArray[4];
                    for (int i = 0; i < 4; i++)
                    {
                        int aMessage = 2015 + i;
                        aPickArray[i].mItem = aMessage;
                        if (mPreviousAmbientSpeechIndex == aMessage)
                        {
                            aPickArray[i].mWeight = 0;
                        }
                        else if (i == 3)
                        {
                            aPickArray[i].mWeight = mApp->HasFinishedAdventure() ? 20 : 0;
                        }
                        else
                        {
                            aPickArray[i].mWeight = 100;
                        }
                    }

                    int aDaveMessage = TodPickFromWeightedArray(aPickArray, 4);
                    mPreviousAmbientSpeechIndex = aDaveMessage;
                    SetBubbleText(aDaveMessage, 800, false);
                    mAmbientSpeechCountDown = RandRangeInt(500, 1000);
                }
            }
        }
    }

    UpdateMouse();
                                                                                                                                           
    if (CanInteractWithButtons() && mTrialLockedWhenStoreOpened && !mApp->IsTrialStageLocked())
    {
        mPurchasedFullVersion = true;
        mResult = Dialog::ID_OK;
    }
    else
    {
        Widget::Update();
        MarkDirty();
    }
}

          
void StoreScreen::AddedToManager(WidgetManager* theWidgetManager)
{
    WidgetContainer::AddedToManager(theWidgetManager);
    AddWidget(mBackButton);
    AddWidget(mPrevButton);
    AddWidget(mNextButton);
    AddWidget(mOverlayWidget);
}

void StoreScreen::OrderInManagerChanged()
{
    mWidgetManager->PutInfront(mBackButton, this);
    mWidgetManager->PutInfront(mPrevButton, this);
    mWidgetManager->PutInfront(mNextButton, this);
    mWidgetManager->PutInfront(mOverlayWidget, this);
}

          
void StoreScreen::RemovedFromManager(WidgetManager* theWidgetManager)
{
    WidgetContainer::RemovedFromManager(theWidgetManager);
    RemoveWidget(mBackButton);
    RemoveWidget(mPrevButton);
    RemoveWidget(mNextButton);
    RemoveWidget(mOverlayWidget);
    mApp->CrazyDaveDie();
#ifdef OPENFL_HOST
    if (mHostedCloseCallback)
    {
        auto callback = std::move(mHostedCloseCallback);
        callback(mGoToTreeNow);
    }
#endif
}

          
void StoreScreen::ButtonPress(int theId)
{
    if (theId != StoreScreen::StoreScreen_Prev && theId != StoreScreen::StoreScreen_Next)
        mApp->PlaySample(Sexier::SOUND_BUTTONCLICK);
}

          
bool StoreScreen::IsPageShown(StorePages thePage)
{
    if (thePage == STORE_PAGE_SPROUTS)
    {
        const bool aHasMushroomRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_MUSHROOM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_MUSHROOM);
        const bool aHasAquariumRoom =
            mApp->mPlayerInfo->mPurchases[STORE_ITEM_AQUARIUM_GARDEN] &&
            !mApp->mZenGarden->IsGardenFull(GardenType::GARDEN_AQUARIUM);
        return aHasMushroomRoom || aHasAquariumRoom || !mApp->mZenGarden->IsZenGardenFull(true);
    }

                                           
    if (mApp->IsTrialStageLocked()) return thePage == STORE_PAGE_SLOT_UPGRADES;
                                              
    if (mApp->HasFinishedAdventure()) return true;
                                                                     
    if (thePage == STORE_PAGE_PLANT_UPGRADES) return mApp->mPlayerInfo->mLevel >= 42;
                                                                           
    if (thePage == STORE_PAGE_ZEN1) return mApp->mPlayerInfo->mLevel >= 45;
                                                             
    return thePage != STORE_PAGE_ZEN2;
}

          
void StoreScreen::ButtonDepress(int theId)
{
    if (theId == StoreScreen::StoreScreen_Back)
        mResult = 1000;
    else if (theId == StoreScreen::StoreScreen_Prev || theId == StoreScreen::StoreScreen_Next)
    {
        mHatchTimer = 50;
        mApp->PlaySample(Sexier::SOUND_HATCHBACK_CLOSE);
        mBubbleCountDown = 0;
        mApp->CrazyDaveStopTalking();
        EnableButtons(false);
        do
        {
            if (theId == StoreScreen::StoreScreen_Prev)
            {
                mPage = (StorePages)(mPage - 1);
                if (mPage < STORE_PAGE_SLOT_UPGRADES)
                {
                    mPage = (StorePages)(NUM_STORE_PAGES - 1);
                }
            }
            else
            {
                mPage = (StorePages)(mPage + 1);
                if (mPage >= NUM_STORE_PAGES)
                {
                    mPage = STORE_PAGE_SLOT_UPGRADES;
                }
            }
        } while (!IsPageShown(mPage));
    }
}

          
void StoreScreen::KeyChar(char theChar)
{
    if (mBubbleClickToContinue && (theChar == ' ' || theChar == '\r')) AdvanceCrazyDaveDialog();
}

          
int StoreScreen::GetItemCost(StoreItem theStoreItem)
{
    if (theStoreItem == STORE_ITEM_BONUS_LAWN_MOWER)    return gLawnApp->mPlayerInfo->mPurchases[STORE_ITEM_BONUS_LAWN_MOWER] ? 500 : 200;
    switch (theStoreItem)
    {
    case STORE_ITEM_PLANT_GATLINGPEA:                   return 500;
    case STORE_ITEM_PLANT_TWINSUNFLOWER:                return 500;
    case STORE_ITEM_PLANT_GLOOMSHROOM:                  return 750;
    case STORE_ITEM_PLANT_CATTAIL:                      return 1000;
    case STORE_ITEM_PLANT_WINTERMELON:                  return 1000;
    case STORE_ITEM_PLANT_GOLD_MAGNET:                  return 300;
    case STORE_ITEM_PLANT_SPIKEROCK:                    return 750;
    case STORE_ITEM_PLANT_COBCANNON:                    return 2000;
    case STORE_ITEM_PLANT_IMITATER:                     return 3000;
    case STORE_ITEM_POTTED_MARIGOLD_1:                  return 250;
    case STORE_ITEM_POTTED_MARIGOLD_2:                  return 250;
    case STORE_ITEM_POTTED_MARIGOLD_3:                  return 250;
    case STORE_ITEM_GOLD_WATERINGCAN:                   return 1000;
    case STORE_ITEM_FERTILIZER:                         return 75;
    case STORE_ITEM_BUG_SPRAY:                          return 100;
    case STORE_ITEM_PHONOGRAPH:                         return 1500;
    case STORE_ITEM_GARDENING_GLOVE:                    return 100;
    case STORE_ITEM_MUSHROOM_GARDEN:                    return 3000;
    case STORE_ITEM_WHEEL_BARROW:                       return 20;
    case STORE_ITEM_STINKY_THE_SNAIL:                   return 300;
    case STORE_ITEM_PACKET_UPGRADE:
    {
        int aPurchase = gLawnApp->mPlayerInfo->mPurchases[STORE_ITEM_PACKET_UPGRADE];
        return aPurchase == 0 ? 75 : aPurchase == 1 ? 500 : aPurchase == 2 ? 2000 : 8000;
    }
    case STORE_ITEM_POOL_CLEANER:                       return 100;
    case STORE_ITEM_ROOF_CLEANER:                       return 300;
    case STORE_ITEM_RAKE:                               return 20;
    case STORE_ITEM_AQUARIUM_GARDEN:                    return 3000;
    case STORE_ITEM_TREE_OF_WISDOM:                     return 1000;
    case STORE_ITEM_TREE_FOOD:                          return 250;
    case STORE_ITEM_FIRSTAID:                           return 200;
    case STORE_ITEM_MYSTERY_SPROUT:                     return 250;
    case STORE_ITEM_BRONZE_SPROUT:                       return 500;
    case STORE_ITEM_SILVER_SPROUT:                       return 750;
    case STORE_ITEM_GOLD_SPROUT:                         return 1000;
    default: TOD_ASSERT();                              return 0;
    }
}

bool StoreScreen::CanAffordItem(StoreItem theStoreItem)
{
    return mApp->mPlayerInfo->mCoins >= GetItemCost(theStoreItem);
}

          
void StoreScreen::PurchaseItem(StoreItem theStoreItem)
{
#ifdef OPENFL_HOST
    if (mWaitForDialog) return;
    const bool confirmed = mHostedConfirmedItem == theStoreItem;
    mHostedConfirmedItem = STORE_ITEM_INVALID;
#endif
    if (mApp->mWidgetManager->mOverWidget)
        mApp->SetCursor(CURSOR_POINTER);
    mBubbleCountDown = 0;
    mApp->CrazyDaveStopTalking();
    if (!CanAffordItem(theStoreItem))
    {
        Dialog* aDialog = mApp->DoDialog(DIALOG_NOT_ENOUGH_MONEY, true, _S("Not enough money"                      ), _S("You can't afford this item yet. Earn more coins by killing zombies!"                        ), _S("[DIALOG_BUTTON_OK]"), BUTTONS_FOOTER);
        mWaitForDialog = true;
#ifdef OPENFL_HOST
        mHostedDialog = DIALOG_NOT_ENOUGH_MONEY;
        mHostedDialogAction = 0;
#else
        aDialog->WaitForResult(true);
        mWaitForDialog = false;
#endif
    }
    else
    {
#ifdef OPENFL_HOST
        if (!confirmed)
        {
            LawnDialog* aComfirmDialog = (LawnDialog*)mApp->DoDialog(
                DIALOG_STORE_PURCHASE,
                true,
                _S("Buy this item?"),
                _S("Are you sure you want to buy this item?"),
                _S(""),
                BUTTONS_YES_NO
            );
            aComfirmDialog->mLawnYesButton->SetLabel(_S("[DIALOG_BUTTON_YES]"));
            aComfirmDialog->mLawnNoButton->SetLabel(_S("[DIALOG_BUTTON_NO]"));

            mWaitForDialog = true;
            mHostedDialog = DIALOG_STORE_PURCHASE;
            mHostedDialogAction = 1;
            mHostedPendingItem = theStoreItem;
            return;
        }
        const int aComfirmResult = ID_OK;
#else
        LawnDialog* aComfirmDialog = (LawnDialog*)mApp->DoDialog(
            DIALOG_STORE_PURCHASE, 
            true, 
            _S("Buy this item?"), 
            _S("Are you sure you want to buy this item?"), 
            _S(""), 
            BUTTONS_YES_NO
        );
        aComfirmDialog->mLawnYesButton->SetLabel(_S("[DIALOG_BUTTON_YES]"));
        aComfirmDialog->mLawnNoButton->SetLabel(_S("[DIALOG_BUTTON_NO]"));

        mWaitForDialog = true;
        int aComfirmResult = aComfirmDialog->WaitForResult(true);
        mWaitForDialog = false;

#endif
        if (aComfirmResult == ID_OK)
        {
            const int itemCost = GetItemCost(theStoreItem);
            mApp->mPlayerInfo->AddCoins(-itemCost);
#ifdef OPENFL_HOST
            pvz_host_achievement_progress(mApp, "shopaholic", itemCost * 10, 25000);
#endif
            if (theStoreItem == STORE_ITEM_PACKET_UPGRADE)
            {
                ++mApp->mPlayerInfo->mPurchases[theStoreItem];
                SexierString aDialogLines = StrFormat(_S("Now you can choose to take %d seeds with you per level!"), 6 + mApp->mPlayerInfo->mPurchases[theStoreItem]);
                Dialog* aDialog = mApp->DoDialog(DIALOG_UPGRADED, true, _S("More slots!"                ), aDialogLines, _S("[DIALOG_BUTTON_OK]"), BUTTONS_FOOTER);

                mWaitForDialog = true;
#ifdef OPENFL_HOST
                mHostedDialog = DIALOG_UPGRADED;
                mHostedDialogAction = 0;
#else
                aDialog->WaitForResult(true);
                mWaitForDialog = false;
#endif

                if (mApp->mBoard)
                {
                    mApp->mBoard->mSeedBank->UpdateWidth();
                }
            }
            else if (theStoreItem == STORE_ITEM_BONUS_LAWN_MOWER)
            {
                mApp->mPlayerInfo->mPurchases[theStoreItem]++;
            }
            else if (theStoreItem == STORE_ITEM_RAKE)
            {
                mApp->mPlayerInfo->mPurchases[theStoreItem] = 3;
            }
            else if (theStoreItem == STORE_ITEM_STINKY_THE_SNAIL)
            {
                mApp->mPlayerInfo->mPurchases[theStoreItem] = static_cast<long>(std::time(nullptr));
            }
            else if (theStoreItem == STORE_ITEM_FERTILIZER || theStoreItem == STORE_ITEM_BUG_SPRAY)
            {
                if (mApp->mPlayerInfo->mPurchases[theStoreItem] < PURCHASE_COUNT_OFFSET)
                {
                    mApp->mPlayerInfo->mPurchases[theStoreItem] = PURCHASE_COUNT_OFFSET;
                }
                mApp->mPlayerInfo->mPurchases[theStoreItem] += 5;
            }
            else if (theStoreItem == STORE_ITEM_TREE_FOOD)
            {
                if (mApp->mPlayerInfo->mPurchases[theStoreItem] < PURCHASE_COUNT_OFFSET)
                {
                    mApp->mPlayerInfo->mPurchases[theStoreItem] = PURCHASE_COUNT_OFFSET;
                }
                mApp->mPlayerInfo->mPurchases[theStoreItem]++;
            }
            else if (theStoreItem == STORE_ITEM_TREE_OF_WISDOM)
            {
                mApp->mPlayerInfo->mPurchases[theStoreItem] = 1;
                mApp->mPlayerInfo->mChallengeRecords[GAMEMODE_TREE_OF_WISDOM] = 1;

                LawnDialog* aDialog = (LawnDialog*)mApp->DoDialog(
                    DIALOG_STORE_PURCHASE, 
                    true, 
                    _S("[VISIT_TREE_HEADER]"), 
                    _S("[VISIT_TREE_BODY]"), 
                    _S(""), 
                    BUTTONS_YES_NO
                );
                aDialog->mLawnYesButton->SetLabel(_S("[DIALOG_BUTTON_YES]"));
                aDialog->mLawnNoButton->SetLabel(_S("[DIALOG_BUTTON_NO]"));

                mWaitForDialog = true;
#ifdef OPENFL_HOST
                mHostedDialog = DIALOG_STORE_PURCHASE;
                mHostedDialogAction = 2;
#else
                int aResult = aDialog->WaitForResult(true);
                mWaitForDialog = false;

                if (aResult == ID_OK)
                {
                    mGoToTreeNow = true;
                    mResult = aResult;
                }
#endif
            }
            else if (theStoreItem >= STORE_ITEM_MYSTERY_SPROUT && theStoreItem <= STORE_ITEM_GOLD_SPROUT)
            {
                std::vector<SeedType> aCandidates;
                std::vector<SeedType> anUnowned;
                for (int aSeed = SEED_PEASHOOTER; aSeed <= SEED_MELONPULT; ++aSeed)
                {
                    if (!IsSproutRewardEligible(aSeed))
                        continue;
                    GardenType aHomeGarden;
                    if (mApp->mZenGarden->IsZenGardenFull(true) && !mApp->mZenGarden->GetSideGardenForSeed((SeedType)aSeed, aHomeGarden))
                        continue;
                    const SeedType aType = (SeedType)aSeed;
                    aCandidates.push_back(aType);
                    bool alreadyInGarden = false;
                    for (int aPlantIndex = 0; aPlantIndex < mApp->mPlayerInfo->mNumPottedPlants; ++aPlantIndex)
                    {
                        const SeedType aOwnedType = mApp->mPlayerInfo->mPottedPlant[aPlantIndex].mSeedType;
                        if (aOwnedType == aType ||
                            (aType == SEED_REPEATER && aOwnedType == SEED_LEFTPEATER) ||
                            (aType == SEED_LEFTPEATER && aOwnedType == SEED_REPEATER))
                        {
                            alreadyInGarden = true;
                            break;
                        }
                    }
                    if (!alreadyInGarden)
                        anUnowned.push_back(aType);
                }

                bool aPreferUnowned = theStoreItem == STORE_ITEM_GOLD_SPROUT;
                if (theStoreItem == STORE_ITEM_BRONZE_SPROUT)
                    aPreferUnowned = !anUnowned.empty() && RandRangeInt(0, 99) < 25;
                else if (theStoreItem == STORE_ITEM_SILVER_SPROUT)
                    aPreferUnowned = !anUnowned.empty() && RandRangeInt(0, 99) < 50;

                const std::vector<SeedType>& aPool =
                    (theStoreItem == STORE_ITEM_GOLD_SPROUT) ? anUnowned :
                    ((aPreferUnowned && !anUnowned.empty()) ? anUnowned : aCandidates);
                if (!aPool.empty())
                {
                    const SeedType aSproutType = aPool[RandRangeInt(0, (int)aPool.size() - 1)];
                    mPottedPlantSpecs.InitializePottedPlant(aSproutType);
                    mApp->mZenGarden->AddPottedPlant(&mPottedPlantSpecs);
                }
            }
            else if (IsPottedPlant(theStoreItem))
            {
                mApp->mZenGarden->AddPottedPlant(&mPottedPlantSpecs);
                mPottedPlantSpecs.InitializePottedPlant(SEED_MARIGOLD);
                mPottedPlantSpecs.mDrawVariation = (DrawVariation)RandRangeInt(VARIATION_MARIGOLD_WHITE, VARIATION_MARIGOLD_LIGHT_GREEN);
                mApp->mPlayerInfo->mPurchases[theStoreItem] = GetCurrentDaysSince2000();
            }
            else
            {
                TOD_ASSERT(theStoreItem >= STORE_ITEM_PLANT_GATLINGPEA && theStoreItem < (StoreItem)MAX_PURCHASES);
                mApp->mPlayerInfo->mPurchases[theStoreItem] = 1;
            }

            if (theStoreItem == STORE_ITEM_FIRSTAID)
            {
                SetBubbleText(3400, 800, false);
            }

            if (mApp->mSeedChooserScreen)
            {
                mApp->mSeedChooserScreen->UpdateAfterPurchase();
            }

                                   
            bool aGiveAchievement = mApp->mPlayerInfo && !mApp->mPlayerInfo->mEarnedAchievements[AchievementId::Morticulturalist];
            for (int i = STORE_ITEM_PLANT_GATLINGPEA; i <= STORE_ITEM_PLANT_IMITATER; i++) {
                if (!mApp->SeedTypeAvailable(SeedType(SEED_GATLINGPEA + i)))
                {
                    aGiveAchievement = false;
                    break;
                }
            }

            if (aGiveAchievement) {
                ReportAchievement::GiveAchievement(mApp, AchievementId::Morticulturalist, false);                            
                SetBubbleText(4000, 0, true);
                mCrazyDaveLastTalkIndex = 4000;
                                           
                                    
                                  
                                  
                                       
            }

#ifdef OPENFL_HOST
            pvz_host_achievement_records(mApp);
#endif
            mApp->WriteCurrentUserConfig();
        }
    }
}

          
void StoreScreen::AdvanceCrazyDaveDialog()
{
    if (!mBubbleClickToContinue)
        return;

                                                                   
    if (mApp->mCrazyDaveMessageIndex == 3100)
    {
        mHatchTimer = 150;
        mHatchOpen = true;
        mApp->PlaySample(Sexier::SOUND_HATCHBACK_OPEN);
    }
    if (!mApp->AdvanceCrazyDaveText())
    {
        mApp->CrazyDaveStopTalking();
        mBubbleClickToContinue = false;
        mBubbleCountDown = 500;
        if (mHatchTimer == 0)
        {
            EnableButtons(true);
        }
    }
    else
    {
        SetBubbleText(mApp->mCrazyDaveMessageIndex, 0, true);
    }

    int aMessage = mApp->mCrazyDaveMessageIndex;
    if (aMessage == 303 || aMessage == 606 || aMessage == 2601)
    {
        mHatchTimer = 150;
        mHatchOpen = true;
        mApp->PlaySample(Sexier::SOUND_HATCHBACK_OPEN);
    }
    else if (aMessage == 603)
    {
        mApp->mPlayerInfo->mNeedsMagicTacoReward = false;
        mApp->WriteCurrentUserConfig();
        mApp->PlaySample(Sexier::SOUND_DIAMOND);
        Coin* aCoin = mCoins.DataArrayAlloc();
        aCoin->CoinInitialize(80, 520, COIN_DIAMOND, COIN_MOTION_FROM_PRESENT);
        aCoin->mVelX = 0;
        aCoin->mVelY = -5;
    }
    else if (aMessage == 902 || aMessage == 1002)
    {
        mApp->mPlayerInfo->AddCoins(100);
    }
}

          
void StoreScreen::MouseDown(int x, int y, int theClickCount)
{
    if (mBubbleClickToContinue)
    {
        AdvanceCrazyDaveDialog();
        return;
    }
    if (!CanInteractWithButtons()) return;
    for (int aItemPos = 0; aItemPos < MAX_PAGE_SPOTS; aItemPos++)
    {
        StoreItem aItemType = GetStoreItemType(aItemPos);
        if (aItemType == STORE_ITEM_INVALID) continue;
        int aItemX, aItemY;
        GetStorePosition(aItemPos, aItemX, aItemY);
        if (Rect(aItemX, aItemY, 50, 87).Contains(x, y))
        {
            if (IsFullVersionOnly(aItemType))
            {
                mWaitForDialog = true;
                mApp->LawnMessageBox(DIALOG_MESSAGE, _S("[GET_FULL_VERSION_TITLE]"), _S("[FULL_VERSION_TO_BUY]"), _S("[DIALOG_BUTTON_OK]"), _S(""), BUTTONS_FOOTER);
                mWaitForDialog = false;
            }
            else if (aItemType == STORE_ITEM_PVZ)
            {
                mWaitForDialog = true;
                int aResult = mApp->LawnMessageBox(
                    DIALOG_MESSAGE, _S("[BUY_PVZ_TITLE]"), _S("[BUY_PVZ_BODY]"), _S("[GET_FULL_VERSION_YES_BUTTON]"), _S("[GET_FULL_VERSION_NO_BUTTON]"), BUTTONS_YES_NO);
                mWaitForDialog = false;
                if (aResult == ID_OK)
                {
                    if (mApp->mDRM) 
                    {
                        mApp->mDRM->BuyGame();
                    }
                }
            }
            else if(!IsItemSoldOut(aItemType) && !IsItemUnavailable(aItemType) && !IsComingSoon(aItemType))
                PurchaseItem(aItemType);
            break;
        }
    }
}

          
void StoreScreen::EnableButtons(bool theEnable)
{
    if (mEasyBuyingCheat || IsPageShown(STORE_PAGE_PLANT_UPGRADES) || !theEnable)
    {
        mNextButton->mMouseVisible = theEnable;
        mNextButton->SetDisabled(!theEnable);
        mPrevButton->mMouseVisible = theEnable;
        mPrevButton->SetDisabled(!theEnable);
    }
    mBackButton->mMouseVisible = theEnable;
    mBackButton->SetDisabled(!theEnable);
}

                         
void StoreScreen::SetupForIntro(int theDialogIndex)
{
    mStartDialog = theDialogIndex;
    mHatchOpen = false;
    mBackButton->mLabel = TodStringTranslate(_S("[STORE_NEXT_LEVEL_BUTTON]"));
    EnableButtons(false);
}

#ifdef OPENFL_HOST
void StoreScreen::UpdateHostedDialog()
{
    if (mHostedDialog < 0) return;
    Dialog* dialog = mApp->GetDialog(mHostedDialog);
    if (dialog && dialog->mResult == 0x7fffffff) return;
    const int result = dialog ? dialog->mResult : ID_NO;
    const int id = mHostedDialog, action = mHostedDialogAction;
    const StoreItem item = mHostedPendingItem;
    mHostedDialog = -1;
    mHostedDialogAction = 0;
    mHostedPendingItem = STORE_ITEM_INVALID;
    mWaitForDialog = false;
    if (dialog) mApp->KillDialog(id);
    if (action == 1 && result == ID_OK)
    {
        mHostedConfirmedItem = item;
        PurchaseItem(item);
    }
    else if (action == 2 && result == ID_OK)
    {
        mGoToTreeNow = true;
        mResult = ID_OK;
    }
    if (!mWaitForDialog) mApp->mWidgetManager->SetFocus(this);
}
#endif
