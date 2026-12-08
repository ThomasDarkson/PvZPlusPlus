#ifndef __ACHIEVEMENTSSCREEN_H__
#define __ACHIEVEMENTSSCREEN_H__
                          

#include "../../ConstEnums.h"
#include "../../SexierAppFramework/Widget.h"
#include "../../GameConstants.h"

class LawnApp;

using namespace Sexier;

enum AchievementId {
	HomeSecurity,
	NovelPeasPrize,
	BetterOffDead,
	ChinaShop,
	Spudow,
	Explodonator,
	Morticulturalist,
	DontPea,
	RollSomeHeads,
	Grounded,
	Zombologist,
	PennyPincher,
	SunnyDays,
	PopcornParty,
	GoodMorning,
	NoFungusAmongUs,
	BeyondTheGrave,
	Immortal,
	ToweringWisdom,
	MustacheMode,
	DiscoIsUndead,
#ifdef _HAS_UNUSED_ACHIEVEMENTS
	SultanOfSpin,
	DisrespectTheDead,
	HeavyWeapons,
	ZenProfit,
	MayNotContainNuts,
	EvenMorticulturalist,
	BeatIt,
	GoldFarmer,
	FaceToFace,
#endif
    MAX_ACHIEVEMENTS
};

class AchievementItem {
public:
	SexierString name;
	SexierString description;
};

extern AchievementItem gAchievementList[MAX_ACHIEVEMENTS];

class AchievementsWidget : public Widget {
public:
	LawnApp*	mApp;                                            
	int			mScrollDirection;			                     
	Rect		mMoreRockRect;				                     
	int			mScrollValue;				                     
	int			mScrollDecay;				                     
	int			mDefaultScrollValue;		                     
	bool		mDidPressMoreButton;		                     

#ifdef OPENFL_HOST
    unsigned long mPekingStart = 0;
    bool mPekingTiming = false;
    bool mAchievementHold = false;
    bool mAchievementHoldDone = false;
    DWORD mAchievementHoldStart = 0;
    int mAchievementHoldIndex = -1;
#endif

	AchievementsWidget(LawnApp* theApp);
	virtual ~AchievementsWidget();

	virtual void                Update();
	virtual void                Draw(Graphics* g);
	virtual void                KeyDown(KeyCode theKey);
	virtual void                MouseDown(int x, int y, int theClickCount);
	virtual void                MouseUp(int x, int y, int theClickCount);
	virtual void				MouseWheel(int theDelta);
};

class ReportAchievement {
public:
	static void GiveAchievement(LawnApp* theApp, int theAchievement, bool theForceGive);
	static void AchievementInitForPlayer(LawnApp* theApp);
	static void MarkAllAchievementsShown(LawnApp* theApp);
};

#endif