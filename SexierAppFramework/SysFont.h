#ifndef __SYSFONT_H__
#define __SYSFONT_H__

#include "Font.h"

namespace Sexier
{

class ImageFont;
class SexierAppBase;

class SysFont : public Font
{
public:	
	HFONT					mHFont;
	SexierAppBase*			mApp;
	bool					mDrawShadow;
	bool					mSimulateBold;
	
	void Init(SexierAppBase* theApp, const std::string& theFace, int thePointSize, int theScript, bool bold, bool italics, bool underline, bool useDevCaps);

public:
	SysFont(const std::string& theFace, int thePointSize, bool bold = false, bool italics = false, bool underline = false);
	SysFont(SexierAppBase* theApp, const std::string& theFace, int thePointSize, int theScript = ANSI_CHARSET, bool bold = false, bool italics = false, bool underline = false);
	SysFont(const SysFont& theSysFont);

	virtual ~SysFont();

	ImageFont*				CreateImageFont();
	virtual int				StringWidth(const SexierString& theString);
	virtual void			DrawString(Graphics* g, int theX, int theY, const SexierString& theString, const Color& theColor, const Rect& theClipRect);

	virtual Font*			Duplicate();
};

}

#endif                