#include "../Board.h"
#include "GameButton.h"
#include "../Cutscene.h"
#include "AlmanacDialog.h"
#include "../LawnCommon.h"
#include "../../LawnApp.h"
#include "../System/Music.h"
#include "../../Resources.h"
#include "NewOptionsDialog.h"
#include "../../ConstEnums.h"
#include "../../Sexier.TodLib/TodFoley.h"
#include "../../SexierAppFramework/Slider.h"
#include "../../SexierAppFramework/Checkbox.h"
#include "../../SexierAppFramework/Font.h"
#include "../../SexierAppFramework/DDInterface.h"
#include "../../Sexier.TodLib/TodStringFile.h"

using namespace Sexier;

#ifdef OPENFL_HOST
#include "LawnDialog.h"
#include "../../openfl/jit/resolution-options.hpp"
#ifdef _WIN32
#include <shellapi.h>
#else
#include <SDL3/SDL.h>
#endif
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

namespace
{
    static SexierString LinuxSaveFolderText()
    {
#ifndef _WIN32
        const char* xdg = std::getenv("XDG_DATA_HOME");
        if (xdg && xdg[0] == '/')
        {
            SexierString path = xdg;
            while (path.size() > 1 && path.back() == '/') path.pop_back();
            return path == _S("/") ? _S("/pvzplusplus") : path + _S("/pvzplusplus");
        }
#endif
        return _S("~/.local/share/pvzplusplus");
    }

    static const SexierChar* const BugOsNote = _S("Please state your OS and PvZ Plus Plus version");
    static const SexierChar* const BugZipNote = _S("Also include A ZIP file of your save folder");
    static const SexierChar* const BugWindowsLabel = _S("On Windows, your save folder is located at:");
    static const SexierChar* const BugWindowsPath = _S("%USERPROFILE%\\AppData\\Roaming\\ThomasDarkson\\openPVZ");
    static const SexierChar* const BugLinuxLabel = _S("On Linux, it is located at:");

    static const int PathSeparatorWidth = 9;

    static std::vector<SexierString> SplitPath(const SexierString& path)
    {
        std::vector<SexierString> parts(1);
        for (SexierChar c : path)
        {
            if (c == _S('\\')) parts.emplace_back();
            else parts.back().push_back(c);
        }
        return parts;
    }

    static int PathWidth(Font* font, const SexierString& path)
    {
        const std::vector<SexierString> parts = SplitPath(path);
        int width = PathSeparatorWidth * int(parts.size() - 1);
        for (const SexierString& part : parts) width += font->StringWidth(part);
        return width;
    }

    static void DrawPathCentered(Graphics* g, Font* font, const SexierString& path, int centerX, int baseline, const Color& color)
    {
        const std::vector<SexierString> parts = SplitPath(path);
        int x = centerX - PathWidth(font, path) / 2;
        const int top = baseline - font->GetAscent() + 2;
        for (size_t i = 0; i < parts.size(); ++i)
        {
            TodDrawString(g, parts[i], x, baseline, font, color, DS_ALIGN_LEFT);
            x += font->StringWidth(parts[i]);
            if (i + 1 < parts.size())
            {
                g->SetColor(color);
                g->DrawLine(x + 2, top, x + PathSeparatorWidth - 3, baseline + 1);
                g->DrawLine(x + 3, top, x + PathSeparatorWidth - 2, baseline + 1);
                x += PathSeparatorWidth;
            }
        }
    }

    static SexierString CreditsVersion(const SexierString& version)
    {
        if (std::count(version.begin(), version.end(), _S('.')) == 3 &&
            version.find_first_not_of(_S("0123456789.")) == SexierString::npos)
            return version.substr(0, version.rfind(_S('.')));
        return version;
    }

    const struct CreditsEntry
    {
        const SexierChar* prefix;
        const SexierChar* name;
        const char* url;
    } creditsEntries[] = {
        {_S("Made by "), _S("Thomas Darkson"), "https://thomasdarkson.com"},
        {_S("stabledecompile by "), _S("InLiothixi"), "https://github.com/InLiothixi"},
        {_S("Plants vs. Zombies by "), _S("PopCap Games"), "https://www.ea.com/ea-studios/popcap"},
    };

    const CreditsEntry bugEntries[] = {
        {_S("Option 1: Open an issue in the "), _S("repo"), "https://github.com/ThomasDarkson/PvZPlusPlus/"},
        {_S("Option 2: Contact me directly on "), _S("Discord"), "https://discord.com/users/162858970141294592"},
    };

    class ScriptableCreditsDialog final : public LawnDialog
    {
        static constexpr int FirstCreditBaseline = 146;
        static constexpr int CreditLineSpacing = 24;
        static constexpr int ContentShiftLeft = 16;
        static constexpr int ButtonShiftLeft = 8;
        static constexpr int ReportBugButtonY = 336;
        int mPressedLink = -1;
        const bool mReportBug;
        const CreditsEntry* Entries() const { return mReportBug ? bugEntries : creditsEntries; }
        int EntryCount() const { return mReportBug ? LENGTH(bugEntries) : LENGTH(creditsEntries); }
        SexierString HeaderText() const
        {
            if (mReportBug)
                return _S("Report a bug");

            SexierString title = _S("Plants vs. Zombies Plus Plus ") + CreditsVersion(mApp->mProductVersion);
            return title;
        }

        Rect LinkBounds(const CreditsEntry& entry, int baseline) const
        {
            const int prefixWidth = mLinesFont->StringWidth(entry.prefix);
            const int nameWidth = mLinesFont->StringWidth(entry.name);
            return Rect((mWidth - prefixWidth - nameWidth) / 2 + prefixWidth - ContentShiftLeft,
                baseline - mLinesFont->GetAscent(), nameWidth, mLinesFont->GetHeight() + 3);
        }

        int LinkAt(int x, int y) const
        {
            for (int i = 0; i < EntryCount(); ++i)
                if (LinkBounds(Entries()[i], FirstCreditBaseline + i * CreditLineSpacing).Contains(x, y)) return i;
            return -1;
        }

    public:
        explicit ScriptableCreditsDialog(LawnApp* app, bool reportBug = false)
            : LawnDialog(app, reportBug ? Dialogs::DIALOG_REPORT_BUG : Dialogs::DIALOG_SCRIPTABLE_CREDITS, true,
                _S(""), _S(""), _S("[DIALOG_BUTTON_OK]"), BUTTONS_FOOTER), mReportBug(reportBug)
        {
        }

        int PreferredHeight(int minHeight) const
        {
            const int top = IMAGE_DIALOG_TOPLEFT->mHeight + DIALOG_HEADER_OFFSET;
            const int bottom = (mTallBottom ? IMAGE_DIALOG_BIGBOTTOMLEFT : IMAGE_DIALOG_BOTTOMLEFT)->mHeight;
            const int tile = IMAGE_DIALOG_CENTERLEFT->mHeight;
            if (tile <= 0) return minHeight;
            return top + bottom + ((minHeight - top - bottom + tile - 1) / tile) * tile;
        }

        int PreferredWidth(int minWidth) const
        {
            int textWidth = mHeaderFont->StringWidth(HeaderText());
            for (int i = 0; i < EntryCount(); ++i)
                textWidth = pvz_max(textWidth, mLinesFont->StringWidth(Entries()[i].prefix) + mLinesFont->StringWidth(Entries()[i].name));
            if (mReportBug)
            {
                textWidth = pvz_max(textWidth, PathWidth(mLinesFont, BugWindowsPath));
                for (const SexierChar* line : {BugOsNote, BugZipNote, BugWindowsLabel, BugLinuxLabel})
                    textWidth = pvz_max(textWidth, mLinesFont->StringWidth(line));
                textWidth = pvz_max(textWidth, mLinesFont->StringWidth(LinuxSaveFolderText()));
            }
            const int insets = mBackgroundInsets.mLeft + mBackgroundInsets.mRight + mContentInsets.mLeft + mContentInsets.mRight;
            const int needed = textWidth + insets + ContentShiftLeft * 2 + 24;
            if (needed <= minWidth) return minWidth;
            const int edges = IMAGE_DIALOG_TOPLEFT->mWidth + IMAGE_DIALOG_TOPRIGHT->mWidth;
            const int tile = IMAGE_DIALOG_TOPMIDDLE->mWidth;
            if (tile <= 0) return needed;
            return edges + ((needed - edges + tile - 1) / tile) * tile;
        }

        void Resize(int x, int y, int width, int height) override
        {
            LawnDialog::Resize(x, y, width, height);
            const int buttonWidth = mLawnYesButton->mWidth;
            mLawnYesButton->Resize((width - buttonWidth) / 2 - ButtonShiftLeft, mReportBug ? ReportBugButtonY : 224,
                buttonWidth, mLawnYesButton->mHeight);
        }

        void Draw(Graphics* g) override
        {
            LawnDialog::Draw(g);
            int titleX = mWidth / 2 - ContentShiftLeft - 6;
            TodDrawString(g, HeaderText(), titleX, 112,
                mHeaderFont, mColors[Dialog::COLOR_HEADER], DS_ALIGN_CENTER);
            g->SetFont(mLinesFont);
            for (int i = 0; i < EntryCount(); ++i)
            {
                const auto& entry = Entries()[i];
                const int baseline = FirstCreditBaseline + i * CreditLineSpacing;
                const Rect link = LinkBounds(entry, baseline);
                g->SetColor(mColors[Dialog::COLOR_LINES]);
                g->DrawString(entry.prefix, link.mX - mLinesFont->StringWidth(entry.prefix), baseline);
                g->SetColor(Color(160, 220, 255));
                g->DrawString(entry.name, link.mX, baseline);
                g->DrawLine(link.mX, baseline + 2, link.mX + link.mWidth - 1, baseline + 2);
            }
            if (mReportBug)
            {
                const int centerX = mWidth / 2 - ContentShiftLeft;
                TodDrawString(g, BugOsNote, centerX, 194,
                    mLinesFont, mColors[Dialog::COLOR_LINES], DS_ALIGN_CENTER);
                TodDrawString(g, BugZipNote, centerX, 222,
                    mLinesFont, mColors[Dialog::COLOR_LINES], DS_ALIGN_CENTER);
                TodDrawString(g, BugWindowsLabel, centerX, 242,
                    mLinesFont, mColors[Dialog::COLOR_LINES], DS_ALIGN_CENTER);
                DrawPathCentered(g, mLinesFont, BugWindowsPath, centerX, 262, Color(160, 220, 255));
                TodDrawString(g, BugLinuxLabel, centerX, 282,
                    mLinesFont, mColors[Dialog::COLOR_LINES], DS_ALIGN_CENTER);
                TodDrawString(g, LinuxSaveFolderText(), centerX, 302,
                    mLinesFont, Color(160, 220, 255), DS_ALIGN_CENTER);
            }
        }

        void KeyDown(KeyCode key) override
        {
            if (key == KEYCODE_ESCAPE)
                ButtonDepress(Dialog::ID_OK);
            else
                LawnDialog::KeyDown(key);
        }

        void MouseMove(int x, int y) override
        {
            mApp->SetCursor(LinkAt(x, y) >= 0 ? CURSOR_HAND : CURSOR_POINTER);
        }

        void MouseLeave() override
        {
            mApp->SetCursor(CURSOR_POINTER);
        }

        void MouseDown(int x, int y, int button, int clicks) override
        {
            if (button != 0) return;
            mPressedLink = LinkAt(x, y);
            if (mPressedLink < 0) LawnDialog::MouseDown(x, y, button, clicks);
        }

        void MouseUp(int x, int y, int button, int clicks) override
        {
            if (button != 0) return;
            LawnDialog::MouseUp(x, y, button, clicks);
            const int link = LinkAt(x, y);
            const int pressed = mPressedLink;
            mPressedLink = -1;
            if (link >= 0 && link == pressed)
            {
#ifdef _WIN32
                ShellExecuteA(nullptr, "open", Entries()[link].url, nullptr, nullptr, SW_SHOWNORMAL);
#else
                SDL_OpenURL(Entries()[link].url);
#endif
            }
        }
    };
}

static void DrawHostedOptionsButton(Graphics* g, LawnStoneButton* button, bool action = false,
    Font* actionFont = nullptr, Font* actionHoverFont = nullptr)
{
    if (!button->mVisible) return;
    Graphics control(*g);
    const bool hovered = button->mIsOver && !button->mDisabled;
    const bool down = button->mIsDown && hovered;
    Image* left = down ? IMAGE_BUTTON_DOWN_LEFT : IMAGE_BUTTON_LEFT;
    Image* middle = down ? IMAGE_BUTTON_DOWN_MIDDLE : IMAGE_BUTTON_MIDDLE;
    Image* right = down ? IMAGE_BUTTON_DOWN_RIGHT : IMAGE_BUTTON_RIGHT;
    const int x = button->mX, y = button->mY, w = button->mWidth, h = button->mHeight;
    const int cap = pvz_min(w / 3, FloatRoundToInt(left->GetWidth() * float(h) / left->GetHeight()));
    auto part = [&](Image* image, int dx, int width)
    {
        control.DrawImage(image, Rect(dx, y, width, h), Rect(0, 0, image->GetWidth(), image->GetHeight()));
    };
    part(left, x, cap);
    part(middle, x + cap, w - cap * 2);
    part(right, x + w - cap, cap);
    Font* font = action ? (hovered ? FONT_DWARVENTODCRAFT18BRIGHTGREENINSET : FONT_DWARVENTODCRAFT18GREENINSET)
        : FONT_DWARVENTODCRAFT15;
    if (action && actionFont) font = hovered && actionHoverFont ? actionHoverFont : actionFont;
    Color color = !action && hovered ? Color(132, 255, 0) : Color::White;
    if (action && actionFont && font->StringWidth(button->mLabel) > w - 12)
        font = hovered ? FONT_DWARVENTODCRAFT18BRIGHTGREENINSET : FONT_DWARVENTODCRAFT18GREENINSET;
    if (font->StringWidth(button->mLabel) > w - 12)
    {
        font = FONT_DWARVENTODCRAFT15;
        if (action) color = Color(132, 255, 0);
        if (font->StringWidth(button->mLabel) > w - 12) font = FONT_DWARVENTODCRAFT12;
    }
    TodDrawString(&control, button->mLabel, x + w / 2, y + (h - font->GetHeight()) / 2 + font->GetAscent(),
        font, color, DS_ALIGN_CENTER);
}

static void DrawHostedResolutionArrow(Graphics* g, LawnStoneButton* button, int direction)
{
    if (!button->mVisible) return;
    DrawHostedOptionsButton(g, button);
    Graphics arrow(*g);
    const bool hovered = button->mIsOver && !button->mDisabled;
    const int x = button->mX + button->mWidth / 2;
    const int y = button->mY + button->mHeight / 2 + (button->mIsDown && hovered ? 1 : 0);
    arrow.SetColor(hovered ? Color(132, 255, 0) : Color::White);
    for (int offset = 0; offset < 2; ++offset)
    {
        arrow.DrawLine(x - 3 * direction + offset, y - 5, x + 3 * direction + offset, y);
        arrow.DrawLine(x + 3 * direction + offset, y, x - 3 * direction + offset, y + 5);
    }
}

static const int ReportBugWidth = 280;
static const int ReportBugHeight = 52;
static const int ReportBugMargin = 16;
static const bool ReportBugBottom = true;

class GameplayModifiersDialog : public LawnDialog, public CheckboxListener, public SliderListener
{
	LawnApp* mApp;
	Checkbox* mOptions[8];
	Slider* mHpMultiplierSlider;
	Slider* mSpeedMultiplierSlider;
	Slider* mSeedSlotSlider;
	static const SexierChar* Label(int index)
	{
		static const SexierChar* labels[] = {
			_S("Gardening Gloves"), _S("Sun Magnet"), _S("Fog Everywhere"), _S("No Lawnmowers"),
			_S("No Utilities"), _S("Chocolate"), _S("No Sun Drops"), _S("Butter")
		};
		return labels[index];
	}
	static GameplayModifier Modifier(int index)
	{
		static const GameplayModifier modifiers[] = {
			GameplayModifier::GARDENING_GLOVES, GameplayModifier::SUN_MAGNET,
			GameplayModifier::FOG_EVERYWHERE, GameplayModifier::NO_LAWNMOWERS,
			GameplayModifier::NO_UTILITIES, GameplayModifier::CHOCOLATE,
			GameplayModifier::NO_SUN_DROPS, GameplayModifier::BUTTER
		};
		return modifiers[index];
	}
public:
	GameplayModifiersDialog(LawnApp* app) : LawnDialog(app, Dialogs::DIALOG_GAMEPLAY_MODIFIERS, true, _S("Gameplay Modifiers"), _S(""), _S("[BUTTON_OK]"), BUTTONS_FOOTER), mApp(app),
		mHpMultiplierSlider(new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, 1210, this)),
		mSpeedMultiplierSlider(new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, 1211, this)),
		mSeedSlotSlider(new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, 1212, this))
	{
		for (int i = 0; i < 8; ++i)
		{
			mOptions[i] = MakeNewCheckbox(1200 + i, this, app->IsGameplayModifierEnabled(Modifier(i)));
		}
		mHpMultiplierSlider->SetValue((app->GetGameplayModifierValue(GameplayModifier::ZOMBIE_HP_MULTIPLIER) - 1) / 9.0);
		mSpeedMultiplierSlider->SetValue((app->GetGameplayModifierValue(GameplayModifier::ZOMBIE_SPEED_MULTIPLIER) - 1) / 9.0);
		const int seedSlotMax = app->GetNormalSeedSlotCount();
		mSeedSlotSlider->SetValue((app->GetGameplayModifierValue(GameplayModifier::SEED_SLOT_COUNT) - 6) / (double)pvz_max(1, seedSlotMax - 6));
		mSeedSlotSlider->SetVisible(seedSlotMax > 6);
		CalcSize(820, 600);
	}
	~GameplayModifiersDialog() override
	{
		for (Checkbox* option : mOptions) delete option;
		delete mHpMultiplierSlider;
		delete mSpeedMultiplierSlider;
		delete mSeedSlotSlider;
	}
	void AddedToManager(WidgetManager* manager) override
	{
		LawnDialog::AddedToManager(manager);
		for (Checkbox* option : mOptions) AddWidget(option);
		AddWidget(mHpMultiplierSlider);
		AddWidget(mSpeedMultiplierSlider);
		AddWidget(mSeedSlotSlider);
	}
	void RemovedFromManager(WidgetManager* manager) override
	{
		for (Checkbox* option : mOptions) RemoveWidget(option);
		RemoveWidget(mHpMultiplierSlider);
		RemoveWidget(mSpeedMultiplierSlider);
		RemoveWidget(mSeedSlotSlider);
		LawnDialog::RemovedFromManager(manager);
	}
	void Resize(int x, int y, int width, int height) override
	{
		LawnDialog::Resize(x, y, width, height);
		if (mLawnYesButton)
		{
			const int buttonWidth = std::min(280, width - 80);
			const int buttonY = height - mContentInsets.mBottom - mBackgroundInsets.mBottom - mLawnYesButton->mHeight + 2;
			mLawnYesButton->Resize((width - buttonWidth) / 2, buttonY, buttonWidth, mLawnYesButton->mHeight);
		}
		for (int i = 0; i < 8; ++i)
		{
			const bool rightColumn = i >= 4;
			const int row = rightColumn ? i - 4 : i;
			mOptions[i]->Resize(rightColumn ? 416 : 42, 128 + row * 48, 48, 42);
		}
		const int sliderX = 100;
		const int sliderWidth = width - 200;
		const int firstSliderY = 365;
		mHpMultiplierSlider->Resize(sliderX, firstSliderY, sliderWidth, 44);
		mSpeedMultiplierSlider->Resize(sliderX, firstSliderY + 90, sliderWidth, 44);
		mSeedSlotSlider->Resize(660, 530, 140, 36);
	}
	void CheckboxChecked(int id, bool checked) override
	{
		if (id < 1200 || id >= 1208) return;
		const int index = id - 1200;
		mApp->SetGameplayModifierEnabled(Modifier(index), checked);
		if (!checked) return;
		if (index == 0 || index == 4 || index == 5 || index == 7)
		{
			for (int conflicting : {0, 4, 5, 7})
			{
				if (conflicting == index) continue;
				mApp->SetGameplayModifierEnabled(Modifier(conflicting), false);
				mOptions[conflicting]->SetChecked(false, false);
			}
		}
	}
	void SliderVal(int id, double value) override
	{
		const int multiplier = 1 + (int)(value * 9.0 + 0.5);
		if (id == 1210) mApp->SetGameplayModifierValue(GameplayModifier::ZOMBIE_HP_MULTIPLIER, multiplier);
		else if (id == 1211) mApp->SetGameplayModifierValue(GameplayModifier::ZOMBIE_SPEED_MULTIPLIER, multiplier);
		else if (id == 1212)
		{
			const int seedSlotMax = mApp->GetNormalSeedSlotCount();
			const int slotCount = 6 + (int)(value * pvz_max(0, seedSlotMax - 6) + 0.5);
			mApp->SetGameplayModifierValue(GameplayModifier::SEED_SLOT_COUNT, slotCount);
		}
		MarkDirty();
	}
	void Draw(Graphics* g) override
	{
		LawnDialog::Draw(g);
		for (int i = 0; i < 8; ++i)
		{
			const bool rightColumn = i >= 4;
			const int row = rightColumn ? i - 4 : i;
			TodDrawString(g, Label(i), rightColumn ? 482 : 108, 154 + row * 48,
				FONT_DWARVENTODCRAFT24, Color::White, DS_ALIGN_LEFT);
		}
		if (mApp->GetNormalSeedSlotCount() > 6)
			TodDrawString(g, StrFormat(_S("Seed Slots: %d/%d"), mApp->GetGameplayModifierValue(GameplayModifier::SEED_SLOT_COUNT), mApp->GetNormalSeedSlotCount()),
				420, mSeedSlotSlider->mY + 26, FONT_DWARVENTODCRAFT24, Color::White, DS_ALIGN_LEFT);
		TodDrawString(g, StrFormat(_S("Zombie HP Multiplier (1x-10x): %dx"), mApp->GetGameplayModifierValue(GameplayModifier::ZOMBIE_HP_MULTIPLIER)),
			100, mHpMultiplierSlider->mY - 8, FONT_DWARVENTODCRAFT24, Color::White, DS_ALIGN_LEFT);
		TodDrawString(g, StrFormat(_S("Zombie Speed Multiplier (1x-10x): %dx"), mApp->GetGameplayModifierValue(GameplayModifier::ZOMBIE_SPEED_MULTIPLIER)),
			100, mSpeedMultiplierSlider->mY - 8, FONT_DWARVENTODCRAFT24, Color::White, DS_ALIGN_LEFT);
	}
};

class ControlsHelpDialog : public LawnDialog
{
    static constexpr int FirstModeButton = 1300;
    static constexpr int ImageSourceWidth = 613;
    static constexpr int ImageSourceHeight = 427;
    LawnStoneButton* mModeButtons[4]{};
    SharedImageRef mImages[4];
    int mSelectedMode = 0;
    bool mXboxController = false;
public:
    explicit ControlsHelpDialog(LawnApp* app) :
        LawnDialog(app, DIALOG_CONTROLS_HELP, true, _S("Controls"), _S(""), _S("[BUTTON_OK]"), BUTTONS_FOOTER)
    {
        static const SexierString labels[] = {
            _S("One Player"), _S("Versus"), _S("Co-op"), _S("Player Two")
        };
        static const char* playStationFiles[] = {
            "controls_help_playstation_oneplayer", "controls_help_playstation_versus",
            "controls_help_playstation_coop", "controls_help_playstation_twoplayers"
        };
        static const char* xboxFiles[] = {
            "controls_help_xbox_oneplayer", "controls_help_xbox_versus",
            "controls_help_xbox_coop", "controls_help_xbox_twoplayers"
        };
        int gamepadCount = 0;
        SDL_JoystickID* gamepads = SDL_GetGamepads(&gamepadCount);
        for (int i = 0; gamepads && i < gamepadCount; ++i)
        {
            const SDL_GamepadType type = SDL_GetGamepadTypeForID(gamepads[i]);
            if (type == SDL_GAMEPAD_TYPE_XBOX360 || type == SDL_GAMEPAD_TYPE_XBOXONE)
            {
                mXboxController = true;
                break;
            }
            if (type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5)
            {
                mXboxController = false;
                break;
            }
        }
        if (gamepads) SDL_free(gamepads);
        for (int i = 0; i < 4; ++i)
        {
            mModeButtons[i] = MakeButton(FirstModeButton + i, this, labels[i]);
            mModeButtons[i]->mBtnNoDraw = true;
            mImages[i] = app->GetSharedImage(std::string("../versus/images/") +
                (mXboxController ? xboxFiles[i] : playStationFiles[i]));
        }
        CalcSize(820, 600);
    }
    ~ControlsHelpDialog() override
    {
        for (LawnStoneButton* button : mModeButtons) delete button;
    }
    void AddedToManager(WidgetManager* manager) override
    {
        LawnDialog::AddedToManager(manager);
        for (LawnStoneButton* button : mModeButtons) AddWidget(button);
    }
    void RemovedFromManager(WidgetManager* manager) override
    {
        for (LawnStoneButton* button : mModeButtons) RemoveWidget(button);
        LawnDialog::RemovedFromManager(manager);
    }
    void Resize(int x, int y, int width, int height) override
    {
        LawnDialog::Resize(x, y, width, height);
        if (mLawnYesButton)
            mLawnYesButton->Resize((width - mLawnYesButton->mWidth) / 2 - 20, mLawnYesButton->mY,
                mLawnYesButton->mWidth, mLawnYesButton->mHeight);
        const int gap = 10;
        const int buttonWidth = 150;
        const int rowWidth = buttonWidth * 4 + gap * 3;
        const int left = (width - rowWidth) / 2;
        const int buttonY = GetTop() + 4;
        for (int i = 0; i < 4; ++i)
            mModeButtons[i]->Resize(left + i * (buttonWidth + gap), buttonY, buttonWidth, 36);
    }
    void ButtonDepress(int id) override
    {
        if (id >= FirstModeButton && id < FirstModeButton + 4)
            mSelectedMode = id - FirstModeButton;
        else
            LawnDialog::ButtonDepress(id);
    }
    void Draw(Graphics* g) override
    {
        LawnDialog::Draw(g);
        for (LawnStoneButton* button : mModeButtons)
            DrawHostedOptionsButton(g, button, true);

        const int left = 40;
        const int gap = 16;
        const int imageY = GetTop() + 60;
        const int bottom = mLawnYesButton ? mLawnYesButton->mY - 20 : mHeight - 40;
        const int availableHeight = pvz_max(1, bottom - imageY);
        const int availableWidth = pvz_max(1, mWidth - left * 2);
        const int imageWidth = pvz_min(ImageSourceWidth,
            pvz_min(availableWidth, availableHeight * ImageSourceWidth / ImageSourceHeight));
        const int imageHeight = imageWidth * ImageSourceHeight / ImageSourceWidth;
        const int imageX = (mWidth - imageWidth) / 2;
        if (Image* image = (Image*)mImages[mSelectedMode])
            g->DrawImage(image, Rect(imageX, imageY, imageWidth, imageHeight),
                Rect(0, 0, image->GetWidth(), image->GetHeight()));
    }
};

static void PlaceReportBugButton(NewOptionsDialog* dialog)
{
    if (!dialog->mReportBugButton) return;
    int screenHeight = 720;
    if (dialog->mApp && dialog->mApp->mDDInterface && dialog->mApp->mDDInterface->mHeight > 0)
        screenHeight = dialog->mApp->mDDInterface->mHeight;
    const int screenX = ReportBugMargin;
    const int screenY = ReportBugBottom ? screenHeight - ReportBugHeight - ReportBugMargin : ReportBugMargin;
    dialog->mReportBugButton->Resize(screenX - dialog->mX, screenY - dialog->mY, ReportBugWidth, ReportBugHeight);
}

static void PlaceGameplayModifiersButton(NewOptionsDialog* dialog)
{
	if (!dialog->mGameplayModifiersButton) return;
	PlaceReportBugButton(dialog);
	dialog->mGameplayModifiersButton->Resize(dialog->mReportBugButton->mX,
		dialog->mReportBugButton->mY - ReportBugHeight - 8, ReportBugWidth, ReportBugHeight);
}

static void PlaceControlsButton(NewOptionsDialog* dialog)
{
	if (!dialog->mControlsButton) return;
	PlaceGameplayModifiersButton(dialog);
	if (!dialog->mFromGameSelector)
	{
		dialog->mControlsButton->Resize(dialog->mGameplayModifiersButton->mX,
			dialog->mGameplayModifiersButton->mY, ReportBugWidth, ReportBugHeight);
		return;
	}
	dialog->mControlsButton->Resize(dialog->mGameplayModifiersButton->mX,
		dialog->mGameplayModifiersButton->mY - ReportBugHeight - 8, ReportBugWidth, ReportBugHeight);
}

#endif

#ifdef OPENFL_HOST
static const int OptionsEntriesOffsetY = 16;
#else
static const int OptionsEntriesOffsetY = 0;
#endif

          
NewOptionsDialog::NewOptionsDialog(LawnApp* theApp, bool theFromGameSelector) : 
	Dialog(nullptr, nullptr, Dialogs::DIALOG_NEWOPTIONS, true, _S("[OPTIONS]"), _S(""), _S(""), Dialog::BUTTONS_NONE)
{
    mApp = theApp;
    mFromGameSelector = theFromGameSelector;
    SetColor(Dialog::COLOR_BUTTON_TEXT, Color(255, 255, 100));
    mAlmanacButton = MakeButton(NewOptionsDialog::NewOptionsDialog_Almanac, this, _S("[VIEW_ALMANAC_BUTTON]"));
    mRestartButton = MakeButton(NewOptionsDialog::NewOptionsDialog_Restart, this, _S("[RESTART_LEVEL]"));
    mBackToMainButton = MakeButton(NewOptionsDialog::NewOptionsDialog_MainMenu, this, _S("[MAIN_MENU_BUTTON]"));

                                                                                                                             
                                                                                                                    
                                                                                                               

    mBackToGameButton = MakeNewButton(
        Dialog::ID_OK, 
        this, 
        _S("[BACK_TO_GAME]"), 
        nullptr, 
        IMAGE_OPTIONS_BACKTOGAMEBUTTON0, 
        IMAGE_OPTIONS_BACKTOGAMEBUTTON0, 
        IMAGE_OPTIONS_BACKTOGAMEBUTTON2
    );
    mBackToGameButton->mTranslateX = 0;
    mBackToGameButton->mTranslateY = 0;
    mBackToGameButton->mTextOffsetX = -2;
    mBackToGameButton->mTextOffsetY = -5;
    mBackToGameButton->mTextDownOffsetX = 0;
    mBackToGameButton->mTextDownOffsetY = 1;
    mBackToGameButton->SetFont(FONT_DWARVENTODCRAFT36GREENINSET);
    mBackToGameButton->SetColor(ButtonWidget::COLOR_LABEL, Color::White);
    mBackToGameButton->SetColor(ButtonWidget::COLOR_LABEL_HILITE, Color::White);
    mBackToGameButton->mHiliteFont = FONT_DWARVENTODCRAFT36BRIGHTGREENINSET;
    
    mMusicVolumeSlider = new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, NewOptionsDialog::NewOptionsDialog_MusicVolume, this);
    double aMusicVolume = theApp->GetMusicVolume();
    aMusicVolume = pvz_max(0.0, pvz_min(1.0, aMusicVolume));
    mMusicVolumeSlider->SetValue(aMusicVolume);

    mSfxVolumeSlider = new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, NewOptionsDialog::NewOptionsDialog_SoundVolume, this);
    mSfxVolumeSlider->SetValue(theApp->GetSfxVolume() / 0.65);

#ifdef OPENFL_HOST
    mWindowSizePreviousButton = MakeButton(NewOptionsDialog_WindowSizePrevious, this, _S(""));
    mWindowSizeNextButton = MakeButton(NewOptionsDialog_WindowSize, this, _S(""));
    mWindowSizePreviousButton->mBtnNoDraw = true;
    mWindowSizeNextButton->mBtnNoDraw = true;
    mFpsLimitButton = MakeButton(NewOptionsDialog_FpsLimit, this, StrFormat("%d FPS", pvz_fps_limit()));
    mFpsLimitButton->mBtnNoDraw = true;
    mSharpnessSlider = new Slider(IMAGE_OPTIONS_SLIDERSLOT, IMAGE_OPTIONS_SLIDERKNOB2, NewOptionsDialog_Sharpness, this);
    mSharpnessSlider->SetValue(pvz_sharpness() / 100.0);
    mScriptableCreditsButton = MakeButton(NewOptionsDialog_ScriptableCredits, this, _S("Credits (PvZ++)"));
    mScriptableCreditsButton->mBtnNoDraw = true;
    mScriptableCreditsButton->SetVisible(mFromGameSelector);
    mReportBugButton = MakeButton(NewOptionsDialog_ReportBug, this, _S("Report a bug"));
    mReportBugButton->mBtnNoDraw = true;
    mGameplayModifiersButton = MakeButton(NewOptionsDialog_GameplayModifiers, this, _S("Gameplay Modifiers"));
    mGameplayModifiersButton->mBtnNoDraw = true;
    mGameplayModifiersButton->SetVisible(mFromGameSelector);
    mControlsButton = MakeButton(NewOptionsDialog_Controls, this, _S("Controls"));
    mControlsButton->mBtnNoDraw = true;
    mControlsButton->SetVisible(true);
    mClip = false;
#endif
    mFullscreenCheckbox = MakeNewCheckbox(NewOptionsDialog::NewOptionsDialog_Fullscreen, this, !theApp->mIsWindowed);
    mHardwareAccelerationCheckbox = MakeNewCheckbox(NewOptionsDialog::NewOptionsDialog_HardwareAcceleration, this, theApp->mEnableVsync);
#ifdef OPENFL_HOST
    mFullscreenCheckbox->SetChecked((pvz_display_flags() & 1) != 0, false);
    mHardwareAccelerationCheckbox->SetChecked((pvz_display_flags() & 2) != 0, false);
#endif

    if (mFromGameSelector)
    {
        mRestartButton->SetVisible(false);
        mBackToGameButton->SetLabel(_S("[DIALOG_BUTTON_OK]"));
        if (mApp->HasFinishedAdventure() && !mApp->IsTrialStageLocked())
        {
            mBackToMainButton->SetLabel(_S("[CREDITS]"));
        }
        else
        {
            mBackToMainButton->SetVisible(false);
        }
    }

    if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE || 
        mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || 
        mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
    {
        mRestartButton->SetVisible(false);
    }
    if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && !mApp->mBoard->mCutScene->IsSurvivalRepick())
    {
        mRestartButton->SetVisible(false);
    }
    if (!mApp->CanShowAlmanac() || 
        mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO || 
        mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
        mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || 
        mFromGameSelector)
    {
        mAlmanacButton->SetVisible(false);
    }

                            
       
                                                
                                              
                                                           
                                                 
       
          
       
                                               
                                               
                                               
       
}

                        
NewOptionsDialog::~NewOptionsDialog()
{
#ifdef OPENFL_HOST
    delete mWindowSizePreviousButton;
    delete mWindowSizeNextButton;
    delete mFpsLimitButton;
    delete mSharpnessSlider;
    delete mScriptableCreditsButton;
    delete mReportBugButton;
    delete mGameplayModifiersButton;
    delete mControlsButton;
#endif
    delete mMusicVolumeSlider;
    delete mSfxVolumeSlider;
    delete mFullscreenCheckbox;
    delete mHardwareAccelerationCheckbox;
    delete mAlmanacButton;
    delete mRestartButton;
    delete mBackToMainButton;
    delete mBackToGameButton;
                             
                             
                             
}

          
int NewOptionsDialog::GetPreferredHeight(int theWidth)
{
    return IMAGE_OPTIONS_MENUBACK->mWidth;
}

          
void NewOptionsDialog::AddedToManager(Sexier::WidgetManager* theWidgetManager)
{
    Dialog::AddedToManager(theWidgetManager);
                                 
                                 
                                 
    AddWidget(mAlmanacButton);
    AddWidget(mRestartButton);
    AddWidget(mBackToMainButton);
    AddWidget(mMusicVolumeSlider);
    AddWidget(mSfxVolumeSlider);
    AddWidget(mHardwareAccelerationCheckbox);
    AddWidget(mFullscreenCheckbox);
    AddWidget(mBackToGameButton);
#ifdef OPENFL_HOST
    AddWidget(mWindowSizePreviousButton);
    AddWidget(mWindowSizeNextButton);
    AddWidget(mFpsLimitButton);
    AddWidget(mSharpnessSlider);
    AddWidget(mScriptableCreditsButton);
    AddWidget(mReportBugButton);
    AddWidget(mGameplayModifiersButton);
    AddWidget(mControlsButton);
#endif
}

          
void NewOptionsDialog::RemovedFromManager(Sexier::WidgetManager* theWidgetManager)
{
    Dialog::RemovedFromManager(theWidgetManager);
                                    
                                    
                                    
    RemoveWidget(mAlmanacButton);
    RemoveWidget(mRestartButton);
    RemoveWidget(mBackToMainButton);
    RemoveWidget(mMusicVolumeSlider);
    RemoveWidget(mSfxVolumeSlider);
    RemoveWidget(mHardwareAccelerationCheckbox);
    RemoveWidget(mFullscreenCheckbox);
    RemoveWidget(mBackToGameButton);
#ifdef OPENFL_HOST
    RemoveWidget(mWindowSizePreviousButton);
    RemoveWidget(mWindowSizeNextButton);
    RemoveWidget(mFpsLimitButton);
    RemoveWidget(mSharpnessSlider);
    RemoveWidget(mScriptableCreditsButton);
    RemoveWidget(mReportBugButton);
    RemoveWidget(mGameplayModifiersButton);
    RemoveWidget(mControlsButton);
#endif
}

          
void NewOptionsDialog::Resize(int theX, int theY, int theWidth, int theHeight)
{
    Dialog::Resize(theX, theY, theWidth, theHeight);
    mMusicVolumeSlider->Resize(199, 116, 135, 40);
    mSfxVolumeSlider->Resize(199, 143, 135, 40);
    mHardwareAccelerationCheckbox->Resize(283, 175, 46, 45);
    mFullscreenCheckbox->Resize(284, 206, 46, 45);
    mAlmanacButton->Resize(107, 241, 209, 46);
    mRestartButton->Resize(mAlmanacButton->mX, mAlmanacButton->mY + 43, 209, 46);
    mBackToMainButton->Resize(mRestartButton->mX, mRestartButton->mY + 43, 209, 46);
    mBackToGameButton->Resize(30, 381, mBackToGameButton->mWidth, mBackToGameButton->mHeight);

                                                                
                                                                                     
                                                                                       

    if (mFromGameSelector)
    {
        mMusicVolumeSlider->mY += 5;
        mSfxVolumeSlider->mY += 10;
        mHardwareAccelerationCheckbox->mY += 15;
        mFullscreenCheckbox->mY += 20;

                                    
                                    
                                  
                                                                                           
    }

    if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE)
    {
        mAlmanacButton->mY += 43;
    }
#ifdef OPENFL_HOST
    const int controlsOffsetY = mFromGameSelector ? 0 : -8;
    mWindowSizePreviousButton->Resize(195, 259 + controlsOffsetY, 26, 28);
    mWindowSizeNextButton->Resize(309, 259 + controlsOffsetY, 26, 28);
    mFpsLimitButton->Resize(215, 291 + controlsOffsetY, 114, 28);
    mSharpnessSlider->Resize(215, 323 + controlsOffsetY, 114, mFromGameSelector ? 32 : 28);
    const int actionWidth = 170;
    const int actionX = (theWidth - actionWidth) / 2;
    const int actionHeight = mFromGameSelector ? 34 : 30;
    mAlmanacButton->Resize(actionX, mFromGameSelector ? 357 : 345, actionWidth, actionHeight);
    mRestartButton->Resize(actionX, mFromGameSelector ? 394 : 378, actionWidth, actionHeight);
    mBackToMainButton->Resize(actionX, mFromGameSelector ? 357 : 411, actionWidth, actionHeight);
    const int creditsY = mBackToMainButton->mVisible ? 394 : 357;
    mScriptableCreditsButton->Resize(actionX, creditsY, actionWidth, 28);
    PlaceReportBugButton(this);
    mAlmanacButton->mBtnNoDraw = true;
    mRestartButton->mBtnNoDraw = true;
    mBackToMainButton->mBtnNoDraw = true;
    mMusicVolumeSlider->mY += OptionsEntriesOffsetY;
    mSfxVolumeSlider->mY += OptionsEntriesOffsetY;
    mHardwareAccelerationCheckbox->mY += OptionsEntriesOffsetY;
    mFullscreenCheckbox->mY += OptionsEntriesOffsetY;
    mWindowSizePreviousButton->mY += OptionsEntriesOffsetY;
    mWindowSizeNextButton->mY += OptionsEntriesOffsetY;
    mFpsLimitButton->mY += OptionsEntriesOffsetY;
    mSharpnessSlider->mY += OptionsEntriesOffsetY;
    mAlmanacButton->mY += OptionsEntriesOffsetY;
    mRestartButton->mY += OptionsEntriesOffsetY;
    mBackToMainButton->mY += OptionsEntriesOffsetY;
    mScriptableCreditsButton->mY += OptionsEntriesOffsetY;
    mBackToGameButton->mY += 119;
#endif

}

          
void NewOptionsDialog::Draw(Sexier::Graphics* g)
{
#ifdef OPENFL_HOST
    g->DrawImage(IMAGE_OPTIONS_MENUBACK, Rect(0, 0, mWidth, mHeight), Rect(0, 0, IMAGE_OPTIONS_MENUBACK->GetWidth(), IMAGE_OPTIONS_MENUBACK->GetHeight()));
#else
    g->DrawImage(IMAGE_OPTIONS_MENUBACK, 0, 0);
#endif

#ifdef OPENFL_HOST
    DrawHostedResolutionArrow(g, mWindowSizePreviousButton, -1);
    DrawHostedResolutionArrow(g, mWindowSizeNextButton, 1);
    const int index = pvz_window_size();
    const int width = HostedResolution::Widths[HostedResolution::Valid(index, HostedResolution::PlatformCount) ? index : 0];
    const SexierString resolution = StrFormat("%d x %d", width, HostedResolution::Height(width));
    Font* resolutionFont = FONT_DWARVENTODCRAFT15;
    const int labelWidth = mWindowSizeNextButton->mX - (mWindowSizePreviousButton->mX + mWindowSizePreviousButton->mWidth);
    if (resolutionFont->StringWidth(resolution) > labelWidth - 18) resolutionFont = FONT_DWARVENTODCRAFT12;
    const int resolutionShift = std::min(6, std::max(0, (labelWidth - resolutionFont->StringWidth(resolution)) / 2 - 2));
    TodDrawString(g, resolution, mWindowSizeNextButton->mX - labelWidth / 2 - resolutionShift,
        mWindowSizePreviousButton->mY + (28 - resolutionFont->GetHeight()) / 2 + resolutionFont->GetAscent(),
        resolutionFont, Color::White, DS_ALIGN_CENTER);
    DrawHostedOptionsButton(g, mFpsLimitButton);
    DrawHostedOptionsButton(g, mAlmanacButton, true);
    DrawHostedOptionsButton(g, mRestartButton, true);
    DrawHostedOptionsButton(g, mBackToMainButton, true);
    DrawHostedOptionsButton(g, mScriptableCreditsButton, true);
    PlaceReportBugButton(this);
    DrawHostedOptionsButton(g, mReportBugButton, true,
        FONT_DWARVENTODCRAFT36GREENINSET, FONT_DWARVENTODCRAFT36BRIGHTGREENINSET);
    PlaceGameplayModifiersButton(this);
    DrawHostedOptionsButton(g, mGameplayModifiersButton, true,
        FONT_DWARVENTODCRAFT36GREENINSET, FONT_DWARVENTODCRAFT36BRIGHTGREENINSET);
    PlaceControlsButton(this);
    DrawHostedOptionsButton(g, mControlsButton, true);
#endif
    int aMusicOffset = 0;
    int aSfxOffset = 0;
    int a3DAccelOffset = 0;
    int aFullScreenOffset = 0;
    if (mFromGameSelector)
    {
        aMusicOffset = 5;
        aSfxOffset = 10;
        a3DAccelOffset = 15;
        aFullScreenOffset = 20;
    }
    Sexier::Color aTextColor(107, 109, 145);

                            
     
                                                                                         
             
                                         
      
                                                                                                                                                             
                                                                                                                                            
     
          
    {
        TodDrawString(g, TodStringTranslate(_S("[MUSIC_LABEL]")), 186, 140 + aMusicOffset + OptionsEntriesOffsetY, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
        TodDrawString(g, TodStringTranslate(_S("[SOUND_LABEL]")), 186, 167 + aSfxOffset + OptionsEntriesOffsetY, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
#ifdef OPENFL_HOST
        TodDrawString(g, _S("Resolution"), 187, mWindowSizePreviousButton->mY + 22, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
        TodDrawString(g, _S("FPS limit"), 202, mFpsLimitButton->mY + 22, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
        TodDrawString(g, StrFormat("Sharpness %d%%", pvz_sharpness()), 202, mSharpnessSlider->mY + 21, FONT_DWARVENTODCRAFT15, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
#endif
        TodDrawString(g, _S("VSync"), 274, 197 + a3DAccelOffset + OptionsEntriesOffsetY, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
        TodDrawString(g, TodStringTranslate(_S("[FULLSCREEN_LABEL]")), 274, 229 + aFullScreenOffset + OptionsEntriesOffsetY, FONT_DWARVENTODCRAFT18, aTextColor, DrawStringJustification::DS_ALIGN_RIGHT);
    }
}

          
void NewOptionsDialog::SliderVal(int theId, double theVal)
{
    switch (theId)
    {
#ifdef OPENFL_HOST
    case NewOptionsDialog::NewOptionsDialog_Sharpness:
        pvz_set_sharpness(int(theVal * 100.0 + 0.5));
        MarkDirty();
        break;
#endif
    case NewOptionsDialog::NewOptionsDialog_MusicVolume:
        mApp->SetMusicVolume(theVal);
        mApp->mSoundSystem->RehookupSoundWithMusicVolume();
                                             
         
                                                
           
        break;

    case NewOptionsDialog::NewOptionsDialog_SoundVolume:
        mApp->SetSfxVolume(theVal * 0.65);
        mApp->mSoundSystem->RehookupSoundWithMusicVolume();
        if (!mSfxVolumeSlider->mDragging)
        {
            mApp->PlaySample(SOUND_BUTTONCLICK);
        }
        break;
    }
}

          
void NewOptionsDialog::CheckboxChecked(int theId, bool checked)
{
    mApp->PlaySample(SOUND_BUTTONCLICK);
#ifdef OPENFL_HOST
    if (theId == NewOptionsDialog_Fullscreen) pvz_host_set_fullscreen(checked);
    if (theId == NewOptionsDialog_HardwareAcceleration) pvz_host_set_vsync(checked);
#endif

                    
     
                                                       
     
                                               
         
                           
                                               
                     
                                           
                                          
                                 
                                      
              

                                                         
         
              
     

                                                                 
     
                    
         

                                                   
             

                                                                        
                               
                                         
                         
                                                 
                                                
                                     
                                          
                  
             
                                                          
             
                               
                                         
                         
                                           
                                          
                                     
                                          
                  
             
         
              
     
       
}

          
void NewOptionsDialog::KeyDown(Sexier::KeyCode theKey)
{
    if (mApp->mBoard)
    {
        mApp->mBoard->DoTypingCheck(theKey);
    }

    if (theKey == KeyCode::KEYCODE_SPACE || theKey == KeyCode::KEYCODE_RETURN)
    {
        Dialog::ButtonDepress(Dialog::ID_OK);
    }
    else if (theKey == KeyCode::KEYCODE_ESCAPE)
    {
        Dialog::ButtonDepress(                     Dialog::ID_OK);
    }
}

          
void NewOptionsDialog::ButtonPress(int theId)
{
    mApp->PlaySample(SOUND_GRAVEBUTTON);
}

          
void NewOptionsDialog::ButtonDepress(int theId)
{
#ifdef OPENFL_HOST
    if (theId == NewOptionsDialog_ReportBug)
    {
        auto* report = new ScriptableCreditsDialog(mApp, true);
        mApp->CenterDialog(report, report->PreferredWidth(630), report->PreferredHeight(408));
        mApp->AddDialog(report);
        mWidgetManager->SetFocus(report);
        return;
    }
    if (theId == NewOptionsDialog_GameplayModifiers && mFromGameSelector)
    {
        auto* modifiers = new GameplayModifiersDialog(mApp);
        const int displayWidth = mApp->mDDInterface ? mApp->mDDInterface->mWidth : mApp->mWidth;
        const int displayHeight = mApp->mDDInterface ? mApp->mDDInterface->mHeight : mApp->mHeight;
		const int width = std::min(1000, std::max(736, displayWidth - 64));
        const int height = std::min(700, std::max(600, displayHeight - 32));
        mApp->CenterDialog(modifiers, width, height);
        mApp->AddDialog(modifiers);
        mWidgetManager->SetFocus(modifiers);
        return;
    }
    if (theId == NewOptionsDialog_Controls)
    {
        auto* controls = new ControlsHelpDialog(mApp);
        const int displayWidth = mApp->mDDInterface ? mApp->mDDInterface->mWidth : mApp->mWidth;
        const int displayHeight = mApp->mDDInterface ? mApp->mDDInterface->mHeight : mApp->mHeight;
        const int width = std::min(1000, std::max(736, displayWidth - 64));
        const int height = std::min(700, std::max(600, displayHeight - 32));
        mApp->CenterDialog(controls, width, height);
        mApp->AddDialog(controls);
        mWidgetManager->SetFocus(controls);
        return;
    }
    if (theId == NewOptionsDialog_ScriptableCredits && mFromGameSelector)
    {
        auto* credits = new ScriptableCreditsDialog(mApp);
        mApp->CenterDialog(credits, credits->PreferredWidth(630), 310);
        mApp->AddDialog(credits);
        mWidgetManager->SetFocus(credits);
        return;
    }
    if (theId == NewOptionsDialog_FpsLimit)
    {
        pvz_host_cycle_fps_limit();
        mFpsLimitButton->SetLabel(StrFormat("%d FPS", pvz_fps_limit()));
        MarkDirty();
        return;
    }
    if (theId == NewOptionsDialog_WindowSize || theId == NewOptionsDialog_WindowSizePrevious)
    {
        pvz_host_step_window_size(theId == NewOptionsDialog_WindowSizePrevious ? -1 : 1);
        MarkDirty();
        return;
    }
#endif
    Dialog::ButtonDepress(theId);

    switch (theId)
    {
    case NewOptionsDialog::NewOptionsDialog_Almanac:
    {
        AlmanacDialog* aDialog = mApp->DoAlmanacDialog(SeedType::SEED_NONE, ZombieType::ZOMBIE_INVALID);
#ifndef OPENFL_HOST
        aDialog->WaitForResult(true);
#endif
        break;
    }

    case NewOptionsDialog::NewOptionsDialog_MainMenu:
    {
        if (mFromGameSelector)
        {
            mApp->KillNewOptionsDialog();
            mApp->KillGameSelector();
            mApp->ShowAwardScreen(AwardType::AWARD_CREDITS_ZOMBIENOTE, false);
        }
        else if (mApp->mBoard && mApp->mBoard->NeedSaveGame())
        {
            mApp->DoConfirmBackToMain();
        }
        else if (mApp->mBoard && mApp->mBoard->mCutScene && mApp->mBoard->mCutScene->IsSurvivalRepick())
        {
            mApp->DoConfirmBackToMain();
        }
        else
        {
            mApp->mBoardResult = BoardResult::BOARDRESULT_QUIT;
            mApp->DoBackToMain();
        }
        break;
    }

    case NewOptionsDialog::NewOptionsDialog_Restart:
    {
        if (mApp->mBoard)
        {
            SexierString aDialogTitle;
            SexierString aDialogMessage;
            if (mApp->IsPuzzleMode())
            {
                aDialogTitle = _S("[RESTART_PUZZLE_HEADER]");
                aDialogMessage = _S("[RESTART_PUZZLE_BODY]");
            }
            else if (mApp->IsChallengeMode())
            {
                aDialogTitle = _S("[RESTART_CHALLENGE_HEADER]");
                aDialogMessage = _S("[RESTART_CHALLENGE_BODY]");
            }
            else if (mApp->IsSurvivalMode())
            {
                aDialogTitle = _S("[RESTART_SURVIVAL_HEADER]");
                aDialogMessage = _S("[RESTART_SURVIVAL_BODY]");
            }
            else
            {
                aDialogTitle = _S("[RESTART_LEVEL_HEADER]");
                aDialogMessage = _S("[RESTART_LEVEL_BODY]");
            }

            LawnDialog* aDialog = (LawnDialog*)mApp->DoDialog(Dialogs::DIALOG_CONFIRM_RESTART, true, aDialogTitle, aDialogMessage, _S(""), Dialog::BUTTONS_YES_NO);
            aDialog->mLawnYesButton->mLabel = TodStringTranslate(_S("[RESTART_LABEL]"));
            aDialog->mLawnNoButton->mLabel = TodStringTranslate(_S("[DIALOG_BUTTON_CANCEL]"));
            
#ifndef OPENFL_HOST
            if (aDialog->WaitForResult(true) == Dialog::ID_YES)
            {
                mApp->mMusic->StopAllMusic();
                mApp->mSoundSystem->CancelPausedFoley();
                mApp->KillNewOptionsDialog();
                mApp->mBoardResult = BoardResult::BOARDRESULT_RESTART;
                mApp->mSawYeti = mApp->mBoard->mKilledYeti;
                mApp->PreNewGame(mApp->mGameMode, false, mApp->mBoard->mLevel);
            }
#endif
        }
        break;
    }

    case NewOptionsDialog::NewOptionsDialog_Update:
        mApp->CheckForUpdates();
        break;

    case NewOptionsDialog::NewOptionsDialog_Language:
    {
        mApp->KillNewOptionsDialog();
        mApp->KillGameSelector();
        mApp->ShowLanagugeScreen();
        break;
    }
    }
}
