#include <map>
#include "Resources.h"
#include "SexierAppFramework/ResourceManager.h"
#include "GameConstants.h"

using namespace Sexier;

bool gNeedRecalcVariableToIdMap = false;

          
bool Sexier::ExtractResourcesByName(ResourceManager* theResourceManager, const char* theName)
{
	if (!strcmp(theName, "DelayLoad_Almanac"))					return ExtractDelayLoad_AlmanacResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_AwardScreen"))			return ExtractDelayLoad_AwardScreenResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background1"))			return ExtractDelayLoad_Background1Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background2"))			return ExtractDelayLoad_Background2Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background3"))			return ExtractDelayLoad_Background3Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background4"))			return ExtractDelayLoad_Background4Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background5"))			return ExtractDelayLoad_Background5Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Background6"))			return ExtractDelayLoad_Background6Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_BackgroundUnsodded"))	return ExtractDelayLoad_BackgroundUnsoddedResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ChallengeScreen"))		return ExtractDelayLoad_ChallengeScreenResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Credits"))				return ExtractDelayLoad_CreditsResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_GreenHouseGarden"))	return ExtractDelayLoad_GreenHouseGardenResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_GreenHouseOverlay"))	return ExtractDelayLoad_GreenHouseOverlayResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_MushroomGarden"))		return ExtractDelayLoad_MushroomGardenResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Store"))				return ExtractDelayLoad_StoreResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_TreeOfWisdom"))		return ExtractDelayLoad_TreeOfWisdomResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieFinalNote"))		return ExtractDelayLoad_ZombieFinalNoteResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNote"))			return ExtractDelayLoad_ZombieNoteResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNote1"))			return ExtractDelayLoad_ZombieNote1Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNote2"))			return ExtractDelayLoad_ZombieNote2Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNote3"))			return ExtractDelayLoad_ZombieNote3Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNote4"))			return ExtractDelayLoad_ZombieNote4Resources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_ZombieNoteHelp"))		return ExtractDelayLoad_ZombieNoteHelpResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Zombiquarium"))		return ExtractDelayLoad_ZombiquariumResources(theResourceManager);
	else if (!strcmp(theName, "Init"))							return ExtractInitResources(theResourceManager);
	else if (!strcmp(theName, "LoaderBar"))						return ExtractLoaderBarResources(theResourceManager);
	else if (!strcmp(theName, "LoadingFonts"))					return ExtractLoadingFontsResources(theResourceManager);
	else if (!strcmp(theName, "LoadingImages"))					return ExtractLoadingImagesResources(theResourceManager);
	else if (!strcmp(theName, "LoadingSounds"))					return ExtractLoadingSoundsResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_Zombatar"))			return ExtractDelayLoad_ZombatarResources(theResourceManager);
	else if (!strcmp(theName, "DelayLoad_LevelSelector"))		return ExtractDelayLoad_LevelSelectorResources(theResourceManager);
	else return false;
}

                              
Image* Sexier::IMAGE_ALMANAC_CLOSEBUTTON;
Image* Sexier::IMAGE_ALMANAC_CLOSEBUTTONHIGHLIGHT;
Image* Sexier::IMAGE_ALMANAC_GROUNDDAY;
Image* Sexier::IMAGE_ALMANAC_GROUNDICE;
Image* Sexier::IMAGE_ALMANAC_GROUNDNIGHT;
Image* Sexier::IMAGE_ALMANAC_GROUNDNIGHTPOOL;
Image* Sexier::IMAGE_ALMANAC_GROUNDPOOL;
Image* Sexier::IMAGE_ALMANAC_GROUNDROOF;
Image* Sexier::IMAGE_ALMANAC_INDEXBACK;
Image* Sexier::IMAGE_ALMANAC_INDEXBUTTON;
Image* Sexier::IMAGE_ALMANAC_INDEXBUTTONHIGHLIGHT;
Image* Sexier::IMAGE_ALMANAC_PLANTBACK;
Image* Sexier::IMAGE_ALMANAC_PLANTCARD;
Image* Sexier::IMAGE_ALMANAC_ZOMBIEBACK;
Image* Sexier::IMAGE_ALMANAC_ZOMBIEBLANK;
Image* Sexier::IMAGE_ALMANAC_ZOMBIECARD;
Image* Sexier::IMAGE_ALMANAC_ZOMBIEWINDOW;
Image* Sexier::IMAGE_ALMANAC_ZOMBIEWINDOW2;

bool Sexier::ExtractDelayLoad_AlmanacResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ALMANAC_CLOSEBUTTON = aMgr.GetImageThrow("IMAGE_ALMANAC_CLOSEBUTTON");
		IMAGE_ALMANAC_CLOSEBUTTONHIGHLIGHT = aMgr.GetImageThrow("IMAGE_ALMANAC_CLOSEBUTTONHIGHLIGHT");
		IMAGE_ALMANAC_GROUNDDAY = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDDAY");
		IMAGE_ALMANAC_GROUNDICE = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDICE");
		IMAGE_ALMANAC_GROUNDNIGHT = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDNIGHT");
		IMAGE_ALMANAC_GROUNDNIGHTPOOL = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDNIGHTPOOL");
		IMAGE_ALMANAC_GROUNDPOOL = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDPOOL");
		IMAGE_ALMANAC_GROUNDROOF = aMgr.GetImageThrow("IMAGE_ALMANAC_GROUNDROOF");
		IMAGE_ALMANAC_INDEXBACK = aMgr.GetImageThrow("IMAGE_ALMANAC_INDEXBACK");
		IMAGE_ALMANAC_INDEXBUTTON = aMgr.GetImageThrow("IMAGE_ALMANAC_INDEXBUTTON");
		IMAGE_ALMANAC_INDEXBUTTONHIGHLIGHT = aMgr.GetImageThrow("IMAGE_ALMANAC_INDEXBUTTONHIGHLIGHT");
		IMAGE_ALMANAC_PLANTBACK = aMgr.GetImageThrow("IMAGE_ALMANAC_PLANTBACK");
		IMAGE_ALMANAC_PLANTCARD = aMgr.GetImageThrow("IMAGE_ALMANAC_PLANTCARD");
		IMAGE_ALMANAC_ZOMBIEBACK = aMgr.GetImageThrow("IMAGE_ALMANAC_ZOMBIEBACK");
		IMAGE_ALMANAC_ZOMBIEBLANK = aMgr.GetImageThrow("IMAGE_ALMANAC_ZOMBIEBLANK");
		IMAGE_ALMANAC_ZOMBIECARD = aMgr.GetImageThrow("IMAGE_ALMANAC_ZOMBIECARD");
		IMAGE_ALMANAC_ZOMBIEWINDOW = aMgr.GetImageThrow("IMAGE_ALMANAC_ZOMBIEWINDOW");
		IMAGE_ALMANAC_ZOMBIEWINDOW2 = aMgr.GetImageThrow("IMAGE_ALMANAC_ZOMBIEWINDOW2");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_AWARDSCREEN_BACK;

bool Sexier::ExtractDelayLoad_AwardScreenResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_AWARDSCREEN_BACK = aMgr.GetImageThrow("IMAGE_AWARDSCREEN_BACK");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND1;
Image* Sexier::IMAGE_BACKGROUND1_GAMEOVER_INTERIOR_OVERLAY;
Image* Sexier::IMAGE_BACKGROUND1_GAMEOVER_MASK;
Image* Sexier::IMAGE_BACKGROUND1_COVER;

bool Sexier::ExtractDelayLoad_Background1Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND1 = aMgr.GetImageThrow("IMAGE_BACKGROUND1");
		IMAGE_BACKGROUND1_GAMEOVER_INTERIOR_OVERLAY = aMgr.GetImageThrow("IMAGE_BACKGROUND1_GAMEOVER_INTERIOR_OVERLAY");
		IMAGE_BACKGROUND1_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND1_GAMEOVER_MASK");
		IMAGE_BACKGROUND1_COVER = aMgr.GetImageThrow("IMAGE_BACKGROUND1_COVER");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND2;
Image* Sexier::IMAGE_BACKGROUND2_GAMEOVER_INTERIOR_OVERLAY;
Image* Sexier::IMAGE_BACKGROUND2_GAMEOVER_MASK;
Image* Sexier::IMAGE_BACKGROUND2_COVER;

bool Sexier::ExtractDelayLoad_Background2Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND2 = aMgr.GetImageThrow("IMAGE_BACKGROUND2");
		IMAGE_BACKGROUND2_GAMEOVER_INTERIOR_OVERLAY = aMgr.GetImageThrow("IMAGE_BACKGROUND2_GAMEOVER_INTERIOR_OVERLAY");
		IMAGE_BACKGROUND2_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND2_GAMEOVER_MASK");
		IMAGE_BACKGROUND2_COVER = aMgr.GetImageThrow("IMAGE_BACKGROUND2_COVER");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND3;
Image* Sexier::IMAGE_BACKGROUND3_GAMEOVER_INTERIOR_OVERLAY;
Image* Sexier::IMAGE_BACKGROUND3_GAMEOVER_MASK;
Image* Sexier::IMAGE_BACKGROUND3_COVER;

bool Sexier::ExtractDelayLoad_Background3Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND3 = aMgr.GetImageThrow("IMAGE_BACKGROUND3");
		IMAGE_BACKGROUND3_GAMEOVER_INTERIOR_OVERLAY = aMgr.GetImageThrow("IMAGE_BACKGROUND3_GAMEOVER_INTERIOR_OVERLAY");
		IMAGE_BACKGROUND3_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND3_GAMEOVER_MASK");
		IMAGE_BACKGROUND3_COVER = aMgr.GetImageThrow("IMAGE_BACKGROUND3_COVER");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND4;
Image* Sexier::IMAGE_BACKGROUND4_GAMEOVER_INTERIOR_OVERLAY;
Image* Sexier::IMAGE_BACKGROUND4_GAMEOVER_MASK;
Image* Sexier::IMAGE_FOG;
Image* Sexier::IMAGE_FOG_SOFTWARE;
Image* Sexier::IMAGE_BACKGROUND4_COVER;

bool Sexier::ExtractDelayLoad_Background4Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND4 = aMgr.GetImageThrow("IMAGE_BACKGROUND4");
		IMAGE_BACKGROUND4_GAMEOVER_INTERIOR_OVERLAY = aMgr.GetImageThrow("IMAGE_BACKGROUND4_GAMEOVER_INTERIOR_OVERLAY");
		IMAGE_BACKGROUND4_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND4_GAMEOVER_MASK");
		IMAGE_FOG = aMgr.GetImageThrow("IMAGE_FOG");
		IMAGE_FOG_SOFTWARE = aMgr.GetImageThrow("IMAGE_FOG_SOFTWARE");
		IMAGE_BACKGROUND4_COVER = aMgr.GetImageThrow("IMAGE_BACKGROUND4_COVER");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND5;
Image* Sexier::IMAGE_BACKGROUND5_GAMEOVER_MASK;
Image* Sexier::IMAGE_POLE;
Image* Sexier::IMAGE_TREES;

bool Sexier::ExtractDelayLoad_Background5Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND5 = aMgr.GetImageThrow("IMAGE_BACKGROUND5");
		IMAGE_BACKGROUND5_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND5_GAMEOVER_MASK");
		IMAGE_POLE = aMgr.GetImageThrow("IMAGE_POLE");
		IMAGE_TREES = aMgr.GetImageThrow("IMAGE_TREES");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_BACKGROUND6;
Image* Sexier::IMAGE_BACKGROUND6BOSS;
Image* Sexier::IMAGE_BACKGROUND6_GAMEOVER_MASK;
Image* Sexier::IMAGE_NIGHT_POLE;
Image* Sexier::IMAGE_NIGHT_TREES;

bool Sexier::ExtractDelayLoad_Background6Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND6 = aMgr.GetImageThrow("IMAGE_BACKGROUND6");
		IMAGE_BACKGROUND6BOSS = aMgr.GetImageThrow("IMAGE_BACKGROUND6BOSS");
		IMAGE_BACKGROUND6_GAMEOVER_MASK = aMgr.GetImageThrow("IMAGE_BACKGROUND6_GAMEOVER_MASK");
		IMAGE_NIGHT_POLE = aMgr.GetImageThrow("IMAGE_NIGHT_POLE");
		IMAGE_NIGHT_TREES = aMgr.GetImageThrow("IMAGE_NIGHT_TREES");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                         
Image* Sexier::IMAGE_BACKGROUND1UNSODDED;
Image* Sexier::IMAGE_SOD1ROW;
Image* Sexier::IMAGE_SOD3ROW;

bool Sexier::ExtractDelayLoad_BackgroundUnsoddedResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND1UNSODDED = aMgr.GetImageThrow("IMAGE_BACKGROUND1UNSODDED");
		IMAGE_SOD1ROW = aMgr.GetImageThrow("IMAGE_SOD1ROW");
		IMAGE_SOD3ROW = aMgr.GetImageThrow("IMAGE_SOD3ROW");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                      
Image* Sexier::IMAGE_CHALLENGE_BACKGROUND;
Image* Sexier::IMAGE_CHALLENGE_BLANK;
Image* Sexier::IMAGE_CHALLENGE_THUMBNAILS;
Image* Sexier::IMAGE_CHALLENGE_WINDOW;
Image* Sexier::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT;
Image* Sexier::IMAGE_LOCK;
Image* Sexier::IMAGE_LOCK_OPEN;
Image* Sexier::IMAGE_SURVIVAL_THUMBNAILS;

bool Sexier::ExtractDelayLoad_ChallengeScreenResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_CHALLENGE_BACKGROUND = aMgr.GetImageThrow("IMAGE_CHALLENGE_BACKGROUND");
		IMAGE_CHALLENGE_BLANK = aMgr.GetImageThrow("IMAGE_CHALLENGE_BLANK");
		IMAGE_CHALLENGE_THUMBNAILS = aMgr.GetImageThrow("IMAGE_CHALLENGE_THUMBNAILS");
		IMAGE_CHALLENGE_WINDOW = aMgr.GetImageThrow("IMAGE_CHALLENGE_WINDOW");
		IMAGE_CHALLENGE_WINDOW_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_CHALLENGE_WINDOW_HIGHLIGHT");
		IMAGE_LOCK = aMgr.GetImageThrow("IMAGE_LOCK");
		IMAGE_LOCK_OPEN = aMgr.GetImageThrow("IMAGE_LOCK_OPEN");
		IMAGE_SURVIVAL_THUMBNAILS = aMgr.GetImageThrow("IMAGE_SURVIVAL_THUMBNAILS");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                              
Font* Sexier::FONT_BRIANNETOD32;
Font* Sexier::FONT_BRIANNETOD32BLACK;
Image* Sexier::IMAGE_CREDITS_PLAYBUTTON;
Image* Sexier::IMAGE_CREDITS_ZOMBIENOTE;
Image* Sexier::IMAGE_REANIM_CREDITS_DISCOLIGHTS;
Image* Sexier::IMAGE_REANIM_CREDITS_FOGMACHINE;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING1;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING2;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING3;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING4;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING5;
Image* Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_WINK;

bool Sexier::ExtractDelayLoad_CreditsResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		FONT_BRIANNETOD32 = aMgr.GetFontThrow("FONT_BRIANNETOD32");
		FONT_BRIANNETOD32BLACK = aMgr.GetFontThrow("FONT_BRIANNETOD32BLACK");
		IMAGE_CREDITS_PLAYBUTTON = aMgr.GetImageThrow("IMAGE_CREDITS_PLAYBUTTON");
		IMAGE_CREDITS_ZOMBIENOTE = aMgr.GetImageThrow("IMAGE_CREDITS_ZOMBIENOTE");
		IMAGE_REANIM_CREDITS_DISCOLIGHTS = aMgr.GetImageThrow("IMAGE_REANIM_CREDITS_DISCOLIGHTS");
		IMAGE_REANIM_CREDITS_FOGMACHINE = aMgr.GetImageThrow("IMAGE_REANIM_CREDITS_FOGMACHINE");
		IMAGE_REANIM_SUNFLOWER_HEAD_SING1 = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_SING1");
		IMAGE_REANIM_SUNFLOWER_HEAD_SING2 = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_SING2");
		IMAGE_REANIM_SUNFLOWER_HEAD_SING3 = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_SING3");
		IMAGE_REANIM_SUNFLOWER_HEAD_SING4 = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_SING4");
		IMAGE_REANIM_SUNFLOWER_HEAD_SING5 = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_SING5");
		IMAGE_REANIM_SUNFLOWER_HEAD_WINK = aMgr.GetImageThrow("IMAGE_REANIM_SUNFLOWER_HEAD_WINK");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                       
Image* Sexier::IMAGE_BACKGROUND_GREENHOUSE;

bool Sexier::ExtractDelayLoad_GreenHouseGardenResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND_GREENHOUSE = aMgr.GetImageThrow("IMAGE_BACKGROUND_GREENHOUSE");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                        
Image* Sexier::IMAGE_BACKGROUND_GREENHOUSE_OVERLAY;

bool Sexier::ExtractDelayLoad_GreenHouseOverlayResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND_GREENHOUSE_OVERLAY = aMgr.GetImageThrow("IMAGE_BACKGROUND_GREENHOUSE_OVERLAY");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                     
Image* Sexier::IMAGE_BACKGROUND_MUSHROOMGARDEN;

bool Sexier::ExtractDelayLoad_MushroomGardenResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BACKGROUND_MUSHROOMGARDEN = aMgr.GetImageThrow("IMAGE_BACKGROUND_MUSHROOMGARDEN");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                            
Image* Sexier::IMAGE_STORE_AQUARIUMGARDENICON;
Image* Sexier::IMAGE_STORE_BACKGROUND;
Image* Sexier::IMAGE_STORE_BACKGROUNDNIGHT;
Image* Sexier::IMAGE_STORE_CAR;
Image* Sexier::IMAGE_STORE_CARCLOSED;
Image* Sexier::IMAGE_STORE_CARCLOSED_NIGHT;
Image* Sexier::IMAGE_STORE_CAR_NIGHT;
Image* Sexier::IMAGE_STORE_FIRSTAIDWALLNUTICON;
Image* Sexier::IMAGE_STORE_HATCHBACKOPEN;
Image* Sexier::IMAGE_STORE_MAINMENUBUTTON;
Image* Sexier::IMAGE_STORE_MAINMENUBUTTONDOWN;
Image* Sexier::IMAGE_STORE_MAINMENUBUTTONHIGHLIGHT;
Image* Sexier::IMAGE_STORE_MUSHROOMGARDENICON;
Image* Sexier::IMAGE_STORE_NEXTBUTTON;
Image* Sexier::IMAGE_STORE_NEXTBUTTONDISABLED;
Image* Sexier::IMAGE_STORE_NEXTBUTTONHIGHLIGHT;
Image* Sexier::IMAGE_STORE_PACKETUPGRADE;
Image* Sexier::IMAGE_STORE_PREVBUTTON;
Image* Sexier::IMAGE_STORE_PREVBUTTONDISABLED;
Image* Sexier::IMAGE_STORE_PREVBUTTONHIGHLIGHT;
Image* Sexier::IMAGE_STORE_PRICETAG;
Image* Sexier::IMAGE_STORE_PVZICON;
Image* Sexier::IMAGE_STORE_SIGN;
Image* Sexier::IMAGE_STORE_TREEOFWISDOMICON;

bool Sexier::ExtractDelayLoad_StoreResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_STORE_AQUARIUMGARDENICON = aMgr.GetImageThrow("IMAGE_STORE_AQUARIUMGARDENICON");
		IMAGE_STORE_BACKGROUND = aMgr.GetImageThrow("IMAGE_STORE_BACKGROUND");
		IMAGE_STORE_BACKGROUNDNIGHT = aMgr.GetImageThrow("IMAGE_STORE_BACKGROUNDNIGHT");
		IMAGE_STORE_CAR = aMgr.GetImageThrow("IMAGE_STORE_CAR");
		IMAGE_STORE_CARCLOSED = aMgr.GetImageThrow("IMAGE_STORE_CARCLOSED");
		IMAGE_STORE_CARCLOSED_NIGHT = aMgr.GetImageThrow("IMAGE_STORE_CARCLOSED_NIGHT");
		IMAGE_STORE_CAR_NIGHT = aMgr.GetImageThrow("IMAGE_STORE_CAR_NIGHT");
		IMAGE_STORE_FIRSTAIDWALLNUTICON = aMgr.GetImageThrow("IMAGE_STORE_FIRSTAIDWALLNUTICON");
		IMAGE_STORE_HATCHBACKOPEN = aMgr.GetImageThrow("IMAGE_STORE_HATCHBACKOPEN");
		IMAGE_STORE_MAINMENUBUTTON = aMgr.GetImageThrow("IMAGE_STORE_MAINMENUBUTTON");
		IMAGE_STORE_MAINMENUBUTTONDOWN = aMgr.GetImageThrow("IMAGE_STORE_MAINMENUBUTTONDOWN");
		IMAGE_STORE_MAINMENUBUTTONHIGHLIGHT = aMgr.GetImageThrow("IMAGE_STORE_MAINMENUBUTTONHIGHLIGHT");
		IMAGE_STORE_MUSHROOMGARDENICON = aMgr.GetImageThrow("IMAGE_STORE_MUSHROOMGARDENICON");
		IMAGE_STORE_NEXTBUTTON = aMgr.GetImageThrow("IMAGE_STORE_NEXTBUTTON");
		IMAGE_STORE_NEXTBUTTONDISABLED = aMgr.GetImageThrow("IMAGE_STORE_NEXTBUTTONDISABLED");
		IMAGE_STORE_NEXTBUTTONHIGHLIGHT = aMgr.GetImageThrow("IMAGE_STORE_NEXTBUTTONHIGHLIGHT");
		IMAGE_STORE_PACKETUPGRADE = aMgr.GetImageThrow("IMAGE_STORE_PACKETUPGRADE");
		IMAGE_STORE_PREVBUTTON = aMgr.GetImageThrow("IMAGE_STORE_PREVBUTTON");
		IMAGE_STORE_PREVBUTTONDISABLED = aMgr.GetImageThrow("IMAGE_STORE_PREVBUTTONDISABLED");
		IMAGE_STORE_PREVBUTTONHIGHLIGHT = aMgr.GetImageThrow("IMAGE_STORE_PREVBUTTONHIGHLIGHT");
		IMAGE_STORE_PRICETAG = aMgr.GetImageThrow("IMAGE_STORE_PRICETAG");
		IMAGE_STORE_PVZICON = aMgr.GetImageThrow("IMAGE_STORE_PVZICON");
		IMAGE_STORE_SIGN = aMgr.GetImageThrow("IMAGE_STORE_SIGN");
		IMAGE_STORE_TREEOFWISDOMICON = aMgr.GetImageThrow("IMAGE_STORE_TREEOFWISDOMICON");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                   

bool Sexier::ExtractDelayLoad_TreeOfWisdomResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                      
Image* Sexier::IMAGE_ZOMBIE_FINAL_NOTE;

bool Sexier::ExtractDelayLoad_ZombieFinalNoteResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_FINAL_NOTE = aMgr.GetImageThrow("IMAGE_ZOMBIE_FINAL_NOTE");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                 
Image* Sexier::IMAGE_ZOMBIE_NOTE;

bool Sexier::ExtractDelayLoad_ZombieNoteResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_ZOMBIE_NOTE1;

bool Sexier::ExtractDelayLoad_ZombieNote1Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE1 = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE1");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_ZOMBIE_NOTE2;

bool Sexier::ExtractDelayLoad_ZombieNote2Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE2 = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE2");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_ZOMBIE_NOTE3;

bool Sexier::ExtractDelayLoad_ZombieNote3Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE3 = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE3");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                  
Image* Sexier::IMAGE_ZOMBIE_NOTE4;

bool Sexier::ExtractDelayLoad_ZombieNote4Resources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE4 = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE4");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                     
Image* Sexier::IMAGE_ZOMBIE_NOTE_HELP;

bool Sexier::ExtractDelayLoad_ZombieNoteHelpResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBIE_NOTE_HELP = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE_HELP");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                                   
Image* Sexier::IMAGE_AQUARIUM1;
Image* Sexier::IMAGE_WAVECENTER;
Image* Sexier::IMAGE_WAVESIDE;

bool Sexier::ExtractDelayLoad_ZombiquariumResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_AQUARIUM1 = aMgr.GetImageThrow("IMAGE_AQUARIUM1");
		IMAGE_WAVECENTER = aMgr.GetImageThrow("IMAGE_WAVECENTER");
		IMAGE_WAVESIDE = aMgr.GetImageThrow("IMAGE_WAVESIDE");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                 
Image* Sexier::IMAGE_BLANK;
Image* Sexier::IMAGE_PARTNER_LOGO;
Image* Sexier::IMAGE_POPCAP_LOGO;

bool Sexier::ExtractInitResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_BLANK = aMgr.GetImageThrow("IMAGE_BLANK");
		IMAGE_PARTNER_LOGO = aMgr.GetImageThrow("IMAGE_PARTNER_LOGO");
		IMAGE_POPCAP_LOGO = aMgr.GetImageThrow("IMAGE_POPCAP_LOGO");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                      
Font* Sexier::FONT_BRIANNETOD16;
Image* Sexier::IMAGE_LOADBAR_DIRT;
Image* Sexier::IMAGE_LOADBAR_GRASS;
Image* Sexier::IMAGE_PVZ_LOGO;
Image* Sexier::IMAGE_REANIM_SODROLLCAP;
Image* Sexier::IMAGE_TITLESCREEN;
int Sexier::SOUND_BUTTONCLICK;
int Sexier::SOUND_LOADINGBAR_FLOWER;
int Sexier::SOUND_LOADINGBAR_ZOMBIE;

bool Sexier::ExtractLoaderBarResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		FONT_BRIANNETOD16 = aMgr.GetFontThrow("FONT_BRIANNETOD16");
		IMAGE_LOADBAR_DIRT = aMgr.GetImageThrow("IMAGE_LOADBAR_DIRT");
		IMAGE_LOADBAR_GRASS = aMgr.GetImageThrow("IMAGE_LOADBAR_GRASS");
		IMAGE_PVZ_LOGO = aMgr.GetImageThrow("IMAGE_PVZ_LOGO");
		IMAGE_REANIM_SODROLLCAP = aMgr.GetImageThrow("IMAGE_REANIM_SODROLLCAP");
		IMAGE_TITLESCREEN = aMgr.GetImageThrow("IMAGE_TITLESCREEN");
		SOUND_BUTTONCLICK = aMgr.GetSoundThrow("SOUND_BUTTONCLICK");
		SOUND_LOADINGBAR_FLOWER = aMgr.GetSoundThrow("SOUND_LOADINGBAR_FLOWER");
		SOUND_LOADINGBAR_ZOMBIE = aMgr.GetSoundThrow("SOUND_LOADINGBAR_ZOMBIE");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                         
Font* Sexier::FONT_BRIANNETOD12;
Font* Sexier::FONT_CONTINUUMBOLD14;
Font* Sexier::FONT_CONTINUUMBOLD14OUTLINE;
Font* Sexier::FONT_DWARVENTODCRAFT12;
Font* Sexier::FONT_DWARVENTODCRAFT15;
Font* Sexier::FONT_DWARVENTODCRAFT18;
Font* Sexier::FONT_DWARVENTODCRAFT18BRIGHTGREENINSET;
Font* Sexier::FONT_DWARVENTODCRAFT18GREENINSET;
Font* Sexier::FONT_DWARVENTODCRAFT18YELLOW;
Font* Sexier::FONT_DWARVENTODCRAFT24;
Font* Sexier::FONT_DWARVENTODCRAFT36BRIGHTGREENINSET;
Font* Sexier::FONT_DWARVENTODCRAFT36GREENINSET;
Font* Sexier::FONT_HOUSEOFTERROR16;
Font* Sexier::FONT_HOUSEOFTERROR20;
Font* Sexier::FONT_HOUSEOFTERROR28;
Image* Sexier::FONT_IMAGE_HOUSEOFTERROR28;
Font* Sexier::FONT_PICO129;
Font* Sexier::FONT_TINYBOLD;

bool Sexier::ExtractLoadingFontsResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
		FONT_BRIANNETOD12 = aMgr.GetFontThrow("FONT_BRIANNETOD12");
		FONT_CONTINUUMBOLD14 = aMgr.GetFontThrow("FONT_CONTINUUMBOLD14");
		FONT_CONTINUUMBOLD14OUTLINE = aMgr.GetFontThrow("FONT_CONTINUUMBOLD14OUTLINE");
		FONT_DWARVENTODCRAFT12 = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT12");
		FONT_DWARVENTODCRAFT15 = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT15");
		FONT_DWARVENTODCRAFT18 = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT18");
		FONT_DWARVENTODCRAFT18BRIGHTGREENINSET = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT18BRIGHTGREENINSET");
		FONT_DWARVENTODCRAFT18GREENINSET = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT18GREENINSET");
		FONT_DWARVENTODCRAFT18YELLOW = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT18YELLOW");
		FONT_DWARVENTODCRAFT24 = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT24");
		FONT_DWARVENTODCRAFT36BRIGHTGREENINSET = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT36BRIGHTGREENINSET");
		FONT_DWARVENTODCRAFT36GREENINSET = aMgr.GetFontThrow("FONT_DWARVENTODCRAFT36GREENINSET");
		FONT_HOUSEOFTERROR16 = aMgr.GetFontThrow("FONT_HOUSEOFTERROR16");
		FONT_HOUSEOFTERROR20 = aMgr.GetFontThrow("FONT_HOUSEOFTERROR20");
		FONT_HOUSEOFTERROR28 = aMgr.GetFontThrow("FONT_HOUSEOFTERROR28");
		FONT_IMAGE_HOUSEOFTERROR28 = aMgr.GetImageThrow("FONT_IMAGE_HOUSEOFTERROR28");
		FONT_PICO129 = aMgr.GetFontThrow("FONT_PICO129");
		FONT_TINYBOLD = aMgr.GetFontThrow("FONT_TINYBOLD");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                          
Image* Sexier::IMAGE_ACHEESEMENTS_BACK_HIGHLIGHT;
Image* Sexier::IMAGE_ACHEESEMENTS_BEJEWELED;
Image* Sexier::IMAGE_ACHEESEMENTS_BOOKWORM;
Image* Sexier::IMAGE_ACHEESEMENTS_CHINA;
Image* Sexier::IMAGE_ACHEESEMENTS_CHUZZLE;
Image* Sexier::IMAGE_ACHEESEMENTS_HOLE_TILE;
Image* Sexier::IMAGE_ACHEESEMENTS_ICONS;
Image* Sexier::IMAGE_ACHEESEMENTS_MORE_BUTTON;
Image* Sexier::IMAGE_ACHEESEMENTS_MORE_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ACHEESEMENTS_MORE_ROCK;
Image* Sexier::IMAGE_ACHEESEMENTS_PEGGLE;
Image* Sexier::IMAGE_ACHEESEMENTS_PIPE;
Image* Sexier::IMAGE_ACHEESEMENTS_TOP_BUTTON;
Image* Sexier::IMAGE_ACHEESEMENTS_TOP_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ACHEESEMENTS_ZUMA;
Image* Sexier::IMAGE_ALMANAC;
Image* Sexier::IMAGE_ALMANAC_IMITATER;
Image* Sexier::IMAGE_AWARDPICKUPGLOW;
Image* Sexier::IMAGE_BEGHOULED_TWIST_OVERLAY;
Image* Sexier::IMAGE_BRAIN;
Image* Sexier::IMAGE_BUG_SPRAY;
Image* Sexier::IMAGE_BUNGEECORD;
Image* Sexier::IMAGE_BUNGEETARGET;
Image* Sexier::IMAGE_BUTTON_DOWN_LEFT;
Image* Sexier::IMAGE_BUTTON_DOWN_MIDDLE;
Image* Sexier::IMAGE_BUTTON_DOWN_RIGHT;
Image* Sexier::IMAGE_BUTTON_LEFT;
Image* Sexier::IMAGE_BUTTON_MIDDLE;
Image* Sexier::IMAGE_BUTTON_RIGHT;
Image* Sexier::IMAGE_CARKEYS;
Image* Sexier::IMAGE_CHOCOLATE;
Image* Sexier::IMAGE_COBCANNON_POPCORN;
Image* Sexier::IMAGE_COBCANNON_TARGET;
Image* Sexier::IMAGE_COBCANNON_TARGET_SHADOW;
Image* Sexier::IMAGE_COINBANK;
Image* Sexier::IMAGE_CONVEYORBELT;
Image* Sexier::IMAGE_CONVEYORBELT_BACKDROP;
Image* Sexier::IMAGE_CRATER;
Image* Sexier::IMAGE_CRATER_FADING;
Image* Sexier::IMAGE_CRATER_ROOF_CENTER;
Image* Sexier::IMAGE_CRATER_ROOF_LEFT;
Image* Sexier::IMAGE_CRATER_WATER_DAY;
Image* Sexier::IMAGE_CRATER_WATER_NIGHT;
Image* Sexier::IMAGE_DIALOG_BIGBOTTOMLEFT;
Image* Sexier::IMAGE_DIALOG_BIGBOTTOMMIDDLE;
Image* Sexier::IMAGE_DIALOG_BIGBOTTOMRIGHT;
Image* Sexier::IMAGE_DIALOG_BOTTOMLEFT;
Image* Sexier::IMAGE_DIALOG_BOTTOMMIDDLE;
Image* Sexier::IMAGE_DIALOG_BOTTOMRIGHT;
Image* Sexier::IMAGE_DIALOG_CENTERLEFT;
Image* Sexier::IMAGE_DIALOG_CENTERMIDDLE;
Image* Sexier::IMAGE_DIALOG_CENTERRIGHT;
Image* Sexier::IMAGE_DIALOG_HEADER;
Image* Sexier::IMAGE_DIALOG_TOPLEFT;
Image* Sexier::IMAGE_DIALOG_TOPMIDDLE;
Image* Sexier::IMAGE_DIALOG_TOPRIGHT;
Image* Sexier::IMAGE_DIRTBIG;
Image* Sexier::IMAGE_DIRTSMALL;
Image* Sexier::IMAGE_DOOMSHROOM_EXPLOSION_BASE;
Image* Sexier::IMAGE_DUST_PUFFS;
Image* Sexier::IMAGE_ZOMBIE_FLAGPOLE1;
Image* Sexier::IMAGE_ZOMBIE_FLAGPOLE3;
Image* Sexier::IMAGE_LENSEFLARE;
Image* Sexier::IMAGE_LENSEFLARE2;
Image* Sexier::IMAGE_LENSEFLARE3;
Image* Sexier::IMAGE_LENSEFLARE4;
Image* Sexier::IMAGE_LENSEFLARE5;
Image* Sexier::IMAGE_LENSEFLARE6;
Image* Sexier::IMAGE_LENSEFLARE7;
Image* Sexier::IMAGE_BOMB_INDICATOR;
Image* Sexier::IMAGE_STRIPECROWS;
Image* Sexier::IMAGE_CAGEICON;
Image* Sexier::IMAGE_ZOMBIEMETALGEAR;
Image* Sexier::IMAGE_EDITBOX;
Image* Sexier::IMAGE_FERTILIZER;
Image* Sexier::IMAGE_FLAGMETER;
Image* Sexier::IMAGE_FLAGMETERLEVELPROGRESS;
Image* Sexier::IMAGE_FLAGMETERPARTS;
Image* Sexier::IMAGE_ICE;
Image* Sexier::IMAGE_ICETRAP;
Image* Sexier::IMAGE_ICETRAP2;
Image* Sexier::IMAGE_ICETRAP_PARTICLES;
Image* Sexier::IMAGE_ICE_CAP;
Image* Sexier::IMAGE_ICE_SPARKLES;
Image* Sexier::IMAGE_ICON_POOLCLEANER;
Image* Sexier::IMAGE_ICON_RAKE;
Image* Sexier::IMAGE_ICON_ROOFCLEANER;
Image* Sexier::IMAGE_IMITATERCLOUDS;
Image* Sexier::IMAGE_IMITATERPUFFS;
Image* Sexier::IMAGE_BEEHIVE;
Image* Sexier::IMAGE_STINGER;
Image* Sexier::IMAGE_CHERRYBOMB;
Image* Sexier::IMAGE_ICEBERG;
Image* Sexier::IMAGE_DUPLICATOR;
Image* Sexier::IMAGE_YAMPOLINE;
Image* Sexier::IMAGE_NUKECUMBER;
Image* Sexier::IMAGE_IMITATERSEED;
Image* Sexier::IMAGE_IMITATERSEEDDISABLED;
Image* Sexier::IMAGE_MELONPULT_PARTICLES;
Image* Sexier::IMAGE_MINIGAME_TROPHY;
Image* Sexier::IMAGE_MONEYBAG;
Image* Sexier::IMAGE_MONEYBAG_HI_RES;
Image* Sexier::IMAGE_NIGHT_GRAVE_GRAPHIC;
Image* Sexier::IMAGE_OPTIONS_BACKTOGAMEBUTTON0;
Image* Sexier::IMAGE_OPTIONS_BACKTOGAMEBUTTON2;
Image* Sexier::IMAGE_OPTIONS_CHECKBOX0;
Image* Sexier::IMAGE_OPTIONS_CHECKBOX1;
Image* Sexier::IMAGE_OPTIONS_MENUBACK;
Image* Sexier::IMAGE_OPTIONS_SLIDERKNOB2;
Image* Sexier::IMAGE_OPTIONS_SLIDERSLOT;
Image* Sexier::IMAGE_PACKET_PLANTS;
Image* Sexier::IMAGE_PEA_PARTICLES;
Image* Sexier::IMAGE_PEA_SHADOWS;
Image* Sexier::IMAGE_PEA_SPLATS;
Image* Sexier::IMAGE_SPIKE_PARTICLES;
Image* Sexier::IMAGE_SPIKE_SPLATS;
Image* Sexier::IMAGE_PHONOGRAPH;
Image* Sexier::IMAGE_PINATA;
Image* Sexier::IMAGE_PLANTSHADOW;
Image* Sexier::IMAGE_PLANTSHADOW2;
Image* Sexier::IMAGE_PLANTSPEECHBUBBLE;
Image* Sexier::IMAGE_POOL;
Image* Sexier::IMAGE_POOLSPARKLY;
Image* Sexier::IMAGE_POOL_BASE;
Image* Sexier::IMAGE_POOL_BASE_NIGHT;
Image* Sexier::IMAGE_POOL_CAUSTIC_EFFECT;
Image* Sexier::IMAGE_POOL_NIGHT;
Image* Sexier::IMAGE_POOL_SHADING;
Image* Sexier::IMAGE_POOL_SHADING_NIGHT;
Image* Sexier::IMAGE_POTATOMINE_PARTICLES;
Image* Sexier::IMAGE_PRESENT;
Image* Sexier::IMAGE_PRESENTOPEN;
Image* Sexier::IMAGE_PROJECTILECACTUS;
Image* Sexier::IMAGE_PROJECTILE;
Image* Sexier::IMAGE_PROJECTILEPEA;
Image* Sexier::IMAGE_PROJECTILESNOWPEA;
Image* Sexier::IMAGE_PROJECTILE_STAR;
Image* Sexier::IMAGE_PUFFSHROOM_PUFF1;
Image* Sexier::IMAGE_SELECTOR_MORE_BUTTON;
Image* Sexier::IMAGE_SELECTOR_MORE_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_SELECTOR_MORE_SIGN;
Image* Sexier::IMAGE_QUICKPLAY_BACK_BUTTON;
Image* Sexier::IMAGE_QUICKPLAY_BACK_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_QUICKPLAY_MINIGAMES_BUTTON;
Image* Sexier::IMAGE_QUICKPLAY_MINIGAMES_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_QUICKPLAY_MINIGAMES_CLOUD;
Image* Sexier::IMAGE_QUICKPLAY_PUZZLES_BUTTON;
Image* Sexier::IMAGE_QUICKPLAY_PUZZLES_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_QUICKPLAY_PUZZLES_CLOUD;
Image* Sexier::IMAGE_QUICKPLAY_SURVIVAL_BUTTON;
Image* Sexier::IMAGE_QUICKPLAY_SURVIVAL_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_QUICKPLAY_SURVIVAL_CLOUD;
Image* Sexier::IMAGE_QUICKPLAY_SIGN;
Image* Sexier::IMAGE_QUICKPLAY_SIGN_HIGHLIGHT;
Image* Sexier::IMAGE_RAIN;
Image* Sexier::IMAGE_REANIM_CABBAGEPULT_CABBAGE;
Image* Sexier::IMAGE_REANIM_COBCANNON_COB;
Image* Sexier::IMAGE_REANIM_COINGLOW;
Image* Sexier::IMAGE_REANIM_COIN_GOLD_DOLLAR;
Image* Sexier::IMAGE_REANIM_COIN_SILVER_DOLLAR;
Image* Sexier::IMAGE_REANIM_CORNPULT_BUTTER;
Image* Sexier::IMAGE_REANIM_CORNPULT_BUTTER_SPLAT;
Image* Sexier::IMAGE_REANIM_CORNPULT_KERNAL;
Image* Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH1;
Image* Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH4;
Image* Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH5;
Image* Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH6;
Image* Sexier::IMAGE_REANIM_DIAMOND;
Image* Sexier::IMAGE_REANIM_GARLIC_BODY2;
Image* Sexier::IMAGE_REANIM_GARLIC_BODY3;
Image* Sexier::IMAGE_REANIM_MELONPULT_MELON;
Image* Sexier::IMAGE_REANIM_POT_TOP_DARK;
Image* Sexier::IMAGE_REANIM_PUMPKIN_DAMAGE1;
Image* Sexier::IMAGE_REANIM_PUMPKIN_DAMAGE3;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_BUTTON;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_HIGHLIGHT;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_ALMANAC_SHADOW;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_BG;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_BUTTON;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_HIGHLIGHT;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_KEY_SHADOW;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_BUTTON;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_HIGHLIGHT;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_BUTTON;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_HIGHLIGHT;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_BUTTON;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_HIGHLIGHT;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_WOODSIGN2_PRESS;
Image* Sexier::IMAGE_REANIM_SELECTORSCREEN_WOODSIGN3_PRESS;
Image* Sexier::IMAGE_REANIM_STINKY_TURN3;
Image* Sexier::IMAGE_REANIM_TALLNUT_CRACKED1;
Image* Sexier::IMAGE_REANIM_TALLNUT_CRACKED2;
Image* Sexier::IMAGE_REANIM_TREE_BG;
Image* Sexier::IMAGE_REANIM_WALLNUT_BODY;
Image* Sexier::IMAGE_REANIM_WALLNUT_CRACKED1;
Image* Sexier::IMAGE_REANIM_WALLNUT_CRACKED2;
Image* Sexier::IMAGE_REANIM_WINTERMELON_PROJECTILE;
Image* Sexier::IMAGE_REANIM_ZENGARDEN_BUGSPRAY_BOTTLE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BALLOON_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_EYEGLOW_BLUE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_ICEBALL;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_MOUTHGLOW_BLUE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_RV2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BUCKET1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BUCKET2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BUCKET3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BUNGI_HEAD_SCARED;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_BASKETBALL;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE_WITHBALL;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_WITHBALL;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_SIDING_DAMAGE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CONE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CONE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_CONE3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DANCER_INNERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DOLPHINRIDER_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FLAG1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FLAG3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_DUCKXING;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_FOOT2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2_REDEYE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD_REDEYE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_OUTERARM_LOWER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_ZOMBIE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_HEAD_GROSSOUT;
Image* Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES4;
Image* Sexier::IMAGE_REANIM_ZOMBIE_IMP_ARM1_BONE;
Image* Sexier::IMAGE_REANIM_ZOMBIE_IMP_ARM2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_JACKBOX_BOX;
Image* Sexier::IMAGE_REANIM_ZOMBIE_JACKBOX_OUTERARM_LOWER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BACKUP_INNERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_BACKUP_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_LADDER_5;
Image* Sexier::IMAGE_REANIM_ZOMBIE_LADDER_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_MUSTACHE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_MUSTACHE3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_OUTERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_LOWER;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_MADHEAD;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKHANDS2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_POLEVAULTER_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR3;
Image* Sexier::IMAGE_REANIM_ZOMBIE_SNORKLE_HEAD;
Image* Sexier::IMAGE_REANIM_ZOMBIE_SNORKLE_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_HAND;
Image* Sexier::IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_UPPER2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_WHEEL_FLAT;
Image* Sexier::IMAGE_ROCKSMALL;
Image* Sexier::IMAGE_SCARY_POT;
Image* Sexier::IMAGE_SEEDBANK;
Image* Sexier::IMAGE_SEEDCHOOSER_BACKGROUND;
Image* Sexier::IMAGE_SEEDCHOOSER_BUTTON;
Image* Sexier::IMAGE_SEEDCHOOSER_BUTTON2;
Image* Sexier::IMAGE_SEEDCHOOSER_BUTTON2_GLOW;
Image* Sexier::IMAGE_SEEDCHOOSER_BUTTON_DISABLED;
Image* Sexier::IMAGE_SEEDCHOOSER_BUTTON_GLOW;
Image* Sexier::IMAGE_SEEDCHOOSER_IMITATERADDON;
Image* Sexier::IMAGE_SEEDPACKETFLASH;
Image* Sexier::IMAGE_SEEDPACKETSILHOUETTE;
Image* Sexier::IMAGE_SEEDPACKET_LARGER;
Image* Sexier::IMAGE_SEEDPACKETUPGRADE_LARGER;
Image* Sexier::IMAGE_SEEDPACKETIMITATER_LARGER;
Image* Sexier::IMAGE_SEED_SELECTOR;
Image* Sexier::IMAGE_P1_ARROW;
Image* Sexier::IMAGE_SEEDS;
Image* Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_BG;
Image* Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL;
Image* Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL_PRESS;
Image* Sexier::IMAGE_SELECTORSCREEN_ALMANAC;
Image* Sexier::IMAGE_SELECTORSCREEN_ALMANACHIGHLIGHT;
Image* Sexier::IMAGE_SELECTORSCREEN_HELP1;
Image* Sexier::IMAGE_SELECTORSCREEN_HELP2;
Image* Sexier::IMAGE_SELECTORSCREEN_LEVELNUMBERS;
Image* Sexier::IMAGE_SELECTORSCREEN_MOREWAYSTOPLAY_BG;
Image* Sexier::IMAGE_SELECTORSCREEN_OPTIONS1;
Image* Sexier::IMAGE_SELECTORSCREEN_OPTIONS2;
Image* Sexier::IMAGE_SELECTORSCREEN_QUIT1;
Image* Sexier::IMAGE_SELECTORSCREEN_QUIT2;
Image* Sexier::IMAGE_SELECTORSCREEN_STORE;
Image* Sexier::IMAGE_SELECTORSCREEN_STOREHIGHLIGHT;
Image* Sexier::IMAGE_SELECTORSCREEN_ZENGARDEN;
Image* Sexier::IMAGE_SELECTORSCREEN_ZENGARDENHIGHLIGHT;
Image* Sexier::IMAGE_SHOVEL;
Image* Sexier::IMAGE_SHOVELBANK;
Image* Sexier::IMAGE_SHOVEL_HI_RES;
Image* Sexier::IMAGE_SLOTMACHINE_OVERLAY;
Image* Sexier::IMAGE_SNOWFLAKES;
Image* Sexier::IMAGE_SNOWPEA_PARTICLES;
Image* Sexier::IMAGE_SNOWPEA_PUFF;
Image* Sexier::IMAGE_SNOWPEA_SPLATS;
Image* Sexier::IMAGE_SPOTLIGHT;
Image* Sexier::IMAGE_SPOTLIGHT2;
Image* Sexier::IMAGE_STAR_PARTICLES;
Image* Sexier::IMAGE_STAR_SPLATS;
Image* Sexier::IMAGE_STORE_SPEECHBUBBLE;
Image* Sexier::IMAGE_STORE_SPEECHBUBBLE2;
Image* Sexier::IMAGE_SUNBANK;
Image* Sexier::IMAGE_SUNFLOWER_TROPHY;
Image* Sexier::IMAGE_TACO;
Image* Sexier::IMAGE_TOMBSTONES;
Image* Sexier::IMAGE_TOMBSTONE_MOUNDS;
Image* Sexier::IMAGE_TREEFOOD;
Image* Sexier::IMAGE_TROPHY;
Image* Sexier::IMAGE_TROPHY_HI_RES;
Image* Sexier::IMAGE_VASE_CHUNKS;
Image* Sexier::IMAGE_WALLNUTPARTICLESLARGE;
Image* Sexier::IMAGE_WALLNUTPARTICLESSMALL;
Image* Sexier::IMAGE_PROPELLER;
Image* Sexier::IMAGE_WALLNUT_BOWLINGSTRIPE;
Image* Sexier::IMAGE_WATERDROP;
Image* Sexier::IMAGE_WATERINGCAN;
Image* Sexier::IMAGE_WATERINGCANGOLD;
Image* Sexier::IMAGE_WATERPARTICLE;
Image* Sexier::IMAGE_WHITEPIXEL;
Image* Sexier::IMAGE_WHITEWATER;
Image* Sexier::IMAGE_WHITEWATER_SHADOW;
Image* Sexier::IMAGE_WINTERMELON_PARTICLES;
Image* Sexier::IMAGE_ZAMBONISMOKE;
Image* Sexier::IMAGE_ZENSHOPBUTTON;
Image* Sexier::IMAGE_ZENSHOPBUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZEN_GARDENGLOVE;
Image* Sexier::IMAGE_ZEN_GOLDTOOLRETICLE;
Image* Sexier::IMAGE_ZEN_MONEYSIGN;
Image* Sexier::IMAGE_ZEN_NEED_ICONS;
Image* Sexier::IMAGE_ZEN_NEXTGARDEN;
Image* Sexier::IMAGE_ZEN_WHEELBARROW;
Image* Sexier::IMAGE_ZOMBIEBACKUPDANCERHEAD;
Image* Sexier::IMAGE_ZOMBIEBALLOONHEAD;
Image* Sexier::IMAGE_ZOMBIEBOBSLEDHEAD;
Image* Sexier::IMAGE_ZOMBIEDANCERHEAD;
Image* Sexier::IMAGE_ZOMBIEDIGGERARM;
Image* Sexier::IMAGE_ZOMBIEDIGGERHEAD;
Image* Sexier::IMAGE_ZOMBIEDOLPHINRIDERHEAD;
Image* Sexier::IMAGE_ZOMBIEFOOTBALLHEAD;
Image* Sexier::IMAGE_ZOMBIEFUTUREGLASSES;
Image* Sexier::IMAGE_ZOMBIEIMPHEAD;
Image* Sexier::IMAGE_ZOMBIEJACKBOXARM;
Image* Sexier::IMAGE_ZOMBIELADDERHEAD;
Image* Sexier::IMAGE_ZOMBIEPOGO;
Image* Sexier::IMAGE_ZOMBIEPOLEVAULTERHEAD;
Image* Sexier::IMAGE_ZOMBIEPOLE;
Image* Sexier::IMAGE_ZOMBIEYETIHEAD;
Image* Sexier::IMAGE_ZOMBIENEWSPAPERHEAD;
Image* Sexier::IMAGE_ZOMBIENEWSPAPERMADHEAD;
Image* Sexier::IMAGE_ZOMBIEJACKBOXHEAD;
Image* Sexier::IMAGE_ZOMBIESNORKLEARM;
Image* Sexier::IMAGE_ZOMBIEDOG;
Image* Sexier::IMAGE_PROPELLERZOMBIE;
Image* Sexier::IMAGE_ZOMBIE;
Image* Sexier::IMAGE_ZOMBIE_BOBSLED1;
Image* Sexier::IMAGE_ZOMBIE_BOBSLED2;
Image* Sexier::IMAGE_ZOMBIE_BOBSLED3;
Image* Sexier::IMAGE_ZOMBIE_BOBSLED4;
Image* Sexier::IMAGE_ZOMBIE_BOBSLED_INSIDE;
Image* Sexier::IMAGE_ZOMBIE_BOSS_FIREBALL_GROUNDPARTICLES;
Image* Sexier::IMAGE_ZOMBIE_BOSS_FIREBALL_PARTICLES;
Image* Sexier::IMAGE_ZOMBIE_BOSS_ICEBALL_GROUNDPARTICLES;
Image* Sexier::IMAGE_ZOMBIE_BOSS_ICEBALL_PARTICLES;
Image* Sexier::IMAGE_ZOMBIE_NOTE_SMALL;
Image* Sexier::IMAGE_ZOMBIE_SEAWEED;
Image* Sexier::IMAGE_ZOMBOSS_PARTICLES;
Image* Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN1;
Image* Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN2;
Image* Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN3;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED2;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_POWERED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_POWERED;
Image* Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_POWERED;
Image* Sexier::IMAGE_SCROLLBG;
Image* Sexier::IMAGE_SCROLLOVERLAY;
Image* Sexier::IMAGE_PAUSE_BUTTON;
Image* Sexier::IMAGE_PAUSE_BUTTON_PRESSED;
Image* Sexier::IMAGE_SPEEDUP_BUTTON;
Image* Sexier::IMAGE_SPEEDUP_BUTTON_PRESSED;
Image* Sexier::IMAGE_SLOWDOWN_BUTTON;
Image* Sexier::IMAGE_SLOWDOWN_BUTTON_PRESSED;
Image* Sexier::IMAGE_UNLOCK_BUTTON;
Image* Sexier::IMAGE_UNLOCK_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_UNLOCK_BUTTON_PRESSED;

bool Sexier::ExtractLoadingImagesResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
#ifdef _HAS_ACHIEVEMENTS
		IMAGE_ACHEESEMENTS_BACK_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_BACK_HIGHLIGHT");
		IMAGE_ACHEESEMENTS_BEJEWELED = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_BEJEWELED");
		IMAGE_ACHEESEMENTS_BOOKWORM = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_BOOKWORM");
		IMAGE_ACHEESEMENTS_CHINA = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_CHINA");
		IMAGE_ACHEESEMENTS_CHUZZLE = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_CHUZZLE");
		IMAGE_ACHEESEMENTS_HOLE_TILE = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_HOLE_TILE");
		IMAGE_ACHEESEMENTS_ICONS = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_ICONS");
		IMAGE_ACHEESEMENTS_MORE_BUTTON = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_MORE_BUTTON");
		IMAGE_ACHEESEMENTS_MORE_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_MORE_BUTTON_HIGHLIGHT");
		IMAGE_ACHEESEMENTS_MORE_ROCK = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_MORE_ROCK");
		IMAGE_ACHEESEMENTS_PEGGLE = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_PEGGLE");
		IMAGE_ACHEESEMENTS_PIPE = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_PIPE");
		IMAGE_ACHEESEMENTS_TOP_BUTTON = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_TOP_BUTTON");
		IMAGE_ACHEESEMENTS_TOP_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_TOP_BUTTON_HIGHLIGHT");
		IMAGE_ACHEESEMENTS_ZUMA = aMgr.GetImageThrow("IMAGE_ACHEESEMENTS_ZUMA");
#endif
		IMAGE_ALMANAC = aMgr.GetImageThrow("IMAGE_ALMANAC");
		IMAGE_ALMANAC_IMITATER = aMgr.GetImageThrow("IMAGE_ALMANAC_IMITATER");
		IMAGE_AWARDPICKUPGLOW = aMgr.GetImageThrow("IMAGE_AWARDPICKUPGLOW");
		IMAGE_BEGHOULED_TWIST_OVERLAY = aMgr.GetImageThrow("IMAGE_BEGHOULED_TWIST_OVERLAY");
		IMAGE_BRAIN = aMgr.GetImageThrow("IMAGE_BRAIN");
		IMAGE_BUG_SPRAY = aMgr.GetImageThrow("IMAGE_BUG_SPRAY");
		IMAGE_BUNGEECORD = aMgr.GetImageThrow("IMAGE_BUNGEECORD");
		IMAGE_BUNGEETARGET = aMgr.GetImageThrow("IMAGE_BUNGEETARGET");
		IMAGE_BUTTON_DOWN_LEFT = aMgr.GetImageThrow("IMAGE_BUTTON_DOWN_LEFT");
		IMAGE_BUTTON_DOWN_MIDDLE = aMgr.GetImageThrow("IMAGE_BUTTON_DOWN_MIDDLE");
		IMAGE_BUTTON_DOWN_RIGHT = aMgr.GetImageThrow("IMAGE_BUTTON_DOWN_RIGHT");
		IMAGE_BUTTON_LEFT = aMgr.GetImageThrow("IMAGE_BUTTON_LEFT");
		IMAGE_BUTTON_MIDDLE = aMgr.GetImageThrow("IMAGE_BUTTON_MIDDLE");
		IMAGE_BUTTON_RIGHT = aMgr.GetImageThrow("IMAGE_BUTTON_RIGHT");
		IMAGE_CARKEYS = aMgr.GetImageThrow("IMAGE_CARKEYS");
		IMAGE_CHOCOLATE = aMgr.GetImageThrow("IMAGE_CHOCOLATE");
		IMAGE_COBCANNON_POPCORN = aMgr.GetImageThrow("IMAGE_COBCANNON_POPCORN");
		IMAGE_COBCANNON_TARGET = aMgr.GetImageThrow("IMAGE_COBCANNON_TARGET");
		IMAGE_COBCANNON_TARGET_SHADOW = aMgr.GetImageThrow("IMAGE_COBCANNON_TARGET_SHADOW");
		IMAGE_COINBANK = aMgr.GetImageThrow("IMAGE_COINBANK");
		IMAGE_CONVEYORBELT = aMgr.GetImageThrow("IMAGE_CONVEYORBELT");
		IMAGE_CONVEYORBELT_BACKDROP = aMgr.GetImageThrow("IMAGE_CONVEYORBELT_BACKDROP");
		IMAGE_CRATER = aMgr.GetImageThrow("IMAGE_CRATER");
		IMAGE_CRATER_FADING = aMgr.GetImageThrow("IMAGE_CRATER_FADING");
		IMAGE_CRATER_ROOF_CENTER = aMgr.GetImageThrow("IMAGE_CRATER_ROOF_CENTER");
		IMAGE_CRATER_ROOF_LEFT = aMgr.GetImageThrow("IMAGE_CRATER_ROOF_LEFT");
		IMAGE_CRATER_WATER_DAY = aMgr.GetImageThrow("IMAGE_CRATER_WATER_DAY");
		IMAGE_CRATER_WATER_NIGHT = aMgr.GetImageThrow("IMAGE_CRATER_WATER_NIGHT");
		IMAGE_DIALOG_BIGBOTTOMLEFT = aMgr.GetImageThrow("IMAGE_DIALOG_BIGBOTTOMLEFT");
		IMAGE_DIALOG_BIGBOTTOMMIDDLE = aMgr.GetImageThrow("IMAGE_DIALOG_BIGBOTTOMMIDDLE");
		IMAGE_DIALOG_BIGBOTTOMRIGHT = aMgr.GetImageThrow("IMAGE_DIALOG_BIGBOTTOMRIGHT");
		IMAGE_DIALOG_BOTTOMLEFT = aMgr.GetImageThrow("IMAGE_DIALOG_BOTTOMLEFT");
		IMAGE_DIALOG_BOTTOMMIDDLE = aMgr.GetImageThrow("IMAGE_DIALOG_BOTTOMMIDDLE");
		IMAGE_DIALOG_BOTTOMRIGHT = aMgr.GetImageThrow("IMAGE_DIALOG_BOTTOMRIGHT");
		IMAGE_DIALOG_CENTERLEFT = aMgr.GetImageThrow("IMAGE_DIALOG_CENTERLEFT");
		IMAGE_DIALOG_CENTERMIDDLE = aMgr.GetImageThrow("IMAGE_DIALOG_CENTERMIDDLE");
		IMAGE_DIALOG_CENTERRIGHT = aMgr.GetImageThrow("IMAGE_DIALOG_CENTERRIGHT");
		IMAGE_DIALOG_HEADER = aMgr.GetImageThrow("IMAGE_DIALOG_HEADER");
		IMAGE_DIALOG_TOPLEFT = aMgr.GetImageThrow("IMAGE_DIALOG_TOPLEFT");
		IMAGE_DIALOG_TOPMIDDLE = aMgr.GetImageThrow("IMAGE_DIALOG_TOPMIDDLE");
		IMAGE_DIALOG_TOPRIGHT = aMgr.GetImageThrow("IMAGE_DIALOG_TOPRIGHT");
		IMAGE_DIRTBIG = aMgr.GetImageThrow("IMAGE_DIRTBIG");
		IMAGE_DIRTSMALL = aMgr.GetImageThrow("IMAGE_DIRTSMALL");
		IMAGE_DOOMSHROOM_EXPLOSION_BASE = aMgr.GetImageThrow("IMAGE_DOOMSHROOM_EXPLOSION_BASE");
		IMAGE_DUST_PUFFS = aMgr.GetImageThrow("IMAGE_DUST_PUFFS");
		IMAGE_ZOMBIE_FLAGPOLE1 = aMgr.GetImageThrow("IMAGE_ZOMBIE_FLAGPOLE1");
		IMAGE_ZOMBIE_FLAGPOLE3 = aMgr.GetImageThrow("IMAGE_ZOMBIE_FLAGPOLE3");
		IMAGE_LENSEFLARE = aMgr.GetImageThrow("IMAGE_LENSEFLARE");
		IMAGE_LENSEFLARE2 = aMgr.GetImageThrow("IMAGE_LENSEFLARE2");
		IMAGE_LENSEFLARE3 = aMgr.GetImageThrow("IMAGE_LENSEFLARE3");
		IMAGE_LENSEFLARE4 = aMgr.GetImageThrow("IMAGE_LENSEFLARE4");
		IMAGE_LENSEFLARE5 = aMgr.GetImageThrow("IMAGE_LENSEFLARE5");
		IMAGE_LENSEFLARE6 = aMgr.GetImageThrow("IMAGE_LENSEFLARE6");
		IMAGE_LENSEFLARE7 = aMgr.GetImageThrow("IMAGE_LENSEFLARE7");
		IMAGE_BOMB_INDICATOR = aMgr.GetImageThrow("IMAGE_BOMB_INDICATOR");
		IMAGE_STRIPECROWS = aMgr.GetImageThrow("IMAGE_STRIPECROWS");
		IMAGE_CAGEICON = aMgr.GetImageThrow("IMAGE_CAGEICON");
		IMAGE_ZOMBIEMETALGEAR = aMgr.GetImageThrow("IMAGE_ZOMBIEMETALGEAR");
		IMAGE_EDITBOX = aMgr.GetImageThrow("IMAGE_EDITBOX");
		IMAGE_FERTILIZER = aMgr.GetImageThrow("IMAGE_FERTILIZER");
		IMAGE_FLAGMETER = aMgr.GetImageThrow("IMAGE_FLAGMETER");
		IMAGE_FLAGMETERLEVELPROGRESS = aMgr.GetImageThrow("IMAGE_FLAGMETERLEVELPROGRESS");
		IMAGE_FLAGMETERPARTS = aMgr.GetImageThrow("IMAGE_FLAGMETERPARTS");
		IMAGE_ICE = aMgr.GetImageThrow("IMAGE_ICE");
		IMAGE_ICETRAP = aMgr.GetImageThrow("IMAGE_ICETRAP");
		IMAGE_ICETRAP2 = aMgr.GetImageThrow("IMAGE_ICETRAP2");
		IMAGE_ICETRAP_PARTICLES = aMgr.GetImageThrow("IMAGE_ICETRAP_PARTICLES");
		IMAGE_ICE_CAP = aMgr.GetImageThrow("IMAGE_ICE_CAP");
		IMAGE_ICE_SPARKLES = aMgr.GetImageThrow("IMAGE_ICE_SPARKLES");
		IMAGE_ICON_POOLCLEANER = aMgr.GetImageThrow("IMAGE_ICON_POOLCLEANER");
		IMAGE_ICON_RAKE = aMgr.GetImageThrow("IMAGE_ICON_RAKE");
		IMAGE_ICON_ROOFCLEANER = aMgr.GetImageThrow("IMAGE_ICON_ROOFCLEANER");
		IMAGE_IMITATERCLOUDS = aMgr.GetImageThrow("IMAGE_IMITATERCLOUDS");
		IMAGE_IMITATERPUFFS = aMgr.GetImageThrow("IMAGE_IMITATERPUFFS");
		IMAGE_BEEHIVE = aMgr.GetImageThrow("IMAGE_BEEHIVE");
		IMAGE_STINGER = aMgr.GetImageThrow("IMAGE_STINGER");
		IMAGE_CHERRYBOMB = aMgr.GetImageThrow("IMAGE_CHERRYBOMB");
		IMAGE_ICEBERG = aMgr.GetImageThrow("IMAGE_ICEBERG");
		IMAGE_DUPLICATOR = aMgr.GetImageThrow("IMAGE_DUPLICATOR");
		IMAGE_YAMPOLINE = aMgr.GetImageThrow("IMAGE_YAMPOLINE");
		IMAGE_NUKECUMBER = aMgr.GetImageThrow("IMAGE_NUKECUMBER");
		IMAGE_IMITATERSEED = aMgr.GetImageThrow("IMAGE_IMITATERSEED");
		IMAGE_IMITATERSEEDDISABLED = aMgr.GetImageThrow("IMAGE_IMITATERSEEDDISABLED");
		IMAGE_MELONPULT_PARTICLES = aMgr.GetImageThrow("IMAGE_MELONPULT_PARTICLES");
		IMAGE_MINIGAME_TROPHY = aMgr.GetImageThrow("IMAGE_MINIGAME_TROPHY");
		IMAGE_MONEYBAG = aMgr.GetImageThrow("IMAGE_MONEYBAG");
		IMAGE_MONEYBAG_HI_RES = aMgr.GetImageThrow("IMAGE_MONEYBAG_HI_RES");
		IMAGE_NIGHT_GRAVE_GRAPHIC = aMgr.GetImageThrow("IMAGE_NIGHT_GRAVE_GRAPHIC");
		IMAGE_OPTIONS_BACKTOGAMEBUTTON0 = aMgr.GetImageThrow("IMAGE_OPTIONS_BACKTOGAMEBUTTON0");
		IMAGE_OPTIONS_BACKTOGAMEBUTTON2 = aMgr.GetImageThrow("IMAGE_OPTIONS_BACKTOGAMEBUTTON2");
		IMAGE_OPTIONS_CHECKBOX0 = aMgr.GetImageThrow("IMAGE_OPTIONS_CHECKBOX0");
		IMAGE_OPTIONS_CHECKBOX1 = aMgr.GetImageThrow("IMAGE_OPTIONS_CHECKBOX1");
		IMAGE_OPTIONS_MENUBACK = aMgr.GetImageThrow("IMAGE_OPTIONS_MENUBACK");
		IMAGE_OPTIONS_SLIDERKNOB2 = aMgr.GetImageThrow("IMAGE_OPTIONS_SLIDERKNOB2");
		IMAGE_OPTIONS_SLIDERSLOT = aMgr.GetImageThrow("IMAGE_OPTIONS_SLIDERSLOT");
		IMAGE_PACKET_PLANTS = aMgr.GetImageThrow("IMAGE_PACKET_PLANTS");
		IMAGE_PEA_PARTICLES = aMgr.GetImageThrow("IMAGE_PEA_PARTICLES");
		IMAGE_PEA_SHADOWS = aMgr.GetImageThrow("IMAGE_PEA_SHADOWS");
		IMAGE_GOOGLYEYE = aMgr.GetImageThrow("IMAGE_GOOGLYEYE");
		IMAGE_PEA_SPLATS = aMgr.GetImageThrow("IMAGE_PEA_SPLATS");
		IMAGE_SPIKE_PARTICLES = aMgr.GetImageThrow("IMAGE_SPIKE_PARTICLES");
		IMAGE_SPIKE_SPLATS = aMgr.GetImageThrow("IMAGE_SPIKE_SPLATS");
		IMAGE_PHONOGRAPH = aMgr.GetImageThrow("IMAGE_PHONOGRAPH");
		IMAGE_PINATA = aMgr.GetImageThrow("IMAGE_PINATA");
		IMAGE_PLANTSHADOW = aMgr.GetImageThrow("IMAGE_PLANTSHADOW");
		IMAGE_PLANTSHADOW2 = aMgr.GetImageThrow("IMAGE_PLANTSHADOW2");
		IMAGE_PLANTSPEECHBUBBLE = aMgr.GetImageThrow("IMAGE_PLANTSPEECHBUBBLE");
		IMAGE_POOL = aMgr.GetImageThrow("IMAGE_POOL");
		IMAGE_POOLSPARKLY = aMgr.GetImageThrow("IMAGE_POOLSPARKLY");
		IMAGE_POOL_BASE = aMgr.GetImageThrow("IMAGE_POOL_BASE");
		IMAGE_POOL_BASE_NIGHT = aMgr.GetImageThrow("IMAGE_POOL_BASE_NIGHT");
		IMAGE_POOL_CAUSTIC_EFFECT = aMgr.GetImageThrow("IMAGE_POOL_CAUSTIC_EFFECT");
		IMAGE_POOL_NIGHT = aMgr.GetImageThrow("IMAGE_POOL_NIGHT");
		IMAGE_POOL_SHADING = aMgr.GetImageThrow("IMAGE_POOL_SHADING");
		IMAGE_POOL_SHADING_NIGHT = aMgr.GetImageThrow("IMAGE_POOL_SHADING_NIGHT");
		IMAGE_POTATOMINE_PARTICLES = aMgr.GetImageThrow("IMAGE_POTATOMINE_PARTICLES");
		IMAGE_PRESENT = aMgr.GetImageThrow("IMAGE_PRESENT");
		IMAGE_PRESENTOPEN = aMgr.GetImageThrow("IMAGE_PRESENTOPEN");
		IMAGE_PROJECTILECACTUS = aMgr.GetImageThrow("IMAGE_PROJECTILECACTUS");
		IMAGE_PROJECTILE = aMgr.GetImageThrow("IMAGE_PROJECTILE");
		IMAGE_PROJECTILEPEA = aMgr.GetImageThrow("IMAGE_PROJECTILEPEA");
		IMAGE_PROJECTILESNOWPEA = aMgr.GetImageThrow("IMAGE_PROJECTILESNOWPEA");
		IMAGE_PROJECTILE_STAR = aMgr.GetImageThrow("IMAGE_PROJECTILE_STAR");
		IMAGE_PUFFSHROOM_PUFF1 = aMgr.GetImageThrow("IMAGE_PUFFSHROOM_PUFF1");
#ifdef _HAS_MORESCREEN
		IMAGE_SELECTOR_MORE_BUTTON = aMgr.GetImageThrow("IMAGE_SELECTOR_MORE_BUTTON");
		IMAGE_SELECTOR_MORE_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_SELECTOR_MORE_BUTTON_HIGHLIGHT");
		IMAGE_SELECTOR_MORE_SIGN = aMgr.GetImageThrow("IMAGE_SELECTOR_MORE_SIGN");
		IMAGE_QUICKPLAY_SIGN = aMgr.GetImageThrow("IMAGE_QUICKPLAY_SIGN");
		IMAGE_QUICKPLAY_SIGN_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_QUICKPLAY_SIGN_HIGHLIGHT");
		IMAGE_QUICKPLAY_BACK_BUTTON = aMgr.GetImageThrow("IMAGE_QUICKPLAY_BACK_BUTTON");
		IMAGE_QUICKPLAY_BACK_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_QUICKPLAY_BACK_BUTTON_HIGHLIGHT");
		IMAGE_QUICKPLAY_MINIGAMES_BUTTON = aMgr.GetImageThrow("IMAGE_QUICKPLAY_MINIGAMES_BUTTON");
		IMAGE_QUICKPLAY_MINIGAMES_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_QUICKPLAY_MINIGAMES_BUTTON_HIGHLIGHT");
		IMAGE_QUICKPLAY_MINIGAMES_CLOUD = aMgr.GetImageThrow("IMAGE_QUICKPLAY_MINIGAMES_CLOUD");
		IMAGE_QUICKPLAY_PUZZLES_BUTTON = aMgr.GetImageThrow("IMAGE_QUICKPLAY_PUZZLES_BUTTON");
		IMAGE_QUICKPLAY_PUZZLES_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_QUICKPLAY_PUZZLES_BUTTON_HIGHLIGHT");
		IMAGE_QUICKPLAY_PUZZLES_CLOUD = aMgr.GetImageThrow("IMAGE_QUICKPLAY_PUZZLES_CLOUD");
		IMAGE_QUICKPLAY_SURVIVAL_BUTTON = aMgr.GetImageThrow("IMAGE_QUICKPLAY_SURVIVAL_BUTTON");
		IMAGE_QUICKPLAY_SURVIVAL_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_QUICKPLAY_SURVIVAL_BUTTON_HIGHLIGHT");
		IMAGE_QUICKPLAY_SURVIVAL_CLOUD = aMgr.GetImageThrow("IMAGE_QUICKPLAY_SURVIVAL_CLOUD");
#endif
		IMAGE_RAIN = aMgr.GetImageThrow("IMAGE_RAIN");
		IMAGE_REANIM_CABBAGEPULT_CABBAGE = aMgr.GetImageThrow("IMAGE_REANIM_CABBAGEPULT_CABBAGE");
		IMAGE_REANIM_COBCANNON_COB = aMgr.GetImageThrow("IMAGE_REANIM_COBCANNON_COB");
		IMAGE_REANIM_COINGLOW = aMgr.GetImageThrow("IMAGE_REANIM_COINGLOW");
		IMAGE_REANIM_COIN_GOLD_DOLLAR = aMgr.GetImageThrow("IMAGE_REANIM_COIN_GOLD_DOLLAR");
		IMAGE_REANIM_COIN_SILVER_DOLLAR = aMgr.GetImageThrow("IMAGE_REANIM_COIN_SILVER_DOLLAR");
		IMAGE_REANIM_CORNPULT_BUTTER = aMgr.GetImageThrow("IMAGE_REANIM_CORNPULT_BUTTER");
		IMAGE_REANIM_CORNPULT_BUTTER_SPLAT = aMgr.GetImageThrow("IMAGE_REANIM_CORNPULT_BUTTER_SPLAT");
		IMAGE_REANIM_CORNPULT_KERNAL = aMgr.GetImageThrow("IMAGE_REANIM_CORNPULT_KERNAL");
		IMAGE_REANIM_CRAZYDAVE_MOUTH1 = aMgr.GetImageThrow("IMAGE_REANIM_CRAZYDAVE_MOUTH1");
		IMAGE_REANIM_CRAZYDAVE_MOUTH4 = aMgr.GetImageThrow("IMAGE_REANIM_CRAZYDAVE_MOUTH4");
		IMAGE_REANIM_CRAZYDAVE_MOUTH5 = aMgr.GetImageThrow("IMAGE_REANIM_CRAZYDAVE_MOUTH5");
		IMAGE_REANIM_CRAZYDAVE_MOUTH6 = aMgr.GetImageThrow("IMAGE_REANIM_CRAZYDAVE_MOUTH6");
		IMAGE_REANIM_DIAMOND = aMgr.GetImageThrow("IMAGE_REANIM_DIAMOND");
		IMAGE_REANIM_GARLIC_BODY2 = aMgr.GetImageThrow("IMAGE_REANIM_GARLIC_BODY2");
		IMAGE_REANIM_GARLIC_BODY3 = aMgr.GetImageThrow("IMAGE_REANIM_GARLIC_BODY3");
		IMAGE_REANIM_MELONPULT_MELON = aMgr.GetImageThrow("IMAGE_REANIM_MELONPULT_MELON");
		IMAGE_REANIM_POT_TOP_DARK = aMgr.GetImageThrow("IMAGE_REANIM_POT_TOP_DARK");
		IMAGE_REANIM_PUMPKIN_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_PUMPKIN_DAMAGE1");
		IMAGE_REANIM_PUMPKIN_DAMAGE3 = aMgr.GetImageThrow("IMAGE_REANIM_PUMPKIN_DAMAGE3");
		IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_BUTTON = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_BUTTON");
		IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_HIGHLIGHT");
		IMAGE_REANIM_SELECTORSCREEN_ALMANAC_SHADOW = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_ALMANAC_SHADOW");
		IMAGE_REANIM_SELECTORSCREEN_BG = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_BG");
		IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_BUTTON = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_BUTTON");
		IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_HIGHLIGHT");
		IMAGE_REANIM_SELECTORSCREEN_KEY_SHADOW = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_KEY_SHADOW");
		IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_BUTTON = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_BUTTON");
		IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_HIGHLIGHT");
		IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_BUTTON = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_BUTTON");
		IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_HIGHLIGHT");
		IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_BUTTON = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_BUTTON");
		IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_HIGHLIGHT");
		IMAGE_REANIM_SELECTORSCREEN_WOODSIGN2_PRESS = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_WOODSIGN2_PRESS");
#ifdef _HAS_ZOMBATAR
		IMAGE_REANIM_SELECTORSCREEN_WOODSIGN3_PRESS = aMgr.GetImageThrow("IMAGE_REANIM_SELECTORSCREEN_WOODSIGN3_PRESS");
#endif
		IMAGE_REANIM_STINKY_TURN3 = aMgr.GetImageThrow("IMAGE_REANIM_STINKY_TURN3");
		IMAGE_REANIM_TALLNUT_CRACKED1 = aMgr.GetImageThrow("IMAGE_REANIM_TALLNUT_CRACKED1");
		IMAGE_REANIM_TALLNUT_CRACKED2 = aMgr.GetImageThrow("IMAGE_REANIM_TALLNUT_CRACKED2");
		IMAGE_REANIM_TREE_BG = aMgr.GetImageThrow("IMAGE_REANIM_TREE_BG");
		IMAGE_REANIM_WALLNUT_BODY = aMgr.GetImageThrow("IMAGE_REANIM_WALLNUT_BODY");
		IMAGE_REANIM_WALLNUT_CRACKED1 = aMgr.GetImageThrow("IMAGE_REANIM_WALLNUT_CRACKED1");
		IMAGE_REANIM_WALLNUT_CRACKED2 = aMgr.GetImageThrow("IMAGE_REANIM_WALLNUT_CRACKED2");
		IMAGE_REANIM_WINTERMELON_PROJECTILE = aMgr.GetImageThrow("IMAGE_REANIM_WINTERMELON_PROJECTILE");
		IMAGE_REANIM_ZENGARDEN_BUGSPRAY_BOTTLE = aMgr.GetImageThrow("IMAGE_REANIM_ZENGARDEN_BUGSPRAY_BOTTLE");
		IMAGE_REANIM_ZOMBIE_BALLOON_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BALLOON_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_HAND");
		IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_BOSS_EYEGLOW_BLUE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_EYEGLOW_BLUE");
		IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_BOSS_ICEBALL = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_ICEBALL");
		IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_BOSS_MOUTHGLOW_BLUE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_MOUTHGLOW_BLUE");
		IMAGE_REANIM_ZOMBIE_BOSS_RV2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_RV2");
		IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_BUCKET1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BUCKET1");
		IMAGE_REANIM_ZOMBIE_BUCKET2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BUCKET2");
		IMAGE_REANIM_ZOMBIE_BUCKET3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BUCKET3");
		IMAGE_REANIM_ZOMBIE_BUNGI_HEAD_SCARED = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BUNGI_HEAD_SCARED");
		IMAGE_REANIM_ZOMBIE_CATAPULT_BASKETBALL = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_BASKETBALL");
		IMAGE_REANIM_ZOMBIE_CATAPULT_POLE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_POLE");
		IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE");
		IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE_WITHBALL = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE_WITHBALL");
		IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_WITHBALL = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_WITHBALL");
		IMAGE_REANIM_ZOMBIE_CATAPULT_SIDING_DAMAGE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CATAPULT_SIDING_DAMAGE");
		IMAGE_REANIM_ZOMBIE_CONE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CONE1");
		IMAGE_REANIM_ZOMBIE_CONE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CONE2");
		IMAGE_REANIM_ZOMBIE_CONE3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_CONE3");
		IMAGE_REANIM_ZOMBIE_DANCER_INNERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DANCER_INNERARM_HAND");
		IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT");
		IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT2");
		IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT3");
		IMAGE_REANIM_ZOMBIE_DIGGER_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DIGGER_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE");
		IMAGE_REANIM_ZOMBIE_DOLPHINRIDER_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DOLPHINRIDER_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_FLAG1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FLAG1");
		IMAGE_REANIM_ZOMBIE_FLAG3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FLAG3");
		IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET");
		IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2");
		IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3");
		IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET");
		IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET2");
		IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET3");
		IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_HAND");
		IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_2");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_3");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_DUCKXING = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_DUCKXING");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_FOOT2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_FOOT2");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2_REDEYE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2_REDEYE");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD_REDEYE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD_REDEYE");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_OUTERARM_LOWER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_OUTERARM_LOWER2");
		IMAGE_REANIM_ZOMBIE_GARGANTUAR_ZOMBIE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_GARGANTUAR_ZOMBIE");
		IMAGE_REANIM_ZOMBIE_HEAD_GROSSOUT = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_HEAD_GROSSOUT");
		IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES1");
		IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES2");
		IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES3");
		IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES4 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES4");
		IMAGE_REANIM_ZOMBIE_IMP_ARM1_BONE = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_IMP_ARM1_BONE");
		IMAGE_REANIM_ZOMBIE_IMP_ARM2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_IMP_ARM2");
		IMAGE_REANIM_ZOMBIE_JACKBOX_BOX = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_JACKBOX_BOX");
		IMAGE_REANIM_ZOMBIE_JACKBOX_OUTERARM_LOWER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_JACKBOX_OUTERARM_LOWER2");
#ifdef _HAS_NEW_DANCERS
		IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_HAND");
		IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_BACKUP_INNERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BACKUP_INNERARM_HAND");
		IMAGE_REANIM_ZOMBIE_BACKUP_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_BACKUP_OUTERARM_UPPER2");
#endif
		IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_HAND");
		IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_LADDER_1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_LADDER_1");
		IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_LADDER_5 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_LADDER_5");
		IMAGE_REANIM_ZOMBIE_LADDER_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_LADDER_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_MUSTACHE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_MUSTACHE2");
		IMAGE_REANIM_ZOMBIE_MUSTACHE3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_MUSTACHE3");
		IMAGE_REANIM_ZOMBIE_OUTERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_OUTERARM_HAND");
		IMAGE_REANIM_ZOMBIE_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_LOWER = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_LOWER");
		IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_PAPER_MADHEAD = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_MADHEAD");
		IMAGE_REANIM_ZOMBIE_PAPER_PAPER1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_PAPER1");
		IMAGE_REANIM_ZOMBIE_PAPER_PAPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_PAPER2");
		IMAGE_REANIM_ZOMBIE_PAPER_PAPER3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_PAPER_PAPER3");
		IMAGE_REANIM_ZOMBIE_POGO_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE1");
		IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE2");
		IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE1");
		IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE2");
		IMAGE_REANIM_ZOMBIE_POGO_STICKHANDS2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POGO_STICKHANDS2");
		IMAGE_REANIM_ZOMBIE_POLEVAULTER_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_POLEVAULTER_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_SCREENDOOR1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_SCREENDOOR1");
		IMAGE_REANIM_ZOMBIE_SCREENDOOR2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_SCREENDOOR2");
		IMAGE_REANIM_ZOMBIE_SCREENDOOR3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_SCREENDOOR3");
		IMAGE_REANIM_ZOMBIE_SNORKLE_HEAD = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_SNORKLE_HEAD");
		IMAGE_REANIM_ZOMBIE_SNORKLE_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_SNORKLE_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_HAND = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_HAND");
		IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_UPPER2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_UPPER2");
		IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE1");
		IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE2");
		IMAGE_REANIM_ZOMBIE_ZAMBONI_WHEEL_FLAT = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_ZAMBONI_WHEEL_FLAT");
		IMAGE_ROCKSMALL = aMgr.GetImageThrow("IMAGE_ROCKSMALL");
		IMAGE_SCARY_POT = aMgr.GetImageThrow("IMAGE_SCARY_POT");
		IMAGE_SEEDBANK = aMgr.GetImageThrow("IMAGE_SEEDBANK");
		IMAGE_SEEDCHOOSER_BACKGROUND = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BACKGROUND");
		IMAGE_SEEDCHOOSER_BUTTON = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BUTTON");
		IMAGE_SEEDCHOOSER_BUTTON2 = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BUTTON2");
		IMAGE_SEEDCHOOSER_BUTTON2_GLOW = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BUTTON2_GLOW");
		IMAGE_SEEDCHOOSER_BUTTON_DISABLED = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BUTTON_DISABLED");
		IMAGE_SEEDCHOOSER_BUTTON_GLOW = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_BUTTON_GLOW");
		IMAGE_SEEDCHOOSER_IMITATERADDON = aMgr.GetImageThrow("IMAGE_SEEDCHOOSER_IMITATERADDON");
		IMAGE_SEEDPACKETFLASH = aMgr.GetImageThrow("IMAGE_SEEDPACKETFLASH");
		IMAGE_SEEDPACKETSILHOUETTE = aMgr.GetImageThrow("IMAGE_SEEDPACKETSILHOUETTE");
		IMAGE_SEEDPACKET_LARGER = aMgr.GetImageThrow("IMAGE_SEEDPACKET_LARGER");
		IMAGE_SEEDPACKETUPGRADE_LARGER = aMgr.GetImageThrow("IMAGE_SEEDPACKETUPGRADE_LARGER");
		IMAGE_SEEDPACKETIMITATER_LARGER = aMgr.GetImageThrow("IMAGE_SEEDPACKETIMITATER_LARGER");
		IMAGE_SEED_SELECTOR = aMgr.GetImageThrow("IMAGE_SEED_SELECTOR");
		IMAGE_P1_ARROW = aMgr.GetImageThrow("IMAGE_P1_ARROW");
		IMAGE_SEEDS = aMgr.GetImageThrow("IMAGE_SEEDS");
#ifdef _HAS_ACHIEVEMENTS
		IMAGE_SELECTORSCREEN_ACHIEVEMENTS_BG = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ACHIEVEMENTS_BG");
		IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL");
		IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL_PRESS = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL_PRESS");
#endif
		IMAGE_SELECTORSCREEN_ALMANAC = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ALMANAC");
		IMAGE_SELECTORSCREEN_ALMANACHIGHLIGHT = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ALMANACHIGHLIGHT");
		IMAGE_SELECTORSCREEN_HELP1 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_HELP1");
		IMAGE_SELECTORSCREEN_HELP2 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_HELP2");
		IMAGE_SELECTORSCREEN_LEVELNUMBERS = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_LEVELNUMBERS");
                        
		IMAGE_SELECTORSCREEN_MOREWAYSTOPLAY_BG = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_MOREWAYSTOPLAY_BG");
        
		IMAGE_SELECTORSCREEN_OPTIONS1 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_OPTIONS1");
		IMAGE_SELECTORSCREEN_OPTIONS2 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_OPTIONS2");
		IMAGE_SELECTORSCREEN_QUIT1 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_QUIT1");
		IMAGE_SELECTORSCREEN_QUIT2 = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_QUIT2");
		IMAGE_SELECTORSCREEN_STORE = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_STORE");
		IMAGE_SELECTORSCREEN_STOREHIGHLIGHT = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_STOREHIGHLIGHT");
		IMAGE_SELECTORSCREEN_ZENGARDEN = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ZENGARDEN");
		IMAGE_SELECTORSCREEN_ZENGARDENHIGHLIGHT = aMgr.GetImageThrow("IMAGE_SELECTORSCREEN_ZENGARDENHIGHLIGHT");
		IMAGE_SHOVEL = aMgr.GetImageThrow("IMAGE_SHOVEL");
		IMAGE_SHOVELBANK = aMgr.GetImageThrow("IMAGE_SHOVELBANK");
		IMAGE_SHOVEL_HI_RES = aMgr.GetImageThrow("IMAGE_SHOVEL_HI_RES");
		IMAGE_SLOTMACHINE_OVERLAY = aMgr.GetImageThrow("IMAGE_SLOTMACHINE_OVERLAY");
		IMAGE_SNOWFLAKES = aMgr.GetImageThrow("IMAGE_SNOWFLAKES");
		IMAGE_SNOWPEA_PARTICLES = aMgr.GetImageThrow("IMAGE_SNOWPEA_PARTICLES");
		IMAGE_SNOWPEA_PUFF = aMgr.GetImageThrow("IMAGE_SNOWPEA_PUFF");
		IMAGE_SNOWPEA_SPLATS = aMgr.GetImageThrow("IMAGE_SNOWPEA_SPLATS");
		IMAGE_SPOTLIGHT = aMgr.GetImageThrow("IMAGE_SPOTLIGHT");
		IMAGE_SPOTLIGHT2 = aMgr.GetImageThrow("IMAGE_SPOTLIGHT2");
		IMAGE_STAR_PARTICLES = aMgr.GetImageThrow("IMAGE_STAR_PARTICLES");
		IMAGE_STAR_SPLATS = aMgr.GetImageThrow("IMAGE_STAR_SPLATS");
		IMAGE_STORE_SPEECHBUBBLE = aMgr.GetImageThrow("IMAGE_STORE_SPEECHBUBBLE");
		IMAGE_STORE_SPEECHBUBBLE2 = aMgr.GetImageThrow("IMAGE_STORE_SPEECHBUBBLE2");
		IMAGE_SUNBANK = aMgr.GetImageThrow("IMAGE_SUNBANK");
		IMAGE_SUNFLOWER_TROPHY = aMgr.GetImageThrow("IMAGE_SUNFLOWER_TROPHY");
		IMAGE_TACO = aMgr.GetImageThrow("IMAGE_TACO");
		IMAGE_TOMBSTONES = aMgr.GetImageThrow("IMAGE_TOMBSTONES");
		IMAGE_TOMBSTONE_MOUNDS = aMgr.GetImageThrow("IMAGE_TOMBSTONE_MOUNDS");
		IMAGE_TREEFOOD = aMgr.GetImageThrow("IMAGE_TREEFOOD");
		IMAGE_TROPHY = aMgr.GetImageThrow("IMAGE_TROPHY");
		IMAGE_TROPHY_HI_RES = aMgr.GetImageThrow("IMAGE_TROPHY_HI_RES");
		IMAGE_VASE_CHUNKS = aMgr.GetImageThrow("IMAGE_VASE_CHUNKS");
		IMAGE_WALLNUTPARTICLESLARGE = aMgr.GetImageThrow("IMAGE_WALLNUTPARTICLESLARGE");
		IMAGE_WALLNUTPARTICLESSMALL = aMgr.GetImageThrow("IMAGE_WALLNUTPARTICLESSMALL");
		IMAGE_PROPELLER = aMgr.GetImageThrow("IMAGE_PROPELLER");
		IMAGE_WALLNUT_BOWLINGSTRIPE = aMgr.GetImageThrow("IMAGE_WALLNUT_BOWLINGSTRIPE");
		IMAGE_WATERDROP = aMgr.GetImageThrow("IMAGE_WATERDROP");
		IMAGE_SQUIRREL = aMgr.GetImageThrow("IMAGE_SQUIRREL");
		IMAGE_WATERINGCAN = aMgr.GetImageThrow("IMAGE_WATERINGCAN");
		IMAGE_WATERINGCANGOLD = aMgr.GetImageThrow("IMAGE_WATERINGCANGOLD");
		IMAGE_WATERPARTICLE = aMgr.GetImageThrow("IMAGE_WATERPARTICLE");
		IMAGE_WHITEPIXEL = aMgr.GetImageThrow("IMAGE_WHITEPIXEL");
		IMAGE_WHITEWATER = aMgr.GetImageThrow("IMAGE_WHITEWATER");
		IMAGE_WHITEWATER_SHADOW = aMgr.GetImageThrow("IMAGE_WHITEWATER_SHADOW");
		IMAGE_WINTERMELON_PARTICLES = aMgr.GetImageThrow("IMAGE_WINTERMELON_PARTICLES");
		IMAGE_ZAMBONISMOKE = aMgr.GetImageThrow("IMAGE_ZAMBONISMOKE");
		IMAGE_ZENSHOPBUTTON = aMgr.GetImageThrow("IMAGE_ZENSHOPBUTTON");
		IMAGE_ZENSHOPBUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZENSHOPBUTTON_HIGHLIGHT");
		IMAGE_ZEN_GARDENGLOVE = aMgr.GetImageThrow("IMAGE_ZEN_GARDENGLOVE");
		IMAGE_ZEN_GOLDTOOLRETICLE = aMgr.GetImageThrow("IMAGE_ZEN_GOLDTOOLRETICLE");
		IMAGE_ZEN_MONEYSIGN = aMgr.GetImageThrow("IMAGE_ZEN_MONEYSIGN");
		IMAGE_ZEN_NEED_ICONS = aMgr.GetImageThrow("IMAGE_ZEN_NEED_ICONS");
		IMAGE_ZEN_NEXTGARDEN = aMgr.GetImageThrow("IMAGE_ZEN_NEXTGARDEN");
		IMAGE_ZEN_WHEELBARROW = aMgr.GetImageThrow("IMAGE_ZEN_WHEELBARROW");
		IMAGE_ZOMBIEBACKUPDANCERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEBACKUPDANCERHEAD");
		IMAGE_ZOMBIEBALLOONHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEBALLOONHEAD");
		IMAGE_ZOMBIEBOBSLEDHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEBOBSLEDHEAD");
		IMAGE_ZOMBIEDANCERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEDANCERHEAD");
		IMAGE_ZOMBIEDIGGERARM = aMgr.GetImageThrow("IMAGE_ZOMBIEDIGGERARM");
		IMAGE_ZOMBIEDIGGERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEDIGGERHEAD");
		IMAGE_ZOMBIEDOLPHINRIDERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEDOLPHINRIDERHEAD");
		IMAGE_ZOMBIEFOOTBALLHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEFOOTBALLHEAD");
		IMAGE_ZOMBIEFUTUREGLASSES = aMgr.GetImageThrow("IMAGE_ZOMBIEFUTUREGLASSES");
		IMAGE_ZOMBIEIMPHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEIMPHEAD");
		IMAGE_ZOMBIEJACKBOXARM = aMgr.GetImageThrow("IMAGE_ZOMBIEJACKBOXARM");
		IMAGE_ZOMBIELADDERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIELADDERHEAD");
		IMAGE_ZOMBIEPOGO = aMgr.GetImageThrow("IMAGE_ZOMBIEPOGO");
		IMAGE_ZOMBIEPOLEVAULTERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEPOLEVAULTERHEAD");
		IMAGE_ZOMBIEPOLE = aMgr.GetImageThrow("IMAGE_ZOMBIEPOLE");
		IMAGE_ZOMBIEYETIHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEYETIHEAD");
		IMAGE_ZOMBIENEWSPAPERHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIENEWSPAPERHEAD");
		IMAGE_ZOMBIENEWSPAPERMADHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIENEWSPAPERMADHEAD");
		IMAGE_ZOMBIEJACKBOXHEAD = aMgr.GetImageThrow("IMAGE_ZOMBIEJACKBOXHEAD");
		IMAGE_ZOMBIESNORKLEARM = aMgr.GetImageThrow("IMAGE_ZOMBIESNORKLEARM");
		IMAGE_ZOMBIEDOG = aMgr.GetImageThrow("IMAGE_ZOMBIEDOG");
		IMAGE_PROPELLERZOMBIE = aMgr.GetImageThrow("IMAGE_PROPELLERZOMBIE");
		IMAGE_ZOMBIE = aMgr.GetImageThrow("IMAGE_ZOMBIE");
		IMAGE_ZOMBIE_BOBSLED1 = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOBSLED1");
		IMAGE_ZOMBIE_BOBSLED2 = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOBSLED2");
		IMAGE_ZOMBIE_BOBSLED3 = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOBSLED3");
		IMAGE_ZOMBIE_BOBSLED4 = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOBSLED4");
		IMAGE_ZOMBIE_BOBSLED_INSIDE = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOBSLED_INSIDE");
		IMAGE_ZOMBIE_BOSS_FIREBALL_GROUNDPARTICLES = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOSS_FIREBALL_GROUNDPARTICLES");
		IMAGE_ZOMBIE_BOSS_FIREBALL_PARTICLES = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOSS_FIREBALL_PARTICLES");
		IMAGE_ZOMBIE_BOSS_ICEBALL_GROUNDPARTICLES = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOSS_ICEBALL_GROUNDPARTICLES");
		IMAGE_ZOMBIE_BOSS_ICEBALL_PARTICLES = aMgr.GetImageThrow("IMAGE_ZOMBIE_BOSS_ICEBALL_PARTICLES");
		IMAGE_ZOMBIE_NOTE_SMALL = aMgr.GetImageThrow("IMAGE_ZOMBIE_NOTE_SMALL");
		IMAGE_ZOMBIE_SEAWEED = aMgr.GetImageThrow("IMAGE_ZOMBIE_SEAWEED");
		IMAGE_ZOMBOSS_PARTICLES = aMgr.GetImageThrow("IMAGE_ZOMBOSS_PARTICLES");
		IMAGE_REANIM_ZOMBIE_TRASHCAN1 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_TRASHCAN1");
		IMAGE_REANIM_ZOMBIE_TRASHCAN2 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_TRASHCAN2");
		IMAGE_REANIM_ZOMBIE_TRASHCAN3 = aMgr.GetImageThrow("IMAGE_REANIM_ZOMBIE_TRASHCAN3");
		IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED");
		IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED2 = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED2");
		IMAGE_REANIM_PEASHOOTER_HEAD_POWERED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_HEAD_POWERED");
		IMAGE_REANIM_PEASHOOTER_MOUTH_POWERED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_MOUTH_POWERED");
		IMAGE_REANIM_PEASHOOTER_SPROUT_POWERED = aMgr.GetImageThrow("IMAGE_REANIM_PEASHOOTER_SPROUT_POWERED");
		IMAGE_SCROLLBG = aMgr.GetImageThrow("IMAGE_SCROLLBG");
		IMAGE_SCROLLOVERLAY = aMgr.GetImageThrow("IMAGE_SCROLLOVERLAY");
		IMAGE_PAUSE_BUTTON = aMgr.GetImageThrow("IMAGE_PAUSE_BUTTON");
		IMAGE_PAUSE_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_PAUSE_BUTTON_PRESSED");
		IMAGE_SPEEDUP_BUTTON = aMgr.GetImageThrow("IMAGE_SPEEDUP_BUTTON");
		IMAGE_SPEEDUP_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_SPEEDUP_BUTTON_PRESSED");
		IMAGE_SLOWDOWN_BUTTON = aMgr.GetImageThrow("IMAGE_SLOWDOWN_BUTTON");
		IMAGE_SLOWDOWN_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_SLOWDOWN_BUTTON_PRESSED");
		IMAGE_UNLOCK_BUTTON = aMgr.GetImageThrow("IMAGE_UNLOCK_BUTTON");
		IMAGE_UNLOCK_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_UNLOCK_BUTTON_HIGHLIGHT");
		IMAGE_UNLOCK_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_UNLOCK_BUTTON_PRESSED");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                          
int Sexier::SOUND_ACHIEVEMENT;
int Sexier::SOUND_AWOOGA;
int Sexier::SOUND_BALLOONINFLATE;
int Sexier::SOUND_BALLOON_POP;
int Sexier::SOUND_BASKETBALL;
int Sexier::SOUND_BIGCHOMP;
int Sexier::SOUND_BLEEP;
int Sexier::SOUND_BLOVER;
int Sexier::SOUND_BOING;
int Sexier::SOUND_BONK;
int Sexier::SOUND_BOSSBOULDERATTACK;
int Sexier::SOUND_BOSSEXPLOSION;
int Sexier::SOUND_BOWLING;
int Sexier::SOUND_BOWLINGIMPACT;
int Sexier::SOUND_BOWLINGIMPACT2;
int Sexier::SOUND_BUGSPRAY;
int Sexier::SOUND_BUNGEE_SCREAM;
int Sexier::SOUND_BUNGEE_SCREAM2;
int Sexier::SOUND_BUNGEE_SCREAM3;
int Sexier::SOUND_BUTTER;
int Sexier::SOUND_BUZZER;
int Sexier::SOUND_CERAMIC;
int Sexier::SOUND_CHERRYBOMB;
int Sexier::SOUND_CHIME;
int Sexier::SOUND_CHOMP;
int Sexier::SOUND_CHOMP2;
int Sexier::SOUND_CHOMPSOFT;
int Sexier::SOUND_COBLAUNCH;
int Sexier::SOUND_COFFEE;
int Sexier::SOUND_COIN;
int Sexier::SOUND_CRAZYDAVECRAZY;
int Sexier::SOUND_CRAZYDAVEEXTRALONG1;
int Sexier::SOUND_CRAZYDAVEEXTRALONG2;
int Sexier::SOUND_CRAZYDAVEEXTRALONG3;
int Sexier::SOUND_CRAZYDAVELONG1;
int Sexier::SOUND_CRAZYDAVELONG2;
int Sexier::SOUND_CRAZYDAVELONG3;
int Sexier::SOUND_CRAZYDAVESCREAM;
int Sexier::SOUND_CRAZYDAVESCREAM2;
int Sexier::SOUND_CRAZYDAVESHORT1;
int Sexier::SOUND_CRAZYDAVESHORT2;
int Sexier::SOUND_CRAZYDAVESHORT3;
int Sexier::SOUND_DANCER;
int Sexier::SOUND_DIAMOND;
int Sexier::SOUND_DIGGER_ZOMBIE;
int Sexier::SOUND_DIRT_RISE;
int Sexier::SOUND_DOLPHIN_APPEARS;
int Sexier::SOUND_DOLPHIN_BEFORE_JUMPING;
int Sexier::SOUND_DOOMSHROOM;
int Sexier::SOUND_EVILLAUGH;
int Sexier::SOUND_EXPLOSION;
int Sexier::SOUND_FERTILIZER;
int Sexier::SOUND_FINALFANFARE;
int Sexier::SOUND_FINALWAVE;
int Sexier::SOUND_FIREPEA;
int Sexier::SOUND_FLOOP;
int Sexier::SOUND_FROZEN;
int Sexier::SOUND_FUME;
int Sexier::SOUND_GARGANTUAR_THUMP;
int Sexier::SOUND_GARGANTUDEATH;
int Sexier::SOUND_GRASSSTEP;
int Sexier::SOUND_GRAVEBUSTERCHOMP;
int Sexier::SOUND_GRAVEBUTTON;
int Sexier::SOUND_GRAVESTONE_RUMBLE;
int Sexier::SOUND_GROAN;
int Sexier::SOUND_GROAN2;
int Sexier::SOUND_GROAN3;
int Sexier::SOUND_GROAN4;
int Sexier::SOUND_GROAN5;
int Sexier::SOUND_GROAN6;
int Sexier::SOUND_GULP;
int Sexier::SOUND_HATCHBACK_CLOSE;
int Sexier::SOUND_HATCHBACK_OPEN;
int Sexier::SOUND_HUGE_WAVE;
int Sexier::SOUND_HYDRAULIC;
int Sexier::SOUND_HYDRAULIC_SHORT;
int Sexier::SOUND_IGNITE;
int Sexier::SOUND_IGNITE2;
int Sexier::SOUND_IMP;
int Sexier::SOUND_IMP2;
int Sexier::SOUND_JACKINTHEBOX;
int Sexier::SOUND_JACK_SURPRISE;
int Sexier::SOUND_JACK_SURPRISE2;
int Sexier::SOUND_JALAPENO;
int Sexier::SOUND_JUICY;
int Sexier::SOUND_KERNELPULT;
int Sexier::SOUND_KERNELPULT2;
int Sexier::SOUND_LADDER_ZOMBIE;
int Sexier::SOUND_LAWNMOWER;
int Sexier::SOUND_LIGHTFILL;
int Sexier::SOUND_LIMBS_POP;
int Sexier::SOUND_LOSEMUSIC;
int Sexier::SOUND_LOWGROAN;
int Sexier::SOUND_LOWGROAN2;
int Sexier::SOUND_MAGNETSHROOM;
int Sexier::SOUND_MELONIMPACT;
int Sexier::SOUND_MELONIMPACT2;
int Sexier::SOUND_MINDCONTROLLED;
int Sexier::SOUND_MONEYFALLS;
int Sexier::SOUND_NEWSPAPER_RARRGH;
int Sexier::SOUND_NEWSPAPER_RARRGH2;
int Sexier::SOUND_NEWSPAPER_RIP;
int Sexier::SOUND_PAPER;
int Sexier::SOUND_PAUSE;
int Sexier::SOUND_PHONOGRAPH;
int Sexier::SOUND_PLANT;
int Sexier::SOUND_PLANT2;
int Sexier::SOUND_PLANTERN;
int Sexier::SOUND_PLANTGROW;
int Sexier::SOUND_PLANT_WATER;
int Sexier::SOUND_PLASTICHIT;
int Sexier::SOUND_PLASTICHIT2;
int Sexier::SOUND_POGO_ZOMBIE;
int Sexier::SOUND_POINTS;
int Sexier::SOUND_POLEVAULT;
int Sexier::SOUND_POOL_CLEANER;
int Sexier::SOUND_PORTAL;
int Sexier::SOUND_POTATO_MINE;
int Sexier::SOUND_PRIZE;
int Sexier::SOUND_PUFF;
int Sexier::SOUND_RAIN;
int Sexier::SOUND_READYSETPLANT;
int Sexier::SOUND_REVERSE_EXPLOSION;
int Sexier::SOUND_ROLL_IN;
int Sexier::SOUND_RVTHROW;
int Sexier::SOUND_SCREAM;
int Sexier::SOUND_SEEDLIFT;
int Sexier::SOUND_SHIELDHIT;
int Sexier::SOUND_SHIELDHIT2;
int Sexier::SOUND_SHOOP;
int Sexier::SOUND_SHOVEL;
int Sexier::SOUND_SIREN;
int Sexier::SOUND_SLOT_MACHINE;
int Sexier::SOUND_SLURP;
int Sexier::SOUND_SNOW_PEA_SPARKLES;
int Sexier::SOUND_SPLAT;
int Sexier::SOUND_SPLAT2;
int Sexier::SOUND_SPLAT3;
int Sexier::SOUND_SQUASH_HMM;
int Sexier::SOUND_SQUASH_HMM2;
int Sexier::SOUND_SUKHBIR;
int Sexier::SOUND_SUKHBIR2;
int Sexier::SOUND_SUKHBIR3;
int Sexier::SOUND_SUKHBIR4;
int Sexier::SOUND_SUKHBIR5;
int Sexier::SOUND_SUKHBIR6;
int Sexier::SOUND_SWING;
int Sexier::SOUND_TAP;
int Sexier::SOUND_TAP2;
int Sexier::SOUND_TAPGLASS;
int Sexier::SOUND_THROW;
int Sexier::SOUND_THROW2;
int Sexier::SOUND_THUNDER;
int Sexier::SOUND_VASE_BREAKING;
int Sexier::SOUND_WAKEUP;
int Sexier::SOUND_WATERING;
int Sexier::SOUND_WINMUSIC;
int Sexier::SOUND_YUCK;
int Sexier::SOUND_YUCK2;
int Sexier::SOUND_ZAMBONI;
int Sexier::SOUND_ZOMBAQUARIUM_DIE;
int Sexier::SOUND_ZOMBIESPLASH;
int Sexier::SOUND_ZOMBIE_ENTERING_WATER;
int Sexier::SOUND_ZOMBIE_FALLING_1;
int Sexier::SOUND_ZOMBIE_FALLING_2;
int Sexier::SOUND_REVERSE_WAKEUP;

bool Sexier::ExtractLoadingSoundsResources(ResourceManager* theManager)
{
	gNeedRecalcVariableToIdMap = true;

	ResourceManager& aMgr = *theManager;
	try
	{
#ifdef _HAS_ACHIEVEMENTS
		SOUND_ACHIEVEMENT = aMgr.GetSoundThrow("SOUND_ACHIEVEMENT");
#endif
		SOUND_AWOOGA = aMgr.GetSoundThrow("SOUND_AWOOGA");
		SOUND_BALLOONINFLATE = aMgr.GetSoundThrow("SOUND_BALLOONINFLATE");
		SOUND_BALLOON_POP = aMgr.GetSoundThrow("SOUND_BALLOON_POP");
		SOUND_BASKETBALL = aMgr.GetSoundThrow("SOUND_BASKETBALL");
		SOUND_BIGCHOMP = aMgr.GetSoundThrow("SOUND_BIGCHOMP");
		SOUND_BLEEP = aMgr.GetSoundThrow("SOUND_BLEEP");
		SOUND_BLOVER = aMgr.GetSoundThrow("SOUND_BLOVER");
		SOUND_BOING = aMgr.GetSoundThrow("SOUND_BOING");
		SOUND_BONK = aMgr.GetSoundThrow("SOUND_BONK");
		SOUND_BOSSBOULDERATTACK = aMgr.GetSoundThrow("SOUND_BOSSBOULDERATTACK");
		SOUND_BOSSEXPLOSION = aMgr.GetSoundThrow("SOUND_BOSSEXPLOSION");
		SOUND_BOWLING = aMgr.GetSoundThrow("SOUND_BOWLING");
		SOUND_BOWLINGIMPACT = aMgr.GetSoundThrow("SOUND_BOWLINGIMPACT");
		SOUND_BOWLINGIMPACT2 = aMgr.GetSoundThrow("SOUND_BOWLINGIMPACT2");
		SOUND_BUGSPRAY = aMgr.GetSoundThrow("SOUND_BUGSPRAY");
		SOUND_BUNGEE_SCREAM = aMgr.GetSoundThrow("SOUND_BUNGEE_SCREAM");
		SOUND_BUNGEE_SCREAM2 = aMgr.GetSoundThrow("SOUND_BUNGEE_SCREAM2");
		SOUND_BUNGEE_SCREAM3 = aMgr.GetSoundThrow("SOUND_BUNGEE_SCREAM3");
		SOUND_BUTTER = aMgr.GetSoundThrow("SOUND_BUTTER");
		SOUND_BUZZER = aMgr.GetSoundThrow("SOUND_BUZZER");
		SOUND_CERAMIC = aMgr.GetSoundThrow("SOUND_CERAMIC");
		SOUND_CHERRYBOMB = aMgr.GetSoundThrow("SOUND_CHERRYBOMB");
		SOUND_CHIME = aMgr.GetSoundThrow("SOUND_CHIME");
		SOUND_CHOMP = aMgr.GetSoundThrow("SOUND_CHOMP");
		SOUND_CHOMP2 = aMgr.GetSoundThrow("SOUND_CHOMP2");
		SOUND_CHOMPSOFT = aMgr.GetSoundThrow("SOUND_CHOMPSOFT");
		SOUND_COBLAUNCH = aMgr.GetSoundThrow("SOUND_COBLAUNCH");
		SOUND_COFFEE = aMgr.GetSoundThrow("SOUND_COFFEE");
		SOUND_COIN = aMgr.GetSoundThrow("SOUND_COIN");
		SOUND_CRAZYDAVECRAZY = aMgr.GetSoundThrow("SOUND_CRAZYDAVECRAZY");
		SOUND_CRAZYDAVEEXTRALONG1 = aMgr.GetSoundThrow("SOUND_CRAZYDAVEEXTRALONG1");
		SOUND_CRAZYDAVEEXTRALONG2 = aMgr.GetSoundThrow("SOUND_CRAZYDAVEEXTRALONG2");
		SOUND_CRAZYDAVEEXTRALONG3 = aMgr.GetSoundThrow("SOUND_CRAZYDAVEEXTRALONG3");
		SOUND_CRAZYDAVELONG1 = aMgr.GetSoundThrow("SOUND_CRAZYDAVELONG1");
		SOUND_CRAZYDAVELONG2 = aMgr.GetSoundThrow("SOUND_CRAZYDAVELONG2");
		SOUND_CRAZYDAVELONG3 = aMgr.GetSoundThrow("SOUND_CRAZYDAVELONG3");
		SOUND_CRAZYDAVESCREAM = aMgr.GetSoundThrow("SOUND_CRAZYDAVESCREAM");
		SOUND_CRAZYDAVESCREAM2 = aMgr.GetSoundThrow("SOUND_CRAZYDAVESCREAM2");
		SOUND_CRAZYDAVESHORT1 = aMgr.GetSoundThrow("SOUND_CRAZYDAVESHORT1");
		SOUND_CRAZYDAVESHORT2 = aMgr.GetSoundThrow("SOUND_CRAZYDAVESHORT2");
		SOUND_CRAZYDAVESHORT3 = aMgr.GetSoundThrow("SOUND_CRAZYDAVESHORT3");
		SOUND_DANCER = aMgr.GetSoundThrow("SOUND_DANCER");
		SOUND_DIAMOND = aMgr.GetSoundThrow("SOUND_DIAMOND");
		SOUND_DIGGER_ZOMBIE = aMgr.GetSoundThrow("SOUND_DIGGER_ZOMBIE");
		SOUND_DIRT_RISE = aMgr.GetSoundThrow("SOUND_DIRT_RISE");
		SOUND_DOLPHIN_APPEARS = aMgr.GetSoundThrow("SOUND_DOLPHIN_APPEARS");
		SOUND_DOLPHIN_BEFORE_JUMPING = aMgr.GetSoundThrow("SOUND_DOLPHIN_BEFORE_JUMPING");
		SOUND_DOOMSHROOM = aMgr.GetSoundThrow("SOUND_DOOMSHROOM");
		SOUND_EVILLAUGH = aMgr.GetSoundThrow("SOUND_EVILLAUGH");
		SOUND_EXPLOSION = aMgr.GetSoundThrow("SOUND_EXPLOSION");
		SOUND_FERTILIZER = aMgr.GetSoundThrow("SOUND_FERTILIZER");
		SOUND_FINALFANFARE = aMgr.GetSoundThrow("SOUND_FINALFANFARE");
		SOUND_FINALWAVE = aMgr.GetSoundThrow("SOUND_FINALWAVE");
		SOUND_FIREPEA = aMgr.GetSoundThrow("SOUND_FIREPEA");
		SOUND_FLOOP = aMgr.GetSoundThrow("SOUND_FLOOP");
		SOUND_FROZEN = aMgr.GetSoundThrow("SOUND_FROZEN");
		SOUND_FUME = aMgr.GetSoundThrow("SOUND_FUME");
		SOUND_GARGANTUAR_THUMP = aMgr.GetSoundThrow("SOUND_GARGANTUAR_THUMP");
		SOUND_GARGANTUDEATH = aMgr.GetSoundThrow("SOUND_GARGANTUDEATH");
		SOUND_GRASSSTEP = aMgr.GetSoundThrow("SOUND_GRASSSTEP");
		SOUND_GRAVEBUSTERCHOMP = aMgr.GetSoundThrow("SOUND_GRAVEBUSTERCHOMP");
		SOUND_GRAVEBUTTON = aMgr.GetSoundThrow("SOUND_GRAVEBUTTON");
		SOUND_GRAVESTONE_RUMBLE = aMgr.GetSoundThrow("SOUND_GRAVESTONE_RUMBLE");
		SOUND_GROAN = aMgr.GetSoundThrow("SOUND_GROAN");
		SOUND_GROAN2 = aMgr.GetSoundThrow("SOUND_GROAN2");
		SOUND_GROAN3 = aMgr.GetSoundThrow("SOUND_GROAN3");
		SOUND_GROAN4 = aMgr.GetSoundThrow("SOUND_GROAN4");
		SOUND_GROAN5 = aMgr.GetSoundThrow("SOUND_GROAN5");
		SOUND_GROAN6 = aMgr.GetSoundThrow("SOUND_GROAN6");
		SOUND_GULP = aMgr.GetSoundThrow("SOUND_GULP");
		SOUND_HATCHBACK_CLOSE = aMgr.GetSoundThrow("SOUND_HATCHBACK_CLOSE");
		SOUND_HATCHBACK_OPEN = aMgr.GetSoundThrow("SOUND_HATCHBACK_OPEN");
		SOUND_HUGE_WAVE = aMgr.GetSoundThrow("SOUND_HUGE_WAVE");
		SOUND_HYDRAULIC = aMgr.GetSoundThrow("SOUND_HYDRAULIC");
		SOUND_HYDRAULIC_SHORT = aMgr.GetSoundThrow("SOUND_HYDRAULIC_SHORT");
		SOUND_IGNITE = aMgr.GetSoundThrow("SOUND_IGNITE");
		SOUND_IGNITE2 = aMgr.GetSoundThrow("SOUND_IGNITE2");
		SOUND_IMP = aMgr.GetSoundThrow("SOUND_IMP");
		SOUND_IMP2 = aMgr.GetSoundThrow("SOUND_IMP2");
		SOUND_JACKINTHEBOX = aMgr.GetSoundThrow("SOUND_JACKINTHEBOX");
		SOUND_JACK_SURPRISE = aMgr.GetSoundThrow("SOUND_JACK_SURPRISE");
		SOUND_JACK_SURPRISE2 = aMgr.GetSoundThrow("SOUND_JACK_SURPRISE2");
		SOUND_JALAPENO = aMgr.GetSoundThrow("SOUND_JALAPENO");
		SOUND_JUICY = aMgr.GetSoundThrow("SOUND_JUICY");
		SOUND_KERNELPULT = aMgr.GetSoundThrow("SOUND_KERNELPULT");
		SOUND_KERNELPULT2 = aMgr.GetSoundThrow("SOUND_KERNELPULT2");
		SOUND_LADDER_ZOMBIE = aMgr.GetSoundThrow("SOUND_LADDER_ZOMBIE");
		SOUND_LAWNMOWER = aMgr.GetSoundThrow("SOUND_LAWNMOWER");
		SOUND_LIGHTFILL = aMgr.GetSoundThrow("SOUND_LIGHTFILL");
		SOUND_LIMBS_POP = aMgr.GetSoundThrow("SOUND_LIMBS_POP");
		SOUND_LOSEMUSIC = aMgr.GetSoundThrow("SOUND_LOSEMUSIC");
		SOUND_LOWGROAN = aMgr.GetSoundThrow("SOUND_LOWGROAN");
		SOUND_LOWGROAN2 = aMgr.GetSoundThrow("SOUND_LOWGROAN2");
		SOUND_MAGNETSHROOM = aMgr.GetSoundThrow("SOUND_MAGNETSHROOM");
		SOUND_MELONIMPACT = aMgr.GetSoundThrow("SOUND_MELONIMPACT");
		SOUND_MELONIMPACT2 = aMgr.GetSoundThrow("SOUND_MELONIMPACT2");
		SOUND_MINDCONTROLLED = aMgr.GetSoundThrow("SOUND_MINDCONTROLLED");
		SOUND_MONEYFALLS = aMgr.GetSoundThrow("SOUND_MONEYFALLS");
		SOUND_NEWSPAPER_RARRGH = aMgr.GetSoundThrow("SOUND_NEWSPAPER_RARRGH");
		SOUND_NEWSPAPER_RARRGH2 = aMgr.GetSoundThrow("SOUND_NEWSPAPER_RARRGH2");
		SOUND_NEWSPAPER_RIP = aMgr.GetSoundThrow("SOUND_NEWSPAPER_RIP");
		SOUND_PAPER = aMgr.GetSoundThrow("SOUND_PAPER");
		SOUND_PAUSE = aMgr.GetSoundThrow("SOUND_PAUSE");
		SOUND_PHONOGRAPH = aMgr.GetSoundThrow("SOUND_PHONOGRAPH");
		SOUND_PLANT = aMgr.GetSoundThrow("SOUND_PLANT");
		SOUND_PLANT2 = aMgr.GetSoundThrow("SOUND_PLANT2");
		SOUND_PLANTERN = aMgr.GetSoundThrow("SOUND_PLANTERN");
		SOUND_PLANTGROW = aMgr.GetSoundThrow("SOUND_PLANTGROW");
		SOUND_PLANT_WATER = aMgr.GetSoundThrow("SOUND_PLANT_WATER");
		SOUND_PLASTICHIT = aMgr.GetSoundThrow("SOUND_PLASTICHIT");
		SOUND_PLASTICHIT2 = aMgr.GetSoundThrow("SOUND_PLASTICHIT2");
		SOUND_POGO_ZOMBIE = aMgr.GetSoundThrow("SOUND_POGO_ZOMBIE");
		SOUND_POINTS = aMgr.GetSoundThrow("SOUND_POINTS");
		SOUND_POLEVAULT = aMgr.GetSoundThrow("SOUND_POLEVAULT");
		SOUND_POOL_CLEANER = aMgr.GetSoundThrow("SOUND_POOL_CLEANER");
		SOUND_PORTAL = aMgr.GetSoundThrow("SOUND_PORTAL");
		SOUND_POTATO_MINE = aMgr.GetSoundThrow("SOUND_POTATO_MINE");
		SOUND_PRIZE = aMgr.GetSoundThrow("SOUND_PRIZE");
		SOUND_PUFF = aMgr.GetSoundThrow("SOUND_PUFF");
		SOUND_RAIN = aMgr.GetSoundThrow("SOUND_RAIN");
		SOUND_READYSETPLANT = aMgr.GetSoundThrow("SOUND_READYSETPLANT");
		SOUND_REVERSE_EXPLOSION = aMgr.GetSoundThrow("SOUND_REVERSE_EXPLOSION");
		SOUND_ROLL_IN = aMgr.GetSoundThrow("SOUND_ROLL_IN");
		SOUND_RVTHROW = aMgr.GetSoundThrow("SOUND_RVTHROW");
		SOUND_SCREAM = aMgr.GetSoundThrow("SOUND_SCREAM");
		SOUND_SEEDLIFT = aMgr.GetSoundThrow("SOUND_SEEDLIFT");
		SOUND_SHIELDHIT = aMgr.GetSoundThrow("SOUND_SHIELDHIT");
		SOUND_SHIELDHIT2 = aMgr.GetSoundThrow("SOUND_SHIELDHIT2");
		SOUND_SHOOP = aMgr.GetSoundThrow("SOUND_SHOOP");
		SOUND_SHOVEL = aMgr.GetSoundThrow("SOUND_SHOVEL");
		SOUND_SIREN = aMgr.GetSoundThrow("SOUND_SIREN");
		SOUND_SLOT_MACHINE = aMgr.GetSoundThrow("SOUND_SLOT_MACHINE");
		SOUND_SLURP = aMgr.GetSoundThrow("SOUND_SLURP");
		SOUND_SNOW_PEA_SPARKLES = aMgr.GetSoundThrow("SOUND_SNOW_PEA_SPARKLES");
		SOUND_SPLAT = aMgr.GetSoundThrow("SOUND_SPLAT");
		SOUND_SPLAT2 = aMgr.GetSoundThrow("SOUND_SPLAT2");
		SOUND_SPLAT3 = aMgr.GetSoundThrow("SOUND_SPLAT3");
		SOUND_SQUASH_HMM = aMgr.GetSoundThrow("SOUND_SQUASH_HMM");
		SOUND_SQUASH_HMM2 = aMgr.GetSoundThrow("SOUND_SQUASH_HMM2");
		SOUND_SUKHBIR = aMgr.GetSoundThrow("SOUND_SUKHBIR");
		SOUND_SUKHBIR2 = aMgr.GetSoundThrow("SOUND_SUKHBIR2");
		SOUND_SUKHBIR3 = aMgr.GetSoundThrow("SOUND_SUKHBIR3");
		SOUND_SUKHBIR4 = aMgr.GetSoundThrow("SOUND_SUKHBIR4");
		SOUND_SUKHBIR5 = aMgr.GetSoundThrow("SOUND_SUKHBIR5");
		SOUND_SUKHBIR6 = aMgr.GetSoundThrow("SOUND_SUKHBIR6");
		SOUND_SWING = aMgr.GetSoundThrow("SOUND_SWING");
		SOUND_TAP = aMgr.GetSoundThrow("SOUND_TAP");
		SOUND_TAP2 = aMgr.GetSoundThrow("SOUND_TAP2");
		SOUND_TAPGLASS = aMgr.GetSoundThrow("SOUND_TAPGLASS");
		SOUND_THROW = aMgr.GetSoundThrow("SOUND_THROW");
		SOUND_THROW2 = aMgr.GetSoundThrow("SOUND_THROW2");
		SOUND_THUNDER = aMgr.GetSoundThrow("SOUND_THUNDER");
		SOUND_VASE_BREAKING = aMgr.GetSoundThrow("SOUND_VASE_BREAKING");
		SOUND_WAKEUP = aMgr.GetSoundThrow("SOUND_WAKEUP");
		SOUND_WATERING = aMgr.GetSoundThrow("SOUND_WATERING");
		SOUND_WINMUSIC = aMgr.GetSoundThrow("SOUND_WINMUSIC");
		SOUND_YUCK = aMgr.GetSoundThrow("SOUND_YUCK");
		SOUND_YUCK2 = aMgr.GetSoundThrow("SOUND_YUCK2");
		SOUND_ZAMBONI = aMgr.GetSoundThrow("SOUND_ZAMBONI");
		SOUND_ZOMBAQUARIUM_DIE = aMgr.GetSoundThrow("SOUND_ZOMBAQUARIUM_DIE");
		SOUND_ZOMBIESPLASH = aMgr.GetSoundThrow("SOUND_ZOMBIESPLASH");
		SOUND_ZOMBIE_ENTERING_WATER = aMgr.GetSoundThrow("SOUND_ZOMBIE_ENTERING_WATER");
		SOUND_ZOMBIE_FALLING_1 = aMgr.GetSoundThrow("SOUND_ZOMBIE_FALLING_1");
		SOUND_ZOMBIE_FALLING_2 = aMgr.GetSoundThrow("SOUND_ZOMBIE_FALLING_2");
		SOUND_REVERSE_WAKEUP = aMgr.GetSoundThrow("SOUND_REVERSE_WAKEUP");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

                     
Image* Sexier::IMAGE_GOOGLYEYE;
Image* Sexier::IMAGE_SQUIRREL;

bool (*gExtractResourcesByName)(Sexier::ResourceManager* theResourceManager, const char* theName);

void* gResources[(int)Sexier::ResourceId::RESOURCE_ID_MAX] =
{
	                     
	&Sexier::IMAGE_BLANK,
	&Sexier::IMAGE_POPCAP_LOGO,
	&Sexier::IMAGE_PARTNER_LOGO,
	                          
	&Sexier::IMAGE_TITLESCREEN,
	&Sexier::IMAGE_LOADBAR_DIRT,
	&Sexier::IMAGE_LOADBAR_GRASS,
	&Sexier::IMAGE_PVZ_LOGO,
	&Sexier::IMAGE_REANIM_SODROLLCAP,
	&Sexier::FONT_BRIANNETOD16,
	&Sexier::SOUND_BUTTONCLICK,
	&Sexier::SOUND_LOADINGBAR_FLOWER,
	&Sexier::SOUND_LOADINGBAR_ZOMBIE,
	                             
	&Sexier::FONT_IMAGE_HOUSEOFTERROR28,
	&Sexier::FONT_HOUSEOFTERROR28,
	&Sexier::FONT_HOUSEOFTERROR20,
	&Sexier::FONT_HOUSEOFTERROR16,
	&Sexier::FONT_TINYBOLD,
	&Sexier::FONT_CONTINUUMBOLD14,
	&Sexier::FONT_CONTINUUMBOLD14OUTLINE,
	&Sexier::FONT_DWARVENTODCRAFT12,
	&Sexier::FONT_DWARVENTODCRAFT15,
	&Sexier::FONT_DWARVENTODCRAFT18,
	&Sexier::FONT_DWARVENTODCRAFT18BRIGHTGREENINSET,
	&Sexier::FONT_DWARVENTODCRAFT18GREENINSET,
	&Sexier::FONT_DWARVENTODCRAFT18YELLOW,
	&Sexier::FONT_DWARVENTODCRAFT24,
	&Sexier::FONT_DWARVENTODCRAFT36BRIGHTGREENINSET,
	&Sexier::FONT_DWARVENTODCRAFT36GREENINSET,
	&Sexier::FONT_PICO129,
	&Sexier::FONT_BRIANNETOD12,
	                              
	&Sexier::IMAGE_EDITBOX,
	&Sexier::IMAGE_DIALOG_TOPLEFT,
	&Sexier::IMAGE_DIALOG_TOPMIDDLE,
	&Sexier::IMAGE_DIALOG_TOPRIGHT,
	&Sexier::IMAGE_DIALOG_CENTERLEFT,
	&Sexier::IMAGE_DIALOG_CENTERMIDDLE,
	&Sexier::IMAGE_DIALOG_CENTERRIGHT,
	&Sexier::IMAGE_DIALOG_BOTTOMLEFT,
	&Sexier::IMAGE_DIALOG_BOTTOMMIDDLE,
	&Sexier::IMAGE_DIALOG_BOTTOMRIGHT,
	&Sexier::IMAGE_DIALOG_BIGBOTTOMLEFT,
	&Sexier::IMAGE_DIALOG_BIGBOTTOMMIDDLE,
	&Sexier::IMAGE_DIALOG_BIGBOTTOMRIGHT,
	&Sexier::IMAGE_DIALOG_HEADER,
	&Sexier::IMAGE_BUTTON_LEFT,
	&Sexier::IMAGE_BUTTON_MIDDLE,
	&Sexier::IMAGE_BUTTON_RIGHT,
	&Sexier::IMAGE_BUTTON_DOWN_LEFT,
	&Sexier::IMAGE_BUTTON_DOWN_MIDDLE,
	&Sexier::IMAGE_BUTTON_DOWN_RIGHT,
	                                
	&Sexier::IMAGE_SEEDCHOOSER_BACKGROUND,
	&Sexier::IMAGE_SEEDCHOOSER_BUTTON,
	&Sexier::IMAGE_SEEDCHOOSER_BUTTON_DISABLED,
	&Sexier::IMAGE_SEEDCHOOSER_BUTTON_GLOW,
	&Sexier::IMAGE_SEEDCHOOSER_BUTTON2,
	&Sexier::IMAGE_SEEDCHOOSER_BUTTON2_GLOW,
	&Sexier::IMAGE_SEEDCHOOSER_IMITATERADDON,
	&Sexier::IMAGE_SEEDS,
	&Sexier::IMAGE_SEEDPACKET_LARGER,
	&Sexier::IMAGE_SEEDPACKETSILHOUETTE,
	&Sexier::IMAGE_FLAGMETER,
	&Sexier::IMAGE_FLAGMETERLEVELPROGRESS,
	&Sexier::IMAGE_FLAGMETERPARTS,
	&Sexier::IMAGE_TROPHY,
	&Sexier::IMAGE_TROPHY_HI_RES,
	&Sexier::IMAGE_MINIGAME_TROPHY,
	&Sexier::IMAGE_ZOMBIE_NOTE_SMALL,
	&Sexier::IMAGE_TACO,
	&Sexier::IMAGE_CARKEYS,
	&Sexier::IMAGE_ALMANAC,
	&Sexier::IMAGE_ICON_POOLCLEANER,
	&Sexier::IMAGE_ICON_ROOFCLEANER,
	&Sexier::IMAGE_ICON_RAKE,
	&Sexier::IMAGE_BRAIN,
	&Sexier::IMAGE_MONEYBAG,
	&Sexier::IMAGE_MONEYBAG_HI_RES,
	&Sexier::IMAGE_CHOCOLATE,
	&Sexier::IMAGE_SEEDPACKETUPGRADE_LARGER,
	&Sexier::IMAGE_SEEDPACKETIMITATER_LARGER,
	&Sexier::IMAGE_SEED_SELECTOR,
	&Sexier::IMAGE_P1_ARROW,
	                                             
	&Sexier::IMAGE_OPTIONS_BACKTOGAMEBUTTON0,
	&Sexier::IMAGE_OPTIONS_BACKTOGAMEBUTTON2,
	&Sexier::IMAGE_OPTIONS_CHECKBOX0,
	&Sexier::IMAGE_OPTIONS_CHECKBOX1,
	&Sexier::IMAGE_OPTIONS_MENUBACK,
	&Sexier::IMAGE_OPTIONS_SLIDERKNOB2,
	&Sexier::IMAGE_OPTIONS_SLIDERSLOT,
	&Sexier::IMAGE_SELECTORSCREEN_HELP1,
	&Sexier::IMAGE_SELECTORSCREEN_HELP2,
	&Sexier::IMAGE_SELECTORSCREEN_OPTIONS1,
	&Sexier::IMAGE_SELECTORSCREEN_OPTIONS2,
	&Sexier::IMAGE_SELECTORSCREEN_QUIT1,
	&Sexier::IMAGE_SELECTORSCREEN_QUIT2,
	&Sexier::IMAGE_SELECTORSCREEN_ALMANAC,
	&Sexier::IMAGE_SELECTORSCREEN_ALMANACHIGHLIGHT,
	&Sexier::IMAGE_SELECTORSCREEN_STORE,
	&Sexier::IMAGE_SELECTORSCREEN_STOREHIGHLIGHT,
	&Sexier::IMAGE_SELECTORSCREEN_LEVELNUMBERS,
	&Sexier::IMAGE_SELECTORSCREEN_ZENGARDEN,
	&Sexier::IMAGE_SELECTORSCREEN_ZENGARDENHIGHLIGHT,
	&Sexier::IMAGE_STORE_SPEECHBUBBLE,
	&Sexier::IMAGE_STORE_SPEECHBUBBLE2,
	&Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_BG,
	&Sexier::IMAGE_SELECTORSCREEN_MOREWAYSTOPLAY_BG,
	&Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL,
	&Sexier::IMAGE_SELECTORSCREEN_ACHIEVEMENTS_PEDESTAL_PRESS,
	&Sexier::IMAGE_ACHEESEMENTS_BEJEWELED,
	&Sexier::IMAGE_ACHEESEMENTS_BOOKWORM,
	&Sexier::IMAGE_ACHEESEMENTS_CHINA,
	&Sexier::IMAGE_ACHEESEMENTS_CHUZZLE,
	&Sexier::IMAGE_ACHEESEMENTS_HOLE_TILE,
	&Sexier::IMAGE_ACHEESEMENTS_PEGGLE,
	&Sexier::IMAGE_ACHEESEMENTS_PIPE,
	&Sexier::IMAGE_ACHEESEMENTS_ZUMA,
	&Sexier::IMAGE_ACHEESEMENTS_ICONS,
	&Sexier::IMAGE_ACHEESEMENTS_BACK_HIGHLIGHT,
	&Sexier::IMAGE_QUICKPLAY_MINIGAMES_BUTTON,
	&Sexier::IMAGE_QUICKPLAY_MINIGAMES_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_QUICKPLAY_MINIGAMES_CLOUD,
	&Sexier::IMAGE_QUICKPLAY_PUZZLES_BUTTON,
	&Sexier::IMAGE_QUICKPLAY_PUZZLES_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_QUICKPLAY_PUZZLES_CLOUD,
	&Sexier::IMAGE_QUICKPLAY_SURVIVAL_BUTTON,
	&Sexier::IMAGE_QUICKPLAY_SURVIVAL_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_QUICKPLAY_SURVIVAL_CLOUD,
	&Sexier::IMAGE_QUICKPLAY_SIGN,
	&Sexier::IMAGE_QUICKPLAY_SIGN_HIGHLIGHT,
	&Sexier::IMAGE_QUICKPLAY_BACK_BUTTON,
	&Sexier::IMAGE_QUICKPLAY_BACK_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_SELECTOR_MORE_BUTTON,
	&Sexier::IMAGE_SELECTOR_MORE_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_SELECTOR_MORE_SIGN,
	&Sexier::IMAGE_ACHEESEMENTS_MORE_ROCK,
	&Sexier::IMAGE_ACHEESEMENTS_MORE_BUTTON,
	&Sexier::IMAGE_ACHEESEMENTS_MORE_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ACHEESEMENTS_TOP_BUTTON,
	&Sexier::IMAGE_ACHEESEMENTS_TOP_BUTTON_HIGHLIGHT,
	                                         
	&Sexier::IMAGE_SHOVEL,
	&Sexier::IMAGE_SHOVEL_HI_RES,
	&Sexier::IMAGE_TOMBSTONES,
	&Sexier::IMAGE_TOMBSTONE_MOUNDS,
	&Sexier::IMAGE_NIGHT_GRAVE_GRAPHIC,
	&Sexier::IMAGE_CRATER,
	&Sexier::IMAGE_CRATER_FADING,
	&Sexier::IMAGE_CRATER_ROOF_CENTER,
	&Sexier::IMAGE_CRATER_ROOF_LEFT,
	&Sexier::IMAGE_CRATER_WATER_DAY,
	&Sexier::IMAGE_CRATER_WATER_NIGHT,
	&Sexier::IMAGE_COBCANNON_TARGET,
	&Sexier::IMAGE_COBCANNON_TARGET_SHADOW,
	&Sexier::IMAGE_COBCANNON_POPCORN,
	&Sexier::IMAGE_FERTILIZER,
	&Sexier::IMAGE_WATERINGCAN,
	&Sexier::IMAGE_WATERINGCANGOLD,
	&Sexier::IMAGE_PHONOGRAPH,
	&Sexier::IMAGE_BEGHOULED_TWIST_OVERLAY,
	&Sexier::IMAGE_ZEN_GOLDTOOLRETICLE,
	&Sexier::IMAGE_ZEN_GARDENGLOVE,
	&Sexier::IMAGE_ZEN_MONEYSIGN,
	&Sexier::IMAGE_ZEN_NEXTGARDEN,
	&Sexier::IMAGE_ZEN_WHEELBARROW,
	&Sexier::IMAGE_ZENSHOPBUTTON,
	&Sexier::IMAGE_ZENSHOPBUTTON_HIGHLIGHT,
	&Sexier::IMAGE_PRESENT,
	&Sexier::IMAGE_PRESENTOPEN,
	&Sexier::IMAGE_SUNFLOWER_TROPHY,
	&Sexier::IMAGE_SLOTMACHINE_OVERLAY,
	&Sexier::IMAGE_SCARY_POT,
	&Sexier::IMAGE_BUG_SPRAY,
	&Sexier::IMAGE_PLANTSPEECHBUBBLE,
	&Sexier::IMAGE_WATERDROP,
	&Sexier::IMAGE_SQUIRREL,
	&Sexier::IMAGE_TREEFOOD,
	&Sexier::IMAGE_PACKET_PLANTS,
	&Sexier::IMAGE_ZEN_NEED_ICONS,
	                                       
	&Sexier::IMAGE_PROJECTILE,
	&Sexier::IMAGE_PROJECTILEPEA,
	&Sexier::IMAGE_PROJECTILESNOWPEA,
	&Sexier::IMAGE_PROJECTILECACTUS,
	&Sexier::IMAGE_DIRTSMALL,
	&Sexier::IMAGE_DIRTBIG,
	&Sexier::IMAGE_ROCKSMALL,
	&Sexier::IMAGE_WATERPARTICLE,
	&Sexier::IMAGE_WHITEWATER,
	&Sexier::IMAGE_WHITEWATER_SHADOW,
	&Sexier::IMAGE_MELONPULT_PARTICLES,
	&Sexier::IMAGE_WINTERMELON_PARTICLES,
	&Sexier::IMAGE_PROJECTILE_STAR,
	                                   
	&Sexier::IMAGE_SEEDBANK,
	&Sexier::IMAGE_CONVEYORBELT_BACKDROP,
	&Sexier::IMAGE_CONVEYORBELT,
	&Sexier::IMAGE_SHOVELBANK,
	&Sexier::IMAGE_SUNBANK,
	&Sexier::IMAGE_COINBANK,
	&Sexier::IMAGE_POOL,
	&Sexier::IMAGE_POOL_NIGHT,
	&Sexier::IMAGE_POOL_BASE,
	&Sexier::IMAGE_POOL_BASE_NIGHT,
	&Sexier::IMAGE_POOL_SHADING,
	&Sexier::IMAGE_POOL_SHADING_NIGHT,
	&Sexier::IMAGE_POOL_CAUSTIC_EFFECT,
	&Sexier::IMAGE_PLANTSHADOW,
	&Sexier::IMAGE_PLANTSHADOW2,
	&Sexier::IMAGE_PEA_SHADOWS,
	&Sexier::IMAGE_GOOGLYEYE,
	&Sexier::IMAGE_PROPELLER,
	&Sexier::IMAGE_WALLNUT_BOWLINGSTRIPE,
	&Sexier::IMAGE_ICE,
	&Sexier::IMAGE_ICE_CAP,
	&Sexier::IMAGE_ICE_SPARKLES,
	              
	&Sexier::IMAGE_BEEHIVE,
	&Sexier::IMAGE_STINGER,
	&Sexier::IMAGE_CHERRYBOMB,
	&Sexier::IMAGE_ICEBERG,
	&Sexier::IMAGE_DUPLICATOR,
	&Sexier::IMAGE_YAMPOLINE,
	&Sexier::IMAGE_NUKECUMBER,
	&Sexier::IMAGE_IMITATERSEED,
	&Sexier::IMAGE_ALMANAC_IMITATER,
	&Sexier::IMAGE_IMITATERSEEDDISABLED,
	&Sexier::IMAGE_ICETRAP,
	&Sexier::IMAGE_ICETRAP2,
	&Sexier::IMAGE_ICETRAP_PARTICLES,
	                                
	&Sexier::IMAGE_ZOMBIEDOG,
	&Sexier::IMAGE_PROPELLERZOMBIE, 
	&Sexier::IMAGE_ZOMBIE,
	&Sexier::IMAGE_ZOMBIE_BOBSLED1,
	&Sexier::IMAGE_ZOMBIE_BOBSLED2,
	&Sexier::IMAGE_ZOMBIE_BOBSLED3,
	&Sexier::IMAGE_ZOMBIE_BOBSLED4,
	&Sexier::IMAGE_ZOMBIE_BOBSLED_INSIDE,
	&Sexier::IMAGE_BUNGEECORD,
	&Sexier::IMAGE_BUNGEETARGET,
	&Sexier::IMAGE_SPOTLIGHT,
	&Sexier::IMAGE_SPOTLIGHT2,
	              
	&Sexier::IMAGE_WHITEPIXEL,
	&Sexier::IMAGE_ZOMBIEPOLEVAULTERHEAD,
	&Sexier::IMAGE_ZOMBIEPOLE,
	&Sexier::IMAGE_ZOMBIEFOOTBALLHEAD,
	&Sexier::IMAGE_POOLSPARKLY,
	&Sexier::IMAGE_WALLNUTPARTICLESSMALL,
	&Sexier::IMAGE_WALLNUTPARTICLESLARGE,
	&Sexier::IMAGE_PEA_SPLATS,
	&Sexier::IMAGE_SPIKE_PARTICLES,
	&Sexier::IMAGE_SPIKE_SPLATS,
	&Sexier::IMAGE_STAR_PARTICLES,
	&Sexier::IMAGE_STAR_SPLATS,
	&Sexier::IMAGE_PEA_PARTICLES,
	&Sexier::IMAGE_SNOWPEA_SPLATS,
	&Sexier::IMAGE_SNOWPEA_PARTICLES,
	&Sexier::IMAGE_SNOWPEA_PUFF,
	&Sexier::IMAGE_SNOWFLAKES,
	&Sexier::IMAGE_POTATOMINE_PARTICLES,
	&Sexier::IMAGE_PUFFSHROOM_PUFF1,
	&Sexier::IMAGE_ZAMBONISMOKE,
	&Sexier::IMAGE_ZOMBIEDANCERHEAD,
	&Sexier::IMAGE_ZOMBIEBALLOONHEAD,
	&Sexier::IMAGE_ZOMBIEIMPHEAD,
	&Sexier::IMAGE_ZOMBIEDIGGERHEAD,
	&Sexier::IMAGE_ZOMBIEDIGGERARM,
	&Sexier::IMAGE_ZOMBIEDOLPHINRIDERHEAD,
	&Sexier::IMAGE_ZOMBIEPOGO,
	&Sexier::IMAGE_ZOMBIEBACKUPDANCERHEAD,
	&Sexier::IMAGE_ZOMBIEBOBSLEDHEAD,
	&Sexier::IMAGE_ZOMBIELADDERHEAD,
	&Sexier::IMAGE_ZOMBIEYETIHEAD,
	&Sexier::IMAGE_ZOMBIENEWSPAPERHEAD,
	&Sexier::IMAGE_ZOMBIENEWSPAPERMADHEAD,
	&Sexier::IMAGE_ZOMBIEJACKBOXHEAD,
	&Sexier::IMAGE_ZOMBIESNORKLEARM,
	&Sexier::IMAGE_SEEDPACKETFLASH,
	&Sexier::IMAGE_ZOMBIEJACKBOXARM,
	&Sexier::IMAGE_IMITATERCLOUDS,
	&Sexier::IMAGE_IMITATERPUFFS,
	&Sexier::IMAGE_ZOMBIE_BOSS_FIREBALL_PARTICLES,
	&Sexier::IMAGE_ZOMBIE_BOSS_ICEBALL_PARTICLES,
	&Sexier::IMAGE_ZOMBIE_BOSS_FIREBALL_GROUNDPARTICLES,
	&Sexier::IMAGE_ZOMBIE_BOSS_ICEBALL_GROUNDPARTICLES,
	&Sexier::IMAGE_DOOMSHROOM_EXPLOSION_BASE,
	&Sexier::IMAGE_RAIN,
	&Sexier::IMAGE_VASE_CHUNKS,
	&Sexier::IMAGE_ZOMBOSS_PARTICLES,
	&Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN1,
	&Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN2,
	&Sexier::IMAGE_REANIM_ZOMBIE_TRASHCAN3,
	&Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_STALK_TOP_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_STALK_BOTTOM_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_RIGHTTIP_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_LEFTTIP_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_LEFTTIP_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_BACKLEAF_RIGHTTIP_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_FRONTLEAF_EXHAUSTED2,
	&Sexier::IMAGE_REANIM_PEASHOOTER_HEAD_POWERED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_MOUTH_POWERED,
	&Sexier::IMAGE_REANIM_PEASHOOTER_SPROUT_POWERED,
	&Sexier::IMAGE_SCROLLBG,
	&Sexier::IMAGE_SCROLLOVERLAY,
	&Sexier::IMAGE_PAUSE_BUTTON,
	&Sexier::IMAGE_PAUSE_BUTTON_PRESSED,
	&Sexier::IMAGE_SPEEDUP_BUTTON,
	&Sexier::IMAGE_SPEEDUP_BUTTON_PRESSED,
	&Sexier::IMAGE_SLOWDOWN_BUTTON,
	&Sexier::IMAGE_SLOWDOWN_BUTTON_PRESSED,
	&Sexier::IMAGE_AWARDPICKUPGLOW,
	&Sexier::IMAGE_ZOMBIE_SEAWEED,
	&Sexier::IMAGE_PINATA,
	&Sexier::IMAGE_ZOMBIEFUTUREGLASSES,
	&Sexier::IMAGE_DUST_PUFFS,
	&Sexier::IMAGE_ZOMBIE_FLAGPOLE1,
	&Sexier::IMAGE_ZOMBIE_FLAGPOLE3,
	&Sexier::IMAGE_LENSEFLARE,
	&Sexier::IMAGE_LENSEFLARE2,
	&Sexier::IMAGE_LENSEFLARE3,
	&Sexier::IMAGE_LENSEFLARE4,
	&Sexier::IMAGE_LENSEFLARE5,
	&Sexier::IMAGE_LENSEFLARE6,
	&Sexier::IMAGE_LENSEFLARE7,
	&Sexier::IMAGE_BOMB_INDICATOR,
	&Sexier::IMAGE_STRIPECROWS,
	&Sexier::IMAGE_CAGEICON,
	&Sexier::IMAGE_ZOMBIEMETALGEAR,
	              
	&Sexier::IMAGE_REANIM_WALLNUT_BODY,
	&Sexier::IMAGE_REANIM_WALLNUT_CRACKED1,
	&Sexier::IMAGE_REANIM_WALLNUT_CRACKED2,
	&Sexier::IMAGE_REANIM_TALLNUT_CRACKED1,
	&Sexier::IMAGE_REANIM_TALLNUT_CRACKED2,
	&Sexier::IMAGE_REANIM_PUMPKIN_DAMAGE1,
	&Sexier::IMAGE_REANIM_PUMPKIN_DAMAGE3,
	&Sexier::IMAGE_REANIM_ZOMBIE_CONE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_CONE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_CONE3,
	&Sexier::IMAGE_REANIM_ZOMBIE_BUCKET1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BUCKET2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BUCKET3,
	&Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT,
	&Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT2,
	&Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT3,
	&Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR1,
	&Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR2,
	&Sexier::IMAGE_REANIM_ZOMBIE_SCREENDOOR3,
	&Sexier::IMAGE_REANIM_ZOMBIE_FLAG1,
	&Sexier::IMAGE_REANIM_ZOMBIE_FLAG3,
	&Sexier::IMAGE_REANIM_ZOMBIE_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET,
	&Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2,
	&Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3,
	&Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET,
	&Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BLACK_FOOTBALL_HELMET3,
	&Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_FOOTBALL_LEFTARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_LEFTARM_LOWER,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER1,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_PAPER3,
	&Sexier::IMAGE_REANIM_ZOMBIE_PAPER_MADHEAD,
	&Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_1_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_2_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_ZAMBONI_WHEEL_FLAT,
	&Sexier::IMAGE_REANIM_COIN_SILVER_DOLLAR,
	&Sexier::IMAGE_REANIM_COIN_GOLD_DOLLAR,
	&Sexier::IMAGE_REANIM_DIAMOND,
	&Sexier::IMAGE_REANIM_COINGLOW,
	&Sexier::IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_DISCO_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BACKUP_INNERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_BACKUP_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_JACKSON_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_DANCER_INNERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_POLEVAULTER_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_OUTERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_BALLOON_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_IMP_ARM1_BONE,
	&Sexier::IMAGE_REANIM_ZOMBIE_IMP_ARM2,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_2,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_BODY1_3,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_DUCKXING,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_ZOMBIE,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_FOOT2,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_OUTERARM_LOWER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD2_REDEYE,
	&Sexier::IMAGE_REANIM_ZOMBIE_GARGANTUAR_HEAD_REDEYE,
	&Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_DOLPHINRIDER_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKDAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICK2DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_POGO_STICKHANDS2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOBSLED_OUTERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_JACKBOX_BOX,
	&Sexier::IMAGE_REANIM_ZOMBIE_JACKBOX_OUTERARM_LOWER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_SNORKLE_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BUNGI_HEAD_SCARED,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_BASKETBALL,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_WITHBALL,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_POLE_DAMAGE_WITHBALL,
	&Sexier::IMAGE_REANIM_ZOMBIE_CATAPULT_SIDING_DAMAGE,
	&Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1,
	&Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_LADDER_5,
	&Sexier::IMAGE_REANIM_ZOMBIE_LADDER_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_ICEBALL,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE1,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_EYEGLOW_BLUE,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_MOUTHGLOW_BLUE,
	&Sexier::IMAGE_REANIM_ZOMBIE_BOSS_RV2,
	&Sexier::IMAGE_REANIM_CABBAGEPULT_CABBAGE,
	&Sexier::IMAGE_REANIM_CORNPULT_KERNAL,
	&Sexier::IMAGE_REANIM_CORNPULT_BUTTER,
	&Sexier::IMAGE_REANIM_CORNPULT_BUTTER_SPLAT,
	&Sexier::IMAGE_REANIM_MELONPULT_MELON,
	&Sexier::IMAGE_REANIM_WINTERMELON_PROJECTILE,
	&Sexier::IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE,
	&Sexier::IMAGE_REANIM_ZOMBIE_HEAD_GROSSOUT,
	&Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES1,
	&Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES2,
	&Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES3,
	&Sexier::IMAGE_REANIM_ZOMBIE_HEAD_SUNGLASSES4,
	&Sexier::IMAGE_REANIM_GARLIC_BODY2,
	&Sexier::IMAGE_REANIM_GARLIC_BODY3,
	&Sexier::IMAGE_REANIM_COBCANNON_COB,
	&Sexier::IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_UPPER2,
	&Sexier::IMAGE_REANIM_ZOMBIE_YETI_OUTERARM_HAND,
	&Sexier::IMAGE_REANIM_ZOMBIE_SNORKLE_HEAD,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_BUTTON,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_ADVENTURE_HIGHLIGHT,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_BUTTON,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_STARTADVENTURE_HIGHLIGHT,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_BUTTON,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_SURVIVAL_HIGHLIGHT,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_BUTTON,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_CHALLENGES_HIGHLIGHT,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_BUTTON,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_VASEBREAKER_HIGHLIGHT,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_WOODSIGN2_PRESS,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_WOODSIGN3_PRESS,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_BG,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_ALMANAC_SHADOW,
	&Sexier::IMAGE_REANIM_SELECTORSCREEN_KEY_SHADOW,
	&Sexier::IMAGE_REANIM_TREE_BG,
	&Sexier::IMAGE_REANIM_POT_TOP_DARK,
	&Sexier::IMAGE_REANIM_ZENGARDEN_BUGSPRAY_BOTTLE,
	&Sexier::IMAGE_REANIM_STINKY_TURN3,
	&Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH1,
	&Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH4,
	&Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH5,
	&Sexier::IMAGE_REANIM_CRAZYDAVE_MOUTH6,
	&Sexier::IMAGE_REANIM_ZOMBIE_MUSTACHE2,
	&Sexier::IMAGE_REANIM_ZOMBIE_MUSTACHE3,
	                   
	&Sexier::SOUND_ACHIEVEMENT,
	&Sexier::SOUND_AWOOGA,
	&Sexier::SOUND_BLEEP,
	&Sexier::SOUND_BUZZER,
	&Sexier::SOUND_CHOMP,
	&Sexier::SOUND_CHOMP2,
	&Sexier::SOUND_CHOMPSOFT,
	&Sexier::SOUND_EVILLAUGH,
	&Sexier::SOUND_FLOOP,
	&Sexier::SOUND_FROZEN,
	&Sexier::SOUND_GULP,
	&Sexier::SOUND_GROAN,
	&Sexier::SOUND_GROAN2,
	&Sexier::SOUND_GROAN3,
	&Sexier::SOUND_GROAN4,
	&Sexier::SOUND_GROAN5,
	&Sexier::SOUND_GROAN6,
	&Sexier::SOUND_LOSEMUSIC,
	&Sexier::SOUND_MINDCONTROLLED,
	&Sexier::SOUND_PAUSE,
	&Sexier::SOUND_PLANT,
	&Sexier::SOUND_PLANT2,
	&Sexier::SOUND_POINTS,
	&Sexier::SOUND_SEEDLIFT,
	&Sexier::SOUND_SIREN,
	&Sexier::SOUND_SLURP,
	&Sexier::SOUND_SPLAT,
	&Sexier::SOUND_SPLAT2,
	&Sexier::SOUND_SPLAT3,
	&Sexier::SOUND_SUKHBIR,
	&Sexier::SOUND_SUKHBIR2,
	&Sexier::SOUND_SUKHBIR3,
	&Sexier::SOUND_SUKHBIR4,
	&Sexier::SOUND_SUKHBIR5,
	&Sexier::SOUND_SUKHBIR6,
	&Sexier::SOUND_TAP,
	&Sexier::SOUND_TAP2,
	&Sexier::SOUND_THROW,
	&Sexier::SOUND_THROW2,
	&Sexier::SOUND_BLOVER,
	&Sexier::SOUND_WINMUSIC,
	&Sexier::SOUND_LAWNMOWER,
	&Sexier::SOUND_BOING,
	&Sexier::SOUND_JACKINTHEBOX,
	&Sexier::SOUND_DIAMOND,
	&Sexier::SOUND_DOLPHIN_APPEARS,
	&Sexier::SOUND_DOLPHIN_BEFORE_JUMPING,
	&Sexier::SOUND_POTATO_MINE,
	&Sexier::SOUND_ZAMBONI,
	&Sexier::SOUND_BALLOON_POP,
	&Sexier::SOUND_THUNDER,
	&Sexier::SOUND_ZOMBIESPLASH,
	&Sexier::SOUND_BOWLING,
	&Sexier::SOUND_BOWLINGIMPACT,
	&Sexier::SOUND_BOWLINGIMPACT2,
	&Sexier::SOUND_GRAVEBUSTERCHOMP,
	&Sexier::SOUND_GRAVEBUTTON,
	&Sexier::SOUND_LIMBS_POP,
	&Sexier::SOUND_PLANTERN,
	&Sexier::SOUND_POGO_ZOMBIE,
	&Sexier::SOUND_SNOW_PEA_SPARKLES,
	&Sexier::SOUND_PLANT_WATER,
	&Sexier::SOUND_ZOMBIE_ENTERING_WATER,
	&Sexier::SOUND_ZOMBIE_FALLING_1,
	&Sexier::SOUND_ZOMBIE_FALLING_2,
	&Sexier::SOUND_REVERSE_WAKEUP,
	&Sexier::SOUND_PUFF,
	&Sexier::SOUND_FUME,
	&Sexier::SOUND_HUGE_WAVE,
	&Sexier::SOUND_SLOT_MACHINE,
	&Sexier::SOUND_COIN,
	&Sexier::SOUND_ROLL_IN,
	&Sexier::SOUND_DIGGER_ZOMBIE,
	&Sexier::SOUND_HATCHBACK_CLOSE,
	&Sexier::SOUND_HATCHBACK_OPEN,
	&Sexier::SOUND_KERNELPULT,
	&Sexier::SOUND_KERNELPULT2,
	&Sexier::SOUND_ZOMBAQUARIUM_DIE,
	&Sexier::SOUND_BUNGEE_SCREAM,
	&Sexier::SOUND_BUNGEE_SCREAM2,
	&Sexier::SOUND_BUNGEE_SCREAM3,
	&Sexier::SOUND_BUTTER,
	&Sexier::SOUND_JACK_SURPRISE,
	&Sexier::SOUND_JACK_SURPRISE2,
	&Sexier::SOUND_NEWSPAPER_RARRGH,
	&Sexier::SOUND_NEWSPAPER_RARRGH2,
	&Sexier::SOUND_NEWSPAPER_RIP,
	&Sexier::SOUND_SQUASH_HMM,
	&Sexier::SOUND_SQUASH_HMM2,
	&Sexier::SOUND_VASE_BREAKING,
	&Sexier::SOUND_POOL_CLEANER,
	&Sexier::SOUND_MAGNETSHROOM,
	&Sexier::SOUND_LADDER_ZOMBIE,
	&Sexier::SOUND_GARGANTUAR_THUMP,
	&Sexier::SOUND_BASKETBALL,
	&Sexier::SOUND_FIREPEA,
	&Sexier::SOUND_IGNITE,
	&Sexier::SOUND_IGNITE2,
	&Sexier::SOUND_READYSETPLANT,
	&Sexier::SOUND_DOOMSHROOM,
	&Sexier::SOUND_EXPLOSION,
	&Sexier::SOUND_FINALWAVE,
	&Sexier::SOUND_REVERSE_EXPLOSION,
	&Sexier::SOUND_RVTHROW,
	&Sexier::SOUND_SHIELDHIT,
	&Sexier::SOUND_SHIELDHIT2,
	&Sexier::SOUND_BOSSEXPLOSION,
	&Sexier::SOUND_CHERRYBOMB,
	&Sexier::SOUND_BONK,
	&Sexier::SOUND_SWING,
	&Sexier::SOUND_RAIN,
	&Sexier::SOUND_LIGHTFILL,
	&Sexier::SOUND_PLASTICHIT,
	&Sexier::SOUND_PLASTICHIT2,
	&Sexier::SOUND_JALAPENO,
	&Sexier::SOUND_BALLOONINFLATE,
	&Sexier::SOUND_BIGCHOMP,
	&Sexier::SOUND_MELONIMPACT,
	&Sexier::SOUND_MELONIMPACT2,
	&Sexier::SOUND_PLANTGROW,
	&Sexier::SOUND_SHOOP,
	&Sexier::SOUND_TAPGLASS,
	&Sexier::SOUND_JUICY,
	&Sexier::SOUND_COFFEE,
	&Sexier::SOUND_WAKEUP,
	&Sexier::SOUND_LOWGROAN,
	&Sexier::SOUND_LOWGROAN2,
	&Sexier::SOUND_PRIZE,
	&Sexier::SOUND_YUCK,
	&Sexier::SOUND_YUCK2,
	&Sexier::SOUND_GRASSSTEP,
	&Sexier::SOUND_SHOVEL,
	&Sexier::SOUND_COBLAUNCH,
	&Sexier::SOUND_WATERING,
	&Sexier::SOUND_POLEVAULT,
	&Sexier::SOUND_GRAVESTONE_RUMBLE,
	&Sexier::SOUND_DIRT_RISE,
	&Sexier::SOUND_FERTILIZER,
	&Sexier::SOUND_PORTAL,
	&Sexier::SOUND_BUGSPRAY,
	&Sexier::SOUND_SCREAM,
	&Sexier::SOUND_PAPER,
	&Sexier::SOUND_MONEYFALLS,
	&Sexier::SOUND_IMP,
	&Sexier::SOUND_IMP2,
	&Sexier::SOUND_HYDRAULIC_SHORT,
	&Sexier::SOUND_HYDRAULIC,
	&Sexier::SOUND_GARGANTUDEATH,
	&Sexier::SOUND_CERAMIC,
	&Sexier::SOUND_BOSSBOULDERATTACK,
	&Sexier::SOUND_CHIME,
	&Sexier::SOUND_CRAZYDAVESHORT1,
	&Sexier::SOUND_CRAZYDAVESHORT2,
	&Sexier::SOUND_CRAZYDAVESHORT3,
	&Sexier::SOUND_CRAZYDAVELONG1,
	&Sexier::SOUND_CRAZYDAVELONG2,
	&Sexier::SOUND_CRAZYDAVELONG3,
	&Sexier::SOUND_CRAZYDAVEEXTRALONG1,
	&Sexier::SOUND_CRAZYDAVEEXTRALONG2,
	&Sexier::SOUND_CRAZYDAVEEXTRALONG3,
	&Sexier::SOUND_CRAZYDAVECRAZY,
	&Sexier::SOUND_PHONOGRAPH,
	&Sexier::SOUND_DANCER,
	&Sexier::SOUND_FINALFANFARE,
	&Sexier::SOUND_CRAZYDAVESCREAM,
	&Sexier::SOUND_CRAZYDAVESCREAM2,
	                           
	&Sexier::IMAGE_BACKGROUND1,
	&Sexier::IMAGE_BACKGROUND1_GAMEOVER_INTERIOR_OVERLAY,
	&Sexier::IMAGE_BACKGROUND1_GAMEOVER_MASK,
	&Sexier::IMAGE_BACKGROUND1_COVER,
	                                  
	&Sexier::IMAGE_BACKGROUND1UNSODDED,
	&Sexier::IMAGE_SOD1ROW,
	&Sexier::IMAGE_SOD3ROW,
	                           
	&Sexier::IMAGE_BACKGROUND2,
	&Sexier::IMAGE_BACKGROUND2_GAMEOVER_INTERIOR_OVERLAY,
	&Sexier::IMAGE_BACKGROUND2_GAMEOVER_MASK,
	&Sexier::IMAGE_BACKGROUND2_COVER,
	                           
	&Sexier::IMAGE_BACKGROUND3,
	&Sexier::IMAGE_BACKGROUND3_GAMEOVER_INTERIOR_OVERLAY,
	&Sexier::IMAGE_BACKGROUND3_GAMEOVER_MASK,
	&Sexier::IMAGE_BACKGROUND3_COVER,
	                           
	&Sexier::IMAGE_BACKGROUND4,
	&Sexier::IMAGE_BACKGROUND4_GAMEOVER_INTERIOR_OVERLAY,
	&Sexier::IMAGE_BACKGROUND4_GAMEOVER_MASK,
	&Sexier::IMAGE_FOG,
	&Sexier::IMAGE_FOG_SOFTWARE,
	&Sexier::IMAGE_BACKGROUND4_COVER,
	                           
	&Sexier::IMAGE_BACKGROUND5,
	&Sexier::IMAGE_BACKGROUND5_GAMEOVER_MASK,
	&Sexier::IMAGE_POLE,
	&Sexier::IMAGE_TREES,
	                           
	&Sexier::IMAGE_BACKGROUND6,
	&Sexier::IMAGE_BACKGROUND6BOSS,
	&Sexier::IMAGE_BACKGROUND6_GAMEOVER_MASK,
	&Sexier::IMAGE_NIGHT_POLE,
	&Sexier::IMAGE_NIGHT_TREES,
	                              
	&Sexier::IMAGE_BACKGROUND_MUSHROOMGARDEN,
	                                
	&Sexier::IMAGE_BACKGROUND_GREENHOUSE,
	                                 
	&Sexier::IMAGE_BACKGROUND_GREENHOUSE_OVERLAY,
	                            
	&Sexier::IMAGE_AQUARIUM1,
	&Sexier::IMAGE_WAVECENTER,
	&Sexier::IMAGE_WAVESIDE,
	                            
	                           
	&Sexier::IMAGE_AWARDSCREEN_BACK,
	                               
	&Sexier::IMAGE_CHALLENGE_BACKGROUND,
	&Sexier::IMAGE_CHALLENGE_WINDOW,
	&Sexier::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT,
	&Sexier::IMAGE_CHALLENGE_BLANK,
	&Sexier::IMAGE_CHALLENGE_THUMBNAILS,
	&Sexier::IMAGE_SURVIVAL_THUMBNAILS,
	&Sexier::IMAGE_LOCK,
	&Sexier::IMAGE_LOCK_OPEN,
	                       
	&Sexier::IMAGE_ALMANAC_INDEXBACK,
	&Sexier::IMAGE_ALMANAC_PLANTBACK,
	&Sexier::IMAGE_ALMANAC_ZOMBIEBACK,
	&Sexier::IMAGE_ALMANAC_PLANTCARD,
	&Sexier::IMAGE_ALMANAC_ZOMBIECARD,
	&Sexier::IMAGE_ALMANAC_ZOMBIEWINDOW,
	&Sexier::IMAGE_ALMANAC_ZOMBIEWINDOW2,
	&Sexier::IMAGE_ALMANAC_ZOMBIEBLANK,
	&Sexier::IMAGE_ALMANAC_GROUNDDAY,
	&Sexier::IMAGE_ALMANAC_GROUNDNIGHT,
	&Sexier::IMAGE_ALMANAC_GROUNDPOOL,
	&Sexier::IMAGE_ALMANAC_GROUNDNIGHTPOOL,
	&Sexier::IMAGE_ALMANAC_GROUNDROOF,
	&Sexier::IMAGE_ALMANAC_GROUNDICE,
	&Sexier::IMAGE_ALMANAC_CLOSEBUTTON,
	&Sexier::IMAGE_ALMANAC_CLOSEBUTTONHIGHLIGHT,
	&Sexier::IMAGE_ALMANAC_INDEXBUTTON,
	&Sexier::IMAGE_ALMANAC_INDEXBUTTONHIGHLIGHT,
	                     
	&Sexier::IMAGE_STORE_BACKGROUND,
	&Sexier::IMAGE_STORE_BACKGROUNDNIGHT,
	&Sexier::IMAGE_STORE_CAR,
	&Sexier::IMAGE_STORE_CAR_NIGHT,
	&Sexier::IMAGE_STORE_CARCLOSED,
	&Sexier::IMAGE_STORE_CARCLOSED_NIGHT,
	&Sexier::IMAGE_STORE_HATCHBACKOPEN,
	&Sexier::IMAGE_STORE_SIGN,
	&Sexier::IMAGE_STORE_MAINMENUBUTTON,
	&Sexier::IMAGE_STORE_MAINMENUBUTTONDOWN,
	&Sexier::IMAGE_STORE_MAINMENUBUTTONHIGHLIGHT,
	&Sexier::IMAGE_STORE_NEXTBUTTON,
	&Sexier::IMAGE_STORE_NEXTBUTTONHIGHLIGHT,
	&Sexier::IMAGE_STORE_NEXTBUTTONDISABLED,
	&Sexier::IMAGE_STORE_PREVBUTTON,
	&Sexier::IMAGE_STORE_PREVBUTTONHIGHLIGHT,
	&Sexier::IMAGE_STORE_PREVBUTTONDISABLED,
	&Sexier::IMAGE_STORE_PRICETAG,
	&Sexier::IMAGE_STORE_PACKETUPGRADE,
	&Sexier::IMAGE_STORE_MUSHROOMGARDENICON,
	&Sexier::IMAGE_STORE_AQUARIUMGARDENICON,
	&Sexier::IMAGE_STORE_TREEOFWISDOMICON,
	&Sexier::IMAGE_STORE_FIRSTAIDWALLNUTICON,
	&Sexier::IMAGE_STORE_PVZICON,
	                          
	&Sexier::IMAGE_ZOMBIE_NOTE,
	                           
	&Sexier::IMAGE_ZOMBIE_NOTE1,
	                           
	&Sexier::IMAGE_ZOMBIE_NOTE2,
	                           
	&Sexier::IMAGE_ZOMBIE_NOTE3,
	                           
	&Sexier::IMAGE_ZOMBIE_NOTE4,
	                               
	&Sexier::IMAGE_ZOMBIE_FINAL_NOTE,
	                              
	&Sexier::IMAGE_ZOMBIE_NOTE_HELP,
	                       
	&Sexier::FONT_BRIANNETOD32,
	&Sexier::FONT_BRIANNETOD32BLACK,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING1,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING2,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING3,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING4,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_SING5,
	&Sexier::IMAGE_REANIM_SUNFLOWER_HEAD_WINK,
	&Sexier::IMAGE_REANIM_CREDITS_DISCOLIGHTS,
	&Sexier::IMAGE_REANIM_CREDITS_FOGMACHINE,
	&Sexier::IMAGE_CREDITS_ZOMBIENOTE,
	&Sexier::IMAGE_CREDITS_PLAYBUTTON,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG,
	&Sexier::IMAGE_ZOMBATAR_PREV_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_PREV_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_NEXT_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_NEXT_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_ZOMBIE_BLANK,
	&Sexier::IMAGE_ZOMBATAR_ZOMBIE_BLANK_SKIN,
	&Sexier::IMAGE_ZOMBATAR_BACKGROUND_CRAZYDAVE,
	&Sexier::IMAGE_ZOMBATAR_BACKGROUND_MENU,
	&Sexier::IMAGE_ZOMBATAR_BACKGROUND_MENU_DOS,
	&Sexier::IMAGE_ZOMBATAR_BACKGROUND_ROOF,
	&Sexier::IMAGE_ZOMBATAR_WIDGET_BG,
	&Sexier::IMAGE_ZOMBATAR_WIDGET_INNER_BG,
	&Sexier::IMAGE_ZOMBATAR_COLORS_BG,
	&Sexier::IMAGE_ZOMBATAR_LOGO,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_HATS_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_HATS_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_HATS_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_SKIN_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_SKIN_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON_OVER,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_TRIPTYCH,
	&Sexier::IMAGE_ZOMBATAR_COLORPICKER,
	&Sexier::IMAGE_ZOMBATAR_COLORPICKER_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_COLORPICKER_NONE,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG_NONE,
	&Sexier::IMAGE_ZOMBATAR_COLORS_BG_SMALL,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_1,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_2,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_3,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_4,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_5,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_6,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_7,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_8,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_9,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_10,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_11,
	&Sexier::IMAGE_ZOMBATAR_CLOTHES_12,
	&Sexier::IMAGE_ZOMBATAR_HATS_1,
	&Sexier::IMAGE_ZOMBATAR_HATS_2,
	&Sexier::IMAGE_ZOMBATAR_HATS_3,
	&Sexier::IMAGE_ZOMBATAR_HATS_4,
	&Sexier::IMAGE_ZOMBATAR_HATS_5,
	&Sexier::IMAGE_ZOMBATAR_HATS_6,
	&Sexier::IMAGE_ZOMBATAR_HATS_7,
	&Sexier::IMAGE_ZOMBATAR_HATS_8,
	&Sexier::IMAGE_ZOMBATAR_HATS_9,
	&Sexier::IMAGE_ZOMBATAR_HATS_10,
	&Sexier::IMAGE_ZOMBATAR_HATS_11,
	&Sexier::IMAGE_ZOMBATAR_HATS_12,
	&Sexier::IMAGE_ZOMBATAR_HATS_13,
	&Sexier::IMAGE_ZOMBATAR_HATS_14,
	&Sexier::IMAGE_ZOMBATAR_HAIR_1,
	&Sexier::IMAGE_ZOMBATAR_HAIR_2,
	&Sexier::IMAGE_ZOMBATAR_HAIR_3,
	&Sexier::IMAGE_ZOMBATAR_HAIR_4,
	&Sexier::IMAGE_ZOMBATAR_HAIR_5,
	&Sexier::IMAGE_ZOMBATAR_HAIR_6,
	&Sexier::IMAGE_ZOMBATAR_HAIR_7,
	&Sexier::IMAGE_ZOMBATAR_HAIR_8,
	&Sexier::IMAGE_ZOMBATAR_HAIR_9,
	&Sexier::IMAGE_ZOMBATAR_HAIR_10,
	&Sexier::IMAGE_ZOMBATAR_HAIR_11,
	&Sexier::IMAGE_ZOMBATAR_HAIR_12,
	&Sexier::IMAGE_ZOMBATAR_HAIR_13,
	&Sexier::IMAGE_ZOMBATAR_HAIR_14,
	&Sexier::IMAGE_ZOMBATAR_HAIR_15,
	&Sexier::IMAGE_ZOMBATAR_HAIR_16,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_1,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_2,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_3,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_4,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_5,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_6,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_7,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_8,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_9,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_10,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_11,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_12,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_13,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_14,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_15,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_16,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_1,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_2,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_3,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_4,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_5,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_6,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_7,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_8,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_9,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_10,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_11,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_12,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_13,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_14,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_15,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_16,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_17,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_18,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_19,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_20,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_21,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_22,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_23,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_24,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_1,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_2,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_3,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_4,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_5,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_6,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_7,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_8,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_9,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_10,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_11,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_12,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_13,
	&Sexier::IMAGE_ZOMBATAR_TIDBITS_14,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_1,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_2,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_3,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_4,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_5,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_6,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_7,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_8,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_9,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_10,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_11,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_12,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_13,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_14,
	&Sexier::IMAGE_ZOMBATAR_HATS_1_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_1_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_2_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_11_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_12_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_13_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_14_MASK,
	&Sexier::IMAGE_ZOMBATAR_HAIR_15_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_1_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_4_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_8_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_9_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_10_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_11_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_12_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_14_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_15_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_16_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_18_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_21_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_22_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_23_MASK,
	&Sexier::IMAGE_ZOMBATAR_FACIALHAIR_24_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_1_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_2_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_3_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_4_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_5_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_6_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_7_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_8_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_9_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_10_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_11_MASK,
	&Sexier::IMAGE_ZOMBATAR_EYEWEAR_12_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_3_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_6_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_7_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_8_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_9_MASK,
	&Sexier::IMAGE_ZOMBATAR_HATS_11_MASK,
	&Sexier::IMAGE_ZOMBATAR_BACKGROUND_BLANK,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_15,
	&Sexier::IMAGE_ZOMBATAR_ACCESSORY_16,
	&Sexier::IMAGE_ZOMBATAR_ACCEPT_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_ACCEPT_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_FINISHED_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_FINISHED_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_MAIN_BG,
	&Sexier::IMAGE_ZOMBATAR_BACK_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_BACK_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_TOS_ARROW,
	&Sexier::IMAGE_ZOMBATAR_BEGIN_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_BEGIN_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_TOS_SLIDER,
	&Sexier::IMAGE_ZOMBATAR_TOS_SLIDER_THUMB,
	&Sexier::IMAGE_ZOMBATAR_DISPLAY_WINDOW,
	&Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_VIEW_BUTTON,
	&Sexier::IMAGE_ZOMBATAR_VIEW_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_ZOMBATAR_DAY_GRAVE,
	&Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED,
	&Sexier::IMAGE_LEVELSELECTOR_DAY_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_NIGHT_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_POOL_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_FOG_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_BOSS_THUMBNAIL,
	&Sexier::IMAGE_LEVELSELECTOR_LEVEL_BUTTON,
	&Sexier::IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_RESERVED_REMOVED_IMAGE_1,
	&Sexier::IMAGE_RESERVED_REMOVED_IMAGE_2,
	&Sexier::IMAGE_RESERVED_REMOVED_IMAGE_3,
	&Sexier::IMAGE_UNLOCK_BUTTON,
	&Sexier::IMAGE_UNLOCK_BUTTON_HIGHLIGHT,
	&Sexier::IMAGE_UNLOCK_BUTTON_PRESSED,
};

Sexier::Image* Sexier::GetImageById(ResourceId theId)
{
	return *(Sexier::Image**)gResources[(int)theId];
}

Sexier::Font* Sexier::GetFontById(ResourceId theId)
{
	return *(Sexier::Font**)gResources[(int)theId];
}

int Sexier::GetSoundById(ResourceId theId)
{
	return *(int*)gResources[(int)theId];
}

Image*& Sexier::GetImageRefById(ResourceId theId)
{
	return *(Image**)gResources[(int)theId];
}

Font*& Sexier::GetFontRefById(ResourceId theId)
{
	return *(Font**)gResources[(int)theId];
}

int& Sexier::GetSoundRefById(ResourceId theId)
{
	return *(int*)gResources[(int)theId];
}

Sexier::ResourceId Sexier::GetIdByImage(Image* theImage)
{
	return GetIdByVariable(theImage);
}

Sexier::ResourceId Sexier::GetIdByFont(Font* theFont)
{
	return GetIdByVariable(theFont);
}

Sexier::ResourceId Sexier::GetIdBySound(int theSound)
{
	return GetIdByVariable((void*)theSound);
}

          
Sexier::ResourceId Sexier::GetIdByVariable(void* theVariable)
{
	static std::map<int, int> aMap;

	if (gNeedRecalcVariableToIdMap)
	{
		gNeedRecalcVariableToIdMap = false;
		aMap.clear();
		for (int i = 0; i < (int)ResourceId::RESOURCE_ID_MAX; i++)
			aMap[*(int*)gResources[i]] = i;
	}

	auto anIter = aMap.find((int)theVariable);
	return anIter == aMap.end() ? ResourceId::RESOURCE_ID_MAX : (ResourceId)anIter->second;
}
  
                     
  
                   
  
                              
  
                                        
                                    
                                                                                               
  
  

Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG;
Image* Sexier::IMAGE_ZOMBATAR_PREV_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_PREV_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_NEXT_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_NEXT_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_ZOMBIE_BLANK;
Image* Sexier::IMAGE_ZOMBATAR_ZOMBIE_BLANK_SKIN;
Image* Sexier::IMAGE_ZOMBATAR_BACKGROUND_CRAZYDAVE;
Image* Sexier::IMAGE_ZOMBATAR_BACKGROUND_MENU;
Image* Sexier::IMAGE_ZOMBATAR_BACKGROUND_MENU_DOS;
Image* Sexier::IMAGE_ZOMBATAR_BACKGROUND_ROOF;
Image* Sexier::IMAGE_ZOMBATAR_WIDGET_BG;
Image* Sexier::IMAGE_ZOMBATAR_WIDGET_INNER_BG;
Image* Sexier::IMAGE_ZOMBATAR_COLORS_BG;
Image* Sexier::IMAGE_ZOMBATAR_LOGO;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_BACKDROPS_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_HATS_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_HATS_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_HATS_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_SKIN_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_SKIN_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_BUTTON_OVER;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_TRIPTYCH;
Image* Sexier::IMAGE_ZOMBATAR_COLORPICKER;
Image* Sexier::IMAGE_ZOMBATAR_COLORPICKER_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_COLORPICKER_NONE;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_BG_NONE;
Image* Sexier::IMAGE_ZOMBATAR_COLORS_BG_SMALL;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_1;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_2;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_3;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_4;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_5;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_6;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_7;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_8;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_9;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_10;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_11;
Image* Sexier::IMAGE_ZOMBATAR_CLOTHES_12;
Image* Sexier::IMAGE_ZOMBATAR_HATS_1;
Image* Sexier::IMAGE_ZOMBATAR_HATS_2;
Image* Sexier::IMAGE_ZOMBATAR_HATS_3;
Image* Sexier::IMAGE_ZOMBATAR_HATS_4;
Image* Sexier::IMAGE_ZOMBATAR_HATS_5;
Image* Sexier::IMAGE_ZOMBATAR_HATS_6;
Image* Sexier::IMAGE_ZOMBATAR_HATS_7;
Image* Sexier::IMAGE_ZOMBATAR_HATS_8;
Image* Sexier::IMAGE_ZOMBATAR_HATS_9;
Image* Sexier::IMAGE_ZOMBATAR_HATS_10;
Image* Sexier::IMAGE_ZOMBATAR_HATS_11;
Image* Sexier::IMAGE_ZOMBATAR_HATS_12;
Image* Sexier::IMAGE_ZOMBATAR_HATS_13;
Image* Sexier::IMAGE_ZOMBATAR_HATS_14;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_1;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_2;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_3;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_4;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_5;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_6;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_7;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_8;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_9;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_10;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_11;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_12;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_13;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_14;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_15;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_16;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_1;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_2;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_3;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_4;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_5;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_6;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_7;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_8;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_9;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_10;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_11;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_12;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_13;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_14;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_15;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_16;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_1;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_2;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_3;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_4;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_5;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_6;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_7;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_8;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_9;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_10;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_11;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_12;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_13;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_14;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_15;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_16;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_17;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_18;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_19;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_20;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_21;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_22;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_23;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_24;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_1;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_2;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_3;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_4;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_5;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_6;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_7;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_8;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_9;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_10;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_11;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_12;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_13;
Image* Sexier::IMAGE_ZOMBATAR_TIDBITS_14;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_1;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_2;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_3;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_4;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_5;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_6;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_7;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_8;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_9;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_10;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_11;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_12;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_13;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_14;
Image* Sexier::IMAGE_ZOMBATAR_HATS_1_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_1_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_2_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_11_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_12_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_13_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_14_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HAIR_15_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_1_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_4_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_8_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_9_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_10_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_11_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_12_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_14_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_15_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_16_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_18_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_21_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_22_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_23_MASK;
Image* Sexier::IMAGE_ZOMBATAR_FACIALHAIR_24_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_1_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_2_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_3_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_4_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_5_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_6_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_7_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_8_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_9_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_10_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_11_MASK;
Image* Sexier::IMAGE_ZOMBATAR_EYEWEAR_12_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_3_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_6_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_7_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_8_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_9_MASK;
Image* Sexier::IMAGE_ZOMBATAR_HATS_11_MASK;
Image* Sexier::IMAGE_ZOMBATAR_BACKGROUND_BLANK;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_15;
Image* Sexier::IMAGE_ZOMBATAR_ACCESSORY_16;
Image* Sexier::IMAGE_ZOMBATAR_ACCEPT_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_ACCEPT_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_FINISHED_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_FINISHED_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_MAIN_BG;
Image* Sexier::IMAGE_ZOMBATAR_BACK_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_BACK_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_TOS_ARROW;
Image* Sexier::IMAGE_ZOMBATAR_BEGIN_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_BEGIN_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_TOS_SLIDER;
Image* Sexier::IMAGE_ZOMBATAR_TOS_SLIDER_THUMB;
Image* Sexier::IMAGE_ZOMBATAR_DISPLAY_WINDOW;
Image* Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_VIEW_BUTTON;
Image* Sexier::IMAGE_ZOMBATAR_VIEW_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_ZOMBATAR_DAY_GRAVE;
Image* Sexier::IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED;

bool Sexier::ExtractDelayLoad_ZombatarResources(ResourceManager* theManager)
{
#ifndef _HAS_ZOMBATAR
	return true;
#endif
	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_ZOMBATAR_ACCESSORY_BG = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BG");
		IMAGE_ZOMBATAR_PREV_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_PREV_BUTTON");
		IMAGE_ZOMBATAR_PREV_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_PREV_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_NEXT_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_NEXT_BUTTON");
		IMAGE_ZOMBATAR_NEXT_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_NEXT_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_ZOMBIE_BLANK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ZOMBIE_BLANK");
		IMAGE_ZOMBATAR_ZOMBIE_BLANK_SKIN = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ZOMBIE_BLANK_SKIN");
		IMAGE_ZOMBATAR_BACKGROUND_CRAZYDAVE = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKGROUND_CRAZYDAVE");
		IMAGE_ZOMBATAR_BACKGROUND_MENU = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKGROUND_MENU");
		IMAGE_ZOMBATAR_BACKGROUND_MENU_DOS = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKGROUND_MENU_DOS");
		IMAGE_ZOMBATAR_BACKGROUND_ROOF = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKGROUND_ROOF");
		IMAGE_ZOMBATAR_WIDGET_BG = aMgr.GetImageThrow("IMAGE_ZOMBATAR_WIDGET_BG");
		IMAGE_ZOMBATAR_WIDGET_INNER_BG = aMgr.GetImageThrow("IMAGE_ZOMBATAR_WIDGET_INNER_BG");
		IMAGE_ZOMBATAR_COLORS_BG = aMgr.GetImageThrow("IMAGE_ZOMBATAR_COLORS_BG");
		IMAGE_ZOMBATAR_LOGO = aMgr.GetImageThrow("IMAGE_ZOMBATAR_LOGO");
		IMAGE_ZOMBATAR_ACCESSORY_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BUTTON");
		IMAGE_ZOMBATAR_ACCESSORY_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_ACCESSORY_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BUTTON_OVER");
		IMAGE_ZOMBATAR_BACKDROPS_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKDROPS_BUTTON");
		IMAGE_ZOMBATAR_BACKDROPS_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKDROPS_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_BACKDROPS_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKDROPS_BUTTON_OVER");
		IMAGE_ZOMBATAR_CLOTHES_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_BUTTON");
		IMAGE_ZOMBATAR_CLOTHES_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_CLOTHES_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_BUTTON_OVER");
		IMAGE_ZOMBATAR_EYEWEAR_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_BUTTON");
		IMAGE_ZOMBATAR_EYEWEAR_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_EYEWEAR_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_BUTTON_OVER");
		IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON");
		IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIAL_HAIR_BUTTON_OVER");
		IMAGE_ZOMBATAR_HAIR_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_BUTTON");
		IMAGE_ZOMBATAR_HAIR_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_HAIR_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_BUTTON_OVER");
		IMAGE_ZOMBATAR_HATS_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_BUTTON");
		IMAGE_ZOMBATAR_HATS_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_HATS_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_BUTTON_OVER");
		IMAGE_ZOMBATAR_SKIN_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_SKIN_BUTTON");
		IMAGE_ZOMBATAR_SKIN_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_SKIN_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_TIDBITS_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_BUTTON");
		IMAGE_ZOMBATAR_TIDBITS_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_TIDBITS_BUTTON_OVER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_BUTTON_OVER");
		IMAGE_ZOMBATAR_ACCESSORY_BG_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BG_HIGHLIGHT");
		IMAGE_ZOMBATAR_TRIPTYCH = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TRIPTYCH");
		IMAGE_ZOMBATAR_COLORPICKER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_COLORPICKER");
		IMAGE_ZOMBATAR_COLORPICKER_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_COLORPICKER_HIGHLIGHT");
		IMAGE_ZOMBATAR_COLORPICKER_NONE = aMgr.GetImageThrow("IMAGE_ZOMBATAR_COLORPICKER_NONE");
		IMAGE_ZOMBATAR_ACCESSORY_BG_NONE = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_BG_NONE");
		IMAGE_ZOMBATAR_COLORS_BG_SMALL = aMgr.GetImageThrow("IMAGE_ZOMBATAR_COLORS_BG_SMALL");
		IMAGE_ZOMBATAR_CLOTHES_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_1");
		IMAGE_ZOMBATAR_CLOTHES_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_2");
		IMAGE_ZOMBATAR_CLOTHES_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_3");
		IMAGE_ZOMBATAR_CLOTHES_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_4");
		IMAGE_ZOMBATAR_CLOTHES_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_5");
		IMAGE_ZOMBATAR_CLOTHES_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_6");
		IMAGE_ZOMBATAR_CLOTHES_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_7");
		IMAGE_ZOMBATAR_CLOTHES_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_8");
		IMAGE_ZOMBATAR_CLOTHES_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_9");
		IMAGE_ZOMBATAR_CLOTHES_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_10");
		IMAGE_ZOMBATAR_CLOTHES_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_11");
		IMAGE_ZOMBATAR_CLOTHES_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_CLOTHES_12");
		IMAGE_ZOMBATAR_HATS_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_1");
		IMAGE_ZOMBATAR_HATS_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_2");
		IMAGE_ZOMBATAR_HATS_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_3");
		IMAGE_ZOMBATAR_HATS_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_4");
		IMAGE_ZOMBATAR_HATS_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_5");
		IMAGE_ZOMBATAR_HATS_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_6");
		IMAGE_ZOMBATAR_HATS_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_7");
		IMAGE_ZOMBATAR_HATS_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_8");
		IMAGE_ZOMBATAR_HATS_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_9");
		IMAGE_ZOMBATAR_HATS_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_10");
		IMAGE_ZOMBATAR_HATS_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_11");
		IMAGE_ZOMBATAR_HATS_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_12");
		IMAGE_ZOMBATAR_HATS_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_13");
		IMAGE_ZOMBATAR_HATS_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_14");
		IMAGE_ZOMBATAR_HAIR_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_1");
		IMAGE_ZOMBATAR_HAIR_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_2");
		IMAGE_ZOMBATAR_HAIR_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_3");
		IMAGE_ZOMBATAR_HAIR_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_4");
		IMAGE_ZOMBATAR_HAIR_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_5");
		IMAGE_ZOMBATAR_HAIR_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_6");
		IMAGE_ZOMBATAR_HAIR_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_7");
		IMAGE_ZOMBATAR_HAIR_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_8");
		IMAGE_ZOMBATAR_HAIR_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_9");
		IMAGE_ZOMBATAR_HAIR_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_10");
		IMAGE_ZOMBATAR_HAIR_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_11");
		IMAGE_ZOMBATAR_HAIR_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_12");
		IMAGE_ZOMBATAR_HAIR_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_13");
		IMAGE_ZOMBATAR_HAIR_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_14");
		IMAGE_ZOMBATAR_HAIR_15 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_15");
		IMAGE_ZOMBATAR_HAIR_16 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_16");
		IMAGE_ZOMBATAR_EYEWEAR_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_1");
		IMAGE_ZOMBATAR_EYEWEAR_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_2");
		IMAGE_ZOMBATAR_EYEWEAR_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_3");
		IMAGE_ZOMBATAR_EYEWEAR_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_4");
		IMAGE_ZOMBATAR_EYEWEAR_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_5");
		IMAGE_ZOMBATAR_EYEWEAR_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_6");
		IMAGE_ZOMBATAR_EYEWEAR_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_7");
		IMAGE_ZOMBATAR_EYEWEAR_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_8");
		IMAGE_ZOMBATAR_EYEWEAR_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_9");
		IMAGE_ZOMBATAR_EYEWEAR_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_10");
		IMAGE_ZOMBATAR_EYEWEAR_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_11");
		IMAGE_ZOMBATAR_EYEWEAR_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_12");
		IMAGE_ZOMBATAR_EYEWEAR_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_13");
		IMAGE_ZOMBATAR_EYEWEAR_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_14");
		IMAGE_ZOMBATAR_EYEWEAR_15 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_15");
		IMAGE_ZOMBATAR_EYEWEAR_16 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_16");
		IMAGE_ZOMBATAR_FACIALHAIR_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_1");
		IMAGE_ZOMBATAR_FACIALHAIR_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_2");
		IMAGE_ZOMBATAR_FACIALHAIR_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_3");
		IMAGE_ZOMBATAR_FACIALHAIR_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_4");
		IMAGE_ZOMBATAR_FACIALHAIR_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_5");
		IMAGE_ZOMBATAR_FACIALHAIR_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_6");
		IMAGE_ZOMBATAR_FACIALHAIR_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_7");
		IMAGE_ZOMBATAR_FACIALHAIR_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_8");
		IMAGE_ZOMBATAR_FACIALHAIR_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_9");
		IMAGE_ZOMBATAR_FACIALHAIR_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_10");
		IMAGE_ZOMBATAR_FACIALHAIR_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_11");
		IMAGE_ZOMBATAR_FACIALHAIR_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_12");
		IMAGE_ZOMBATAR_FACIALHAIR_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_13");
		IMAGE_ZOMBATAR_FACIALHAIR_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_14");
		IMAGE_ZOMBATAR_FACIALHAIR_15 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_15");
		IMAGE_ZOMBATAR_FACIALHAIR_16 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_16");
		IMAGE_ZOMBATAR_FACIALHAIR_17 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_17");
		IMAGE_ZOMBATAR_FACIALHAIR_18 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_18");
		IMAGE_ZOMBATAR_FACIALHAIR_19 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_19");
		IMAGE_ZOMBATAR_FACIALHAIR_20 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_20");
		IMAGE_ZOMBATAR_FACIALHAIR_21 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_21");
		IMAGE_ZOMBATAR_FACIALHAIR_22 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_22");
		IMAGE_ZOMBATAR_FACIALHAIR_23 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_23");
		IMAGE_ZOMBATAR_FACIALHAIR_24 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_24");
		IMAGE_ZOMBATAR_TIDBITS_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_1");
		IMAGE_ZOMBATAR_TIDBITS_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_2");
		IMAGE_ZOMBATAR_TIDBITS_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_3");
		IMAGE_ZOMBATAR_TIDBITS_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_4");
		IMAGE_ZOMBATAR_TIDBITS_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_5");
		IMAGE_ZOMBATAR_TIDBITS_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_6");
		IMAGE_ZOMBATAR_TIDBITS_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_7");
		IMAGE_ZOMBATAR_TIDBITS_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_8");
		IMAGE_ZOMBATAR_TIDBITS_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_9");
		IMAGE_ZOMBATAR_TIDBITS_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_10");
		IMAGE_ZOMBATAR_TIDBITS_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_11");
		IMAGE_ZOMBATAR_TIDBITS_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_12");
		IMAGE_ZOMBATAR_TIDBITS_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_13");
		IMAGE_ZOMBATAR_TIDBITS_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TIDBITS_14");
		IMAGE_ZOMBATAR_ACCESSORY_1 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_1");
		IMAGE_ZOMBATAR_ACCESSORY_2 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_2");
		IMAGE_ZOMBATAR_ACCESSORY_3 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_3");
		IMAGE_ZOMBATAR_ACCESSORY_4 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_4");
		IMAGE_ZOMBATAR_ACCESSORY_5 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_5");
		IMAGE_ZOMBATAR_ACCESSORY_6 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_6");
		IMAGE_ZOMBATAR_ACCESSORY_7 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_7");
		IMAGE_ZOMBATAR_ACCESSORY_8 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_8");
		IMAGE_ZOMBATAR_ACCESSORY_9 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_9");
		IMAGE_ZOMBATAR_ACCESSORY_10 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_10");
		IMAGE_ZOMBATAR_ACCESSORY_11 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_11");
		IMAGE_ZOMBATAR_ACCESSORY_12 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_12");
		IMAGE_ZOMBATAR_ACCESSORY_13 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_13");
		IMAGE_ZOMBATAR_ACCESSORY_14 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_14");
		IMAGE_ZOMBATAR_HATS_1_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_1_MASK");
		IMAGE_ZOMBATAR_HAIR_1_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_1_MASK");
		IMAGE_ZOMBATAR_HAIR_2_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_2_MASK");
		IMAGE_ZOMBATAR_HAIR_11_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_11_MASK");
		IMAGE_ZOMBATAR_HAIR_12_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_12_MASK");
		IMAGE_ZOMBATAR_HAIR_13_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_13_MASK");
		IMAGE_ZOMBATAR_HAIR_14_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_14_MASK");
		IMAGE_ZOMBATAR_HAIR_15_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HAIR_15_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_1_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_1_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_4_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_4_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_8_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_8_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_9_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_9_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_10_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_10_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_11_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_11_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_12_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_12_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_14_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_14_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_15_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_15_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_16_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_16_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_18_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_18_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_21_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_21_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_22_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_22_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_23_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_23_MASK");
		IMAGE_ZOMBATAR_FACIALHAIR_24_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FACIALHAIR_24_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_1_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_1_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_2_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_2_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_3_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_3_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_4_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_4_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_5_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_5_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_6_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_6_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_7_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_7_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_8_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_8_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_9_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_9_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_10_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_10_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_11_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_11_MASK");
		IMAGE_ZOMBATAR_EYEWEAR_12_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_EYEWEAR_12_MASK");
		IMAGE_ZOMBATAR_HATS_3_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_3_MASK");
		IMAGE_ZOMBATAR_HATS_6_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_6_MASK");
		IMAGE_ZOMBATAR_HATS_7_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_7_MASK");
		IMAGE_ZOMBATAR_HATS_8_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_8_MASK");
		IMAGE_ZOMBATAR_HATS_9_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_9_MASK");
		IMAGE_ZOMBATAR_HATS_11_MASK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_HATS_11_MASK");
		IMAGE_ZOMBATAR_BACKGROUND_BLANK = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACKGROUND_BLANK");
		IMAGE_ZOMBATAR_ACCESSORY_15 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_15");
		IMAGE_ZOMBATAR_ACCESSORY_16 = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCESSORY_16");
		IMAGE_ZOMBATAR_ACCEPT_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCEPT_BUTTON");
		IMAGE_ZOMBATAR_ACCEPT_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_ACCEPT_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_FINISHED_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FINISHED_BUTTON");
		IMAGE_ZOMBATAR_FINISHED_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_FINISHED_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_MAIN_BG = aMgr.GetImageThrow("IMAGE_ZOMBATAR_MAIN_BG");
		IMAGE_ZOMBATAR_BACK_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACK_BUTTON");
		IMAGE_ZOMBATAR_BACK_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BACK_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON");
		IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_NEWZOMBIE_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_TOS_ARROW = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TOS_ARROW");
		IMAGE_ZOMBATAR_BEGIN_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BEGIN_BUTTON");
		IMAGE_ZOMBATAR_BEGIN_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_BEGIN_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_TOS_SLIDER = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TOS_SLIDER");
		IMAGE_ZOMBATAR_TOS_SLIDER_THUMB = aMgr.GetImageThrow("IMAGE_ZOMBATAR_TOS_SLIDER_THUMB");
		IMAGE_ZOMBATAR_DISPLAY_WINDOW = aMgr.GetImageThrow("IMAGE_ZOMBATAR_DISPLAY_WINDOW");
		IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_MAINMENUBACK_HIGHLIGHT");
		IMAGE_ZOMBATAR_VIEW_BUTTON = aMgr.GetImageThrow("IMAGE_ZOMBATAR_VIEW_BUTTON");
		IMAGE_ZOMBATAR_VIEW_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_ZOMBATAR_VIEW_BUTTON_HIGHLIGHT");
		IMAGE_ZOMBATAR_DAY_GRAVE = aMgr.GetImageThrow("IMAGE_ZOMBATAR_DAY_GRAVE");
		IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED = aMgr.GetImageThrow("IMAGE_ZOMBATAR_MAINMENUBACK_PRESSED");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}

Image* Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED;
Image* Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED;
Image* Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED;
Image* Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED;
Image* Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED;
Image* Sexier::IMAGE_LEVELSELECTOR_DAY_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_NIGHT_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_POOL_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_FOG_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_BOSS_THUMBNAIL;
Image* Sexier::IMAGE_LEVELSELECTOR_LEVEL_BUTTON;
Image* Sexier::IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT;
Image* Sexier::IMAGE_RESERVED_REMOVED_IMAGE_1;
Image* Sexier::IMAGE_RESERVED_REMOVED_IMAGE_2;
Image* Sexier::IMAGE_RESERVED_REMOVED_IMAGE_3;

bool Sexier::ExtractDelayLoad_LevelSelectorResources(ResourceManager* theManager)
{
#ifndef _HAS_LEVELSELECTOR
	return true;
#endif

	ResourceManager& aMgr = *theManager;
	try
	{
		IMAGE_LEVELSELECTOR_DAY_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_DAY_BUTTON");
		IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_DAY_BUTTON_HIGHLIGHT");
		IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_DAY_BUTTON_PRESSED");
		IMAGE_LEVELSELECTOR_NIGHT_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_NIGHT_BUTTON");
		IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_NIGHT_BUTTON_HIGHLIGHT");
		IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_NIGHT_BUTTON_PRESSED");
		IMAGE_LEVELSELECTOR_POOL_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_POOL_BUTTON");
		IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_POOL_BUTTON_HIGHLIGHT");
		IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_POOL_BUTTON_PRESSED");
		IMAGE_LEVELSELECTOR_FOG_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_FOG_BUTTON");
		IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_FOG_BUTTON_HIGHLIGHT");
		IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_FOG_BUTTON_PRESSED");
		IMAGE_LEVELSELECTOR_ROOF_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_ROOF_BUTTON");
		IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_ROOF_BUTTON_HIGHLIGHT");
		IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_ROOF_BUTTON_PRESSED");
		IMAGE_LEVELSELECTOR_DAY_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_DAY_THUMBNAIL");
		IMAGE_LEVELSELECTOR_NIGHT_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_NIGHT_THUMBNAIL");
		IMAGE_LEVELSELECTOR_POOL_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_POOL_THUMBNAIL");
		IMAGE_LEVELSELECTOR_FOG_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_FOG_THUMBNAIL");
		IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_ROOF_THUMBNAIL");
		IMAGE_LEVELSELECTOR_BOSS_THUMBNAIL = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_BOSS_THUMBNAIL");
		IMAGE_LEVELSELECTOR_LEVEL_BUTTON = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_LEVEL_BUTTON");
		IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT = aMgr.GetImageThrow("IMAGE_LEVELSELECTOR_LEVEL_BUTTON_HIGHLIGHT");
	}
	catch (ResourceManagerException&)
	{
		return false;
	}
	return true;
}