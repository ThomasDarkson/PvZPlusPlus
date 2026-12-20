#include "TypingCheck.h"
using namespace Sexier;

          
TypingCheck::TypingCheck(const std::string& thePhrase)
{
	SetPhrase(thePhrase);
}

          
void TypingCheck::SetPhrase(const std::string& thePhrase)
{
	for (int i = 0; i < thePhrase.size(); i++)
		AddChar(thePhrase[i]);
}

void TypingCheck::AddKeyCode(Sexier::KeyCode theKeyCode)
{
	mPhrase.append(1, (char)theKeyCode);
}

          
void TypingCheck::AddChar(char theChar)
{
	theChar = (char)tolower(theChar);
	std::string aCharString(1, theChar);
	AddKeyCode(GetKeyCodeFromName(aCharString));
}

bool TypingCheck::Check()
{
	if (mRecentTyping.compare(mPhrase) == 0)
	{
		mRecentTyping.clear();
		return true;
	}
	return false;
}

          
bool TypingCheck::Check(Sexier::KeyCode theKeyCode)
{
	mRecentTyping.append(1, (char)theKeyCode);
	int aLength = mPhrase.size();
	if (aLength == 0)
		return false;

	if (mRecentTyping.size() > aLength)
		mRecentTyping = mRecentTyping.substr(1, aLength);
	
	return Check();
}
