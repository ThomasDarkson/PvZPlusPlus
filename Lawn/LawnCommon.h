#ifndef __LAWN_COMMON_H__
#define __LAWN_COMMON_H__

#include "../ConstEnums.h"
#include "../SexierAppFramework/Graphics.h"
#include "../SexierAppFramework/EditWidget.h"

using namespace Sexier;
using namespace std;

class Board;
class LawnStoneButton;
class NewLawnButton;
namespace Sexier
{
	class Dialog;
	class Checkbox;
	class DialogButton;
	class CheckboxListener;
}

class LawnEditWidget : public EditWidget
{
public:
	Dialog*					mDialog;
	bool					mAutoCapFirstLetter;

public:
	LawnEditWidget(int theId, EditListener* theListener, Dialog* theDialog);
	~LawnEditWidget();

	virtual void			KeyDown(KeyCode theKey);
	virtual void			KeyChar(char theChar);
};

                                                                                                       
                         
                                                                                                       
           bool				ModInRange(int theNumber, int theMod, int theRange = 0);
           bool				GridInRange(int x1, int y1, int x2, int y2, int theRangeX = 1, int theRangeY = 1);

                                                                                                       
                                     
                                                                                                       
           void				TileImageHorizontally(Graphics* g, Image* theImage, int theX, int theY, int theWidth);
           void				TileImageVertically(Graphics* g, Image* theImage, int theX, int theY, int theHeight);

                                                                                                       
             
                                                                                                       
Checkbox*					MakeNewCheckbox(int theId, CheckboxListener* theListener, bool theDefault);
LawnEditWidget*				CreateEditWidget(int theId, EditListener* theListener, Dialog* theDialog);
void						DrawEditBox(Graphics* g, EditWidget* theWidget);

                                                                                                       
             
                                                                                                       
SexierString					GetSavedGameName(GameMode theGameMode, int theProfileId);
SexierString					GetSavedGameName(GameMode theGameMode, int theProfileId, int theLevel);
int							GetCurrentDaysSince2000();

#endif


