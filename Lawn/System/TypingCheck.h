#ifndef __TYPINGCHECK_H__
#define __TYPINGCHECK_H__

#include <string>
#include "../../SexierAppFramework/KeyCodes.h"

class TypingCheck
{
protected:
	std::string		mPhrase;
	std::string		mRecentTyping;

public:
	TypingCheck() : mPhrase() { }
	TypingCheck(const std::string& thePhrase);

	void			SetPhrase(const std::string& thePhrase);
	           void	AddKeyCode(Sexier::KeyCode theKeyCode);
	void			AddChar(char theChar);
	           bool	Check();
	bool			Check(Sexier::KeyCode theKeyCode);
};

#endif
