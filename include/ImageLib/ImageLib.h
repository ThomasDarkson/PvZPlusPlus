#ifndef __IMAGELIB_H__
#define __IMAGELIB_H__

#include <string>
#include "../../SexierAppFramework/Common.h"

namespace ImageLib
{

class Image
{
public:
	int						mWidth;
	int						mHeight;
	Pixel32*			mBits;

#ifdef __linux__
private:
    Pixel32* mDecodedAllocation = nullptr;
    size_t mDecodedPixelCount = 0;
public:
    // Decoder-only: the allocation must contain count + 1 Pixel32 entries.
    void SetPaddedDecodedBits(Pixel32* bits, size_t count);
    Pixel32* ReleasePaddedDecodedBits(Pixel32 guard);
#endif

public:
	Image();
	virtual ~Image();

	int						GetWidth();
	int						GetHeight();
	Pixel32*			GetBits();
};

bool WriteJPEGImage(const SexierString& theFileName, Image* theImage);
bool WritePNGImage(const SexierString& theFileName, Image* theImage);
bool WriteTGAImage(const SexierString& theFileName, Image* theImage);
bool WriteBMPImage(const SexierString& theFileName, Image* theImage);
extern int gAlphaComposeColor;
extern bool gAutoLoadAlpha;
extern bool gIgnoreJPEG2000Alpha;                                                                                        


Image* GetImage(const SexierString& theFileName, bool lookForAlphaImage = true);

void InitJPEG2000();
void CloseJPEG2000();
void SetJ2KCodecKey(const SexierString& theKey);

}

#endif                 