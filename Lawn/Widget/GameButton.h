#ifndef __GAMEBUTTON_H__
#define __GAMEBUTTON_H__

#include <cstddef>
#include "../../SexierAppFramework/SexierVector.h"
#include "../../SexierAppFramework/DialogButton.h"

using namespace std;
using namespace Sexier;

class LawnApp;
class GameButton
{
public:
	enum
	{
		BUTTON_LABEL_LEFT = -1,
		BUTTON_LABEL_CENTER = 0,
		BUTTON_LABEL_RIGHT = 1
	};
	enum
	{
		COLOR_LABEL = 0,
		COLOR_LABEL_HILITE = 1,
		COLOR_DARK_OUTLINE = 2,
		COLOR_LIGHT_OUTLINE = 3,
		COLOR_MEDIUM_OUTLINE = 4,
		COLOR_BKG = 5,
		NUM_COLORS = 6
	};

public:
	LawnApp*				mApp;							      
	Widget*					mParentWidget;					      
	int						mX;								      
	int						mY;								      
	int						mWidth;							       
	int						mHeight;						       
	bool					mIsOver;						       
	bool					mIsDown;						       
	bool					mDisabled;						       
	Color					mColors[6];						       
	int						mId;							       
	SexierString				mLabel;							       
	int						mLabelJustify;					       
	Font*					mFont;							       
	Image*					mButtonImage;					       
	Image*					mOverImage;						       
	Image*					mDownImage;						       
	Image*					mDisabledImage;					       
	Image*					mOverOverlayImage;				       
	Rect					mNormalRect;					       
	Rect					mOverRect;						       
	Rect					mDownRect;						       
	Rect					mDisabledRect;					       
	bool					mInverted;						       
	bool					mBtnNoDraw;						       
	bool					mFrameNoDraw;					       
	double					mOverAlpha;						        
	double					mOverAlphaSpeed;				        
	double					mOverAlphaFadeInSpeed;			           
	bool					mDrawStoneButton;				        
	int						mTextOffsetX;					        
	int						mTextOffsetY;					        
	int						mButtonOffsetX;					        
	int						mButtonOffsetY;					        

public:
	GameButton(int theId);
	~GameButton();

	static            bool	HaveButtonImage(Image* theImage, Rect& theRect);
	void					DrawButtonImage(Graphics* g, Image* theImage, Rect& theRect, int theX, int theY);
	           void			SetFont(Font* theFont);
	           bool			IsButtonDown();
	void					Draw(Graphics* g);
	           void			SetDisabled(bool theDisabled);
	           bool			IsMouseOver();
	void					Update();
	           void			Resize(int theX, int theY, int theWidth, int theHeight);
	           void			SetLabel(const SexierString& theLabel);
};

class ContentPageSelector
{
	GameButton mPrevious{-1};
	GameButton mNext{-1};
	std::size_t mPage = 0;
	std::size_t mPageCount = 1;
	bool mVisible = false;

public:
	ContentPageSelector(Widget* owner, int x, int y);
	void SetCustomEntryCount(std::size_t count, std::size_t capacity);
	void Reset() { mPage = 0; }
	void ShowFirstCustomPage() { if (mPageCount > 1) mPage = 1; }
	bool IsCustomPage() const { return mPage != 0; }
	std::size_t GetPage() const { return mPage; }
	std::size_t GetPageCount() const { return mPageCount; }
	void Update(bool visible, bool enabled = true);
	bool IsMouseOver();
	bool Click();
	void Draw(Graphics* g, bool drawBackground = false);
};

class LawnStoneButton : public DialogButton
{
public:
	LawnStoneButton(Image* theComponentImage, int theId, ButtonListener* theListener) : DialogButton(theComponentImage, theId, theListener) { }

	virtual void			Draw(Graphics* g);
	           void			SetLabel(const SexierString& theLabel);
};

class NewLawnButton : public DialogButton
{
public:
    Font*					mHiliteFont;                    
    int						mTextDownOffsetX;               
    int						mTextDownOffsetY;               
	int						mButtonOffsetX;			        
	int						mButtonOffsetY;			        
	bool					mUsePolygonShape;		        
	SexierVector2				mPolygonShape[4];		        
#ifdef OPENFL_HOST
    Image* mHostedHitImage = nullptr;
#endif

public:
    NewLawnButton(Image* theComponentImage, int theId, ButtonListener* theListener);
	virtual ~NewLawnButton();
	
    virtual void			Draw(Graphics* g);
	virtual void			Render(Graphics* g);
	virtual bool			IsPointVisible(int x, int y);
    void					SetLabel(const SexierString& theLabel);
	                        
	void					SetOffset(int theX, int theY);
};

LawnStoneButton*			MakeButton(int theId, ButtonListener* theListener, const SexierString& theText);
NewLawnButton*				MakeNewButton(int theId, ButtonListener* theListener, const SexierString& theText, Font* theFont, Image* theImageNormal, Image* theImageOver, Image* theImageDown);
void						DrawStoneButton(Graphics* g, int x, int y, int theWidth, int theHeight, bool isDown, bool isHighLighted, const SexierString& theLabel);

#endif
