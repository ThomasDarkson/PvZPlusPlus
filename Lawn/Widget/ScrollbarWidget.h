#ifndef __LAWN_SCROLLBARWIDGET_H__
#define __LAWN_SCROLLBARWIDGET_H__

#include "../../LawnApp.h"
#include "../../SexierAppFramework/Widget.h"

enum ScrollbarMode{
	HORIZONTAL,
	VERTICAL
};

class LawnScrollbarWidget : public Widget {
public:
	LawnApp* mApp;
	ScrollbarMode mScrollbarMode;
	Color mThumbColor;
	Color mThumbInnerHighlight;
	Color mThumbInnerHighlight2;
	Color mThumbInnerHighlightShadow; 
	Color mThumbInnerShadow;
	Color mThumbInnerShadow2; 
	Color mThumbOuterShadow;
	Color mThumbOuterShadow2;
	Color mBackgroundColor;
	Rect mViewport;
	float mThumbX;
	float mThumbY;
	float mThumbWidth;
	float mThumbHeight;
	float mScrollValue;
	float mScrollRange;
	bool mButtonNoDraw;

public:
	LawnScrollbarWidget(LawnApp* theApp, ScrollbarMode theScrollbarMode);
	virtual ~LawnScrollbarWidget();

	bool isThumbOver();
	bool isThumbDown();
	void DrawScrollBackground(Graphics* g);
	void DrawThumb(Graphics* g);
	virtual void Update();
	virtual void Draw(Graphics* g);
};

#endif