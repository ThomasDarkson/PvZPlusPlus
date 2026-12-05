#ifndef __DIALOGLISTENER_H__
#define __DIALOGLISTENER_H__

namespace Sexier
{

class DialogListener
{
public:
	virtual void			DialogButtonPress(int theDialogId, int theButtonId) {}
	virtual void			DialogButtonDepress(int theDialogId, int theButtonId) {}
};

}

#endif                        