#ifndef __MESSAGEWIDGET_H__
#define __MESSAGEWIDGET_H__

#include "../ConstEnums.h"
#include "../SexierAppFramework/Common.h"

#define MAX_MESSAGE_LENGTH 128
#define MAX_REANIM_LINES 5

class LawnApp;
namespace Sexier
{
	class Font;
	class Graphics;
}

class MessageWidget
{
public:
	LawnApp*			mApp;									      
	SexierChar			mLabel[MAX_MESSAGE_LENGTH];				      
	int					mDisplayTime;							       
	int					mDuration;								       
	MessageStyle		mMessageStyle;							       
	ReanimationID		mTextReanimID[MAX_MESSAGE_LENGTH];		       
	ReanimationType		mReanimType;							        
	int					mSlideOffTime;							        
	SexierChar			mLabelNext[MAX_MESSAGE_LENGTH];			        
	MessageStyle		mMessageStyleNext;						        

public:
	MessageWidget(LawnApp* theApp);
	~MessageWidget() { ClearReanim(); }

	           void		SetLabel(const SexierString& theNewLabel, MessageStyle theMessageStyle);
	void				Update();
	void				Draw(Sexier::Graphics* g);
	void				ClearReanim();
	           void		ClearLabel();
	inline bool			IsBeingDisplayed() { return mDuration != 0; }
	           Font*	GetFont();
	void				DrawReanimatedText(Sexier::Graphics* g, Sexier::Font* theFont, const Sexier::Color& theColor, float thePosY);
	void				LayoutReanimText();
};

#endif