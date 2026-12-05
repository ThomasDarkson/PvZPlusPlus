#ifndef __AWARDSCREEN_H__
#define __AWARDSCREEN_H__

#include "../../ConstEnums.h"
#include "../../SexierAppFramework/Widget.h"
using namespace Sexier;

class LawnApp;
class GameButton;

class AchievementScreenItem {
public:
	int mId;                      
	int mStartAnimTime;                      
	int mEndAnimTime;                      
	int mDestY;                      
	int mStartY;                      
	int mY;                      
};

class AwardScreen : public Widget
{
private:
	enum
	{
		AwardScreen_Start = 100,
		AwardScreen_Menu = 101
	};

public:
	GameButton*							mStartButton;			       
	GameButton*							mMenuButton;			       
	LawnApp*							mApp;					       
	int									mFadeInCounter;			       
	AwardType							mAwardType;				                          
	GameButton*							mContinueButton;		                     
	bool								mShowStartButtonAfterAchievements;	                     
	bool								mShowMenuButtonAfterAchievements;	                     
	int									mAchievementAnimTime;	                     
	bool								mShowingAchievements;	                     
	std::vector<AchievementScreenItem>	mAchievementItems;		                     

public:
	                          
	AwardScreen(LawnApp* theApp, AwardType theAwardType, bool theShowingAchievements = false);
	virtual ~AwardScreen();

	           bool		IsPaperNote();
	virtual void		Resize(int theX, int theY, int theWidth, int theHeight) { Widget::Resize(theX, theY, theWidth, theHeight); }
	static void			DrawBottom(Graphics* g, const SexierString& theTitle, const SexierString& theAward, const SexierString& theMessage);
	void				DrawAwardSeed(Graphics* g);
	virtual void		Draw(Graphics* g);
	virtual void		Update();
	virtual void		AddedToManager(WidgetManager* theWidgetManager) { Widget::AddedToManager(theWidgetManager); }
	virtual void		RemovedFromManager(WidgetManager* theWidgetManager) { Widget::RemovedFromManager(theWidgetManager); }
	virtual void		KeyChar(char theChar);
	void				StartButtonPressed();
	virtual void		MouseDown(int x, int y, int theClickCount);
	virtual void		MouseUp(int x, int y, int theClickCount);
	                               
	void				DrawAchievements(Graphics* g);
	void				AchievementsContinuePressed();
};

#endif
