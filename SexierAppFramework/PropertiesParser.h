#ifndef __SEXIERAPPFRAMEWORK_NO_PROPERTIES_PARSER__
#ifndef __PROPERTIESPARSER_H__
#define __PROPERTIESPARSER_H__

#include "SexierAppBase.h"

namespace Sexier
{

	class XMLParser;

	class PropertiesParser
	{
	public:
		SexierAppBase* mApp;
		XMLParser* mXMLParser;
		SexierString				mError;
		bool					mHasFailed;

	protected:
		void					Fail(const SexierString& theErrorText);

		bool					ParseSingleElement(SexierString* theString);
		bool					ParseStringArray(StringVector* theStringVector);
		bool					ParseProperties();
		bool					DoParseProperties();

	public:
		PropertiesParser(SexierAppBase* theApp);
		virtual ~PropertiesParser();

		bool					ParsePropertiesFile(const std::string& theFilename);
		bool					ParsePropertiesBuffer(const Buffer& theBuffer);
		SexierString				GetErrorText();
	};

}

#endif                         

#endif                                             