#include "Common.h"
#include "MTRand.h"
#include "Debug.h"
#include <sstream>
#include <vector>
#include <stdexcept>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <aclapi.h>
#include "PerfTimer.h"
#else
#include <filesystem>
#include <unistd.h>
#include <sys/stat.h>
#endif

HINSTANCE Sexier::gHInstance;
bool Sexier::gDebug = false;
static Sexier::MTRand gMTRand;
namespace Sexier
{
	SexierString gAppDataFolder = _S("");
}

int Sexier::Rand()
{
	return gMTRand.Next();
}

int Sexier::Rand(int range)
{
	return gMTRand.Next((unsigned long)range);
}

float Sexier::Rand(float range)
{
	return gMTRand.Next(range);
}

void Sexier::SRand(ulong theSeed)
{
	gMTRand.SRand(theSeed);
}

#ifdef _WIN32
bool Sexier::CheckFor98Mill()
{
	static bool needOsCheck = true;
	static bool is98Mill = false;

	if (needOsCheck)
	{
		bool invalid = false;
		OSVERSIONINFOEXA osvi;
		ZeroMemory(&osvi, sizeof(OSVERSIONINFOEXA));

		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);
		if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
		{
			osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
			if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
				return false;
		}

		needOsCheck = false;
		is98Mill = osvi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS;                                    
	}

	return is98Mill;
}
#else
bool Sexier::CheckFor98Mill() { return false; }
#endif

#ifdef _WIN32
bool Sexier::CheckForVista()
{
	static bool needOsCheck = true;
	static bool isVista = false;

	if (needOsCheck)
	{
		bool invalid = false;
		OSVERSIONINFOEXA osvi;
		ZeroMemory(&osvi, sizeof(OSVERSIONINFOEXA));

		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);
		if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
		{
			osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
			if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
				return false;
		}

		needOsCheck = false;
		isVista = osvi.dwMajorVersion >= 6;
	}

	return isVista;
}
#else
bool Sexier::CheckForVista() { return false; }
#endif

#ifdef _WIN32
bool Sexier::CheckForWindows7OrLater()
{
	static bool needOsCheck = true;
	static bool isWin7OrLater = false;

	if (needOsCheck)
	{
		OSVERSIONINFOEXA osvi;
		ZeroMemory(&osvi, sizeof(OSVERSIONINFOEXA));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);

		if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
		{
			osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
			if (GetVersionExA((LPOSVERSIONINFOA)&osvi) == 0)
				return false;
		}

		needOsCheck = false;
		isWin7OrLater = (osvi.dwMajorVersion > 6) ||
			(osvi.dwMajorVersion == 6 && osvi.dwMinorVersion >= 1);
	}

	return isWin7OrLater;
}
#else
bool Sexier::CheckForWindows7OrLater() { return false; }
#endif

SexierString Sexier::GetAppDataFolder()
{
	return Sexier::gAppDataFolder;
}

#ifdef _WIN32
void Sexier::SetAppDataFolder(const std::string& thePath)
{
	if (CheckForVista())
	{
		std::string aPath = thePath;
		if (!aPath.empty())
		{
			if (aPath[aPath.length() - 1] != '\\' && aPath[aPath.length() - 1] != '/')
				aPath += '\\';
		}

		Sexier::gAppDataFolder = aPath;
	}
}
#else
void Sexier::SetAppDataFolder(const std::string& path) { gAppDataFolder = path.empty() ? path : AddTrailingSlash(PvzLinuxFS::Slashes(path)); }
#endif


std::string Sexier::URLEncode(const std::string& theString)
{
	const char* aHexChars = "0123456789ABCDEF";

	std::string aString;

	for (unsigned i = 0; i < theString.length(); i++)
	{
		switch (theString[i])
		{
		case ' ':
			aString.insert(aString.end(), '+');
			break;
		case '?':
		case '&':
		case '%':
		case '+':
		case '\r':
		case '\n':
		case '\t':
			aString.insert(aString.end(), '%');
			aString.insert(aString.end(), aHexChars[(theString[i] >> 4) & 0xF]);
			aString.insert(aString.end(), aHexChars[(theString[i]) & 0xF]);
			break;
		default:
			aString.insert(aString.end(), theString[i]);
		}
	}

	return aString;
}

std::string Sexier::StringToUpper(const std::string& theString)
{
	std::string aString;

	for (unsigned i = 0; i < theString.length(); i++)
		aString += toupper(theString[i]);

	return aString;
}

std::wstring Sexier::StringToUpper(const std::wstring& theString)
{
	std::wstring aString;

	for (unsigned i = 0; i < theString.length(); i++)
		aString += towupper(theString[i]);

	return aString;
}

std::string Sexier::StringToLower(const std::string& theString)
{
	std::string aString;

	for (unsigned i = 0; i < theString.length(); i++)
		aString += tolower(theString[i]);

	return aString;
}

std::wstring Sexier::StringToLower(const std::wstring& theString)
{
	std::wstring aString;

	for (unsigned i = 0; i < theString.length(); ++i)
		aString += tolower(theString[i]);

	return aString;
}

std::wstring Sexier::StringToWString(const std::string& theString)
{
	std::wstring aString;
	aString.reserve(theString.length());
	for (size_t i = 0; i < theString.length(); ++i)
		aString += (unsigned char)theString[i];
	return aString;
}
#include <string>
#include <locale>
#include <codecvt>
std::string Sexier::WStringToString(const std::wstring& theString)
{
#ifdef _USE_WIDE_STRING
	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
	return converter.to_bytes(theString);
#else
	bool isByteString = true;
	for (wchar_t character : theString)
	{
		if (static_cast<unsigned int>(character) > 0xFF)
		{
			isByteString = false;
			break;
		}
	}
	if (isByteString)
	{
		std::string result;
		result.reserve(theString.size());
		for (wchar_t character : theString)
			result.push_back(static_cast<char>(character));
		return result;
	}
	size_t aRequiredLength = wcstombs(NULL, theString.c_str(), 0);
	if (aRequiredLength < 16384)
	{
		char aBuffer[16384];
		wcstombs(aBuffer, theString.c_str(), 16384);
		return std::string(aBuffer);
	}
	else
	{
		DBG_ASSERTE(aRequiredLength != (size_t)-1);
		if (aRequiredLength == (size_t)-1) return "";

		char* aBuffer = new char[aRequiredLength + 1];
		wcstombs(aBuffer, theString.c_str(), aRequiredLength + 1);
		std::string aStr = aBuffer;
		delete[] aBuffer;
		return aStr;
}
#endif
}

SexierString Sexier::StringToSexierString(const std::string& theString)
{
#ifdef _USE_WIDE_STRING
	return std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.from_bytes(theString);
#else 
	return SexierString(theString);
#endif
}

SexierString Sexier::WStringToSexierString(const std::wstring& theString)
{
#ifdef _USE_WIDE_STRING
	return SexierString(theString);
#else 
	return WStringToString(theString);
#endif
}

std::string Sexier::SexierStringToString(const SexierString& theString)
{
#ifdef _USE_WIDE_STRING
	return WStringToString(theString);

#else
	return std::string(theString);
#endif
}

std::wstring Sexier::SexierStringToWString(const SexierString& theString)
{
#ifdef _USE_WIDE_STRING
	return std::wstring(theString);
#else
	return StringToWString(theString);
#endif
}

std::string Sexier::Trim(const std::string& theString)
{
	int aStartPos = 0;
	while (aStartPos < (int)theString.length() && iswspace(theString[aStartPos]))
		aStartPos++;

	int anEndPos = theString.length() - 1;
	while (anEndPos >= 0 && iswspace(theString[anEndPos]))
		anEndPos--;

	return theString.substr(aStartPos, anEndPos - aStartPos + 1);
}

std::wstring Sexier::Trim(const std::wstring& theString)
{
	int aStartPos = 0;
	while (aStartPos < (int)theString.length() && iswspace(theString[aStartPos]))
		aStartPos++;

	int anEndPos = theString.length() - 1;
	while (anEndPos >= 0 && iswspace(theString[anEndPos]))
		anEndPos--;

	return theString.substr(aStartPos, anEndPos - aStartPos + 1);
}

bool Sexier::StringToInt(const std::string theString, int* theIntVal)
{
	*theIntVal = 0;

	if (theString.length() == 0)
		return false;

	int theRadix = 10;
	bool isNeg = false;

	unsigned i = 0;
	if (theString[i] == '-')
	{
		isNeg = true;
		i++;
	}

	for (; i < theString.length(); i++)
	{
		char aChar = theString[i];

		if ((theRadix == 10) && (aChar >= '0') && (aChar <= '9'))
			*theIntVal = (*theIntVal * 10) + (aChar - '0');
		else if ((theRadix == 0x10) &&
			(((aChar >= '0') && (aChar <= '9')) ||
				((aChar >= 'A') && (aChar <= 'F')) ||
				((aChar >= 'a') && (aChar <= 'f'))))
		{
			if (aChar <= '9')
				*theIntVal = (*theIntVal * 0x10) + (aChar - '0');
			else if (aChar <= 'F')
				*theIntVal = (*theIntVal * 0x10) + (aChar - 'A') + 0x0A;
			else
				*theIntVal = (*theIntVal * 0x10) + (aChar - 'a') + 0x0A;
		}
		else if (((aChar == 'x') || (aChar == 'X')) && (i == 1) && (*theIntVal == 0))
		{
			theRadix = 0x10;
		}
		else
		{
			*theIntVal = 0;
			return false;
		}
	}

	if (isNeg)
		*theIntVal = -*theIntVal;

	return true;
}

bool Sexier::StringToInt(const std::wstring theString, int* theIntVal)
{
	*theIntVal = 0;

	if (theString.length() == 0)
		return false;

	int theRadix = 10;
	bool isNeg = false;

	unsigned i = 0;
	if (theString[i] == '-')
	{
		isNeg = true;
		i++;
	}

	for (; i < theString.length(); i++)
	{
		wchar_t aChar = theString[i];

		if ((theRadix == 10) && (aChar >= L'0') && (aChar <= L'9'))
			*theIntVal = (*theIntVal * 10) + (aChar - L'0');
		else if ((theRadix == 0x10) &&
			(((aChar >= L'0') && (aChar <= L'9')) ||
				((aChar >= L'A') && (aChar <= L'F')) ||
				((aChar >= L'a') && (aChar <= L'f'))))
		{
			if (aChar <= L'9')
				*theIntVal = (*theIntVal * 0x10) + (aChar - L'0');
			else if (aChar <= L'F')
				*theIntVal = (*theIntVal * 0x10) + (aChar - L'A') + 0x0A;
			else
				*theIntVal = (*theIntVal * 0x10) + (aChar - L'a') + 0x0A;
		}
		else if (((aChar == L'x') || (aChar == L'X')) && (i == 1) && (*theIntVal == 0))
		{
			theRadix = 0x10;
		}
		else
		{
			*theIntVal = 0;
			return false;
		}
	}

	if (isNeg)
		*theIntVal = -*theIntVal;

	return true;
}

bool Sexier::StringToDouble(const std::string theString, double* theDoubleVal)
{
	*theDoubleVal = 0.0;

	if (theString.length() == 0)
		return false;

	bool isNeg = false;

	unsigned i = 0;
	if (theString[i] == '-')
	{
		isNeg = true;
		i++;
	}

	for (; i < theString.length(); i++)
	{
		char aChar = theString[i];

		if ((aChar >= '0') && (aChar <= '9'))
			*theDoubleVal = (*theDoubleVal * 10) + (aChar - '0');
		else if (aChar == '.')
		{
			i++;
			break;
		}
		else
		{
			*theDoubleVal = 0.0;
			return false;
		}
	}

	double aMult = 0.1;
	for (; i < theString.length(); i++)
	{
		char aChar = theString[i];

		if ((aChar >= '0') && (aChar <= '9'))
		{
			*theDoubleVal += (aChar - '0') * aMult;
			aMult /= 10.0;
		}
		else
		{
			*theDoubleVal = 0.0;
			return false;
		}
	}

	if (isNeg)
		*theDoubleVal = -*theDoubleVal;

	return true;
}

bool Sexier::StringToDouble(const std::wstring theString, double* theDoubleVal)
{
	*theDoubleVal = 0.0;

	if (theString.length() == 0)
		return false;

	bool isNeg = false;

	unsigned i = 0;
	if (theString[i] == '-')
	{
		isNeg = true;
		i++;
	}

	for (; i < theString.length(); i++)
	{
		wchar_t aChar = theString[i];

		if ((aChar >= L'0') && (aChar <= L'9'))
			*theDoubleVal = (*theDoubleVal * 10) + (aChar - L'0');
		else if (aChar == L'.')
		{
			i++;
			break;
		}
		else
		{
			*theDoubleVal = 0.0;
			return false;
		}
	}

	double aMult = 0.1;
	for (; i < theString.length(); i++)
	{
		wchar_t aChar = theString[i];

		if ((aChar >= L'0') && (aChar <= L'9'))
		{
			*theDoubleVal += (aChar - L'0') * aMult;
			aMult /= 10.0;
		}
		else
		{
			*theDoubleVal = 0.0;
			return false;
		}
	}

	if (isNeg)
		*theDoubleVal = -*theDoubleVal;

	return true;
}

                                                               
#include <locale>
#include <sstream>
#include <iomanip>
SexierString Sexier::CommaSeperate(int theValue)
{
	if (theValue == 0)
		return _S("0");

	SexierString aCurString;

	                 
                          

                      
  
                                         
                                     
                                                                   
                  
           
    
	std::stringstream ss;
	ss.imbue(std::locale(""));
	ss << std::fixed << theValue;
	aCurString = _S(ss.str().c_str());
	return aCurString;
}

#ifdef _WIN32
std::string Sexier::GetCurDir()
{
	char aDir[256];
	return _getcwd(aDir, sizeof(aDir));
}
#else
std::string Sexier::GetCurDir() { std::error_code ec; auto path = std::filesystem::current_path(ec); return ec ? std::string() : path.string(); }
#endif

std::string Sexier::GetFullPath(const std::string& theRelPath)
{
	return GetPathFrom(theRelPath, GetCurDir());
}

#ifdef _WIN32
std::string Sexier::GetPathFrom(const std::string& theRelPath, const std::string& theDir)
{
	std::string aDriveString;
	std::string aNewPath = theDir;

	if ((theRelPath.length() >= 2) && (theRelPath[1] == ':'))
		return theRelPath;

	char aSlashChar = '/';

	if ((theRelPath.find('\\') != -1) || (theDir.find('\\') != -1))
		aSlashChar = '\\';

	if ((aNewPath.length() >= 2) && (aNewPath[1] == ':'))
	{
		aDriveString = aNewPath.substr(0, 2);
		aNewPath.erase(aNewPath.begin(), aNewPath.begin() + 2);
	}

	                                       
	if ((aNewPath.length() > 0) && (aNewPath[aNewPath.length() - 1] != '\\') && (aNewPath[aNewPath.length() - 1] != '/'))
		aNewPath += aSlashChar;

	std::string aTempRelPath = theRelPath;

	for (;;)
	{
		if (aNewPath.length() == 0)
			break;

		int aFirstSlash = aTempRelPath.find('\\');
		int aFirstForwardSlash = aTempRelPath.find('/');

		if ((aFirstSlash == -1) || ((aFirstForwardSlash != -1) && (aFirstForwardSlash < aFirstSlash)))
			aFirstSlash = aFirstForwardSlash;

		if (aFirstSlash == -1)
			break;

		std::string aChDir = aTempRelPath.substr(0, aFirstSlash);

		aTempRelPath.erase(aTempRelPath.begin(), aTempRelPath.begin() + aFirstSlash + 1);

		if (aChDir.compare("..") == 0)
		{
			int aLastDirStart = aNewPath.length() - 1;
			while ((aLastDirStart > 0) && (aNewPath[aLastDirStart - 1] != '\\') && (aNewPath[aLastDirStart - 1] != '/'))
				aLastDirStart--;

			std::string aLastDir = aNewPath.substr(aLastDirStart, aNewPath.length() - aLastDirStart - 1);
			if (aLastDir.compare("..") == 0)
			{
				aNewPath += "..";
				aNewPath += aSlashChar;
			}
			else
			{
				aNewPath.erase(aNewPath.begin() + aLastDirStart, aNewPath.end());
			}
		}
		else if (aChDir.compare("") == 0)
		{
			aNewPath = aSlashChar;
			break;
		}
		else if (aChDir.compare(".") != 0)
		{
			aNewPath += aChDir + aSlashChar;
			break;
		}
	}

	aNewPath = aDriveString + aNewPath + aTempRelPath;

	if (aSlashChar == '/')
	{
		for (;;)
		{
			int aSlashPos = aNewPath.find('\\');
			if (aSlashPos == -1)
				break;
			aNewPath[aSlashPos] = '/';
		}
	}
	else
	{
		for (;;)
		{
			int aSlashPos = aNewPath.find('/');
			if (aSlashPos == -1)
				break;
			aNewPath[aSlashPos] = '\\';
		}
	}

	return aNewPath;
}
#else
std::string Sexier::GetPathFrom(const std::string& relative, const std::string& dir) { return (std::filesystem::path(PvzLinuxFS::Slashes(dir)) / PvzLinuxFS::Slashes(relative)).lexically_normal().string(); }
#endif

#ifdef _WIN32
bool Sexier::AllowAllAccess(const std::string& theFileName)
{
	HMODULE aLib = LoadLibraryA("advapi32.dll");
	if (aLib == NULL)
		return false;

	BOOL(WINAPI * fnSetFileSecurity)(LPCTSTR lpFileName, SECURITY_INFORMATION SecurityInformation, PSECURITY_DESCRIPTOR pSecurityDescriptor);
	BOOL(WINAPI * fnSetSecurityDescriptorDacl)(PSECURITY_DESCRIPTOR pSecurityDescriptor, BOOL bDaclPresent, PACL pDacl, BOOL bDaclDefaulted);
	BOOL(WINAPI * fnInitializeSecurityDescriptor)(PSECURITY_DESCRIPTOR pSecurityDescriptor, DWORD dwRevision);
	BOOL(WINAPI * fnAllocateAndInitializeSid)(
		PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority,
		BYTE nSubAuthorityCount,
		DWORD dwSubAuthority0,
		DWORD dwSubAuthority1,
		DWORD dwSubAuthority2,
		DWORD dwSubAuthority3,
		DWORD dwSubAuthority4,
		DWORD dwSubAuthority5,
		DWORD dwSubAuthority6,
		DWORD dwSubAuthority7,
		PSID * pSid
		);
	DWORD(WINAPI * fnSetEntriesInAcl)(ULONG cCountOfExplicitEntries, PEXPLICIT_ACCESS pListOfExplicitEntries, PACL OldAcl, PACL * NewAcl);
	PVOID(WINAPI * fnFreeSid)(PSID pSid);

	*(void**)&fnSetFileSecurity = (void*)GetProcAddress(aLib, "SetFileSecurityA");
	*(void**)&fnSetSecurityDescriptorDacl = (void*)GetProcAddress(aLib, "SetSecurityDescriptorDacl");
	*(void**)&fnInitializeSecurityDescriptor = (void*)GetProcAddress(aLib, "InitializeSecurityDescriptor");
	*(void**)&fnAllocateAndInitializeSid = (void*)GetProcAddress(aLib, "AllocateAndInitializeSid");
	*(void**)&fnSetEntriesInAcl = (void*)GetProcAddress(aLib, "SetEntriesInAclA");
	*(void**)&fnFreeSid = (void*)GetProcAddress(aLib, "FreeSid");

	if (!(fnSetFileSecurity && fnSetSecurityDescriptorDacl && fnInitializeSecurityDescriptor && fnAllocateAndInitializeSid && fnSetEntriesInAcl && fnFreeSid))
	{
		FreeLibrary(aLib);
		return false;
	}


	PSID pEveryoneSID = NULL;
	SID_IDENTIFIER_AUTHORITY SIDAuthWorld = SECURITY_WORLD_SID_AUTHORITY;
	bool result = false;

	                                                  
	if (fnAllocateAndInitializeSid(&SIDAuthWorld, 1,
		SECURITY_WORLD_RID,
		0, 0, 0, 0, 0, 0, 0,
		&pEveryoneSID))
	{
		EXPLICIT_ACCESS ea;

		                                                      
		                                                      
		ZeroMemory(&ea, sizeof(EXPLICIT_ACCESS));
		ea.grfAccessPermissions = STANDARD_RIGHTS_ALL | SPECIFIC_RIGHTS_ALL;
		ea.grfAccessMode = SET_ACCESS;
		ea.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
		ea.Trustee.TrusteeForm = TRUSTEE_IS_SID;
		ea.Trustee.TrusteeType = TRUSTEE_IS_WELL_KNOWN_GROUP;
		ea.Trustee.ptstrName = (LPTSTR)pEveryoneSID;

		                                               
		PACL pACL = NULL;
		if (fnSetEntriesInAcl(1, &ea, NULL, &pACL) == ERROR_SUCCESS)
		{
			                                      
			PSECURITY_DESCRIPTOR pSD = (PSECURITY_DESCRIPTOR) new char[SECURITY_DESCRIPTOR_MIN_LENGTH];

			if (fnInitializeSecurityDescriptor(pSD, SECURITY_DESCRIPTOR_REVISION))
			{
				                                           
				if (fnSetSecurityDescriptorDacl(pSD,
					TRUE,                            
					pACL,
					FALSE))                         
				{
					if (fnSetFileSecurity(theFileName.c_str(), DACL_SECURITY_INFORMATION, pSD))
						result = true;
				}
			}
		}
	}

	FreeLibrary(aLib);
	return result;
}
#else
bool Sexier::AllowAllAccess(const std::string& name) { auto path = PvzLinuxFS::Resolve(name); return !path.empty() && access(path.c_str(), R_OK | W_OK) == 0; }
#endif

#ifdef _WIN32
bool Sexier::Deltree(const std::string& thePath)
{
	bool success = true;

	std::string aSourceDir = thePath;

	if (aSourceDir.length() < 2)
		return false;

	if ((aSourceDir[aSourceDir.length() - 1] != '\\') ||
		(aSourceDir[aSourceDir.length() - 1] != '/'))
		aSourceDir += "\\";

	WIN32_FIND_DATAA aFindData;

	HANDLE aFindHandle = FindFirstFileA((aSourceDir + "*.*").c_str(), &aFindData);
	if (aFindHandle == INVALID_HANDLE_VALUE)
		return false;

	do
	{
		if ((aFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
		{
			if ((strcmp(aFindData.cFileName, ".") != 0) &&
				(strcmp(aFindData.cFileName, "..") != 0))
			{
				                       
				if (!Deltree(aSourceDir + aFindData.cFileName))
					success = false;
			}
		}
		else
		{
			std::string aFullName = aSourceDir + aFindData.cFileName;
			if (!DeleteFileA(aFullName.c_str()))
				success = false;
		}
	} while (FindNextFileA(aFindHandle, &aFindData));
	FindClose(aFindHandle);

	if (rmdir(thePath.c_str()) == 0)
		success = false;

	return success;
}
#else
bool Sexier::Deltree(const std::string& name) {
    if (name.empty()) return false;
    auto path = PvzLinuxFS::Resolve(name);
    std::error_code ec;
    if (path.empty() || !std::filesystem::is_directory(std::filesystem::symlink_status(path, ec))) return false;
    auto absolute = std::filesystem::canonical(path, ec);
    if (ec || absolute == absolute.root_path() || absolute == std::filesystem::current_path(ec) || ec) return false;
    return std::filesystem::remove_all(path, ec) > 0 && !ec;
}
#endif

#ifdef _WIN32
bool Sexier::FileExists(const std::string& theFileName)
{
	WIN32_FIND_DATAA aFindData;

	HANDLE aFindHandle = FindFirstFileA(theFileName.c_str(), &aFindData);
	if (aFindHandle == INVALID_HANDLE_VALUE)
		return false;

	FindClose(aFindHandle);
	return true;
}
#else
bool Sexier::FileExists(const std::string& name) { if (name.empty()) return false; auto path = PvzLinuxFS::Resolve(name); std::error_code ec; return !path.empty() && std::filesystem::exists(path, ec); }
#endif

#ifdef _WIN32
void Sexier::MkDir(const std::string& theDir)
{
	std::string aPath = theDir;

	int aCurPos = 0;
	for (;;)
	{
		int aSlashPos = aPath.find_first_of("\\/", aCurPos);
		if (aSlashPos == -1)
		{
			_mkdir(aPath.c_str());
			break;
		}

		aCurPos = aSlashPos + 1;

		std::string aCurPath = aPath.substr(0, aSlashPos);
		_mkdir(aCurPath.c_str());
	}
}
#else
void Sexier::MkDir(const std::string& name) { if (name.empty()) return; auto path = PvzLinuxFS::Resolve(name); std::error_code ec; if (!path.empty()) std::filesystem::create_directories(path, ec); }
#endif

std::string Sexier::GetFileName(const std::string& thePath, bool noExtension)
{
	int aLastSlash = std::max((int)thePath.rfind('\\'), (int)thePath.rfind('/'));

	if (noExtension)
	{
		int aLastDot = (int)thePath.rfind('.');
		if (aLastDot > aLastSlash)
			return thePath.substr(aLastSlash + 1, aLastDot - aLastSlash - 1);
	}

	if (aLastSlash == -1)
		return thePath;
	else
		return thePath.substr(aLastSlash + 1);
}

SexierString Sexier::GetFileDir(const SexierString& thePath, bool withSlash)
{
	int aLastSlash = std::max((int)thePath.rfind(_S('\\')), (int)thePath.rfind(_S('/')));

	if (aLastSlash == -1)
		return _S("");
	else
	{
		if (withSlash)
			return thePath.substr(0, aLastSlash + 1);
		else
			return thePath.substr(0, aLastSlash);
	}
}

std::string Sexier::RemoveTrailingSlash(const std::string& theDirectory)
{
	int aLen = theDirectory.length();

	if ((aLen > 0) && ((theDirectory[aLen - 1] == '\\') || (theDirectory[aLen - 1] == '/')))
		return theDirectory.substr(0, aLen - 1);
	else
		return theDirectory;
}

std::string	Sexier::AddTrailingSlash(const std::string& theDirectory, bool backSlash)
{
	if (!theDirectory.empty())
	{
		char aChar = theDirectory[theDirectory.length() - 1];
		if (aChar != '\\' && aChar != '/')
			return theDirectory + (backSlash ? '\\' : '/');
		else
			return theDirectory;
	}
	else
		return "";
}


#ifdef _WIN32
time_t Sexier::GetFileDate(const std::string& theFileName)
{
	time_t aFileDate = 0;

	WIN32_FIND_DATAA aFindData;
	HANDLE aFindHandle = ::FindFirstFileA(theFileName.c_str(), &aFindData);

	if (aFindHandle != INVALID_HANDLE_VALUE)
	{
		FILETIME aFileTime = aFindData.ftLastWriteTime;

		                                                    

		LONGLONG ll = (__int64)aFileTime.dwHighDateTime << 32;
		ll = ll + aFileTime.dwLowDateTime - 116444736000000000;
		aFileDate = (time_t)(ll / 10000000);

		FindClose(aFindHandle);
	}

	return aFileDate;
}
#else
time_t Sexier::GetFileDate(const std::string& name) { auto path = PvzLinuxFS::Resolve(name); struct stat st{}; return !name.empty() && !path.empty() && ::stat(path.c_str(), &st) == 0 ? st.st_mtime : 0; }
#endif

#ifdef _WIN32
std::string Sexier::vformat(const char* fmt, va_list argPtr)
{
	                                    
	const int maxSize = 1000000;

	                                             
	                                              
	                        
	const int bufSize = 161;
	char stackBuffer[bufSize];

	int attemptedSize = bufSize - 1;

	int numChars = 0;
#ifdef _WIN32
	numChars = _vsnprintf(stackBuffer, attemptedSize, fmt, argPtr);
#else
	numChars = vsnprintf(stackBuffer, attemptedSize, fmt, argPtr);
#endif

	                                           

	if ((numChars >= 0) && (numChars <= attemptedSize))
	{
		                                                
		stackBuffer[numChars] = '\0';

		                           
		return std::string(stackBuffer);
	}

	                    
	char* heapBuffer = NULL;

	while (((numChars == -1) || (numChars > attemptedSize)) &&
		(attemptedSize < maxSize))
	{
		                    
		attemptedSize *= 2;
		heapBuffer = (char*)realloc(heapBuffer, (attemptedSize + 1));
#ifdef _WIN32
		numChars = _vsnprintf(heapBuffer, attemptedSize, fmt, argPtr);
#else
		numChars = vsnprintf(heapBuffer, attemptedSize, fmt, argPtr);
#endif
	}

	heapBuffer[numChars] = 0;

	std::string result = std::string(heapBuffer);

	free(heapBuffer);
	return result;
}
#else
std::string Sexier::vformat(const char* fmt, va_list argPtr)
{
    for (size_t size = 256; size <= 1048576; size *= 2) {
        std::vector<char> buffer(size);
        va_list copy;
        va_copy(copy, argPtr);
        int count = std::vsnprintf(buffer.data(), buffer.size(), fmt, copy);
        va_end(copy);
        if (count >= 0 && static_cast<size_t>(count) < buffer.size())
            return std::string(buffer.data(), count);
    }
    return {};
}
#endif

                                                              
std::string Sexier::StrFormat(const char* fmt ...)
{
	va_list argList;
	va_start(argList, fmt);
	std::string result = vformat(fmt, argList);
	va_end(argList);

	return result;
}

#ifdef _WIN32
std::wstring Sexier::vformat(const wchar_t* fmt, va_list argPtr)
{
	                                    
	const int maxSize = 1000000;

	                                             
	                                              
	                        
	const int bufSize = 161;
	wchar_t stackBuffer[bufSize];

	int attemptedSize = bufSize - 1;

	int numChars = 0;
#ifdef _WIN32
	numChars = _vsnwprintf(stackBuffer, attemptedSize, fmt, argPtr);
#else
	numChars = vsnwprintf(stackBuffer, attemptedSize, fmt, argPtr);
#endif

	                                           

	if ((numChars >= 0) && (numChars <= attemptedSize))
	{
		                                                
		stackBuffer[numChars] = '\0';

		                           
		return std::wstring(stackBuffer);
	}

	                    
	wchar_t* heapBuffer = NULL;

	while (((numChars == -1) || (numChars > attemptedSize)) &&
		(attemptedSize < maxSize))
	{
		                    
		attemptedSize *= 2;
		heapBuffer = (wchar_t*)realloc(heapBuffer, (attemptedSize + 1));
#ifdef _WIN32
		numChars = _vsnwprintf(heapBuffer, attemptedSize, fmt, argPtr);
#else
		numChars = vsnwprintf(heapBuffer, attemptedSize, fmt, argPtr);
#endif
	}

	heapBuffer[numChars] = 0;

	std::wstring result = std::wstring(heapBuffer);

	free(heapBuffer);

	return result;
}
#else
std::wstring Sexier::vformat(const wchar_t* fmt, va_list argPtr)
{
    for (size_t size = 256; size <= 1048576; size *= 2) {
        std::vector<wchar_t> buffer(size);
        va_list copy;
        va_copy(copy, argPtr);
        int count = std::vswprintf(buffer.data(), buffer.size(), fmt, copy);
        va_end(copy);
        if (count >= 0 && static_cast<size_t>(count) < buffer.size())
            return std::wstring(buffer.data(), count);
    }
    return {};
}
#endif

                                                              
std::wstring Sexier::StrFormat(const wchar_t* fmt ...)
{
	va_list argList;
	va_start(argList, fmt);
	std::wstring result = vformat(fmt, argList);
	va_end(argList);

	return result;
}

std::string Sexier::Evaluate(const std::string& theString, const DefinesMap& theDefinesMap)
{
	std::string anEvaluatedString = theString;

	for (;;)
	{
		int aPercentPos = anEvaluatedString.find('%');

		if (aPercentPos == std::string::npos)
			break;

		int aSecondPercentPos = anEvaluatedString.find('%', aPercentPos + 1);
		if (aSecondPercentPos == std::string::npos)
			break;

		std::string aName = anEvaluatedString.substr(aPercentPos + 1, aSecondPercentPos - aPercentPos - 1);

		std::string aValue;
		DefinesMap::const_iterator anItr = theDefinesMap.find(aName);
		if (anItr != theDefinesMap.end())
			aValue = anItr->second;
		else
			aValue = "";

		anEvaluatedString.erase(anEvaluatedString.begin() + aPercentPos, anEvaluatedString.begin() + aSecondPercentPos + 1);
		anEvaluatedString.insert(anEvaluatedString.begin() + aPercentPos, aValue.begin(), aValue.begin() + aValue.length());
	}

	return anEvaluatedString;
}

std::string Sexier::XMLDecodeString(const std::string& theString)
{
	std::string aNewString;

	int aUTF8Len = 0;
	int aUTF8CurVal = 0;

	for (ulong i = 0; i < theString.length(); i++)
	{
		char c = theString[i];

		if (c == '&')
		{
			int aSemiPos = theString.find(';', i);

			if (aSemiPos != -1)
			{
				std::string anEntName = theString.substr(i + 1, aSemiPos - i - 1);
				i = aSemiPos;

				if (anEntName == "lt")
					c = '<';
				else if (anEntName == "amp")
					c = '&';
				else if (anEntName == "gt")
					c = '>';
				else if (anEntName == "quot")
					c = '"';
				else if (anEntName == "apos")
					c = '\'';
				else if (anEntName == "nbsp")
					c = ' ';
				else if (anEntName == "cr")
					c = '\n';
			}
		}

		aNewString += c;
	}

	return aNewString;
}

std::wstring Sexier::XMLDecodeString(const std::wstring& theString)
{
	std::wstring aNewString;

	int aUTF8Len = 0;
	int aUTF8CurVal = 0;

	for (ulong i = 0; i < theString.length(); i++)
	{
		wchar_t c = theString[i];

		if (c == L'&')
		{
			int aSemiPos = theString.find(L';', i);

			if (aSemiPos != -1)
			{
				std::wstring anEntName = theString.substr(i + 1, aSemiPos - i - 1);
				i = aSemiPos;

				if (anEntName == L"lt")
					c = L'<';
				else if (anEntName == L"amp")
					c = L'&';
				else if (anEntName == L"gt")
					c = L'>';
				else if (anEntName == L"quot")
					c = L'"';
				else if (anEntName == L"apos")
					c = L'\'';
				else if (anEntName == L"nbsp")
					c = L' ';
				else if (anEntName == L"cr")
					c = L'\n';
			}
		}

		aNewString += c;
	}

	return aNewString;
}


std::string Sexier::XMLEncodeString(const std::string& theString)
{
	std::string aNewString;

	bool hasSpace = false;

	for (ulong i = 0; i < theString.length(); i++)
	{
		char c = theString[i];

		if (c == ' ')
		{
			if (hasSpace)
			{
				aNewString += "&nbsp;";
				continue;
			}

			hasSpace = true;
		}
		else
			hasSpace = false;

		                        
   
                    
                                                   
                                            
   
        
		{
			switch (c)
			{
			case '<':
				aNewString += "&lt;";
				break;
			case '&':
				aNewString += "&amp;";
				break;
			case '>':
				aNewString += "&gt;";
				break;
			case '"':
				aNewString += "&quot;";
				break;
			case '\'':
				aNewString += "&apos;";
				break;
			case '\n':
				aNewString += "&cr;";
				break;
			default:
				aNewString += c;
				break;
			}
		}
	}

	return aNewString;
}

std::wstring Sexier::XMLEncodeString(const std::wstring& theString)
{
	std::wstring aNewString;

	bool hasSpace = false;

	for (ulong i = 0; i < theString.length(); i++)
	{
		wchar_t c = theString[i];

		if (c == ' ')
		{
			if (hasSpace)
			{
				aNewString += L"&nbsp;";
				continue;
			}

			hasSpace = true;
		}
		else
			hasSpace = false;

		                        
   
                    
                                                   
                                            
   
        
		{
			switch (c)
			{
			case L'<':
				aNewString += L"&lt;";
				break;
			case L'&':
				aNewString += L"&amp;";
				break;
			case L'>':
				aNewString += L"&gt;";
				break;
			case L'"':
				aNewString += L"&quot;";
				break;
			case L'\'':
				aNewString += L"&apos;";
				break;
			case L'\n':
				aNewString += L"&cr;";
				break;
			default:
				aNewString += c;
				break;
			}
		}
	}

	return aNewString;
}

std::string Sexier::Upper(const std::string& _data)
{
	std::string s = _data;
	std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::toupper(c); });
	return s;
}

std::wstring Sexier::Upper(const std::wstring& _data)
{
	std::wstring s = _data;
	std::transform(s.begin(), s.end(), s.begin(), towupper);
	return s;
}

std::string Sexier::Lower(const std::string& _data)
{
	std::string s = _data;
	std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::tolower(c); });
	return s;
}

std::wstring Sexier::Lower(const std::wstring& _data)
{
	std::wstring s = _data;
	std::transform(s.begin(), s.end(), s.begin(), towlower);
	return s;
}

                                                                               
                                                                               
int Sexier::StrFindNoCase(const char* theStr, const char* theFind)
{
	int p1, p2;
	int cp = 0;
	const int len1 = (int)strlen(theStr);
	const int len2 = (int)strlen(theFind);
	while (cp < len1)
	{
		p1 = cp;
		p2 = 0;
		while (p1 < len1 && p2 < len2)
		{
			if (tolower(theStr[p1]) != tolower(theFind[p2]))
				break;

			p1++; p2++;
		}
		if (p2 == len2)
			return p1 - len2;

		cp++;
	}

	return -1;
}

                                                                               
                                                                               
bool Sexier::StrPrefixNoCase(const char* theStr, const char* thePrefix, int maxLength)
{
	int i;
	char c1 = 0, c2 = 0;
	for (i = 0; i < maxLength; i++)
	{
		c1 = tolower(*theStr++);
		c2 = tolower(*thePrefix++);

		if (c1 == 0 || c2 == 0)
			break;

		if (c1 != c2)
			return false;
	}

	return c2 == 0 || i == maxLength;
}

void Sexier::SMemR(void*& _Src, void* _Dst, size_t _Size)
{
	memcpy(_Dst, _Src, _Size);
	_Src = (void*)((size_t)_Src + _Size);
}

void Sexier::SMemRStr(void*& _Src, std::string& theString)
{
	size_t aStrLen;
	SMemR(_Src, &aStrLen, sizeof(aStrLen));
	theString.resize(aStrLen);
	SMemR(_Src, (void*)theString.c_str(), aStrLen);
}

void Sexier::SMemW(void*& _Dst, const void* _Src, size_t _Size)
{
	memcpy(_Dst, _Src, _Size);
	_Dst = (void*)((uintptr_t)_Dst + _Size);
}

void Sexier::SMemWStr(void*& _Dst, const std::string& theString)
{
	size_t aStrLen = theString.size();
	SMemW(_Dst, &aStrLen, sizeof(aStrLen));
	SMemW(_Dst, theString.c_str(), aStrLen);
}
