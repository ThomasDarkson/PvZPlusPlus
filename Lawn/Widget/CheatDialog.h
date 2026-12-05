#ifndef __CHEATDIALOG_H__
#define __CHEATDIALOG_H__

#include "LawnDialog.h"
#include "../../SexierAppFramework/EditListener.h"

class CheatDialog : public LawnDialog, public EditListener
{
public:
	LawnApp*			mApp;					        
	EditWidget*			mLevelEditWidget;		        

public:
	CheatDialog(LawnApp* theApp);
	virtual ~CheatDialog();

	virtual int			GetPreferredHeight(int theWidth);
	virtual void		Resize(int theX, int theY, int theWidth, int theHeight);
	virtual void		AddedToManager(WidgetManager* theWidgetManager);
	virtual void		RemovedFromManager(WidgetManager* theWidgetManager);
	virtual void		Draw(Graphics* g);
	virtual void		EditWidgetText(int theId, const SexierString& theString);
	virtual bool		AllowChar(int theId, SexierChar theChar);
	bool				ApplyCheat();
};

#endif