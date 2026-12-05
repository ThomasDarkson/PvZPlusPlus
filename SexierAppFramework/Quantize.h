#ifndef __QUANTIZE_H__
#define __QUANTIZE_H__

#include "Common.h"

namespace Sexier
{

bool Quantize8Bit(const Pixel32* theSrcBits, int theWidth, int theHeight, uchar* theDestColorIndices, Pixel32* theDestColorTable);

}

#endif                 