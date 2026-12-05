#include "config.hpp"
#include "external.hpp"
#include "crt-compat.hpp"
#include <map>
#include "../../Lawn/BoardInclude.h"
#include "../../Lawn/System/Music.h"
#include "../../Lawn/System/PlayerInfo.h"
#include "../../Lawn/System/ProfileMgr.h"
#include "../../Lawn/Widget/AchievementsScreen.h"
#include "../../Lawn/Widget/GameSelector.h"
#include "../../Lawn/Widget/LawnDialog.h"
#include "../../Lawn/Widget/StoreScreen.h"
#include "../../SexierAppFramework/DDImage.h"
#include "../../SexierAppFramework/DDInterface.h"
#include "../../SexierAppFramework/WidgetManager.h"
#include "../../Sexier.TodLib/TodCommon.h"
#include "../../Sexier.TodLib/TodStringFile.h"
#include "../../Sexier.TodLib/Reanimator.h"
#include "../../Sexier.TodLib/EffectSystem.h"
#include "../../include/ImageLib/ImageLib.h"
#include "../../PakLib/PakInterface.h"
#include "../../Lawn/ZenGarden.h"
#include "../../Lawn/System/ReanimationLawn.h"
#include "../../Lawn/Widget/AwardScreen.h"
#include "../../Lawn/Widget/ChallengeScreen.h"
#include "../../Lawn/Widget/CreditScreen.h"
#include "../../Lawn/Widget/TitleScreen.h"
#include "../../Sexier.TodLib/ReanimAtlas.h"
#include "../../Sexier.TodLib/TodFoley.h"

using namespace Sexier;

namespace OpenPVZImports
{
    std::string& errors();
    #ifdef _WIN32
    FARPROC resolve(const char* dll, const char* symbol);
    #else
    void* resolve(const char* dll, const char* symbol);
    #endif
}

#include "achievement-notifications.cpp"
#include "widescreen-dialogs.cpp"
#include "widescreen-menu.cpp"
#include "bridge.cpp"
