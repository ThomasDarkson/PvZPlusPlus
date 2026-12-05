#include "SexierMatrix.h"

#include <math.h>

using namespace Sexier;

                                                                               
                                                                               
SexierMatrix3::SexierMatrix3()
{
}

                                                                               
                                                                               
void SexierMatrix3::ZeroMatrix()
{
	m00 = m01 = m02 =
	m10 = m11 = m12 = 
	m20 = m21 = m22 = 0;
}

                                                                               
                                                                               
void SexierMatrix3::LoadIdentity()
{
	m01	= m02 = m10 = m12 = m20 = m21 = 0;
	m00 = m11 = m22 = 1;
}

                                                                               
                                                                               
SexierMatrix3 SexierMatrix3::operator*(const SexierMatrix3 &theMat) const
{
	SexierMatrix3 aResult;

	for(int i=0; i<3; i++)
	{
		for(int j=0; j<3; j++)
		{
			float x = 0;
			for(int k=0; k<3; k++)				
				x += m[i][k]*theMat.m[k][j];

			aResult.m[i][j] = x;
		}
	}

	return aResult;
}

                                                                               
                                                                               
SexierVector2 SexierMatrix3::operator*(const SexierVector2 &theVec) const
{
	return SexierVector2(
		m00*theVec.x + m01*theVec.y + m02,
		m10*theVec.x + m11*theVec.y + m12);
}
	
                                                                               
                                                                               
SexierVector3 SexierMatrix3::operator*(const SexierVector3 &theVec) const
{
	return SexierVector3(
		m00*theVec.x + m01*theVec.y + m02*theVec.z,
		m10*theVec.x + m11*theVec.y + m12*theVec.z,
		m20*theVec.x + m21*theVec.y + m22*theVec.z);
}

                                                                               
                                                                               
const SexierMatrix3& SexierMatrix3::operator*=(const SexierMatrix3 &theMat)
{
	return operator=(operator*(theMat));
}

                                                                               
                                                                               
SexierTransform2D::SexierTransform2D()
{
	LoadIdentity();
}

                                                                               
                                                                               
SexierTransform2D::SexierTransform2D(bool loadIdentity)
{
	if (loadIdentity)
		LoadIdentity();
}

                                                                               
                                                                               
SexierTransform2D::SexierTransform2D(const SexierMatrix3& theMatrix) : SexierMatrix3(theMatrix)
{
}

                                                                               
                                                                               
const SexierTransform2D& SexierTransform2D::operator=(const SexierMatrix3 &theMat)
{
	SexierMatrix3::operator=(theMat);
	return *this;
}

                                                                               
                                                                               
void SexierTransform2D::Translate(float tx, float ty)
{
	SexierMatrix3 aMat;
	aMat.LoadIdentity();
	aMat.m02 = tx;
	aMat.m12 = ty;
	aMat.m22 = 1;

	*this = aMat * (*this);
}

                                                                               
                                                                               
void SexierTransform2D::RotateRad(float rot)
{
	SexierMatrix3 aMat;
	aMat.LoadIdentity();

	float sinRot = -sinf(rot);
	float cosRot = cosf(rot);

	aMat.m00 = cosRot;
	aMat.m01 = -sinRot;
	aMat.m10 = sinRot;
	aMat.m11 = cosRot;

	*this = aMat * (*this);
}

                                                                               
                                                                               
void SexierTransform2D::RotateDeg(float rot)
{
	RotateRad(3.1415926535897932384626433832795028841971f * rot / 180.0f);
}

                                                                               
                                                                               
void SexierTransform2D::Scale(float sx, float sy)
{
	SexierMatrix3 aMat;
	aMat.LoadIdentity();
	aMat.m00 = sx;
	aMat.m11 = sy;

	*this = aMat * (*this);
}

                                                                               
                                                                               
Transform::Transform() : mMatrix(false)
{
	Reset();
}

                                                                               
                                                                               
void Transform::Reset()
{
	mNeedCalcMatrix = true;
	mComplex = false;
	mTransX1 = mTransY1 = 0;
	mTransX2 = mTransY2 = 0;
	mScaleX = mScaleY = 1;
	mRot = 0;
	mHaveRot = false;
	mHaveScale = false;
}

                                                                               
                                                                               
void Transform::Translate(float tx, float ty)
{
	if (!mComplex)
	{
		mNeedCalcMatrix = true;
		if (mHaveRot || mHaveScale)
		{
			mTransX2 += tx;
			mTransY2 += ty;
		}
		else
		{
			mTransX1 += tx;
			mTransY1 += ty;
		}
	}
	else
		mMatrix.Translate(tx,ty);
}

                                                                               
                                                                               
void Transform::RotateRad(float rot)
{
	if (!mComplex)
	{
		if (mHaveScale)
		{
			MakeComplex();
			mMatrix.RotateRad(rot);
		}
		else 
		{
			mNeedCalcMatrix = true;
			mHaveRot = true;
			mRot += rot;
		}
	}
	else
		mMatrix.RotateRad(rot);
}

                                                                               
                                                                               
void Transform::RotateDeg(float rot)
{
	Transform::RotateRad(3.1415926535897932384626433832795028841971f * rot / 180.0f);
}

                                                                               
                                                                               
void Transform::Scale(float sx, float sy)
{
	if (!mComplex)
	{
		if (mHaveRot || mTransX1!=0 || mTransY1!=0 || (sx<0 && mScaleX*sx!=-1) || sy<0)
		{
			MakeComplex();
			mMatrix.Scale(sx,sy);
		}
		else
		{
			mNeedCalcMatrix = true;
			mHaveScale = true;
			mScaleX *= sx;
			mScaleY *= sy;
		}
	}
	else
		mMatrix.Scale(sx,sy);
}

                                                                               
                                                                               
void Transform::MakeComplex()
{
	if (!mComplex)
	{
		mComplex = true;
		CalcMatrix();
	}
}

                                                                               
                                                                               
void Transform::CalcMatrix() const
{
	if (mNeedCalcMatrix)
	{
		mNeedCalcMatrix = false;

		mMatrix.LoadIdentity();
		mMatrix.m02 = mTransX1;
		mMatrix.m12 = mTransY1;
		mMatrix.m22 = 1;

		if (mHaveScale)
		{
			mMatrix.m00 = mScaleX;
			mMatrix.m11 = mScaleY;
		}
		else if (mHaveRot)
			mMatrix.RotateRad(mRot);

		if (mTransX2!=0 || mTransY2!=0)
			mMatrix.Translate(mTransX2,mTransY2);
	}

}

                                                                               
                                                                               
const SexierTransform2D& Transform::GetMatrix() const
{
	CalcMatrix();
	return mMatrix;
}
