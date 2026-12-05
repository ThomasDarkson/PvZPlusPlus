#include "TodFoley.h"
#include "TodDebug.h"
#include "TodCommon.h"
#include "../SexierAppFramework/SoundManager.h"

int gFoleyParamArraySize;                    
FoleyParams* gFoleyParamArray;               

FoleyParams gLawnFoleyParamArray[(int)FoleyType::NUM_FOLEY] = {            
	{ FoleyType::FOLEY_SUN,                     10.0f,  { &Sexier::SOUND_POINTS}, 0U },
	{ FoleyType::FOLEY_SPLAT,                   10.0f,  { &Sexier::SOUND_SPLAT, &Sexier::SOUND_SPLAT2, &Sexier::SOUND_SPLAT3}, 0U },
	{ FoleyType::FOLEY_LAWNMOWER,               10.0f,  { &Sexier::SOUND_LAWNMOWER}, 0U },
	{ FoleyType::FOLEY_THROW,                   10.0f,  { &Sexier::SOUND_THROW, &Sexier::SOUND_THROW, &Sexier::SOUND_THROW, &Sexier::SOUND_THROW2 }, 0U },
	{ FoleyType::FOLEY_SPAWN_SUN,               10.0f,  { &Sexier::SOUND_THROW}, 0U },
	{ FoleyType::FOLEY_CHOMP,                   0.0f,   { &Sexier::SOUND_CHOMP, &Sexier::SOUND_CHOMP2}, 0U },
	{ FoleyType::FOLEY_CHOMP_SOFT,              4.0f,   { &Sexier::SOUND_CHOMPSOFT}, 0U },
	{ FoleyType::FOLEY_PLANT,                   0.0f,   { &Sexier::SOUND_PLANT, &Sexier::SOUND_PLANT2}, 0U },
	{ FoleyType::FOLEY_USE_SHOVEL,              0.0f,   { &Sexier::SOUND_PLANT2}, 0U },
	{ FoleyType::FOLEY_DROP,                    0.0f,   { &Sexier::SOUND_TAP2}, 0U },
	{ FoleyType::FOLEY_BLEEP,                   0.0f,   { &Sexier::SOUND_BLEEP}, 0U },
	{ FoleyType::FOLEY_GROAN,                   0.0f,   { &Sexier::SOUND_GROAN, &Sexier::SOUND_GROAN2, &Sexier::SOUND_GROAN3, &Sexier::SOUND_GROAN4, &Sexier::SOUND_GROAN5, &Sexier::SOUND_GROAN6 }, 0U },
	{ FoleyType::FOLEY_BRAINS,                  0.0f,   { &Sexier::SOUND_GROAN, &Sexier::SOUND_GROAN2, &Sexier::SOUND_GROAN3, &Sexier::SOUND_GROAN4, &Sexier::SOUND_GROAN5, &Sexier::SOUND_GROAN6, &Sexier::SOUND_SUKHBIR4, &Sexier::SOUND_SUKHBIR5, &Sexier::SOUND_SUKHBIR6 }, 0U },
	{ FoleyType::FOLEY_SUKHBIR,                 0.0f,   { &Sexier::SOUND_GROAN, &Sexier::SOUND_GROAN2, &Sexier::SOUND_GROAN3, &Sexier::SOUND_GROAN4, &Sexier::SOUND_GROAN5, &Sexier::SOUND_GROAN6, &Sexier::SOUND_SUKHBIR, &Sexier::SOUND_SUKHBIR2, &Sexier::SOUND_SUKHBIR3 }, 0U },
	{ FoleyType::FOLEY_JACKINTHEBOX,            0.0f,   { &Sexier::SOUND_JACKINTHEBOX}, 7U },
	{ FoleyType::FOLEY_ART_CHALLENGE,           0.0f,   { &Sexier::SOUND_DIAMOND}, 0U },
	{ FoleyType::FOLEY_ZAMBONI,                 5.0f,   { &Sexier::SOUND_ZAMBONI}, 0U },
	{ FoleyType::FOLEY_THUNDER,                 10.0f,  { &Sexier::SOUND_THUNDER}, 0U },
	{ FoleyType::FOLEY_FROZEN,                  0.0f,   { &Sexier::SOUND_FROZEN}, 0U },
	{ FoleyType::FOLEY_ZOMBIESPLASH,            10.0f,  { &Sexier::SOUND_PLANT_WATER, &Sexier::SOUND_ZOMBIE_ENTERING_WATER}, 0U },
	{ FoleyType::FOLEY_BOWLINGIMPACT,           -3.0f,  { &Sexier::SOUND_BOWLINGIMPACT}, 0U },
	{ FoleyType::FOLEY_SQUISH,                  0.0f,   { &Sexier::SOUND_CHOMP, &Sexier::SOUND_CHOMP2}, 0U },
	{ FoleyType::FOLEY_TIRE_POP,                0.0f,   { &Sexier::SOUND_BALLOON_POP}, 0U },
	{ FoleyType::FOLEY_EXPLOSION,               0.0f,   { &Sexier::SOUND_EXPLOSION}, 0U },
	{ FoleyType::FOLEY_SLURP,                   2.0f,   { &Sexier::SOUND_SLURP}, 0U },
	{ FoleyType::FOLEY_LIMBS_POP,               10.0f,  { &Sexier::SOUND_LIMBS_POP}, 0U },
	{ FoleyType::FOLEY_POGO_ZOMBIE,             4.0f,   { &Sexier::SOUND_POGO_ZOMBIE}, 0U },
	{ FoleyType::FOLEY_SNOW_PEA_SPARKLES,       10.0f,  { &Sexier::SOUND_SNOW_PEA_SPARKLES}, 0U },
	{ FoleyType::FOLEY_ZOMBIE_FALLING,          10.0f,  { &Sexier::SOUND_ZOMBIE_FALLING_1, &Sexier::SOUND_ZOMBIE_FALLING_2}, 0U },
	{ FoleyType::FOLEY_PUFF,                    10.0f,  { &Sexier::SOUND_PUFF}, 0U },
	{ FoleyType::FOLEY_FUME,                    10.0f,  { &Sexier::SOUND_FUME}, 0U },
	{ FoleyType::FOLEY_COIN,                    10.0f,  { &Sexier::SOUND_COIN}, 0U },
	{ FoleyType::FOLEY_KERNEL_SPLAT,            10.0f,  { &Sexier::SOUND_KERNELPULT, &Sexier::SOUND_KERNELPULT2}, 0U },
	{ FoleyType::FOLEY_DIGGER,                  0.0f,   { &Sexier::SOUND_DIGGER_ZOMBIE}, 7U },
	{ FoleyType::FOLEY_JACK_SURPRISE,           1.0f,   { &Sexier::SOUND_JACK_SURPRISE, &Sexier::SOUND_JACK_SURPRISE, &Sexier::SOUND_JACK_SURPRISE2}, 0U },
	{ FoleyType::FOLEY_VASE_BREAKING,           -5.0f,  { &Sexier::SOUND_VASE_BREAKING}, 0U },
	{ FoleyType::FOLEY_POOL_CLEANER,            2.0f,   { &Sexier::SOUND_POOL_CLEANER}, 0U },
	{ FoleyType::FOLEY_BASKETBALL,              10.0f,  { &Sexier::SOUND_BASKETBALL}, 0U },
	{ FoleyType::FOLEY_IGNITE,                  5.0f,   { &Sexier::SOUND_IGNITE, &Sexier::SOUND_IGNITE, &Sexier::SOUND_IGNITE, &Sexier::SOUND_IGNITE2}, 0U },
	{ FoleyType::FOLEY_FIREPEA,                 10.0f,  { &Sexier::SOUND_FIREPEA}, 0U },
	{ FoleyType::FOLEY_THUMP,                   2.0f,   { &Sexier::SOUND_GARGANTUAR_THUMP}, 0U },
	{ FoleyType::FOLEY_SQUASH_HMM,              2.0f,   { &Sexier::SOUND_SQUASH_HMM, &Sexier::SOUND_SQUASH_HMM, &Sexier::SOUND_SQUASH_HMM2}, 0U },
	{ FoleyType::FOLEY_MAGNETSHROOM,            2.0f,   { &Sexier::SOUND_MAGNETSHROOM}, 0U },
	{ FoleyType::FOLEY_BUTTER,                  2.0f,   { &Sexier::SOUND_BUTTER}, 0U },
	{ FoleyType::FOLEY_BUNGEE_SCREAM,           2.0f,   { &Sexier::SOUND_BUNGEE_SCREAM, &Sexier::SOUND_BUNGEE_SCREAM2, &Sexier::SOUND_BUNGEE_SCREAM3}, 0U },
	{ FoleyType::FOLEY_BOSS_EXPLOSION_SMALL,    2.0f,   { &Sexier::SOUND_EXPLOSION}, 0U },
	{ FoleyType::FOLEY_SHIELD_HIT,              10.0f,  { &Sexier::SOUND_SHIELDHIT, &Sexier::SOUND_SHIELDHIT2}, 0U },
	{ FoleyType::FOLEY_SWING,                   2.0f,   { &Sexier::SOUND_SWING}, 0U },
	{ FoleyType::FOLEY_BONK,                    2.0f,   { &Sexier::SOUND_BONK}, 0U },
	{ FoleyType::FOLEY_RAIN,                    0.0f,   { &Sexier::SOUND_RAIN}, 5U },
	{ FoleyType::FOLEY_DOLPHIN_BEFORE_JUMPING,  0.0f,   { &Sexier::SOUND_DOLPHIN_BEFORE_JUMPING}, 0U },
	{ FoleyType::FOLEY_DOLPHIN_APPEARS,         0.0f,   { &Sexier::SOUND_DOLPHIN_APPEARS}, 0U },
	{ FoleyType::FOLEY_PLANT_WATER,             0.0f,   { &Sexier::SOUND_PLANT_WATER}, 0U },
	{ FoleyType::FOLEY_ZOMBIE_ENTERING_WATER,   0.0f,   { &Sexier::SOUND_ZOMBIE_ENTERING_WATER}, 0U },
	{ FoleyType::FOLEY_GRAVEBUSTERCHOMP,        0.0f,   { &Sexier::SOUND_GRAVEBUSTERCHOMP}, 4U },
	{ FoleyType::FOLEY_CHERRYBOMB,              0.0f,   { &Sexier::SOUND_CHERRYBOMB}, 0U },
	{ FoleyType::FOLEY_JALAPENO_IGNITE,         0.0f,   { &Sexier::SOUND_JALAPENO}, 0U },
	{ FoleyType::FOLEY_REVERSE_EXPLOSION,       0.0f,   { &Sexier::SOUND_REVERSE_EXPLOSION}, 0U },
	{ FoleyType::FOLEY_PLASTIC_HIT,             5.0f,   { &Sexier::SOUND_PLASTICHIT, &Sexier::SOUND_PLASTICHIT2}, 0U },
	{ FoleyType::FOLEY_WINMUSIC,                0.0f,   { &Sexier::SOUND_WINMUSIC}, 8U },
	{ FoleyType::FOLEY_BALLOONINFLATE,          10.0f,  { &Sexier::SOUND_BALLOONINFLATE}, 0U },
	{ FoleyType::FOLEY_BIGCHOMP,                -2.0f,  { &Sexier::SOUND_BIGCHOMP}, 0U },
	{ FoleyType::FOLEY_MELONIMPACT,             -5.0f,  { &Sexier::SOUND_MELONIMPACT, &Sexier::SOUND_MELONIMPACT2}, 0U },
	{ FoleyType::FOLEY_PLANTGROW,               -2.0f,  { &Sexier::SOUND_PLANTGROW}, 0U },
	{ FoleyType::FOLEY_SHOOP,                   -5.0f,  { &Sexier::SOUND_SHOOP}, 0U },
	{ FoleyType::FOLEY_JUICY,                   2.0f,   { &Sexier::SOUND_JUICY}, 0U },
	{ FoleyType::FOLEY_NEWSPAPER_RARRGH,        -2.0f,  { &Sexier::SOUND_NEWSPAPER_RARRGH, &Sexier::SOUND_NEWSPAPER_RARRGH2, &Sexier::SOUND_NEWSPAPER_RARRGH2}, 0U },
	{ FoleyType::FOLEY_NEWSPAPER_RIP,           -2.0f,  { &Sexier::SOUND_NEWSPAPER_RIP}, 0U },
	{ FoleyType::FOLEY_FLOOP,                   0.0f,   { &Sexier::SOUND_FLOOP}, 0U },
	{ FoleyType::FOLEY_COFFEE,                  0.0f,   { &Sexier::SOUND_COFFEE}, 0U },
	{ FoleyType::FOLEY_LOW_GROAN,               2.0f,   { &Sexier::SOUND_LOWGROAN, &Sexier::SOUND_LOWGROAN2}, 0U },
	{ FoleyType::FOLEY_PRIZE,                   0.0f,   { &Sexier::SOUND_PRIZE}, 0U },
	{ FoleyType::FOLEY_YUCK,                    1.0f,   { &Sexier::SOUND_YUCK, &Sexier::SOUND_YUCK, &Sexier::SOUND_YUCK2}, 0U },
	{ FoleyType::FOLEY_UMBRELLA,                2.0f,   { &Sexier::SOUND_THROW2}, 0U },
	{ FoleyType::FOLEY_GRASSSTEP,               2.0f,   { &Sexier::SOUND_GRASSSTEP}, 0U },
	{ FoleyType::FOLEY_SHOVEL,                  5.0f,   { &Sexier::SOUND_SHOVEL}, 0U },
	{ FoleyType::FOLEY_COB_LAUNCH,              10.0f,  { &Sexier::SOUND_COBLAUNCH}, 0U },
	{ FoleyType::FOLEY_WATERING,                10.0f,  { &Sexier::SOUND_WATERING}, 0U },
	{ FoleyType::FOLEY_POLEVAULT,               5.0f,   { &Sexier::SOUND_POLEVAULT}, 0U },
	{ FoleyType::FOLEY_GRAVESTONE_RUMBLE,       10.0f,  { &Sexier::SOUND_GRAVESTONE_RUMBLE}, 0U },
	{ FoleyType::FOLEY_DIRT_RISE,               5.0f,   { &Sexier::SOUND_DIRT_RISE}, 0U },
	{ FoleyType::FOLEY_FERTILIZER,              0.0f,   { &Sexier::SOUND_FERTILIZER}, 0U },
	{ FoleyType::FOLEY_PORTAL,                  0.0f,   { &Sexier::SOUND_PORTAL}, 0U },
	{ FoleyType::FOLEY_WAKEUP,                  0.0f,   { &Sexier::SOUND_WAKEUP}, 0U },
	{ FoleyType::FOLEY_BUGSPRAY,                0.0f,   { &Sexier::SOUND_BUGSPRAY}, 0U },
	{ FoleyType::FOLEY_SCREAM,                  0.0f,   { &Sexier::SOUND_SCREAM}, 0U },
	{ FoleyType::FOLEY_PAPER,                   0.0f,   { &Sexier::SOUND_PAPER}, 0U },
	{ FoleyType::FOLEY_MONEYFALLS,              0.0f,   { &Sexier::SOUND_MONEYFALLS}, 0U },
	{ FoleyType::FOLEY_IMP,                     5.0f,   { &Sexier::SOUND_IMP, &Sexier::SOUND_IMP2}, 0U },
	{ FoleyType::FOLEY_HYDRAULIC_SHORT,         3.0f,   { &Sexier::SOUND_HYDRAULIC_SHORT}, 0U },
	{ FoleyType::FOLEY_HYDRAULIC,               0.0f,   { &Sexier::SOUND_HYDRAULIC}, 0U },
	{ FoleyType::FOLEY_GARGANTUDEATH,           3.0f,   { &Sexier::SOUND_GARGANTUDEATH}, 0U },
	{ FoleyType::FOLEY_CERAMIC,                 0.0f,   { &Sexier::SOUND_CERAMIC}, 0U },
	{ FoleyType::FOLEY_BOSS_BOULDER_ATTACK,     0.0f,   { &Sexier::SOUND_BOSSBOULDERATTACK}, 0U },
	{ FoleyType::FOLEY_CHIME,                   0.0f,   { &Sexier::SOUND_CHIME}, 0U },
	{ FoleyType::FOLEY_CRAZY_DAVE_SHORT,        0.0f,   { &Sexier::SOUND_CRAZYDAVESHORT1, &Sexier::SOUND_CRAZYDAVESHORT2, &Sexier::SOUND_CRAZYDAVESHORT3}, 16U },
	{ FoleyType::FOLEY_CRAZY_DAVE_LONG,         0.0f,   { &Sexier::SOUND_CRAZYDAVELONG1, &Sexier::SOUND_CRAZYDAVELONG2, &Sexier::SOUND_CRAZYDAVELONG3}, 16U },
	{ FoleyType::FOLEY_CRAZY_DAVE_EXTRA_LONG,   0.0f,   { &Sexier::SOUND_CRAZYDAVEEXTRALONG1, &Sexier::SOUND_CRAZYDAVEEXTRALONG2, &Sexier::SOUND_CRAZYDAVEEXTRALONG3}, 16U },
	{ FoleyType::FOLEY_CRAZY_DAVE_CRAZY,        0.0f,   { &Sexier::SOUND_CRAZYDAVECRAZY}, 0U },
	{ FoleyType::FOLEY_PHONOGRAPH,              0.0f,   { &Sexier::SOUND_PHONOGRAPH}, 0U },
	{ FoleyType::FOLEY_DANCER,                  0.0f,   { &Sexier::SOUND_DANCER}, 6U },
	{ FoleyType::FOLEY_FINAL_FANFARE,           0.0f,   { &Sexier::SOUND_FINALFANFARE}, 0U },
	{ FoleyType::FOLEY_CRAZY_DAVE_SCREAM,       0.0f,   { &Sexier::SOUND_CRAZYDAVESCREAM}, 0U },
	{ FoleyType::FOLEY_CRAZY_DAVE_SCREAM_2,     0.0f,   { &Sexier::SOUND_CRAZYDAVESCREAM2}, 0U },
	{ FoleyType::FOLEY_REVERSE_WAKEUP,          0.0f,   { &Sexier::SOUND_REVERSE_WAKEUP}, 0U }
};

FoleyInstance::FoleyInstance()
{
	mInstance = nullptr;
	mRefCount = 0;
	mPaused = false;
	mStartTime = 0;
	mPauseOffset = 0;
}

          
FoleyTypeData::FoleyTypeData()
{
	mLastVariationPlayed = -1;
}

#ifdef _WIN32
int TodDSoundInstance::GetSoundPosition()
{
	unsigned long dwCurrentPlayerCursor;
	mSoundBuffer->GetCurrentPosition(&dwCurrentPlayerCursor, nullptr);
	return dwCurrentPlayerCursor;
}

void TodDSoundInstance::SetSoundPosition(int thePosition)
{
	mSoundBuffer->SetCurrentPosition(thePosition);
}

#endif

void TodFoleyInitialize(FoleyParams* theFoleyParamArray, int theFoleyParamArraySize)
{
	TOD_ASSERT(gFoleyParamArray == nullptr && gFoleyParamArraySize == 0);
	gFoleyParamArray = theFoleyParamArray;
	gFoleyParamArraySize = theFoleyParamArraySize;
}

void TodFoleyDispose()
{
	gFoleyParamArray = nullptr;
	gFoleyParamArraySize = 0;
}

          
void SoundSystemReleaseFinishedInstances(TodFoley* theSoundSystem)
{
	for (int aFoleyType = 0; aFoleyType < gFoleyParamArraySize; aFoleyType++)
		for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)
		{
			FoleyInstance* aFoleyInstance = &theSoundSystem->mFoleyTypeData[aFoleyType].mFoleyInstances[i];
			if (aFoleyInstance->mRefCount == 0)
			{
				TOD_ASSERT(aFoleyInstance->mInstance == nullptr);
			}
			else if (!aFoleyInstance->mPaused)
			{
				TOD_ASSERT(aFoleyInstance->mInstance);
				if (!aFoleyInstance->mInstance->IsPlaying())
				{
					aFoleyInstance->mInstance->Release();
					aFoleyInstance->mInstance = nullptr;
					aFoleyInstance->mRefCount = 0;
				}
			}
		}
}

          
bool SoundSystemHasFoleyPlayedTooRecently(TodFoley* theSoundSystem, FoleyType theFoleyType)
{
	FoleyTypeData* aFoleyData = &theSoundSystem->mFoleyTypeData[(int)theFoleyType];
	for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)
	{
		FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
		if (aFoleyInstance->mRefCount != 0 && gSexierAppBase->mUpdateCount - aFoleyInstance->mStartTime < 10)                                                      
			return true;
	}
	return false;
}

FoleyParams* LookupFoley(FoleyType theFoleyType)
{
	TOD_ASSERT(theFoleyType >= 0 && theFoleyType < gFoleyParamArraySize);
	TOD_ASSERT(gFoleyParamArraySize < MAX_FOLEY_TYPES);
	FoleyParams* aFoleyParams = &gFoleyParamArray[(int)theFoleyType];
	TOD_ASSERT(aFoleyParams->mFoleyType == theFoleyType);
	return aFoleyParams;
}

FoleyInstance* SoundSystemFindInstance(TodFoley* theSoundSystem, FoleyType theFoleyType)
{
	FoleyTypeData* aFoleyData = &theSoundSystem->mFoleyTypeData[(int)theFoleyType];
	for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)
	{
		FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
		if (aFoleyInstance->mRefCount > 0)
		{
			TOD_ASSERT(aFoleyInstance->mInstance);
			return aFoleyInstance;
		}
	}
	return nullptr;
}

FoleyInstance* SoundSystemGetFreeInstanceIndex(TodFoley* theSoundSystem, FoleyType theFoleyType)
{
	FoleyTypeData* aFoleyData = &theSoundSystem->mFoleyTypeData[(int)theFoleyType];
	for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)
	{
		FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
		if (aFoleyInstance->mRefCount == 0)
		{
			TOD_ASSERT(aFoleyInstance->mInstance == nullptr);
			return aFoleyInstance;
		}
	}
	return nullptr;
}

          
void TodFoley::PlayFoleyPitch(FoleyType theFoleyType, float thePitch)
{
	FoleyParams* aFoleyParams = LookupFoley(theFoleyType);
	SoundSystemReleaseFinishedInstances(this);                                         
	if (SoundSystemHasFoleyPlayedTooRecently(this, theFoleyType) && !TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_LOOP))
		return;                                      

	if (TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_ONE_AT_A_TIME))                                      
	{
		FoleyInstance* aFoleyInstance = SoundSystemFindInstance(this, theFoleyType);
		if (aFoleyInstance != nullptr)
		{
			aFoleyInstance->mRefCount++;                             
			aFoleyInstance->mStartTime = gSexierAppBase->mUpdateCount;                          
			return;
		}
	}
	FoleyInstance* aFoleyInstance = SoundSystemGetFreeInstanceIndex(this, theFoleyType);
	if (aFoleyInstance == nullptr)                                         
		return;

	int aVariations = 0;
	int aVariationsArray[10];
	FoleyTypeData* aFoleyData = &mFoleyTypeData[(int)theFoleyType];
	for (int i = 0; i < 10; i++)
	{
		if (!TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_DONT_REPEAT) || aFoleyData->mLastVariationPlayed != i)                                      
		{
			if (aFoleyParams->mSfxID[i] == nullptr)
				break;
			aVariationsArray[aVariations] = i;
			aVariations++;
		}
	}
	TOD_ASSERT(aVariations > 0);
	int aVariation = TodPickFromArray(aVariationsArray, aVariations);
	aFoleyData->mLastVariationPlayed = aVariation;
	SoundInstance* aSoundInstance = gSexierAppBase->mSoundManager->GetSoundInstance(*aFoleyParams->mSfxID[aVariation]);
	if (aSoundInstance == nullptr)
		return;

	aFoleyInstance->mInstance = aSoundInstance;
	aFoleyInstance->mRefCount = 1;
	aFoleyInstance->mStartTime = gSexierAppBase->mUpdateCount;
	aFoleyData->mLastVariationPlayed = aVariation;
	if (thePitch != 0.0f)                                
		aSoundInstance->AdjustPitch(thePitch);                 
	if (TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_USES_MUSIC_VOLUME))                                      
		ApplyMusicVolume(aFoleyInstance);                                               
	bool aIsLooping = TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_LOOP);
	aSoundInstance->Play(aIsLooping, false);                             
}

          
void TodFoley::PlayFoley(FoleyType theFoleyType)
{
	FoleyParams* aFoleyParams = LookupFoley(theFoleyType);
	float aPitch = 0.0f;
	if (aFoleyParams->mPitchRange != 0.0f)                                
		aPitch = Sexier::Rand(aFoleyParams->mPitchRange);                                         
	PlayFoleyPitch(theFoleyType, aPitch);
}

          
void TodFoley::StopFoley(FoleyType theFoleyType)
{
	SoundSystemReleaseFinishedInstances(this);
	FoleyInstance* aFoleyInstance = SoundSystemFindInstance(this, theFoleyType);
	if (aFoleyInstance == nullptr)
		return;

	TOD_ASSERT(aFoleyInstance->mRefCount > 0);
	TOD_ASSERT(aFoleyInstance->mInstance);
	aFoleyInstance->mRefCount--;                             
	if (aFoleyInstance->mRefCount == 0)                                                  
	{
		aFoleyInstance->mInstance->Release();
		aFoleyInstance->mInstance = nullptr;
	}
}

          
void TodFoley::GamePause(bool theEnteringPause)
{
	SoundSystemReleaseFinishedInstances(this);
	for (int aFoleyType = 0; aFoleyType < gFoleyParamArraySize; aFoleyType++)
	{
		FoleyParams* aFoleyParams = LookupFoley((FoleyType)aFoleyType);
		if (TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_MUTE_ON_PAUSE))                                   
		{
			FoleyTypeData* aFoleyData = &mFoleyTypeData[aFoleyType];
			for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)                                               
			{
				FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
				if (aFoleyInstance->mRefCount != 0)                                   
				{
					#ifdef _WIN32
					TodDSoundInstance* aSoundInstance = (TodDSoundInstance*)aFoleyInstance->mInstance;
					if (theEnteringPause)
					{
						aFoleyInstance->mPaused = true;
						if (aSoundInstance->mSoundBuffer == nullptr)
						{
							aFoleyInstance->mPauseOffset = 0;
							aSoundInstance->Stop();
						}
						else
						{
							aFoleyInstance->mPauseOffset = aSoundInstance->GetSoundPosition();                                   
							aSoundInstance->Stop();
						}
					}
					else if (aFoleyInstance->mPaused)
					{
						aFoleyInstance->mPaused = false;
						bool aIsLooping = TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_LOOP);
						aSoundInstance->Play(aIsLooping, false);
						if (aSoundInstance->mSoundBuffer != nullptr)
							aSoundInstance->SetSoundPosition(aFoleyInstance->mPauseOffset);                                   
					}
#else
                    auto* sound = aFoleyInstance->mInstance;
                    if (theEnteringPause && !aFoleyInstance->mPaused)
                        aFoleyInstance->mPaused = sound->PausePlayback();
                    else if (!theEnteringPause && aFoleyInstance->mPaused)
                    {
                        aFoleyInstance->mPaused = false;
                        sound->ResumePlayback();
                    }
#endif
				}
			}
		}
	}
}

          
void TodFoley::CancelPausedFoley()
{
	SoundSystemReleaseFinishedInstances(this);
	for (int aFoleyType = 0; aFoleyType < gFoleyParamArraySize; aFoleyType++)
	{
		FoleyTypeData* aFoleyData = &mFoleyTypeData[aFoleyType];
		for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)                                               
		{
			FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
			if (aFoleyInstance->mRefCount != 0 && aFoleyInstance->mPaused)                                                        
			{
				aFoleyInstance->mRefCount = 0;
				aFoleyInstance->mInstance->Release();
				aFoleyInstance->mInstance = nullptr;
			}
		}
	}
}

          
void TodFoley::ApplyMusicVolume(FoleyInstance* theFoleyInstance)
{
	if (gSexierAppBase->mSfxVolume < 1e-6)
		theFoleyInstance->mInstance->SetVolume(0.0);
	else
		theFoleyInstance->mInstance->SetVolume(gSexierAppBase->mMusicVolume / gSexierAppBase->mSfxVolume);                                                                          
}

          
void TodFoley::RehookupSoundWithMusicVolume()
{
	SoundSystemReleaseFinishedInstances(this);
	for (int aFoleyType = 0; aFoleyType < gFoleyParamArraySize; aFoleyType++)
	{
		FoleyParams* aFoleyParams = LookupFoley((FoleyType)aFoleyType);
		if (TestBit(aFoleyParams->mFoleyFlags, FoleyFlags::FOLEYFLAGS_USES_MUSIC_VOLUME))                                      
		{
			FoleyTypeData* aFoleyData = &mFoleyTypeData[aFoleyType];
			for (int i = 0; i < MAX_FOLEY_INSTANCES; i++)                                         
			{
				FoleyInstance* aFoleyInstance = &aFoleyData->mFoleyInstances[i];
				if (aFoleyInstance->mRefCount != 0)                                   
					ApplyMusicVolume(aFoleyInstance);
			}
		}
	}
}

          
bool TodFoley::IsFoleyPlaying(FoleyType theFoleyType)
{
	SoundSystemReleaseFinishedInstances(this);
	return SoundSystemFindInstance(this, theFoleyType) != nullptr;
}
