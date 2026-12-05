#ifndef __EDITLISTENER_H__
#define __EDITLISTENER_H__

#include "Common.h"
#include "KeyCodes.h"

namespace Sexier
{

class EditListener
{
public:
	virtual void			EditWidgetText(int theId, const SexierString& theString) {};

	virtual bool			AllowKey(int theId, KeyCode theKey) { return true; }
	virtual bool			AllowChar(int theId, SexierChar theChar) { return true; }
	virtual bool			AllowText(int theId, const SexierString& theText) { return true; }
};

}

#endif                     