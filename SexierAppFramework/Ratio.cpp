
#include "Ratio.h"

namespace Sexier
{

	Ratio::Ratio()
		: mNumerator(1)
		, mDenominator(1)
	{
	}

	Ratio::Ratio(int theNumerator, int theDenominator)
	{
		Set(theNumerator, theDenominator);
	}

	void Ratio::Set(int theNumerator, int theDenominator)
	{
		                                                                           
		int t;
		int a = theNumerator;
		int b = theDenominator;
		while (b != 0)
		{
			t = b;
			b = a % b;
			a = t;
		}

		                                                                         
		mNumerator = theNumerator/a;
		mDenominator = theDenominator/a;
	}

}
