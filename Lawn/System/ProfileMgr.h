#ifndef __PROFILEMGR_H__
#define __PROFILEMGR_H__

#include <map>
#include <string>
#include <set>
#include <vector>
#include "../../SexierAppFramework/Common.h"
#include "../../SexierAppFramework/DialogListener.h"

class DataSync;
class PlayerInfo;
typedef std::pair<SexierString, PlayerInfo> ProfilePair;
typedef std::map<SexierString, PlayerInfo, Sexier::StringLessNoCase> ProfileMap;

class ProfileMgr : public Sexier::DialogListener
{
protected:
	ProfileMap			mProfileMap;			      
	unsigned long		mNextProfileId;			       
	unsigned long		mNextProfileUseSeq;		       
	bool				mGotyImportProcessed;
	ProfileMap			mGotyPendingProfiles;
	std::vector<SexierString> mGotyPendingNames;
	std::set<std::string> mGotySeenNames;
	std::string			mGotySourceFolder;
	std::string			mGotyDestinationFolder;
	std::string			mGotyMarkerPath;
	bool				mGotyOverwroteProfile;
	SexierString			mGotyDefaultName;

protected:
	void				SyncState(DataSync& theSync);
	void				DeleteOldestProfile();
	int					ImportGotyProfiles();
	void					WriteGotyImportMarker();
	void					ShowNextGotyConflict();
	inline void			DeleteOldProfiles() { while(mProfileMap.size() > 200) DeleteOldestProfile(); }

public:
	bool				DeleteProfile(const SexierString& theName);

protected:
	           void		DeleteProfile(ProfileMap::iterator theProfile);

public:
	ProfileMgr() : mGotyImportProcessed(false), mGotyOverwroteProfile(false) { Clear(); }            
	virtual ~ProfileMgr() { ; }            

	           void		Clear();
	void				Load();
	void				ProcessGotyImport();
	void				DialogButtonDepress(int theDialogId, int theButtonId) override;
	void				Save();
	inline int			GetNumProfiles() const { return mProfileMap.size(); }
	PlayerInfo*			GetProfile(const SexierString& theName);
	PlayerInfo*			AddProfile(const SexierString& theName);
	PlayerInfo*			GetAnyProfile();
	bool				RenameProfile(const SexierString& theOldName, const SexierString& theNewName);
	inline ProfileMap&	GetProfileMap() { return mProfileMap; }
};

#endif
