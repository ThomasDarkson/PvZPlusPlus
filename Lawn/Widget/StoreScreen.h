#ifndef __STORESCREEN_H__
#define __STORESCREEN_H__

#include "../../ConstEnums.h"
#include "../System/PlayerInfo.h"
#include "../../Sexier.TodLib/DataArray.h"
#include "../../SexierAppFramework/Dialog.h"
#ifdef OPENFL_HOST
#include <functional>
#endif
using namespace std;
using namespace Sexier;

#define MAX_PAGE_SPOTS 8
#define MAX_PURCHASES 80

class Coin;
class LawnApp;
class NewLawnButton;

class StoreScreen : public Dialog
{
private:
    enum
    {
        StoreScreen_Back = 100,
        StoreScreen_Prev = 101,
        StoreScreen_Next = 102
    };

public:
	LawnApp*					mApp;                                   
	NewLawnButton*				mBackButton;                            
	NewLawnButton*				mPrevButton;                            
	NewLawnButton*				mNextButton;                            
    Widget*                     mOverlayWidget;                         
	int                         mStoreTime;                             
	string                      mBubbleText;                            
    int                         mBubbleCountDown;                       
    bool                        mBubbleClickToContinue;                 
    int                         mAmbientSpeechCountDown;                
    int                         mPreviousAmbientSpeechIndex;            
    StorePages                  mPage;                                  
    StoreItem                   mMouseOverItem;                         
    int                         mHatchTimer;                            
    bool                        mHatchOpen;                             
    int                         mShakeX;                                
    int                         mShakeY;                                
    int                         mStartDialog;                           
    bool                        mEasyBuyingCheat;                       
    bool                        mWaitForDialog;                         
    PottedPlant                 mPottedPlantSpecs;                      
    DataArray<Coin>             mCoins;                                 
    bool                        mDrawnOnce;                             
    bool                        mGoToTreeNow;                           
    bool                        mPurchasedFullVersion;                  
    bool                        mTrialLockedWhenStoreOpened;            
    int                         mCrazyDaveLastTalkIndex;

public:
    StoreScreen(LawnApp* theApp);
    virtual ~StoreScreen();

               StoreItem        GetStoreItemType(int theSpotIndex);
    bool                        IsFullVersionOnly(StoreItem theStoreItem);
    static            bool      IsPottedPlant(StoreItem theStoreItem);
    bool                        IsComingSoon(StoreItem theStoreItem);
    bool                        IsItemSoldOut(StoreItem theStoreItem);
    bool                        IsItemUnavailable(StoreItem theStoreItem);
    static            void      GetStorePosition(int theSpotIndex, int& thePosX, int& thePosY);
    void                        DrawItemIcon(Graphics* g, int theItemPosition, StoreItem theItemType, bool theIsForHighlight);
    void                        DrawItem(Graphics* g, int theItemPosition, StoreItem theItemType);
    virtual void                Draw(Graphics* g);
    virtual void                DrawOverlay(Graphics* g);
               void             SetBubbleText(int theCrazyDaveMessage, int theTime, bool theClickToContinue);
    void                        UpdateMouse();
    void                        StorePreload();
               bool             CanInteractWithButtons();
    virtual void                Update();
    virtual void                AddedToManager(WidgetManager* theWidgetManager);
    virtual void                RemovedFromManager(WidgetManager* theWidgetManager);
    virtual void                ButtonPress(int theId);
               bool             IsPageShown(StorePages thePage);
    virtual void                ButtonDepress(int theId);
    virtual void                KeyChar(char theChar);
    static            int		GetItemCost(StoreItem theStoreItem);
               bool             CanAffordItem(StoreItem theStoreItem);
    void                        PurchaseItem(StoreItem theStoreItem);
#ifdef OPENFL_HOST
    std::function<void(bool)> mHostedCloseCallback;
    int mHostedDialog = -1;
    int mHostedDialogAction = 0;
    StoreItem mHostedPendingItem = STORE_ITEM_INVALID;
    StoreItem mHostedConfirmedItem = STORE_ITEM_INVALID;
    void UpdateHostedDialog();
#endif
    void                        AdvanceCrazyDaveDialog();
    virtual void                MouseDown(int x, int y, int theClickCount);
               void             EnableButtons(bool theEnable);
    void                        SetupForIntro(int theDialogIndex);
    virtual void                OrderInManagerChanged();
};

class StoreScreenOverlay : public Widget
{
public:
    StoreScreen*                mParent;

public:
    StoreScreenOverlay(StoreScreen* theParent);
    virtual void                Draw(Graphics* g);
};


#endif
