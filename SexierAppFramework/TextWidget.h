#ifndef __TEXTWIDGET_H__
#define __TEXTWIDGET_H__

#include "Widget.h"
#include "ScrollListener.h"

namespace Sexier
{

class ScrollbarWidget;
class Font;

typedef std::vector<SexierString> SexierStringVector;
typedef std::vector<int> IntVector;

class TextWidget : public Widget, public ScrollListener
{
public:
	Font*				mFont;
	ScrollbarWidget*	mScrollbar;		
	
	SexierStringVector	mLogicalLines;
	SexierStringVector	mPhysicalLines;	
	IntVector			mLineMap;
	double				mPosition;
	double				mPageSize;	
	bool				mStickToBottom;	
	int					mHiliteArea[2][2];
	int					mMaxLines;
	
public:
	TextWidget();

	virtual SexierStringVector GetLines();
	virtual void SetLines(SexierStringVector theNewLines);	
	virtual void Clear();		
	virtual void DrawColorString(Graphics* g, const SexierString& theString, int x, int y, bool useColors);			
	virtual void DrawColorStringHilited(Graphics* g, const SexierString& theString, int x, int y, int theStartPos, int theEndPos);		
	virtual int GetStringIndex(const SexierString& theString, int thePixel);
	
	virtual int GetColorStringWidth(const SexierString& theString);
	virtual void Resize(int theX, int theY, int theWidth, int theHeight);		
	virtual Color GetLastColor(const SexierString& theString);		
	virtual void AddToPhysicalLines(int theIdx, const SexierString& theLine);
	
	virtual void AddLine(const SexierString& theString);
	virtual bool SelectionReversed();		
	virtual void GetSelectedIndices(int theLineIdx, int* theIndices);		
	virtual void Draw(Graphics* g);
	virtual void ScrollPosition(int theId, double thePosition);		
	virtual void GetTextIndexAt(int x, int y, int* thePosArray);
	virtual SexierString GetSelection();		

	virtual void MouseDown(int x, int y, int theClickCount);		
	virtual void MouseDrag(int x, int y);	
	
	virtual void KeyDown(KeyCode theKey);
};

}

#endif                   