#ifndef __FONT_H__
#define __FONT_H__

#include "Common.h"
#include "Rect.h"
#include "Color.h"

namespace Sexier
{

class Graphics;

class Font
{
public:
	int						mAscent;
	int						mAscentPadding;                                                  
	int						mHeight;
	int						mLineSpacingOffset;                                                   
	
public:
	Font();
	Font(const Font& theFont);
	virtual ~Font();

	virtual int				GetAscent();
	virtual int				GetAscentPadding();
	virtual int				GetDescent();
	virtual int				GetHeight();
	virtual int				GetLineSpacingOffset();
	virtual int				GetLineSpacing();
	virtual int				StringWidth(const SexierString& theString);
	virtual int				CharWidth(SexierChar theChar);
	virtual int				CharWidthKern(SexierChar theChar, SexierChar thePrevChar);

	virtual void			DrawString(Graphics* g, int theX, int theY, const SexierString& theString, const Color& theColor, const Rect& theClipRect);

	virtual Font*			Duplicate() = 0;
};

}

#endif             