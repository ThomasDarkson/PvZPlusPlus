#ifndef __POOLEFFECT_H__
#define __POOLEFFECT_H__

#include "../../ConstEnums.h"
#include "../../SexierAppFramework/SDL3Image.h"

constexpr const int CAUSTIC_IMAGE_WIDTH = 128;
constexpr const int CAUSTIC_IMAGE_HEIGHT = 64;

namespace Sexier
{
	class MemoryImage;
	class Graphics;
};

class LawnApp;
class PoolEffect
{
public:
	unsigned char*		mCausticGrayscaleImage;
	Sexier::SDL3Image*	mCausticImage;
	LawnApp*			mApp;
	int					mPoolCounter;

public:
	void				PoolEffectInitialize();
	void				PoolEffectDispose();
	void				PoolEffectDraw(Sexier::Graphics* g, bool theIsNight);
	void				UpdateWaterEffect(Sexier::Graphics* g);
	unsigned int		BilinearLookupFixedPoint(unsigned int u, unsigned int v);
	                                                 
	void				PoolEffectUpdate();
};

#endif
