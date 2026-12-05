#ifndef __CHALLENGESCREEN_H__
#define __CHALLENGESCREEN_H__

#include "../../ConstEnums.h"
#include "../../SexierAppFramework/Dialog.h"
#include "../../SexierAppFramework/ScrollListener.h"
#include "ImageScrollbar.h"

using namespace Sexier;

#define NUM_CHALLENGE_MODES ((int)GameMode::NUM_GAME_MODES - 1)

class LawnApp;
class ToolTipWidget;
class NewLawnButton;
class ChallengeScreen : public Widget, public ButtonListener, public ScrollListener
{
private:
    enum
    {
        ChallengeScreen_Back = 100,
        ChallengeScreen_Mode = 200,
        ChallengeScreen_Page = ChallengeScreen_Mode + NUM_CHALLENGE_MODES
    };

public:
    NewLawnButton*              mBackButton;                                       
    ButtonWidget*               mPageButton[MAX_CHALLANGE_PAGES];                  
    ButtonWidget*               mChallengeButtons[NUM_CHALLENGE_MODES];            
    LawnApp*                    mApp;                                               
    ToolTipWidget*              mToolTip;                                           
    ChallengePage               mPageIndex;                                         
    bool                        mCheatEnableChallenges;                             
    UnlockingState              mUnlockState;                                       
    int                         mUnlockStateCounter;                                
    int                         mUnlockChallengeIndex;                              
    float                       mLockShakeX;                                        
    float                       mLockShakeY;                                        
    ImageScrollbar*             mScrollbar;

public:
    ChallengeScreen(LawnApp* theApp, ChallengePage thePage);
    virtual ~ChallengeScreen();
    void                        SetUnlockChallengeIndex(ChallengePage thePage, bool theIsIZombie = false);
    int                         MoreTrophiesNeeded(int theChallengeIndex);
               bool             ShowPageButtons();
    void                        UpdateButtons();
    int                         AccomplishmentsNeeded(int theChallengeIndex);
    void                        DrawButton(Graphics* g, int theChallengeIndex);
    virtual void                Draw(Graphics* g);
    virtual void                Update();
    virtual void                AddedToManager(WidgetManager* theWidgetManager);
    virtual void                RemovedFromManager(WidgetManager* theWidgetManager);
    virtual void                ButtonPress(int theId);
    virtual void                ButtonDepress(int theId);
    void                        UpdateToolTip();
    virtual void                KeyChar(char theChar) { ; }
    virtual void                MouseWheel(int theDelta);

               bool             IsScaryPotterLevel(GameMode theGameMode);
               bool             IsIZombieLevel(GameMode theGameMode);
    void                        UpdateScrollRange();
};

class ChallengeDefinition
{
public:
    GameMode                    mChallengeMode;
    int                         mChallengeIconIndex;
    ChallengePage               mPage;
    int                         mRow;
    int                         mCol;
    const SexierChar*             mChallengeName;
};
extern ChallengeDefinition gChallengeDefs[NUM_CHALLENGE_MODES];

ChallengeDefinition& GetChallengeDefinition(int theChallengeMode);

#endif