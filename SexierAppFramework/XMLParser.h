#ifndef __XMLPARSER_H__
#define __XMLPARSER_H__

#include "Common.h"

#include "PerfTimer.h"

struct PFILE;

namespace Sexier
{

	class XMLParam
	{
	public:
		std::string				mKey;
		std::string				mValue;
	};

	typedef std::map<SexierString, SexierString>	XMLParamMap;
	typedef std::list<XMLParamMap::iterator>	XMLParamMapIteratorList;

	typedef std::vector<wchar_t> XMLParserBuffer;

	class XMLElement
	{
	public:
		enum
		{
			TYPE_NONE,
			TYPE_START,
			TYPE_END,
			TYPE_ELEMENT,
			TYPE_INSTRUCTION,
			TYPE_COMMENT
		};
	public:

		int						mType;
		SexierString				mSection;
		SexierString				mValue;
		SexierString				mInstruction;
		XMLParamMap				mAttributes;
		XMLParamMapIteratorList	mAttributeIteratorList;                                                      
	};

	class XMLParser
	{
	protected:
		SexierString			mFileName;
		SexierString				mErrorText;
		int						mLineNum;
		PFILE* mFile;
		bool					mHasFailed;
		bool					mAllowComments;
		XMLParserBuffer			mBufferedText;
		SexierString				mSection;
		bool					(XMLParser::* mGetCharFunc)(wchar_t* theChar, bool* error);
		bool					mForcedEncodingType;
		bool					mFirstChar;
		bool					mByteSwap;

	protected:
		void					Fail(const SexierString& theErrorText);
		void					Init();

		bool					AddAttribute(XMLElement* theElement, const SexierString& aAttributeKey, const SexierString& aAttributeValue);

		bool					GetAsciiChar(wchar_t* theChar, bool* error);
		bool					GetUTF8Char(wchar_t* theChar, bool* error);
		bool					GetUTF16Char(wchar_t* theChar, bool* error);
		bool					GetUTF16LEChar(wchar_t* theChar, bool* error);
		bool					GetUTF16BEChar(wchar_t* theChar, bool* error);

	public:
		enum XMLEncodingType
		{
			ASCII,
			UTF_8,
			UTF_16,
			UTF_16_LE,
			UTF_16_BE
		};

	public:
		XMLParser();
		virtual ~XMLParser();

		void					SetEncodingType(XMLEncodingType theEncoding);
		bool					OpenFile(const SexierString& theFilename);
		void					SetStringSource(const std::wstring& theString);
		void					SetStringSource(const std::string& theString);
		bool					NextElement(XMLElement* theElement);
		SexierString				GetErrorText();
		int						GetCurrentLineNum();
		SexierString				GetFileName();

		inline void				AllowComments(bool doAllow) { mAllowComments = doAllow; }

		bool					HasFailed();
		bool					EndOfFile();
	};

};

#endif                  
