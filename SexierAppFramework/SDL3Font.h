#ifndef __SDL3FONT_H__
#define __SDL3FONT_H__

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <unordered_map>
#include "Font.h"

namespace Sexier
{
	class SexierAppBase;

	class SDL3Font : public Font
	{
	public:
		static std::vector<SDL3Font*> gSDLFonts;

		static void RebuildFonts(float scale);

	public:
		TTF_Font* mFont;
		std::string mPathFile;
		SexierAppBase* mApp;

		bool mItalic;
		bool mBold;
		bool mUnderline;

		int mPointSize;
		float mDefaultScale = 1.0f;
		float mScaleOffset = 0.0f;

		bool mInitializedScale = false;
		float mScale = 1.0f;
		bool mIsActive;

		void SetActive(bool active);

		std::unordered_map<SexierChar, SDL_Texture*> mGlyphCache;
		std::unordered_map<SexierChar, int> mGlyphWidth;
		std::unordered_map<SexierChar, int> mGlyphHeight;

		void Init(SexierAppBase* theApp, const std::string& theFace, int thePointSize, bool bold, bool italics, bool underline);
		void CacheGlyph(SexierChar c, const Color& color);

	public:
		SDL3Font(const std::string& theFace, int thePointSize, bool bold = false, bool italics = false, bool underline = false);
		SDL3Font(SexierAppBase* theApp, const std::string& theFace, int thePointSize, bool bold = false, bool italics = false, bool underline = false);
		virtual ~SDL3Font();

		virtual int StringWidth(const SexierString& theString);
		virtual void DrawString(Graphics* g, int theX, int theY, const SexierString& theString, const Color& theColor, const Rect& theClipRect);

		virtual SDL3Font* Duplicate();

		virtual int GetAscent();
		virtual int GetAscentPadding();
		virtual int GetDescent();
		virtual int GetHeight();
		virtual int GetLineSpacingOffset();
		virtual int GetLineSpacing();

		virtual int CharWidth(SexierChar theChar);
		virtual int CharWidthKern(SexierChar theChar, SexierChar thePrevChar);

		void		Rebuild();
		float		GetRelativeScale();
	};

}

#endif