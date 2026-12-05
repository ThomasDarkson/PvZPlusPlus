#include "PakInterface.h"
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <climits>
#include <fstream>
#include <set>
#include <strings.h>
#endif
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <cctype>

typedef unsigned char uchar;
typedef unsigned short ushort;
#ifndef _WIN32
PakInterfaceBase* gPakInterfaceInstance = nullptr;
namespace {
thread_local PvzLinuxFS::ReadDirectoryIndex* startupReadIndex = nullptr;
}
PvzLinuxFS::StartupReadScope::StartupReadScope() : previous(startupReadIndex) {
    startupReadIndex = &index;
}
PvzLinuxFS::StartupReadScope::~StartupReadScope() {
    startupReadIndex = previous;
}
#endif

enum
{
	FILEFLAGS_END = 0x80
};

PakInterface* gPakInterface = new PakInterface();

static std::string PakStringToUpper(const std::string& theString)
{
	std::string aString;

	for (unsigned i = 0; i < theString.length(); i++)
		aString += static_cast<char>(std::toupper(static_cast<unsigned char>(theString[i])));

	return aString;
}

PakInterface::PakInterface()
{
	if (GetPakPtr() == NULL)
		*gPakInterfaceP = this;
}

PakInterface::~PakInterface()
{
#ifndef _WIN32
    if (gPakInterfaceInstance == this) gPakInterfaceInstance = nullptr;
#endif
}

#ifndef _WIN32
namespace {
std::string PakKey(const std::string& filename)
{
    namespace fs = std::filesystem;
    fs::path path(PvzLinuxFS::Slashes(filename));
    if (path.is_absolute()) {
        std::error_code ec;
        auto cwd = fs::current_path(ec);
        if (!ec) path = path.lexically_relative(cwd);
    }
    auto key = path.lexically_normal().generic_string();
    std::replace(key.begin(), key.end(), '/', '\\');
    return PakStringToUpper(key);
}
}
#endif
#ifdef _WIN32
static void FixFileName(const char* theFileName, char* theUpperName);
#endif
bool PakInterface::AddPakFile(const std::string& theFileName)
{
#ifdef _WIN32
	HANDLE aFileHandle = CreateFile(theFileName.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

	if (aFileHandle == INVALID_HANDLE_VALUE)
		return false;

	int aFileSize = GetFileSize(aFileHandle, 0);

	HANDLE aFileMapping = CreateFileMapping(aFileHandle, NULL, PAGE_READONLY, 0, aFileSize, NULL);
	if (aFileMapping == NULL)
	{
		CloseHandle(aFileHandle);
		return false;
	}

	void* aPtr = MapViewOfFile(aFileMapping, FILE_MAP_READ, 0, 0, aFileSize);
	if (aPtr == NULL)
	{
		CloseHandle(aFileMapping);
		CloseHandle(aFileHandle);
		return false;
	}

	mPakCollectionList.push_back(PakCollection());
	PakCollection* aPakCollection = &mPakCollectionList.back();

	aPakCollection->mFileHandle = aFileHandle;
	aPakCollection->mMappingHandle = aFileMapping;
	aPakCollection->mDataPtr = aPtr;
	
	char aPakKeyBuf[1024];
	FixFileName(theFileName.c_str(), aPakKeyBuf);
	const std::string aPakKey(aPakKeyBuf);

	PakRecordMap::iterator aRecordItr = mPakRecordMap.insert(PakRecordMap::value_type(aPakKey, PakRecord())).first;
	PakRecord* aPakRecord = &(aRecordItr->second);
	aPakRecord->mCollection = aPakCollection;
	aPakRecord->mFileName = theFileName;
	aPakRecord->mStartPos = 0;
	aPakRecord->mSize = aFileSize;
	
	PFILE* aFP = FOpen(theFileName.c_str(), "rb");
	if (aFP == NULL)
		return false;

	std::uint32_t aMagic = 0;
	FRead(&aMagic, sizeof(std::uint32_t), 1, aFP);
	if (aMagic != 0xBAC04AC0)
	{
		FClose(aFP);
		return false;
	}

	std::uint32_t aVersion = 0;
	FRead(&aVersion, sizeof(std::uint32_t), 1, aFP);
	if (aVersion > 0)
	{
		FClose(aFP);
		return false;
	}

	int aPos = 0;

	for (;;)
	{
		uchar aFlags = 0;
		int aCount = FRead(&aFlags, 1, 1, aFP);
		if ((aFlags & FILEFLAGS_END) || (aCount == 0))
			break;

		uchar aNameWidth = 0;
		char aName[256];
		FRead(&aNameWidth, 1, 1, aFP);
		FRead(aName, 1, aNameWidth, aFP);
		aName[aNameWidth] = 0;

		int aSrcSize = 0;
		FRead(&aSrcSize, sizeof(int), 1, aFP);
		FILETIME aFileTime;
		FRead(&aFileTime, sizeof(FILETIME), 1, aFP);

		PakRecordMap::iterator aRecordItr = mPakRecordMap.insert(PakRecordMap::value_type(PakStringToUpper(aName), PakRecord())).first;
		PakRecord* aPakRecord = &(aRecordItr->second);
		aPakRecord->mCollection = aPakCollection;
		aPakRecord->mFileName = aName;
		aPakRecord->mStartPos = aPos;
		aPakRecord->mSize = aSrcSize;
		aPakRecord->mFileTime = aFileTime;

		aPos += aSrcSize;
	}

	int anOffset = FTell(aFP);

	                      
	aRecordItr = mPakRecordMap.begin();
	while (aRecordItr != mPakRecordMap.end())
	{
		PakRecord* aPakRecord = &(aRecordItr->second);
		if (aPakRecord->mCollection == aPakCollection)
			aPakRecord->mStartPos += anOffset;
		++aRecordItr;
	}

	FClose(aFP);

	return true;
#else
    auto path = PvzLinuxFS::Resolve(theFileName);
    if (path.empty()) return false;
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    const auto length = input.tellg();
    if (!input || length < 9 || length > INT_MAX) return false;
    std::vector<unsigned char> bytes(static_cast<std::size_t>(length));
    input.seekg(0);
    if (!input.read(reinterpret_cast<char*>(bytes.data()), length)) return false;
    std::size_t pos = 0;
    auto read8 = [&](unsigned char& value) {
        if (pos >= bytes.size()) return false;
        value = bytes[pos++] ^ 0xF7; return true;
    };
    auto read32 = [&](std::uint32_t& value) {
        value = 0;
        for (unsigned shift = 0; shift < 32; shift += 8) {
            unsigned char byte;
            if (!read8(byte)) return false;
            value |= static_cast<std::uint32_t>(byte) << shift;
        }
        return true;
    };
    std::uint32_t magic, version;
    if (!read32(magic) || magic != 0xBAC04AC0 || !read32(version) || version != 0) return false;
    PakRecordMap records;
    std::size_t payloadSize = 0;
    for (;;) {
        unsigned char flags, nameSize;
        if (!read8(flags)) return false;
        if (flags == FILEFLAGS_END) break;
        if (flags != 0 || !read8(nameSize) || !nameSize) return false;
        std::string name;
        for (unsigned i = 0; i < nameSize; ++i) {
            unsigned char byte;
            if (!read8(byte) || !byte) return false;
            name += static_cast<char>(byte);
        }
        std::uint32_t size, low, high;
        if (!read32(size) || !read32(low) || !read32(high) || size > bytes.size() - payloadSize) return false;
        auto key = PakKey(name);
        if (!records.emplace(key, PakRecord{nullptr, name, {low, high}, static_cast<int>(payloadSize), static_cast<int>(size)}).second)
            return false;
        payloadSize += size;
    }
    if (payloadSize > bytes.size() - pos) return false;
    mPakCollectionList.emplace_back();
    auto& collection = mPakCollectionList.back();
    collection.mBytes = std::move(bytes);
    collection.mDataPtr = collection.mBytes.data();
    for (auto& [key, record] : records) {
        record.mCollection = &collection;
        record.mStartPos += static_cast<int>(pos);
        mPakRecordMap.insert_or_assign(key, std::move(record));
    }
    return true;
#endif
}

          
#ifdef _WIN32
static void FixFileName(const char* theFileName, char* theUpperName)
{
	                                                      
	if ((theFileName[0] != 0) && (theFileName[1] == ':'))
	{
		char aDir[256];
		getcwd(aDir, 256);                             
		int aLen = strlen(aDir);
		aDir[aLen++] = '\\';
		aDir[aLen] = 0;

		                                                       
		if (strnicmp(aDir, theFileName, aLen) == 0)
			theFileName += aLen;                                                                                
	}

	bool lastSlash = false;
	const char* aSrc = theFileName;
	char* aDest = theUpperName;

	for (;;)
	{
		char c = *(aSrc++);

		if ((c == '\\') || (c == '/'))
		{
			                                                                     
			if (!lastSlash)
				*(aDest++) = '\\';
			lastSlash = true;
		}
		else if ((c == '.') && (lastSlash) && (*aSrc == '.'))
		{
			                               
			aDest--;
			while ((aDest > theUpperName + 1) && (*(aDest-1) != '\\'))                             
				--aDest;
			aSrc++;
			                                                           
		}
		else
		{
			*(aDest++) = toupper((uchar) c);
			if (c == 0)
				break;
			lastSlash = false;				
		}
	}
}

          
#endif
PFILE* PakInterface::FOpen(const char* theFileName, const char* anAccess)
{
	if (anAccess && (std::strcmp(anAccess, "r") == 0 || std::strcmp(anAccess, "rb") == 0 || std::strcmp(anAccess, "rt") == 0))
	{
		#ifdef _WIN32
		char anUpperName[256];
		FixFileName(theFileName, anUpperName);
#else
		const auto anUpperName = PakKey(theFileName);
#endif
		
		PakRecordMap::iterator anItr = mPakRecordMap.find(anUpperName);
		if (anItr != mPakRecordMap.end())
		{			
			PFILE* aPFP = new PFILE;
			aPFP->mRecord = &anItr->second;
			aPFP->mPos = 0;
			aPFP->mFP = NULL;
			return aPFP;
		}
	}

	#ifdef _WIN32
	FILE* aFP = fopen(theFileName, anAccess);
#else
	const bool readOnly = anAccess && (std::strcmp(anAccess, "r") == 0 ||
        std::strcmp(anAccess, "rb") == 0 || std::strcmp(anAccess, "rt") == 0);
	FILE* aFP = PvzLinuxFS::Open(theFileName, anAccess, readOnly ? startupReadIndex : nullptr);
#endif
	if (aFP == NULL)
		return NULL;
	PFILE* aPFP = new PFILE;
	aPFP->mRecord = NULL;
	aPFP->mPos = 0;
	aPFP->mFP = aFP;
	return aPFP;
}

          
int PakInterface::FClose(PFILE* theFile)
{
	if (theFile->mRecord == NULL)
		fclose(theFile->mFP);
	delete theFile;
	return 0;
}

          
int PakInterface::FSeek(PFILE* theFile, long theOffset, int theOrigin)
{
	if (theFile->mRecord != NULL)
	{
		#ifdef _WIN32
        if (theOrigin == SEEK_SET) theFile->mPos = theOffset;
        else if (theOrigin == SEEK_END) theFile->mPos = theFile->mRecord->mSize - theOffset;
        else if (theOrigin == SEEK_CUR) theFile->mPos += theOffset;
#else
        long base = 0;
        if (theOrigin == SEEK_END) base = theFile->mRecord->mSize;
        else if (theOrigin == SEEK_CUR) base = theFile->mPos;
        else if (theOrigin != SEEK_SET) return -1;
        if (theOffset < -base) theFile->mPos = 0;
        else if (theOffset > theFile->mRecord->mSize - base) theFile->mPos = theFile->mRecord->mSize;
        else theFile->mPos = static_cast<int>(base + theOffset);
#endif

		                                                                          
		theFile->mPos = std::clamp(theFile->mPos, 0, theFile->mRecord->mSize);
		return 0;
	}
	else
		return fseek(theFile->mFP, theOffset, theOrigin);
}

          
int PakInterface::FTell(PFILE* theFile)
{
	if (theFile->mRecord != NULL)
		return theFile->mPos;
	else
		return ftell(theFile->mFP);	
}

          
size_t PakInterface::FRead(void* thePtr, int theElemSize, int theCount, PFILE* theFile)
{
	if (theFile->mRecord != NULL)
	{
		                                                                                    
		if (theElemSize <= 0 || theCount <= 0) return 0;
        const auto requested = static_cast<std::int64_t>(theElemSize) * theCount;
        int aSizeBytes = static_cast<int>(std::min<std::int64_t>(requested, theFile->mRecord->mSize - theFile->mPos));

		                                                        
		uchar* src = (uchar*) theFile->mRecord->mCollection->mDataPtr + theFile->mRecord->mStartPos + theFile->mPos;
		uchar* dest = (uchar*) thePtr;
		for (int i = 0; i < aSizeBytes; i++)
			*(dest++) = (*src++) ^ 0xF7;             
		theFile->mPos += aSizeBytes;                                                        
		return aSizeBytes / theElemSize;                                
	}
	
	return fread(thePtr, theElemSize, theCount, theFile->mFP);	
}

int PakInterface::FGetC(PFILE* theFile)
{
	if (theFile->mRecord != NULL)
	{
		for (;;)
		{
			if (theFile->mPos >= theFile->mRecord->mSize)
				return EOF;		
			char aChar = *((char*) theFile->mRecord->mCollection->mDataPtr + theFile->mRecord->mStartPos + theFile->mPos++) ^ 0xF7;
			if (aChar != '\r')
				return (uchar) aChar;
		}
	}

	return fgetc(theFile->mFP);
}

int PakInterface::UnGetC(int theChar, PFILE* theFile)
{
	if (theFile->mRecord != NULL)
	{
		                                                                         
		theFile->mPos = (std::max)(theFile->mPos - 1, 0);
		return theChar;
	}

	return ungetc(theChar, theFile->mFP);
}

char* PakInterface::FGetS(char* thePtr, int theSize, PFILE* theFile)
{
	if (theFile->mRecord != NULL)
	{
		if (theSize <= 0) return nullptr;
		int anIdx = 0;
		while (anIdx < theSize - 1)
		{
			if (theFile->mPos >= theFile->mRecord->mSize)
			{
				if (anIdx == 0)
					return NULL;
				break;
			}
			char aChar = *((char*) theFile->mRecord->mCollection->mDataPtr + theFile->mRecord->mStartPos + theFile->mPos++) ^ 0xF7;
			if (aChar != '\r')
				thePtr[anIdx++] = aChar;
			if (aChar == '\n')
				break;
		}
		thePtr[anIdx] = 0;
		return thePtr;
	}

	return fgets(thePtr, theSize, theFile->mFP);
}

int PakInterface::FEof(PFILE* theFile)
{
	if (theFile->mRecord != NULL)
		return theFile->mPos >= theFile->mRecord->mSize;
	else
		return feof(theFile->mFP);
}

#ifdef _WIN32
bool PakInterface::PFindNext(PFindData* theFindData, LPWIN32_FIND_DATA lpFindFileData)
{
	PakRecordMap::iterator anItr;
	if (theFindData->mLastFind.size() == 0)
		anItr = mPakRecordMap.begin();
	else
	{
		anItr = mPakRecordMap.find(theFindData->mLastFind);
		if (anItr != mPakRecordMap.end())
			anItr++;
	}

	while (anItr != mPakRecordMap.end())
	{
		const char* aFileName = anItr->first.c_str();
		PakRecord* aPakRecord = &anItr->second;

		int aStarPos = (int) theFindData->mFindCriteria.find('*');
		if (aStarPos != -1)
		{
			if (strncmp(theFindData->mFindCriteria.c_str(), aFileName, aStarPos) == 0)
			{				
				                     
				const char* anEndData = theFindData->mFindCriteria.c_str() + aStarPos + 1;
				if ((*anEndData == 0) || (strcmp(anEndData, ".*") == 0) ||								
					(strcmp(theFindData->mFindCriteria.c_str() + aStarPos + 1, 
					aFileName + strlen(aFileName) - (theFindData->mFindCriteria.length() - aStarPos) + 1) == 0))
				{
					                                
					memset(lpFindFileData, 0, sizeof(lpFindFileData));
					
					int aLastSlashPos = (int) anItr->second.mFileName.rfind('\\');
					if (aLastSlashPos == -1)
						strcpy(lpFindFileData->cFileName, anItr->second.mFileName.c_str());
					else
						strcpy(lpFindFileData->cFileName, anItr->second.mFileName.c_str() + aLastSlashPos + 1);

					const char* aEndStr = aFileName + strlen(aFileName) - (theFindData->mFindCriteria.length() - aStarPos) + 1;
					if (strchr(aEndStr, '\\') != NULL)
						lpFindFileData->dwFileAttributes |= FILE_ATTRIBUTE_DIRECTORY;

					lpFindFileData->nFileSizeLow = aPakRecord->mSize;
					lpFindFileData->ftCreationTime = aPakRecord->mFileTime;
					lpFindFileData->ftLastWriteTime = aPakRecord->mFileTime;
					lpFindFileData->ftLastAccessTime = aPakRecord->mFileTime;
					theFindData->mLastFind = aFileName;

					return true;
				}
			}
		}

		++anItr;
	}

	return false;
}

HANDLE PakInterface::FindFirstFile(LPCTSTR lpFileName, LPWIN32_FIND_DATA lpFindFileData)
{
	PFindData* aFindData = new PFindData;

	char anUpperName[256];
	FixFileName(lpFileName, anUpperName);
	aFindData->mFindCriteria = anUpperName;
	aFindData->mWHandle = INVALID_HANDLE_VALUE;

	if (PFindNext(aFindData, lpFindFileData))
		return (HANDLE) aFindData;

	aFindData->mWHandle = ::FindFirstFile(aFindData->mFindCriteria.c_str(), lpFindFileData);
	if (aFindData->mWHandle != INVALID_HANDLE_VALUE)
		return (HANDLE) aFindData;

	delete aFindData;
	return INVALID_HANDLE_VALUE;
}

BOOL PakInterface::FindNextFile(HANDLE hFindFile, LPWIN32_FIND_DATA lpFindFileData)
{
	PFindData* aFindData = (PFindData*) hFindFile;

	if (aFindData->mWHandle == INVALID_HANDLE_VALUE)
	{
		if (PFindNext(aFindData, lpFindFileData))
			return TRUE;

		aFindData->mWHandle = ::FindFirstFile(aFindData->mFindCriteria.c_str(), lpFindFileData);
		return (aFindData->mWHandle != INVALID_HANDLE_VALUE);			
	}
	
	return ::FindNextFile(aFindData->mWHandle, lpFindFileData);
}

BOOL PakInterface::FindClose(HANDLE hFindFile)
{
	PFindData* aFindData = (PFindData*) hFindFile;

	if (aFindData->mWHandle != INVALID_HANDLE_VALUE)
		::FindClose(aFindData->mWHandle);

	delete aFindData;
	return TRUE;
}


#else
bool PakInterface::PFindNext(PFindData* find, LPWIN32_FIND_DATA data)
{
    if (!find || !data) return false;
    auto it = find->mLastFind.empty() ? mPakRecordMap.begin() : mPakRecordMap.upper_bound(find->mLastFind);
    const auto pattern = PvzLinuxFS::Slashes(find->mFindCriteria);
    auto query = std::filesystem::path(pattern);
    for (; it != mPakRecordMap.end(); ++it) {
        const auto path = std::filesystem::path(PvzLinuxFS::Slashes(it->first));
        if (path.parent_path() != query.parent_path() || !PvzLinuxFS::Match(query.filename().string(), path.filename().string())) continue;
        const auto& record = it->second;
        auto name = std::filesystem::path(PvzLinuxFS::Slashes(record.mFileName)).filename().string();
        if (name.size() >= sizeof(data->cFileName)) continue;
        *data = {};
        data->dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
        data->nFileSizeLow = record.mSize;
        data->ftCreationTime = data->ftLastAccessTime = data->ftLastWriteTime = record.mFileTime;
        std::memcpy(data->cFileName, name.c_str(), name.size() + 1);
        find->mLastFind = it->first;
        return true;
    }
    return false;
}
HANDLE PakInterface::FindFirstFile(LPCTSTR filename, LPWIN32_FIND_DATA data)
{
    if (!filename || !data) return INVALID_HANDLE_VALUE;
    auto search = std::make_unique<PvzLinuxFS::Search>();
    PFindData state{};
    state.mFindCriteria = PakKey(filename);
    WIN32_FIND_DATA entry{};
    std::set<std::string> names;
    while (PFindNext(&state, &entry)) {
        names.insert(PvzLinuxFS::LowerASCII(entry.cFileName));
        search->entries.push_back(entry);
    }
    PvzLinuxFS::Search disk;
    PvzLinuxFS::AddDiskMatches(disk, filename);
    for (const auto& item : disk.entries) {
        if (names.insert(PvzLinuxFS::LowerASCII(item.cFileName)).second) search->entries.push_back(item);
    }
    if (!PvzLinuxFS::Next(*search, data)) return INVALID_HANDLE_VALUE;
    return search.release();
}
BOOL PakInterface::FindNextFile(HANDLE handle, LPWIN32_FIND_DATA data) { return ::FindNextFileA(handle, data); }
BOOL PakInterface::FindClose(HANDLE handle) { return ::FindClose(handle); }
#endif
