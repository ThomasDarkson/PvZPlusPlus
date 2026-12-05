#ifndef __TODSTRINGFILE_H__
#define __TODSTRINGFILE_H__

#include "../SexierAppFramework/Graphics.h"
using namespace Sexier;

enum DrawStringJustification;
enum TodStringFormatFlag
{
    TOD_FORMAT_IGNORE_NEWLINES,
    TOD_FORMAT_HIDE_UNTIL_MAGNETSHROOM
};

class TodStringListFormat
{
public:
    const SexierChar* mFormatName;
    Font**          mNewFont;
    Color           mNewColor;
    int             mLineSpacingOffset;
    unsigned int    mFormatFlags;

public:
    TodStringListFormat();
    TodStringListFormat(const SexierChar* theFormatName, Font** theFont, const Color& theColor, int theLineSpacingOffset, unsigned int theFormatFlags);
};
extern int gTodStringFormatCount;                           
extern TodStringListFormat* gTodStringFormats;              

extern int gLawnStringFormatCount;
extern TodStringListFormat gLawnStringFormats[14];            

void                TodStringListSetColors(TodStringListFormat* theFormats, int theCount);
void                TodWriteStringSetFormat(const SexierChar* theFormat, TodStringListFormat& theCurrentFormat);
bool                TodStringListReadName(const SexierChar*& thePtr, std::string& theName);
bool                TodStringListReadValue(const SexierChar*& thePtr, SexierString& theValue);
bool                TodStringListReadItems(const SexierChar* theFileText);
bool                TodStringListReadFile(const SexierChar* theFileName);
void                TodStringListLoad(const SexierChar* theFileName);
SexierString          TodStringListFind(const std::string& theName);
SexierString			TodStringTranslate(const SexierString& theString);
SexierString			TodStringTranslate(const SexierChar* theString);
bool                TodStringListExists(const std::string& theString);
void                TodStringRemoveReturnChars(SexierString& theString);
bool                CharIsSpaceInFormat(SexierChar theChar, const TodStringListFormat& theCurrentFormat);
int                 TodWriteString(Graphics* g, const SexierString& theString, int theX, int theY, TodStringListFormat& theCurrentFormat, int theWidth, DrawStringJustification theJustification, bool drawString, int theOffset, int theLength);
           int      TodWriteWordWrappedHelper(Graphics* g, const SexierString& theString, int theX, int theY, TodStringListFormat& theCurrentFormat, int theWidth, DrawStringJustification theJustification, bool drawString, int theOffset, int theLength, int theMaxChars);
int                 TodDrawStringWrappedHelper(Graphics* g, const SexierString& theText, const Rect& theRect, Font* theFont, const Color& theColor, DrawStringJustification theJustification, bool drawString, bool reuseFormat = false);
           void		TodDrawStringWrapped(Graphics* g, const SexierString& theText, const Rect& theRect, Font* theFont, const Color& theColor, DrawStringJustification theJustification, bool reuseFormat = false);

#endif                       