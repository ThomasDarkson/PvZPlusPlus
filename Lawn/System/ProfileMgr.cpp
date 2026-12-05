#include "DataSync.h"
#include "ProfileMgr.h"
#include "PlayerInfo.h"
#include "../../LawnApp.h"
#include "../../SexierAppFramework/Dialog.h"
#include "../../SexierAppFramework/SexierAppBase.h"
#include "../../SexierAppFramework/WidgetManager.h"
#include "../Widget/GameSelector.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

using namespace Sexier;
static int gProfileVersion = 14;

          
PlayerInfo* ProfileMgr::GetAnyProfile()
{
    if (mProfileMap.size() == 0)
        return nullptr;

    PlayerInfo* aPlayerInfo = &mProfileMap.begin()->second;
    aPlayerInfo->LoadDetails();
    aPlayerInfo->mUseSeq = mNextProfileUseSeq++;
    return aPlayerInfo;
}

          
void ProfileMgr::Clear()
{
    mProfileMap.clear();
    mNextProfileId = 1U;
    mNextProfileUseSeq = 1U;
}

          
void ProfileMgr::SyncState(DataSync& theSync)
{
    DataReader* aReader = theSync.GetReader();
    DataWriter* aWriter = theSync.GetWriter();

    int aVersion = gProfileVersion;
    theSync.SyncLong(aVersion);
    theSync.SetVersion(aVersion);
    if (aVersion == gProfileVersion)
    {
        if (aReader)
        {
            mProfileMap.clear();

            int aMaxProfileId = 0;
            int aMaxUseSeq = 0;
            for (int aProfileCount = aReader->ReadShort(); aProfileCount > 0; aProfileCount--)
            {
                PlayerInfo aProfile;
                aProfile.SyncSummary(theSync);

                if (aProfile.mId > aMaxProfileId)
                    aMaxProfileId = aProfile.mId;
                if (aProfile.mUseSeq > aMaxUseSeq)
                    aMaxUseSeq = aProfile.mUseSeq;

                mProfileMap[aProfile.mName] = aProfile;
            }

            mNextProfileId = aMaxProfileId + 1;
            mNextProfileUseSeq = aMaxUseSeq + 1;
        }
        else
        {
            aWriter->WriteShort((short)mProfileMap.size());
            
            for (auto anItr = mProfileMap.begin(); anItr != mProfileMap.end(); anItr++)
                anItr->second.SyncSummary(theSync);
        }
    }
}

          
void ProfileMgr::Load()
{
    Buffer aBuffer;
    SexierString aFileName = GetAppDataFolder() + _S("userdata/users.dat");

    try
    {
        if (gSexierAppBase->ReadBufferFromFile(aFileName, &aBuffer, false))
        {
            DataReader aReader;
            aReader.OpenMemory(aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
            DataSync aSync(aReader);
            SyncState(aSync);
        }
    }
    catch (DataReaderException&)
    {
        Clear();
    }

}

void ProfileMgr::ProcessGotyImport()
{
    if (mGotyImportProcessed)
        return;

    mGotyImportProcessed = true;
#if defined(_WIN32) || defined(__linux__)
    try
    {
        if (ImportGotyProfiles() > 0)
            Save();

        if (gLawnApp && gLawnApp->mPlayerInfo == nullptr && !mGotyDefaultName.empty())
        {
            auto aDefault = mProfileMap.find(mGotyDefaultName);
            if (aDefault != mProfileMap.end())
            {
                PlayerInfo* aInfo = &aDefault->second;
                aInfo->LoadDetails();
                aInfo->mUseSeq = mNextProfileUseSeq++;
                gLawnApp->mPlayerInfo = aInfo;
                gLawnApp->mPlayerLevelRef = aInfo->GetLevel();
                Save();
                gLawnApp->mWidgetManager->MarkAllDirty();
                if (gLawnApp->mGameSelector)
                    gLawnApp->mGameSelector->SyncProfile(true);
            }
        }
    }
    catch (...) {}
#endif
}

#if defined(_WIN32) || defined(__linux__)
namespace
{
    namespace fs = std::filesystem;

    fs::path FindGotySaveFolder()
    {
#ifdef _WIN32
        std::vector<fs::path> aSteamRoots = { "C:\\Program Files (x86)\\Steam" };
        if (const char* aProgramFiles = std::getenv("ProgramFiles(x86)"))
            aSteamRoots.push_back(fs::path(aProgramFiles) / "Steam");
#else
        std::vector<fs::path> aSteamRoots;
        if (const char* aHome = std::getenv("HOME"))
        {
            const fs::path aHomePath(aHome);
            aSteamRoots.push_back(aHomePath / ".steam/steam");
            aSteamRoots.push_back(aHomePath / ".local/share/Steam");
            aSteamRoots.push_back(aHomePath / ".var/app/com.valvesoftware.Steam/.local/share/Steam");
        }
#endif

        fs::path aBest;
        fs::file_time_type aBestTime{};
        std::error_code anError;
        for (const fs::path& aSteam : aSteamRoots)
        {
            for (fs::directory_iterator anItr(aSteam / "userdata", anError), anEnd; !anError && anItr != anEnd; anItr.increment(anError))
            {
                fs::path aRemote = anItr->path() / "3590" / "remote";
                fs::path aSaves = fs::is_directory(aRemote / "userdata", anError) ? aRemote / "userdata" : aRemote;
                fs::path aUsers = aSaves / "users.dat";
                if (!fs::is_regular_file(aUsers, anError))
                    continue;
                fs::file_time_type aTime = fs::last_write_time(aUsers, anError);
                if (aBest.empty() || aTime > aBestTime)
                {
                    aBest = aSaves;
                    aBestTime = aTime;
                }
            }
            anError.clear();
        }
        return aBest;
    }

    std::string LowerName(const std::string& theName)
    {
        std::string aName = theName;
        std::transform(aName.begin(), aName.end(), aName.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return aName;
    }

    bool StartsWith(const std::string& theText, const std::string& thePrefix)
    {
        return theText.compare(0, thePrefix.size(), thePrefix) == 0;
    }
}

static void CopyGotyProfileFiles(const fs::path& theSource, const fs::path& theDestination, int theOldId, int theNewId)
{
    std::error_code anError;
    const std::string aUserFile = "user" + std::to_string(theOldId) + ".dat";
    const std::string aZombatarFile = "zombatar-user" + std::to_string(theOldId) + ".dat";
    const std::string aGamePrefix = "game" + std::to_string(theOldId) + "_";

    for (fs::directory_iterator anItr(theSource, anError), anEnd; !anError && anItr != anEnd; anItr.increment(anError))
    {
        if (!anItr->is_regular_file(anError))
            continue;
        const std::string aFile = anItr->path().filename().string();
        std::string aTarget;
        if (aFile == aUserFile)
            aTarget = "user" + std::to_string(theNewId) + ".dat";
        else if (aFile == aZombatarFile)
            aTarget = "zombatar-user" + std::to_string(theNewId) + ".dat";
        else if (StartsWith(aFile, aGamePrefix))
            aTarget = "game" + std::to_string(theNewId) + "_" + aFile.substr(aGamePrefix.size());
        else
            continue;
        fs::copy_file(anItr->path(), theDestination / aTarget, fs::copy_options::overwrite_existing, anError);
        anError.clear();
    }
}

void ProfileMgr::WriteGotyImportMarker()
{
    if (mGotyMarkerPath.empty())
        return;
    std::ofstream aMarker(mGotyMarkerPath, std::ios::trunc);
    if (!aMarker)
        return;
    for (const std::string& aKey : mGotySeenNames)
        aMarker << aKey << "\n";
}

void ProfileMgr::ShowNextGotyConflict()
{
    if (mGotyPendingNames.empty() || !gLawnApp)
        return;

    const SexierString& aName = mGotyPendingNames.front();
    Dialog* aDialog = gLawnApp->DoDialog(
        DIALOG_MESSAGE, true,
        _S("GOTY save found"),
        StrFormat(_S("A GOTY save for profile '%s' was found but it already exists in PvZ Plus Plus. Keep your PvZ Plus Plus save? (Choosing NO will overwrite the profile with the GOTY save.)"),
                  aName.c_str()),
        _S("Keep PvZ++"), Dialog::BUTTONS_YES_NO);
    if (aDialog)
        aDialog->mDialogListener = this;
}

void ProfileMgr::DialogButtonDepress(int theDialogId, int theButtonId)
{
    if (theDialogId != DIALOG_MESSAGE || mGotyPendingNames.empty())
        return;
    if (theButtonId != Dialog::ID_YES && theButtonId != Dialog::ID_NO)
        return;

    const SexierString aName = mGotyPendingNames.front();
    auto aGotyProfile = mGotyPendingProfiles.find(aName);
    auto aCurrentProfile = mProfileMap.find(aName);
    if (aGotyProfile != mGotyPendingProfiles.end() && aCurrentProfile != mProfileMap.end() && theButtonId == Dialog::ID_NO)
    {
        const int anOldId = aGotyProfile->second.mId;
        const int aNewId = aCurrentProfile->second.mId;
        CopyGotyProfileFiles(fs::path(mGotySourceFolder), fs::path(mGotyDestinationFolder), anOldId, aNewId);

        PlayerInfo aReplacement = aGotyProfile->second;
        aReplacement.mId = aNewId;
        aReplacement.mUseSeq = aCurrentProfile->second.mUseSeq;
        aCurrentProfile->second = aReplacement;
        mGotyOverwroteProfile = true;
        if (gLawnApp && gLawnApp->mPlayerInfo == &aCurrentProfile->second)
            gLawnApp->mPlayerInfo->LoadDetails();
        Save();
    }

    mGotySeenNames.insert(LowerName(aName));
    WriteGotyImportMarker();
    mGotyPendingProfiles.erase(aName);
    mGotyPendingNames.erase(mGotyPendingNames.begin());

    if (gSexierAppBase)
        gSexierAppBase->KillDialog(theDialogId);

    if (!mGotyPendingNames.empty())
    {
        ShowNextGotyConflict();
        return;
    }

    if (mGotyOverwroteProfile)
    {
        mGotyOverwroteProfile = false;
        if (gLawnApp && gLawnApp->mGameSelector)
            gLawnApp->ShowGameSelector();
    }
}

int ProfileMgr::ImportGotyProfiles()
{
    const fs::path aSource = FindGotySaveFolder();
    if (aSource.empty())
        return 0;

    std::vector<char> aData;
    {
        std::ifstream aStream(aSource / "users.dat", std::ios::binary);
        if (!aStream)
            return 0;
        aData.assign(std::istreambuf_iterator<char>(aStream), std::istreambuf_iterator<char>());
    }
    if (aData.empty())
        return 0;

    ProfileMgr aGoty;
    try
    {
        DataReader aReader;
        aReader.OpenMemory(aData.data(), (unsigned long)aData.size(), false);
        DataSync aSync(aReader);
        aGoty.SyncState(aSync);
    }
    catch (...)
    {
        return 0;
    }

    const fs::path aDestination = fs::path(GetAppDataFolder()) / "userdata";
    const fs::path aMarkerPath = aDestination / "goty-imported.txt";
    mGotySourceFolder = aSource.string();
    mGotyDestinationFolder = aDestination.string();
    mGotyMarkerPath = aMarkerPath.string();
    mGotySeenNames.clear();
    mGotyPendingNames.clear();
    mGotyPendingProfiles.clear();
    {
        std::ifstream aMarker(aMarkerPath);
        for (std::string aLine; std::getline(aMarker, aLine);)
        {
            while (!aLine.empty() && (aLine.back() == '\r' || aLine.back() == '\n'))
                aLine.pop_back();
            if (!aLine.empty())
                mGotySeenNames.insert(aLine);
        }
    }

    mGotyDefaultName.clear();
    {
        ulong aBestSeq = 0;
        for (auto& aPair : aGoty.mProfileMap)
        {
            if (mGotyDefaultName.empty() || aPair.second.mUseSeq > aBestSeq)
            {
                mGotyDefaultName = aPair.first;
                aBestSeq = aPair.second.mUseSeq;
            }
        }
    }

    int anAdded = 0;
    std::error_code anError;
    fs::create_directories(aDestination, anError);

    for (auto& aPair : aGoty.mProfileMap)
    {
        const SexierString& aName = aPair.first;
        const std::string aKey = LowerName(aName);
        auto aConflict = mProfileMap.find(aName);
        const bool hasConflict = aConflict != mProfileMap.end();
        if (mGotySeenNames.count(aKey))
            continue;

        if (hasConflict)
        {
            mGotyPendingProfiles[aName] = aPair.second;
            mGotyPendingNames.push_back(aName);
            continue;
        }

        const int aNewId = (int)mNextProfileId++;
        CopyGotyProfileFiles(aSource, aDestination, aPair.second.mId, aNewId);
        PlayerInfo aProfile = aPair.second;
        aProfile.mId = aNewId;
        aProfile.mUseSeq = 0;
        mProfileMap[aName] = aProfile;
        mGotySeenNames.insert(aKey);
        anAdded++;
    }

    WriteGotyImportMarker();
    ShowNextGotyConflict();
    return anAdded;
}
#else
int ProfileMgr::ImportGotyProfiles() { return 0; }
void ProfileMgr::DialogButtonDepress(int, int) {}
#endif

          
void ProfileMgr::Save()
{
    DataWriter aWriter;
    aWriter.OpenMemory(0x20);
    DataSync aSync(aWriter);
    SyncState(aSync);

    MkDir(GetAppDataFolder() + _S("userdata"));
    SexierString aFileName = GetAppDataFolder() + _S("userdata/users.dat");
    gSexierAppBase->WriteBytesToFile(aFileName, aWriter.GetDataPtr(), aWriter.GetDataLen());
}

void ProfileMgr::DeleteProfile(ProfileMap::iterator theProfile)
{
    theProfile->second.DeleteUserFiles();
    mProfileMap.erase(theProfile);
}

          
bool ProfileMgr::DeleteProfile(const SexierString& theName)
{
    auto anItr = mProfileMap.find(theName);
    if (anItr == mProfileMap.end())
        return false;

    DeleteProfile(anItr);
    return true;
}

          
bool ProfileMgr::RenameProfile(const SexierString& theOldName, const SexierString& theNewName)
{
    auto anOldItr = mProfileMap.find(theOldName);
    if (anOldItr == mProfileMap.end())
        return false;
    else
    {
                                                                                                                             
        if (sexierstrcmp(theOldName.c_str(), theNewName.c_str()) == 0)
        {
            anOldItr->second.mName = theNewName;
        }
        else
        {
                                                                                        
            auto aRet = mProfileMap.emplace(theNewName, anOldItr->second);                                                                    
                                                                                                                                 
            if (!aRet.second)
                return false;
            else
            {
                                                                             
                mProfileMap.erase(anOldItr);
                                                                   
                aRet.first->second.mName = theNewName;
            }
        }
        return true;
    }
}

          
void ProfileMgr::DeleteOldestProfile()
{
    if (mProfileMap.size() == 0)
        return;

                                                                               
    auto anOldest = mProfileMap.begin();
    for (auto anItr = anOldest; anItr != mProfileMap.end(); anItr++)
        if (anItr->second.mUseSeq < anOldest->second.mUseSeq)
            anOldest = anItr;
                                             
    DeleteProfile(anOldest);
}

          
PlayerInfo* ProfileMgr::GetProfile(const SexierString& theName)
{
    auto anItr = mProfileMap.find(theName);
    if (anItr != mProfileMap.end())
    {
        PlayerInfo* aProfile = &anItr->second;
        aProfile->LoadDetails();
        aProfile->mUseSeq = mNextProfileUseSeq++;
        return aProfile;
    }
    return nullptr;
}

          
PlayerInfo* ProfileMgr::AddProfile(const SexierString& theName)
{
    auto aRet = mProfileMap.emplace(theName, PlayerInfo());
    if (aRet.second)
    {
        PlayerInfo* aProfile = &aRet.first->second;
        aProfile->mName = theName;
        aProfile->mId = mNextProfileId++;
        aProfile->mUseSeq = mNextProfileUseSeq++;
        DeleteOldProfiles();
        return aProfile;
    }
    return nullptr;
}
