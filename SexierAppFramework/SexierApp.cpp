#include "SexierApp.h"

                              
#ifdef _WIN32
#include "SEHCatcher.h"
#endif
                              
#include <time.h>
#include <cassert>
#include <fstream>
#ifdef _WIN32
#include <direct.h>
#else
#include <filesystem>
#include "../PakLib/LinuxFileSystem.h"
#endif
                          

#ifdef ZYLOM
#include "zylomso.h"
using namespace zylom::zylomso;
#endif

using namespace Sexier;

SexierApp* Sexier::gSexierApp = NULL;

                         
const char DYNAMIC_DATA_BLOCK[400] =
	"DYN00000PACPOPPOPCAPPACPOPPOPCAPBUILDINFOMARKERPACPOPPOPCAPPACPOPPOPCAPXXXXXXXXX"
	"00000000PACPOPPOPCAPPACPOPPOPCAPBUILDINFOMARKERPACPOPPOPCAPPACPOPPOPCAPXXXXXXXXX";
									
const char* BUILD_INFO_MARKER		= DYNAMIC_DATA_BLOCK + 80;
const char* SIGNATURE_CODE_MARKER	= DYNAMIC_DATA_BLOCK + 80*2;
const char* BETA_ID_MARKER			= DYNAMIC_DATA_BLOCK + 80*3;

SexierApp::SexierApp()
{
	gSexierApp = this;

	mTimesPlayed = 0;
	mTimesExecuted = 0;
	mTimedOut = false;

	mIsRegistered = false;
	mBuildUnlocked = false;
	mDownloadId = 0;
	mRegSource = "ingame";
	mSkipAd = false;
	mDontUpdate = false;
	mLastVerCheckQueryTime = 0;

	mDemoPrefix = "popcap";
	mDemoFileName = mDemoPrefix + ".dmo";	
	mCompanyName = "PopCap";
	mFullCompanyName= "PopCap Games";
	mInternetManager = nullptr;                        
	mBetaSupport = NULL;
	mBetaValidate = false;

	SetString("UPDATE_CHECK_BODY", L"Contacting PopCap.com to determine if there are any updates available for this product ...");

	char aStr[9] = {0};
	strncpy(aStr, BUILD_INFO_MARKER, 8);
	mBuildNum = atoi(aStr);

	if (mBuildNum != 0)
		mBuildDate = BUILD_INFO_MARKER + 8;
}

SexierApp::~SexierApp()
{
    assert(mBetaSupport == nullptr && mInternetManager == nullptr);
}

bool SexierApp::Validate(const std::string& theUserName, const std::string& theRegCode)
{
	                                       
                

         
                         
                     
                                         
  
                            
   
                                
                 
   
      
   
             
    
                       
                  
    

                               
                                                           
                                               
                                           

                                 
   
  

                      
                      
                                        
                                     

                     
                         
                                             
 
                                          
                                            

                             
	return true;
}

void SexierApp::ReadFromRegistry()
{
	SexierAppBase::ReadFromRegistry();

#ifdef _WIN32
	if (!mPlayingDemoBuffer)
	{
		mTimesPlayed = 0;
		mTimesExecuted = 0;

		char aFileName[256];
		GetWindowsDirectory(aFileName, 256);
		if (aFileName[strlen(aFileName)-1] != '\\')
		{
			strcat(aFileName, "\\");
		}

		strcat(aFileName, "popcinfo.dat");
		FILE* fp = fopen(aFileName, "rb");
		if (fp != NULL)
		{
			for (;;)
			{
				ushort aLen;
				if (fread(&aLen, 1, sizeof(short), fp) == 0)
					break;

				if (aLen < 256)
				{
					char aProdName[256];
					aProdName[aLen] = '\0';
					fread(aProdName, aLen, sizeof(char), fp);

					if (strcmp(aProdName, mProdName.c_str()) == 0)
					{
						short aShort;
						fread(&aShort, 1, sizeof(short), fp);
						mTimesPlayed = aShort;

						fread(&aShort, 1, sizeof(short), fp);
						mTimesExecuted = aShort;

						break;
					}
				}

				fseek(fp, sizeof(int), SEEK_CUR);
			}
			fclose(fp);
		}
	}
#else
	mTimesPlayed = mTimesExecuted = 0;
#endif
	RegistryReadString("ReferId", &mReferId);
	mReferId = SexierStringToString(GetString("ReferId", StringToSexierString(mReferId)));
	mRegisterLink = "http://www.popcap.com/register.php?theGame=" + mProdName + "&referid=" + mReferId;	
	RegistryReadString("RegisterLink", &mRegisterLink);

	int anInt;

	if (RegistryReadInteger("DontUpdate", &anInt))
		mDontUpdate = anInt != 0;

	if (RegistryReadInteger("DownloadId", &anInt))
		mDownloadId = anInt;

	RegistryReadString("Variation", &mVariation);

	if (RegistryReadInteger("TimesPlayed", &anInt))
	{
#ifdef _WIN32
		if (!mPlayingDemoBuffer)
		{
			if (mTimesPlayed != anInt)
				mTimesPlayed = 100;
		}
		else
		{
			mTimesPlayed = anInt;
		}
#else
		mTimesPlayed = anInt;
#endif
	}

	if (RegistryReadInteger("TimesExecuted", &anInt))
	{
#ifdef _WIN32
		if (!mPlayingDemoBuffer)
		{
			if (mTimesExecuted != anInt)
				mTimesExecuted = 100;
		}
		else
		{
			mTimesExecuted = anInt;
		}
#else
		mTimesExecuted = anInt;
#endif
	}
	
	if (RegistryReadInteger("LastVerCheckQueryTime", &anInt))
	{
		mLastVerCheckQueryTime = anInt;
	}
	else
	{
		time_t aTimeNow;
		time(&aTimeNow);

		mLastVerCheckQueryTime = aTimeNow;
	}

	RegistryReadString("RegName", &mRegUserName);
	RegistryReadString("RegCode", &mRegCode);		

	mIsRegistered |= Validate(mRegUserName, mRegCode);	

	                                                   
	mRegisterLink = SexierStringToString(GetString("RegisterLink", StringToSexierString(mRegisterLink)));
	mDontUpdate = GetBoolean("DontUpdate", mDontUpdate);
}

void SexierApp::WriteToRegistry()
{
	SexierAppBase::WriteToRegistry();

#ifdef _WIN32
	if (!mPlayingDemoBuffer)
	{
		char aFileName[256];
		GetWindowsDirectory(aFileName, 256);
		if (aFileName[strlen(aFileName)-1] != '\\')
			strcat(aFileName, "\\");
		strcat(aFileName, "popcinfo.dat");

		FILE* fp = fopen(aFileName, "r+b");
		if (fp != NULL)
		{
			for (;;)
			{
				ushort aLen;
				if (fread(&aLen, 1, sizeof(short), fp) == 0)
					break;

				if (aLen < 256)
				{
					char aProdName[256];
					aProdName[aLen] = '\0';
					fread(aProdName, aLen, sizeof(SexierChar), fp);

					if (strcmp(aProdName, mProdName.c_str()) == 0)
					{
						fseek(fp, -(2 + aLen), SEEK_CUR);
						break;
					}
				}

				fseek(fp, sizeof(int), SEEK_CUR);
			}
		}
		else
			fp = fopen(aFileName, "wb");
			
		if (fp != NULL)
		{
			ushort aLen = mProdName.length();
			fwrite(&aLen, 1, sizeof(short), fp);
			fwrite(mProdName.c_str(), aLen, sizeof(char), fp);

			short aShort = mTimesPlayed;
			fwrite(&aShort, 1, sizeof(short), fp);

			aShort = mTimesExecuted;
			fwrite(&aShort, 1, sizeof(short), fp);

			fclose(fp);
		}
	}

#endif
	RegistryWriteInteger("LastVerCheckQueryTime", mLastVerCheckQueryTime);
	RegistryWriteInteger("TimesPlayed", mTimesPlayed);
	RegistryWriteInteger("TimesExecuted", mTimesExecuted);

	                              
	if ((mRegUserName.length() == 0) &&
		(mUserName.length() > 0) &&
		(mRegCode.length() > 0))
		mRegUserName = mUserName;

	if (mRegUserName.length() > 0)
		RegistryWriteString("RegName", mRegUserName);

	if (mRegCode.length() > 0)
		RegistryWriteString("RegCode", mRegCode);
}

bool SexierApp::OpenHTMLTemplate(const std::string& theTemplateFile, const DefinesMap& theDefinesMap)
{
	#ifdef _WIN32
	std::fstream anInStream(theTemplateFile.c_str(), std::ios::in);
#else
	std::fstream anInStream(PvzLinuxFS::Resolve(theTemplateFile), std::ios::in);
#endif

	if (!anInStream.is_open())
		return false;

#ifdef _WIN32
	WIN32_FIND_DATA aFindData;
	HANDLE aHandle = FindFirstFile("temp\\tpl*.html", &aFindData);
	if (aHandle != NULL)
	{
		do
		{
			std::string aFilePath = std::string("temp\\") + aFindData.cFileName;
			DeleteFile(aFilePath.c_str());
		}
		while (FindNextFile(aHandle, &aFindData));
		
		FindClose(aHandle);
	}

	mkdir("temp");

	std::string anOutFilename = StrFormat("temp\\tpl%04d.html", rand()%10000);
#else
	std::error_code ec;
	std::filesystem::create_directories("temp", ec);
	if (ec) return false;
	for (std::filesystem::directory_iterator it("temp", ec), end; !ec && it != end; it.increment(ec))
	{
		const auto name = it->path().filename().string();
		std::error_code status;
		if (it->is_regular_file(status) && name.starts_with("tpl") && name.ends_with(".html"))
		{
			std::error_code ignored;
			std::filesystem::remove(it->path(), ignored);
		}
	}
	std::string anOutFilename = StrFormat("temp/tpl%04d.html", rand()%10000);
#endif

	                                              
	std::fstream anOutStream(anOutFilename.c_str(), std::ios::out);
	if (!anOutStream.is_open())
		return false;

	char aStr[4096];
	while (!anInStream.eof())
	{
		anInStream.getline(aStr, 4096);
		
		std::string aNewString = Evaluate(aStr, theDefinesMap);

		anOutStream << aNewString.c_str() << std::endl;
	}
	
	return OpenURL(GetFullPath(anOutFilename));
}

bool SexierApp::OpenRegisterPage(DefinesMap theStatsMap)
{
#ifdef ZYLOM
	ZylomGS_StandAlone_ShowBuyPage();
	return true;
#endif

	                           
	DefinesMap aDefinesMap;
	
	aDefinesMap.insert(DefinesMap::value_type("Src", mRegSource));
	aDefinesMap.insert(DefinesMap::value_type("ProdName", mProdName));
	aDefinesMap.insert(DefinesMap::value_type("Version", mProductVersion));
	aDefinesMap.insert(DefinesMap::value_type("Variation", mVariation));
	aDefinesMap.insert(DefinesMap::value_type("ReferId", mReferId));
	aDefinesMap.insert(DefinesMap::value_type("DownloadId", StrFormat("%d", mDownloadId).c_str()));
	aDefinesMap.insert(DefinesMap::value_type("TimesPlayed", StrFormat("%d", mTimesPlayed).c_str()));
	aDefinesMap.insert(DefinesMap::value_type("TimesExecuted", StrFormat("%d", mTimesExecuted).c_str()));
	aDefinesMap.insert(DefinesMap::value_type("TimedOut", mTimedOut ? "Y" : "N"));

	                              
	std::string aStatsString;
	DefinesMap::iterator anItr = theStatsMap.begin();
	while (anItr != theStatsMap.end())
	{
		std::string aKeyString = anItr->first;
		std::string aValueString = anItr->second;

		aStatsString += 
			StrFormat("%04X", aKeyString.length()).c_str() + aKeyString +
			"S" +
			StrFormat("%04X", aValueString.length()).c_str() + aValueString;

		++anItr;
	}

	aDefinesMap.insert(DefinesMap::value_type("Stats", aStatsString));

	if (FileExists("register.tpl"))
	{
		return OpenHTMLTemplate("register.tpl", aDefinesMap);
	}
	else
	{
		return OpenURL(mRegisterLink);
	}	
}

bool SexierApp::ShouldCheckForUpdate()
{
	if (mDontUpdate)
		return false;

#ifdef ZYLOM
	return ZylomUpdateCheckNeeded();
#else
	time_t aTimeNow;
	time(&aTimeNow);



	                                                       
	return ((mLastVerCheckQueryTime == 0) || 
		(!mLastShutdownWasGraceful) ||
		((mLastVerCheckQueryTime != 0) && 
		(aTimeNow - mLastVerCheckQueryTime > 7*24*60*60)));
#endif
}

void SexierApp::UpdateCheckQueried()
{
	time_t aTimeNow;
	time(&aTimeNow);

	mLastVerCheckQueryTime = aTimeNow;
}

void SexierApp::URLOpenSucceeded(const std::string& theURL)
{
	SexierAppBase::URLOpenSucceeded(theURL);

	if (mShutdownOnURLOpen)
		mSkipAd = true;
}

bool SexierApp::OpenRegisterPage()
{
	DefinesMap aStatsMap;
	return OpenRegisterPage(aStatsMap);
}

bool SexierApp::CheckSignature(const Buffer& theBuffer, const std::string& theFileName)
{
#ifdef _DEBUG
	                                                                                     
	                             
	return true;
#endif

	                           
              

                  

                                                         
                 
               

                            
                 

             

                                                      
                      
 
                    
                                         
                                 

                                                     
                                                            
                                                             
                                                             

                       
                           
  
                                         
                       
                    
                                 
   

                    
                                      
                
   
                                                      
                  
 
                            
                                            

                             
	return true;
}

void SexierApp::PreTerminate()
{
#ifdef ZYLOM
	ZylomShowAd();
#else
	                    
	                                                                                  
	   
	                                 
	   
#endif
}

void SexierApp::OpenUpdateURL()
{
#ifdef ZYLOM
	ZylomGS_StandAlone_ShowUpdatePage();
#else
	                                                   
#endif
	Shutdown();
}

void SexierApp::HandleCmdLineParam(const std::string& theParamName, const std::string& theParamValue)
{
	if (theParamName == "-version")
	{
		                                        
		
		std::string aVersionString = 
			"Product: " + mProdName + "\r\n" +
			"Version: " + mProductVersion + "\r\n" +
			"Build Num: " + StrFormat("%d", mBuildNum) + "\r\n" +
			"Build Date: " + mBuildDate;

#ifndef _WIN32
		MsgBox(aVersionString, "Version Info", AppMessageOK);
#elif defined(_USE_WIDE_STRING)
		MessageBoxA(NULL, aVersionString.c_str(), "Version Info", MB_ICONINFORMATION | MB_OK);
#else
		MessageBox(NULL, aVersionString.c_str(), "Version Info", MB_ICONINFORMATION | MB_OK);
#endif
		DoExit(0);
	}
	else
		SexierAppBase::HandleCmdLineParam(theParamName, theParamValue);
}

std::string SexierApp::GetGameSEHInfo()
{
	char aGamesPlayedStr[16];
	sprintf(aGamesPlayedStr, "%d", mTimesPlayed);

	std::string anInfoString = SexierAppBase::GetGameSEHInfo() + 
		"Times Played: " + std::string(aGamesPlayedStr) + "\r\n" +
		"Build Num: " + StrFormat("%d", mBuildNum) + "\r\n" +
		"Build Date: " + mBuildDate + "\r\n";

	if (mReferId.length() != 0)
	{
		anInfoString +=
			"ReferId: " + mReferId + "\r\n";
	}

	return anInfoString;
}

void SexierApp::GetSEHWebParams(DefinesMap* theDefinesMap)
{
	theDefinesMap->insert(DefinesMap::value_type("username", mUserName));
	theDefinesMap->insert(DefinesMap::value_type("buildnum", StrFormat("%d", mBuildNum).c_str()));
	theDefinesMap->insert(DefinesMap::value_type("builddate", mBuildDate));
	theDefinesMap->insert(DefinesMap::value_type("referid", mReferId));
}

void SexierApp::PreDisplayHook()
{
	                                                 
	   
	              
	             
	          
	   
}

#include "../Sexier.TodLib/TodDebug.h"

void SexierApp::InitPropertiesHook()
{
	                                
	bool checkSig = !IsScreenSaver();
	LoadProperties(_S("properties\\partner.xml"), false, checkSig);

	                                          
	if (GetBoolean("NoReg", false))
	{
		mIsRegistered = true;
		mBuildUnlocked = true;
	}

	mProdName = SexierStringToString(GetString("ProdName", StringToSexierString(mProdName)));
	mIsWindowed = GetBoolean("DefaultWindowed", mIsWindowed);	

	std::string aNewTitle = SexierStringToString(GetString("Title", _S("")));
	if (aNewTitle.length() > 0)
	mTitle = StringToSexierString(aNewTitle + " " + mProductVersion);
		
	                           
	mBetaSupport = nullptr;                        

#ifdef ZYLOM
	LoadProperties();
	ZylomGS_StandAlone_Init(mZylomGameId, (char*) GetString("BUG_REPORT_TITLE").c_str(), (char*) GetString("BUG_REPORT_BODY").c_str());
#endif
}

void SexierApp::Init()
{
#ifdef _WIN32
	SEHCatcher::mCrashMessage = 
		L"An unexpected error has occured!  Pressing 'Send Report' "
		"will send us helpful debugging information that may help "
		"us resolve this issue in the future.\r\n\r\n"
		"You can also contact us directly at feedback@popcap.com.";

	SEHCatcher::mSubmitMessage = 
		L"Please help us out by providing as much information as "
		"you can about this crash. Is this the first time it happened? "
		"Have you used other PopCap Deluxe games successfully before? "
		"Have you upgraded your drivers or any software recently that "
		"may be interfering with this program?";

	SEHCatcher::mSubmitErrorMessage = 
		L"Failed to connect to PopCap servers.  Please check your Internet connection.\n"
		"If you are on a dial-up connection, you may have to manually connect to your ISP.";

	SEHCatcher::mSubmitHost = "www.popcap.com";
#endif

	TodTrace(StrFormat("Product: %s\r\n", mProdName.c_str()).c_str());
	TodTrace(StrFormat("BuildNum: %d\r\n", mBuildNum).c_str());
	TodTrace(StrFormat("BuildDate: %s\r\n", mBuildDate.c_str()).c_str());

	SexierAppBase::Init();

	if (IsScreenSaver())	
		mSkipAd = true;	

	mTimesExecuted++;
}

void SexierApp::UpdateFrames()
{
	SexierAppBase::UpdateFrames();

	                             
}

#ifdef ZYLOM

bool SexierApp::ZylomUpdateCheckNeeded()
{
	return ZylomGS_StandAlone_UpdateCheckNeeded();
}

void SexierApp::ZylomShowAd()
{
	ZylomGS_StandAlone_ShowAd(mIsRegistered);
}

#endif