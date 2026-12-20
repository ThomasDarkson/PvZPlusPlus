#include <time.h>
#include "Board.h"
#include "Plant.h"
#include "../LawnApp.h"
#include "LawnCommon.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../Sexier.TodLib/TodCommon.h"
#include "../SexierAppFramework/Font.h"
#include "../../SexierAppFramework/Dialog.h"
#include "../SexierAppFramework/SexierMatrix.h"
#include "../../SexierAppFramework/Checkbox.h"

int gLawnEditWidgetColors[][4] = {
    { 0,   0,   0,   0 },
    { 0,   0,   0,   0 },
    { 240, 240, 255, 255 },
    { 255, 255, 255, 255 },
    { 0,   0,   0,   255 },
};

                                                                                                      
bool ModInRange(int theNumber, int theMod, int theRange)
{
	theRange = abs(theRange);
	for (int i = theNumber - theRange; i <= theNumber + theRange; i++)
		if (i % theMod == 0) return true;
	return false;
}

                                                                                         
bool GridInRange(int x1, int y1, int x2, int y2, int theRangeX, int theRangeY)
{
	return x1 >= x2 - theRangeX && x1 <= x2 + theRangeX && y1 >= y2 - theRangeY && y1 <= y2 + theRangeY;
}

void TileImageHorizontally(Graphics* g, Image* theImage, int theX, int theY, int theWidth)
{
	while (theWidth > 0)
	{
		int aImageWidth = pvz_min(theWidth, theImage->GetWidth());
		g->DrawImage(theImage, theX, theY, Rect(0, 0, aImageWidth, theImage->GetHeight()));
		theX += aImageWidth;
		theWidth -= aImageWidth;
	}
}

void TileImageVertically(Graphics* g, Image* theImage, int theX, int theY, int theHeight)
{
	while (theHeight > 0)
	{
		int aImageHeight = pvz_min(theHeight, theImage->GetHeight());
		g->DrawImage(theImage, theX, theY, Rect(0, 0, theImage->GetWidth(), aImageHeight));
		theY += aImageHeight;
		theHeight -= aImageHeight;
	}
}

LawnEditWidget::LawnEditWidget(int theId, EditListener* theListener, Dialog* theDialog) : EditWidget(theId, theListener)
{
    mDialog = theDialog;
    mAutoCapFirstLetter = true;
}

          
LawnEditWidget::~LawnEditWidget()
{
}

          
void LawnEditWidget::KeyDown(KeyCode theKey)
{
    EditWidget::KeyDown(theKey);
    if (theKey == KeyCode::KEYCODE_ESCAPE)
        mDialog->KeyDown(KeyCode::KEYCODE_ESCAPE);
}

          
void LawnEditWidget::KeyChar(char theChar)
{
    if (mAutoCapFirstLetter && isalpha(static_cast<unsigned char>(theChar)))
    {
        theChar = toupper(static_cast<unsigned char>(theChar));
        mAutoCapFirstLetter = false;
    }

    EditWidget::KeyChar(theChar);
}

          
LawnEditWidget* CreateEditWidget(int theId, EditListener* theListener, Dialog* theDialog)
{
    LawnEditWidget* aEditWidget = new LawnEditWidget(theId, theListener, theDialog);
    aEditWidget->SetFont(Sexier::FONT_BRIANNETOD16);
    aEditWidget->SetColors(gLawnEditWidgetColors, EditWidget::NUM_COLORS);
    aEditWidget->mBlinkDelay = 14;

    return aEditWidget;
}

void DrawEditBox(Graphics* g, EditWidget* theWidget)
{
    Rect aDest(theWidget->mX - 8, theWidget->mY - 4, theWidget->mWidth + 16, theWidget->mHeight + 8);
    g->DrawImageBox(aDest, IMAGE_EDITBOX);
}

          
Checkbox* MakeNewCheckbox(int theId, CheckboxListener* theListener, bool theDefault)
{
    Checkbox* aCheckbox = new Checkbox(Sexier::IMAGE_OPTIONS_CHECKBOX0, Sexier::IMAGE_OPTIONS_CHECKBOX1, theId, theListener);
    aCheckbox->mChecked = theDefault;
    aCheckbox->mHasAlpha = true;
    aCheckbox->mHasTransparencies = true;

    return aCheckbox;
}

          
SexierString GetSavedGameName(GameMode theGameMode, int theProfileId)
{
    if (theGameMode == GAMEMODE_CLOUDY_DAY && gLawnApp)
        return GetSavedGameName(theGameMode, theProfileId, gLawnApp->GetAdventureLevel());
    return GetAppDataFolder() + StrFormat(_S("userdata/game%d_%d.dat"), theProfileId, (int)theGameMode);
}

SexierString GetSavedGameName(GameMode theGameMode, int theProfileId, int theLevel)
{
    SexierString aName = GetAppDataFolder();
    if (theGameMode == GAMEMODE_CLOUDY_DAY || (theGameMode == GameMode::GAMEMODE_ADVENTURE && theLevel != 0 && gLawnApp->mPlayerInfo->mLevel != theLevel))
        aName += StrFormat(_S("userdata/game%d_%d_replay_%d.dat"), theProfileId, (int)theGameMode, theLevel);
    else
        aName += StrFormat(_S("userdata/game%d_%d.dat"), theProfileId, (int)theGameMode);
    return aName;
}

          
int GetCurrentDaysSince2000()
{
    std::int64_t aNow = static_cast<std::int64_t>(std::time(nullptr));
    tm aNowTM;
    #ifdef _WIN32
    _localtime64_s(&aNowTM, &aNow);
#else
    const std::time_t localTime = static_cast<std::time_t>(aNow);
    if (!localtime_r(&localTime, &aNowTM)) return 0;
#endif

    int dy = aNowTM.tm_year - 100;
    return dy * 365 + (dy - 1) / 400 - (dy - 1) / 100 + (dy - 1) / 4 + aNowTM.tm_yday + 1;
}
