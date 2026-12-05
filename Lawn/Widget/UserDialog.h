#ifndef __USERDIALOG_H__
#define __USERDIALOG_H__

#include "LawnDialog.h"
#include "../../SexierAppFramework/ListListener.h"
#include "../../SexierAppFramework/EditListener.h"

namespace Sexier
{
	class ListWidget;
};

class UserDialog : public LawnDialog, public ListListener, public EditListener
{
protected:
	enum
	{
		UserDialog_RenameUser,
		UserDialog_DeleteUser
	};

public:
	ListWidget*			mUserList;				        
	DialogButton*		mRenameButton;			        
	DialogButton*		mDeleteButton;			        
	int					mNumUsers;				        

public:
	UserDialog(LawnApp* theApp);
	virtual ~UserDialog();

	virtual void		Resize(int theX, int theY, int theWidth, int theHeight);
	virtual int			GetPreferredHeight(int theWidth);
	virtual void		AddedToManager(WidgetManager* theWidgetManager);
	virtual void		RemovedFromManager(WidgetManager* theWidgetManager);
	virtual void		ListClicked(int theId, int theIdx, int theClickCount);
	virtual void		ButtonDepress(int theId);
	virtual void		EditWidgetText(int theId, const SexierString& theString);
	virtual bool		AllowChar(int theId, SexierChar theChar);
	virtual void		Draw(Graphics* g);
	void				FinishDeleteUser();
	void				FinishRenameUser(const SexierString& theNewName);
	SexierString			GetSelName();
};

#endif
