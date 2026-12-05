#ifndef __TOOLTIPWIDGET_H__ 
#define __TOOLTIPWIDGET_H__

#include "../SexierAppFramework/Common.h"
namespace Sexier
{
    class Graphics;
}

class ToolTipWidget
{
public:
    SexierString			mTitle;                       
    SexierString			mLabel;                        
    SexierString			mWarningText;                  
    int                 mX;                            
    int                 mY;                            
    int                 mWidth;                        
    int                 mHeight;                       
    bool                mVisible;                      
    bool                mCenter;                       
    int                 mMinLeft;                      
    int                 mMaxBottom;                    
    int                 mGetsLinesWidth;               
    int                 mWarningFlashCounter;          

public:
    ToolTipWidget();

    void                Draw(Sexier::Graphics* g);
    void                SetLabel(const SexierString& theLabel);
    void                SetTitle(const SexierString& theTitle);
    void                SetWarningText(const SexierString& theWarningText);
    void                CalculateSize();
    void                GetLines(std::vector<SexierString>& theLines);
    inline void         FlashWarning() { mWarningFlashCounter = 70; }
    inline void         Update() { if (mWarningFlashCounter > 0) mWarningFlashCounter--; }
    inline void         SetPosition(int theX, int theY) { mX = theX; mY = theY; }
};

#endif