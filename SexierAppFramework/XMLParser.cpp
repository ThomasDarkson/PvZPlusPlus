#include "XMLParser.h"
#include "Debug.h"
#include "../PakLib/PakInterface.h"

using namespace Sexier;

XMLParser::XMLParser()
{
	mFile = NULL;
	mLineNum = 0;
	mAllowComments = false;
	mGetCharFunc = &XMLParser::GetUTF8Char;
	mForcedEncodingType = false;
}

XMLParser::~XMLParser()
{
	if (mFile != NULL)
		p_fclose(mFile);
}

void XMLParser::SetEncodingType(XMLEncodingType theEncoding)
{
	switch (theEncoding)
	{
	case ASCII:		mGetCharFunc = &XMLParser::GetAsciiChar;	mForcedEncodingType = true; break;
	case UTF_8:		mGetCharFunc = &XMLParser::GetUTF8Char;		mForcedEncodingType = true; break;
	case UTF_16:	mGetCharFunc = &XMLParser::GetUTF16Char;	mForcedEncodingType = true; break;
	case UTF_16_LE:	mGetCharFunc = &XMLParser::GetUTF16LEChar;	mForcedEncodingType = true; break;
	case UTF_16_BE:	mGetCharFunc = &XMLParser::GetUTF16BEChar;	mForcedEncodingType = true; break;
	}
}

void XMLParser::Fail(const SexierString& theErrorText)
{
	mHasFailed = true;
	mErrorText = theErrorText;
}

void XMLParser::Init()
{
	mSection = _S("");
	mLineNum = 1;
	mHasFailed = false;
	mErrorText = _S("");
	mFirstChar = true;
	mByteSwap = false;
}

bool XMLParser::AddAttribute(XMLElement* theElement, const SexierString& theAttributeKey, const SexierString& theAttributeValue)
{
	std::pair<XMLParamMap::iterator, bool> aRet;

	aRet = theElement->mAttributes.insert(XMLParamMap::value_type(theAttributeKey, theAttributeValue));
	if (!aRet.second)
		aRet.first->second = theAttributeValue;

	if (theAttributeKey != _S("/"))
		theElement->mAttributeIteratorList.push_back(aRet.first);

	return aRet.second;
}

bool XMLParser::GetAsciiChar(wchar_t* theChar, bool* error)
{
	wchar_t aChar = 0;
	if (p_fread(&aChar, 1, 1, mFile) != 1)
		return false;

	*theChar = aChar;
	return true;
}

bool XMLParser::GetUTF8Char(wchar_t* theChar, bool* error)
{
	static const unsigned short aMaskData[] = {
		0xC0,		               
		0xE0,		                
		0xF0,		                
		0xF8,		                
		0xFC		                
	};
	*error = true;

	int aTempChar = 0;
	if (p_fread(&aTempChar, 1, 1, mFile) == 1)
	{
		if ((aTempChar & 0x80) != 0)
		{
			if ((aTempChar & 0xC0) != 0xC0) return false;                                                                                        

			int aBytesRead[6];
			int* aBytesReadPtr = &aBytesRead[0];

			*aBytesReadPtr++ = aTempChar;

			int aLen;
			for (aLen = 0; aLen < (int)(sizeof(aMaskData) / sizeof(*aMaskData)); ++aLen)
			{
				if ((aTempChar & aMaskData[aLen]) == ((aMaskData[aLen] << 1) & aMaskData[aLen])) break;
			}
			if (aLen >= (int)(sizeof(aMaskData) / sizeof(*aMaskData))) return false;

			aTempChar &= ~aMaskData[aLen];
			int aTotalLen = aLen + 1;

			DBG_ASSERTE(aTotalLen >= 2 && aTotalLen <= 6);

			int anExtraChar = 0;
			while (aLen > 0)
			{
				if (p_fread(&anExtraChar, 1, 1, mFile) != 1) return false;
				if ((anExtraChar & 0xC0) != 0x80) return false;                                                             

				*aBytesReadPtr++ = anExtraChar;

				aTempChar = (aTempChar << 6) | (anExtraChar & 0x3F);
				--aLen;
			}

			                      
			bool valid = true;
			switch (aTotalLen)
			{
			case 2:
				valid = !((aBytesRead[0] & 0x3E) == 0);
				break;
			case 3:
				valid = !((aBytesRead[0] & 0x1F) == 0 && (aBytesRead[1] & 0x20) == 0);
				break;
			case 4:
				valid = !((aBytesRead[0] & 0x0F) == 0 && (aBytesRead[1] & 0x30) == 0);
				break;
			case 5:
				valid = !((aBytesRead[0] & 0x07) == 0 && (aBytesRead[1] & 0x38) == 0);
				break;
			case 6:
				valid = !((aBytesRead[0] & 0x03) == 0 && (aBytesRead[1] & 0x3C) == 0);
				break;
			}
			if (!valid) return false;
		}

		if ((aTempChar >= 0xD800 && aTempChar <= 0xDFFF) || (aTempChar >= 0xFFFE && aTempChar <= 0xFFFF)) return false;

		if (aTempChar == 0xFEFF && mFirstChar)                                                                           
		{
			mFirstChar = false;
			return GetUTF8Char(theChar, error);
		}

		*theChar = (wchar_t)aTempChar;
		*error = false;
		return true;
	}

	*error = false;
	return false;
}

bool XMLParser::GetUTF16Char(wchar_t* theChar, bool* error)
{
	wchar_t aTempChar = 0;
	if (p_fread(&aTempChar, 2, 1, mFile) != 1)
		return false;

	if (mFirstChar)
	{
		mFirstChar = false;
		if (aTempChar == 0xFEFF)
		{
			mByteSwap = false;
			return GetUTF16Char(theChar, error);
		}
		else if (aTempChar == 0xFFFE)
		{
			mByteSwap = true;
			return GetUTF16Char(theChar, error);
		}
	}
	if (mByteSwap) aTempChar = (wchar_t)((aTempChar << 8) | (aTempChar >> 8));

	if ((aTempChar & 0xD800) == 0xD800)
	{
		wchar_t aNextChar = 0;
		if (p_fread(&aNextChar, 2, 1, mFile) != 1)
			return false;

		if (mByteSwap) aNextChar = (wchar_t)((aNextChar << 8) | (aNextChar >> 8));
		if ((aNextChar & 0xDC00) == 0xDC00)
		{
			*theChar = (wchar_t)((((aTempChar & ~0xD800) << 10) | (aNextChar & ~0xDC00)) + 0x10000);
		}
		else return false;
	}
	else *theChar = aTempChar;

	return true;
}

bool XMLParser::GetUTF16LEChar(wchar_t* theChar, bool* error)
{
	wchar_t aTempChar = 0;
	if (p_fread(&aTempChar, 2, 1, mFile) != 1)
		return false;

	aTempChar = WORD_LITTLEE_TO_NATIVE(aTempChar);

	if ((aTempChar & 0xD800) == 0xD800)
	{
		wchar_t aNextChar = 0;
		if (p_fread(&aNextChar, 2, 1, mFile) != 1)
			return false;

		aNextChar = WORD_LITTLEE_TO_NATIVE(aTempChar);
		if ((aNextChar & 0xDC00) == 0xDC00)
		{
			*theChar = (wchar_t)((((aTempChar & ~0xD800) << 10) | (aNextChar & ~0xDC00)) + 0x10000);
		}
		else return false;
	}

	return true;
}

bool XMLParser::GetUTF16BEChar(wchar_t* theChar, bool* error)
{
	wchar_t aTempChar = 0;
	if (p_fread(&aTempChar, 2, 1, mFile) != 1)
		return false;

	aTempChar = WORD_BIGE_TO_NATIVE(aTempChar);

	if ((aTempChar & 0xD800) == 0xD800)
	{
		wchar_t aNextChar = 0;
		if (p_fread(&aNextChar, 2, 1, mFile) != 1)
			return false;

		aNextChar = WORD_BIGE_TO_NATIVE(aTempChar);
		if ((aNextChar & 0xDC00) == 0xDC00)
		{
			*theChar = (wchar_t)((((aTempChar & ~0xD800) << 10) | (aNextChar & ~0xDC00)) + 0x10000);
		}
		else return false;
	}

	return true;
}

bool XMLParser::OpenFile(const SexierString& theFileName)
{
	mFile = p_fopen(theFileName.c_str(), _S("r"));

	if (mFile == NULL)
	{
		mLineNum = 0;
		Fail(_S("Unable to open file ") + theFileName);
		return false;
	}
	else if (!mForcedEncodingType)
	{
		p_fseek(mFile, 0, SEEK_END);
		long aFileLen = p_ftell(mFile);
		p_fseek(mFile, 0, SEEK_SET);

		mGetCharFunc = &XMLParser::GetAsciiChar;
		if (aFileLen >= 2)           
		{
			int aChar1 = p_fgetc(mFile);
			int aChar2 = p_fgetc(mFile);

			if ((aChar1 == 0xFF && aChar2 == 0xFE) || (aChar1 == 0xFE && aChar2 == 0xFF))
				mGetCharFunc = &XMLParser::GetUTF16Char;

			p_fseek(mFile, 0, SEEK_SET);
		}
		if (mGetCharFunc == &XMLParser::GetAsciiChar)
		{
			if (aFileLen >= 3)          
			{
				int aChar1 = p_fgetc(mFile);
				int aChar2 = p_fgetc(mFile);
				int aChar3 = p_fgetc(mFile);

				if (aChar1 == 0xEF && aChar2 == 0xBB && aChar3 == 0xBF)
					mGetCharFunc = &XMLParser::GetUTF8Char;

				p_fseek(mFile, 0, SEEK_SET);
			}
		}
	}

	mFileName = theFileName.c_str();
	Init();
	return true;
}

void XMLParser::SetStringSource(const std::wstring& theString)
{
	Init();

	int aSize = theString.size();

	mBufferedText.resize(aSize);
	for (int i = 0; i < aSize; i++)
		mBufferedText[i] = theString[aSize - i - 1];
}

void XMLParser::SetStringSource(const std::string& theString)
{
	SetStringSource(StringToWString(theString));
}

bool XMLParser::NextElement(XMLElement* theElement)
{
	for (;;)
	{
		theElement->mType = XMLElement::TYPE_NONE;
		theElement->mSection = mSection;
		theElement->mValue = _S("");
		theElement->mAttributes.clear();
		theElement->mInstruction.erase();

		bool hasSpace = false;
		bool inQuote = false;
		bool gotEndQuote = false;

		bool doingAttribute = false;
		bool AttributeVal = false;
		std::wstring aAttributeKey;
		std::wstring aAttributeValue;

		std::wstring aLastAttributeKey;

		for (;;)
		{
			                                 

			wchar_t c;
			int aVal;

			if (mBufferedText.size() > 0)
			{
				c = mBufferedText[mBufferedText.size() - 1];
				mBufferedText.pop_back();

				aVal = 1;
			}
			else
			{
				if (mFile != NULL)
				{
					bool error = false;
					if ((this->*mGetCharFunc)(&c, &error))
					{
						aVal = 1;
					}
					else
					{
						if (error) Fail(_S("Illegal Character"));
						aVal = 0;
					}
				}
				else
				{
					aVal = 0;
				}
			}

			if (aVal == 1)
			{
				bool processChar = false;

				if (c == L'\n')
				{
					mLineNum++;
				}

				if (theElement->mType == XMLElement::TYPE_COMMENT)
				{
					                                                              

					SexierString* aStrPtr = &theElement->mInstruction;

					*aStrPtr += (SexierChar)c;

					int aLen = aStrPtr->length();

					if ((c == L'>') && (aLen >= 3) && ((*aStrPtr)[aLen - 2] == L'-') && ((*aStrPtr)[aLen - 3] == L'-'))
					{
						*aStrPtr = aStrPtr->substr(0, aLen - 3);
						break;
					}
				}
				else if (theElement->mType == XMLElement::TYPE_INSTRUCTION)
				{
					                                                             

					SexierString* aStrPtr = &theElement->mValue;

					if ((theElement->mInstruction.length() != 0) || (::iswspace(c)))
						aStrPtr = &theElement->mInstruction;

					*aStrPtr += (SexierChar)c;

					int aLen = aStrPtr->length();

					if ((c == L'>') && (aLen >= 2) && ((*aStrPtr)[aLen - 2] == L'?'))
					{
						*aStrPtr = aStrPtr->substr(0, aLen - 2);
						break;
					}
				}
				else
				{
					if (c == L'"')
					{
						inQuote = !inQuote;
						if (theElement->mType == XMLElement::TYPE_NONE || theElement->mType == XMLElement::TYPE_ELEMENT)
							processChar = true;

						if (!inQuote)
							gotEndQuote = true;
					}
					else if (!inQuote)
					{
						if (c == L'<')
						{
							if (theElement->mType == XMLElement::TYPE_ELEMENT)
							{
								                                                          

								                                         

								mBufferedText.push_back(c);
								break;
							}

							if (theElement->mType == XMLElement::TYPE_NONE)
							{
								theElement->mType = XMLElement::TYPE_START;
							}
							else
							{
								Fail(_S("Unexpected '<'"));
								return false;
							}
						}
						else if (c == L'>')
						{
							if (theElement->mType == XMLElement::TYPE_START)
							{
								bool insertEnd = false;

								if (aAttributeKey == L"/")
								{
									                                                                         
									                                 
									insertEnd = true;
								}
								else
								{
									                               
									if (aAttributeKey.length() > 0)
									{
										                                                                         

										aAttributeKey = XMLDecodeString(aAttributeKey);
										aAttributeValue = XMLDecodeString(aAttributeValue);

										aLastAttributeKey = aAttributeKey;
										AddAttribute(theElement, WStringToSexierString(aLastAttributeKey), WStringToSexierString(aAttributeValue));

										aAttributeKey = L"";
										aAttributeValue = L"";
									}

									if (aLastAttributeKey.length() > 0)
									{
										SexierString aVal = theElement->mAttributes[WStringToSexierString(aLastAttributeKey)];

										int aLen = aVal.length();

										if ((aLen > 0) && (aVal[aLen - 1] == '/'))
										{
											                                                    
                                                                                   

											AddAttribute(theElement, WStringToSexierString(aLastAttributeKey), XMLDecodeString(aVal.substr(0, aLen - 1)));

											insertEnd = true;
										}
									}
									else
									{
										int aLen = theElement->mValue.length();

										if ((aLen > 0) && (theElement->mValue[aLen - 1] == '/'))
										{
											                                                    
											theElement->mValue = theElement->mValue.substr(0, aLen - 1);
											insertEnd = true;
										}
									}
								}

								                                        
								if (insertEnd)
								{
									SexierString anAddString = _S("</") + theElement->mValue + _S(">");

									size_t  anOldSize = mBufferedText.size();
									size_t  anAddLength = anAddString.length();

									mBufferedText.resize(anOldSize + anAddLength);

									for (size_t i = 0; i < anAddLength; i++)
										mBufferedText[anOldSize + i] = (wchar_t)(anAddString[anAddLength - i - 1]);

									                                                                              
									                                       
									aAttributeKey = L"";

									                                                                       
								}

								if (mSection.length() != 0)
									mSection += _S("/");

								mSection += theElement->mValue;

								break;
							}
							else if (theElement->mType == XMLElement::TYPE_END)
							{
								int aLastSlash = mSection.rfind(_S('/'));
								if ((aLastSlash == -1) && (mSection.length() == 0))
								{
									Fail(_S("Unexpected End"));
									return false;
								}

								SexierString aLastSectionName = mSection.substr(aLastSlash + 1);

								if (aLastSectionName != theElement->mValue)
								{
									Fail(_S("End '") + theElement->mValue + _S("' Doesn't Match Start '") + aLastSectionName + _S("'"));
									return false;
								}

								if (aLastSlash == -1)
									mSection.erase(mSection.begin(), mSection.end());
								else
									mSection.erase(mSection.begin() + aLastSlash, mSection.end());

								break;
							}
							else
							{
								Fail(_S("Unexpected '>'"));
								return false;
							}
						}
						else if ((c == L'/') && (theElement->mType == XMLElement::TYPE_START) && (theElement->mValue == _S("")))
						{
							theElement->mType = XMLElement::TYPE_END;
						}
						else if ((c == L'?') && (theElement->mType == XMLElement::TYPE_START) && (theElement->mValue == _S("")))
						{
							theElement->mType = XMLElement::TYPE_INSTRUCTION;
						}
						else if (::isspace((uchar)c))
						{
							if (theElement->mValue != _S(""))
								hasSpace = true;

							                  
							if ((theElement->mType == XMLElement::TYPE_START) && (theElement->mValue == _S("!--")))
								theElement->mType = XMLElement::TYPE_COMMENT;
						}
						else if (c > 32)
						{
							processChar = true;
						}
						else
						{
							Fail(_S("Illegal Character"));
							return false;
						}
					}
					else
					{
						processChar = true;
					}

					if (processChar)
					{
						if (theElement->mType == XMLElement::TYPE_NONE)
							theElement->mType = XMLElement::TYPE_ELEMENT;

						if (theElement->mType == XMLElement::TYPE_START)
						{
							if (hasSpace)
							{
								if ((!doingAttribute) || ((!AttributeVal) && (c != _S('='))) ||
									((AttributeVal) && ((aAttributeValue.length() > 0) || gotEndQuote)))
								{
									if (doingAttribute)
									{
										aAttributeKey = XMLDecodeString(aAttributeKey);
										aAttributeValue = XMLDecodeString(aAttributeValue);

										                                                                     

										AddAttribute(theElement, WStringToSexierString(aAttributeKey), WStringToSexierString(aAttributeValue));

										aAttributeKey = L"";
										aAttributeValue = L"";

										aLastAttributeKey = aAttributeKey;
									}
									else
									{
										doingAttribute = true;
									}

									AttributeVal = false;
								}

								hasSpace = false;
							}

							std::wstring* aStrPtr = NULL;

							if (!doingAttribute)
							{
								theElement->mValue += (SexierChar)c;
							}
							else
							{
								if (c == L'=')
								{
									AttributeVal = true;
									gotEndQuote = false;
								}
								else
								{
									if (!AttributeVal)
										aStrPtr = &aAttributeKey;
									else
										aStrPtr = &aAttributeValue;
								}
							}

							if (aStrPtr != NULL)
							{
								*aStrPtr += c;
							}
						}
						else
						{
							if (hasSpace)
							{
								theElement->mValue += _S(" ");
								hasSpace = false;
							}

							theElement->mValue += (SexierChar)c;
						}
					}
				}
			}
			else
			{
				if (theElement->mType != XMLElement::TYPE_NONE)
					Fail(_S("Unexpected End of File"));

				return false;
			}
		}

		if (aAttributeKey.length() > 0)
		{
			aAttributeKey = XMLDecodeString(aAttributeKey);
			aAttributeValue = XMLDecodeString(aAttributeValue);
			                                                              

			AddAttribute(theElement, WStringToSexierString(aAttributeKey), WStringToSexierString(aAttributeValue));
		}

		theElement->mValue = XMLDecodeString(theElement->mValue);

		                  
		if ((theElement->mType != XMLElement::TYPE_COMMENT) || mAllowComments)
			return true;
	}
}

bool XMLParser::HasFailed()
{
	return mHasFailed;
}

SexierString XMLParser::GetErrorText()
{
	return mErrorText;
}

int XMLParser::GetCurrentLineNum()
{
	return mLineNum;
}

SexierString XMLParser::GetFileName()
{
	return mFileName;
}
