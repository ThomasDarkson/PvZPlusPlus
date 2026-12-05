#ifndef __REANIMATLAS_H__
#define __REANIMATLAS_H__

#include "../SexierAppFramework/Rect.h"
using namespace Sexier;

#define MAX_REANIM_IMAGES 256

class ReanimatorDefinition;
namespace Sexier
{
    class Image;
    class MemoryImage;
};

class ReanimAtlasImage
{
public:
    int                             mX;
    int                             mY;
    int                             mWidth;
    int                             mHeight;
    Image*                          mOriginalImage;

public:
    ReanimAtlasImage() : mX(0), mY(0), mWidth(0), mHeight(0), mOriginalImage(nullptr){ }
};

bool                                sSortByNonIncreasingHeight(const ReanimAtlasImage& image1, const ReanimAtlasImage& image2);

class ReanimAtlas
{
public:
    ReanimAtlasImage                mImageArray[MAX_REANIM_IMAGES];           
    int                             mImageCount;                                
    MemoryImage*                    mMemoryImage;                               

public:
    ReanimAtlas();

    void                            ReanimAtlasCreate(ReanimatorDefinition* theReanimDef);
    void                            ReanimAtlasDispose();
               void                 AddImage(Image* theImage);
               int                  FindImage(Image* theImage);
    bool                            ImageFits(int theImageCount, const Rect& rectTest, int theMaxWidth);
    bool                            ImageFindPlaceOnSide(ReanimAtlasImage* theAtlasImageToPlace, int theImageCount, int theMaxWidth, bool theToRight);
               bool                 ImageFindPlace(ReanimAtlasImage* theAtlasImageToPlace, int theImageCount, int theMaxWidth);
               bool                 PlaceAtlasImage(ReanimAtlasImage* theAtlasImageToPlace, int theImageCount, int theMaxWidth);
    int                             PickAtlasWidth();
    void                            ArrangeImages(int& theAtlasWidth, int& theAtlasHeight);
    ReanimAtlasImage*               GetEncodedReanimAtlas(Image* theImage);
};

MemoryImage*                        ReanimAtlasMakeBlankMemoryImage(int theWidth, int theHeight);

#endif
