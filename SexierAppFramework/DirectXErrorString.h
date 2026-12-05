#ifndef __SEXIER_DIRECTXERRORSTRING_H__
#define __SEXIER_DIRECTXERRORSTRING_H__
#include <string>
#include <ddraw.h>

namespace Sexier
{
	std::string GetDirectXErrorString(HRESULT theResult);
}              

#endif