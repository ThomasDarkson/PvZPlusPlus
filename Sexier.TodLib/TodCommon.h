#pragma once
#include <stdlib.h>
#include "../Lawn/LawnCommon.h"
#include "../SexierAppFramework/Common.h"
#include "../SexierAppFramework/ResourceManager.h"
#include "TodDebug.h"

struct TodAllocator;
namespace Sexier
{
	class Graphics;
	class SexierMatrix;
	class SexierVector2;
};
using namespace std;
using namespace Sexier;

#define D3DIMAGEFLAG_SANDING 0x1000
#define DEG_TO_RAD(deg) ((deg) * 0.017453292f)
#define RAD_TO_DEG(rad) ((rad) * 57.29578f)

                                                                                                          

template <typename T>
struct TodWeightedArray
{
	T mItem;
	int mWeight;
};

struct TodWeightedGridArray
{
	int mX;
	int mY;
	int mWeight;
};

template <typename T>
class TodSmoothArray
{
public:
	T	mItem;
	float		mWeight;
	float		mLastPicked;
	float		mSecondLastPicked;
};

template <typename T>
T TodPickFromArray(const T* theArray, int theCount)
{
	TOD_ASSERT(theCount > 0);
	return theCount > 0 ? theArray[Sexier::Rand(theCount)] : T{};
}

template <typename T>
T TodPickFromWeightedArray(const TodWeightedArray<T>* theArray, int theCount)
{
	return TodPickArrayItemFromWeightedArray(theArray, theCount)->mItem;
}

template <typename T>
          
TodWeightedArray<T>* TodPickArrayItemFromWeightedArray(const TodWeightedArray<T>* theArray, int theCount)
{
	if (theCount <= 0)
		return nullptr;

	int aTotalWeight = 0;
	for (int i = 0; i < theCount; i++)
	{
		aTotalWeight += theArray[i].mWeight;
	}
	TOD_ASSERT(aTotalWeight > 0);

	aTotalWeight = Sexier::Rand(aTotalWeight);

	for (int i = 0; i < theCount; i++)
	{
		aTotalWeight -= theArray[i].mWeight;
		if (aTotalWeight < 0)
		{
			return (TodWeightedArray<T>*)&theArray[i];
		}
	}

	TOD_ASSERT();
	return nullptr;
}
TodWeightedGridArray* TodPickFromWeightedGridArray(const TodWeightedGridArray* theArray, int theCount);
float					TodCalcSmoothWeight(float aWeight, float aLastPicked, float aSecondLastPicked);
          
template <typename T>
void TodUpdateSmoothArrayPick(TodSmoothArray<T>* theArray, int theCount, int thePickIndex)
{
	for (int i = 0; i < theCount; i++)
	{
		if (theArray[i].mWeight > 0.0f)
		{
			theArray[i].mLastPicked += 1.0f;
			theArray[i].mSecondLastPicked += 1.0f;
		}
	}

	theArray[thePickIndex].mSecondLastPicked = theArray[thePickIndex].mLastPicked;
	theArray[thePickIndex].mLastPicked = 0.0f;
}
template <typename T>
T TodPickFromSmoothArray(TodSmoothArray<T>* theArray, int theCount)
{
	float aTotalWeight = 0.0f;
	for (int i = 0; i < theCount; i++)
	{
		aTotalWeight += theArray[i].mWeight;
	}
	TOD_ASSERT(aTotalWeight > 0.0f);

	float aNormalizeFactor = 1.0f / aTotalWeight;
	float aTotalAdjustedWeight = 0.0f;
	for (int j = 0; j < theCount; j++)
	{
		aTotalAdjustedWeight += TodCalcSmoothWeight(theArray[j].mWeight * aNormalizeFactor, theArray[j].mLastPicked, theArray[j].mSecondLastPicked);
	}
	TOD_ASSERT(aTotalAdjustedWeight > 0.0f);

	float aRandWeight = Rand(aTotalAdjustedWeight);
	float aAccumulatedWeight = 0.0f;
	int k;
	for (k = 0; k < theCount - 1; k++)
	{
		aAccumulatedWeight += TodCalcSmoothWeight(theArray[k].mWeight * aNormalizeFactor, theArray[k].mLastPicked, theArray[k].mSecondLastPicked);
		if (aRandWeight <= aAccumulatedWeight)
		{
			break;
		}
	}

	TodUpdateSmoothArrayPick(theArray, theCount, k);
	return theArray[k].mItem;
}

                                                                                                          

class TodResourceManager : public ResourceManager
{
public:
	bool				FindImagePath(Image* theImage, std::string* thePath);
	void				AddImageToMap(SharedImageRef* theImage, const std::string& thePath);
	bool				TodLoadNextResource();
	bool				TodLoadResources(const std::string& theGroup);
	bool 				FindFontPath(Font* theFont, std::string* thePath);
};

           bool			TodLoadResources(const std::string& theGroup);
           bool			TodLoadNextResource();
void					TodAddImageToMap(SharedImageRef* theImage, const SexierString& thePath);
bool					TodFindImagePath(Image* theImage, std::string* thePath);

                                                                                                          

           float		TodCurveQuad(float theTime);
           float		TodCurveInvQuad(float theTime);
           float		TodCurveS(float theTime);
           float		TodCurveInvQuadS(float theTime);
           float		TodCurveBounce(float theTime);
float					TodCurveQuadS(float theTime);
float					TodCurveCubic(float theTime);
float					TodCurveInvCubic(float theTime);
float					TodCurveCubicS(float theTime);
float					TodCurvePoly(float theTime, float thePoly);
float					TodCurveInvPoly(float theTime, float thePoly);
float					TodCurvePolyS(float theTime, float thePoly);
float					TodCurveCircle(float theTime);
float					TodCurveInvCircle(float theTime);
float					TodCurveEvaluate(float theTime, float thePositionStart, float thePositionEnd, TodCurves theCurve);
float					TodCurveEvaluateClamped(float theTime, float thePositionStart, float thePositionEnd, TodCurves theCurve);
float					TodAnimateCurveFloatTime(float theTimeStart, float theTimeEnd, float theTimeAge, float thePositionStart, float thePositionEnd, TodCurves theCurve);
float					TodAnimateCurveFloat(int theTimeStart, int theTimeEnd, int theTimeAge, float thePositionStart, float thePositionEnd, TodCurves theCurve);
int						TodAnimateCurve(int theTimeStart, int theTimeEnd, int theTimeAge, int thePositionStart, int thePositionEnd, TodCurves theCurve);

           void			TodScaleTransformMatrix(SexierMatrix3& m, float x, float y, float theScaleX, float theScaleY);
void					TodScaleRotateTransformMatrix(SexierMatrix3& m, float x, float y, float rad, float theScaleX, float theScaleY);
void					SexierMatrix3ExtractScale(const SexierMatrix3& m, float& theScaleX, float& theScaleY);
           void			SexierMatrix3Translation(SexierMatrix3& m, float x, float y);
void					SexierMatrix3Transpose(const SexierMatrix3& m, SexierMatrix3& r);              
void					SexierMatrix3Inverse(const SexierMatrix3& m, SexierMatrix3& r);               
void					SexierMatrix3Multiply(SexierMatrix3& m, const SexierMatrix3& l, const SexierMatrix3& r);                 
bool					TodIsPointInPolygon(const SexierVector2* thePolygonPoint, int theNumberPolygonPoints, const SexierVector2& theCheckPoint);

void					TodDrawString(Graphics* g, const SexierString& theText, int thePosX, int thePosY, Font* theFont, const Color& theColor, DrawStringJustification theJustification);
void					TodDrawStringMatrix(Graphics* g, const Font* theFont, const SexierMatrix3& theMatrix, const SexierString& theString, const Color& theColor);
void					TodDrawImageScaledF(Graphics* g, Image* theImage, float thePosX, float thePosY, float theScaleX, float theScaleY);
void					TodDrawImageCenterScaledF(Graphics* g, Image* theImage, float thePosX, float thePosY, float theScaleX, float theScaleY);
void					TodDrawImageCelF(Graphics* g, Image* theImageStrip, float thePosX, float thePosY, int theCelCol, int theCelRow);
void					TodDrawImageCelScaled(Graphics* g, Image* theImageStrip, int thePosX, int thePosY, int theCelCol, int theCelRow, float theScaleX, float theScaleY);
void					TodDrawImageCelScaledF(Graphics* g, Image* theImageStrip, float thePosX, float thePosY, int theCelCol, int theCelRow, float theScaleX, float theScaleY);
void					TodDrawImageCelCenterScaledF(Graphics* g, Image* theImageStrip, float thePosX, float thePosY, int theCelCol, float theScaleX, float theScaleY);
void					TodBltMatrix(Graphics* g, Image* theImage, const SexierMatrix3& theTransform, const Rect& theClipRect, const Color& theColor, int theDrawMode, const Rect& theSrcRect, bool separateTriangles = false);
void					TodMarkImageForSanding(Image* theImage);
void					TodSandImageIfNeeded(Image* theImage);
void					FixPixelsOnAlphaEdgeForBlending(Image* theImage);
unsigned long			AverageNearByPixels(MemoryImage* theImage, Pixel32* thePixel, int x, int y);
void					Tod_SWTri_AddAllDrawTriFuncs();

SexierString				TodReplaceString(const SexierString& theText, const SexierChar* theStringToFind, const SexierString& theStringToSubstitute);
SexierString				TodReplaceNumberString(const SexierString& theText, const SexierChar* theStringToFind, int theNumber);
int						TodSnprintf(char* theBuffer, int theSize, const char* theFormat, ...);
int						TodVsnprintf(char* theBuffer, int theSize, const char* theFormat, va_list theArgList);

TodAllocator* FindGlobalAllocator(int theSize);
void                    FreeGlobalAllocators();

SexierString				TodGetCurrentLevelName();
bool					TodHasUsedCheatKeys();
bool					TodAppCloseRequest();

                                                                                                        
           int			RandRangeInt(int theMin, int theMax);
           float		RandRangeFloat(float theMin, float theMax);
inline char				ClampByte(char theNum, char theMin, char theMax) { return theNum <= theMin ? theMin : theNum >= theMax ? theMax : theNum; }
inline int				ClampInt(int theNum, int theMin, int theMax) { return theNum <= theMin ? theMin : theNum >= theMax ? theMax : theNum; }
inline float			ClampFloat(float theNum, float theMin, float theMax) { return theNum <= theMin ? theMin : theNum >= theMax ? theMax : theNum; }
inline float			Distance2D(float x1, float y1, float x2, float y2) { return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)); }
inline float			FloatLerp(float theStart, float theEnd, float theFactor) { return theStart + theFactor * (theEnd - theStart); }
inline int				FloatRoundToInt(float theFloatValue) { return theFloatValue > 0 ? theFloatValue + 0.5f : theFloatValue - 0.5f; }
inline bool				FloatApproxEqual(float theFloatVal1, float theFloatVal2) { return fabs(theFloatVal1 - theFloatVal2) < FLT_EPSILON; }

Color					GetFlashingColor(int theCounter, int theFlashTime);
           int			ColorComponentMultiply(int theColor1, int theColor2);
Color					ColorsMultiply(const Color& theColor1, const Color& theColor2);
Color					ColorAdd(const Color& theColor1, const Color& theColor2);

inline void				SetBit(uint& theNum, int theIdx, bool theValue = true) { if (theValue) theNum |= 1 << theIdx; else theNum &= ~(1 << theIdx); }
inline bool				TestBit(uint theNum, int theIdx) { return theNum & (1 << theIdx); }

bool					TodFindFontPath(Font* theFont, std::string* thePath);
                                                                                              
                                                 