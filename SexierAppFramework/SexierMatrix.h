#ifndef __SEXIERMATRIX_H__
#define __SEXIERMATRIX_H__

#include "SexierVector.h"

namespace Sexier
{

                                                                               
                                                                               
class SexierMatrix3
{
public:
	union
    {
        float m[3][3];
        struct
        {
            float m00, m01, m02;
            float m10, m11, m12;
            float m20, m21, m22;
        };
    };

public:
	SexierMatrix3();
	void ZeroMatrix();
	void LoadIdentity();

	SexierVector2 operator*(const SexierVector2 &theVec) const;
	SexierVector3 operator*(const SexierVector3 &theVec) const;
	SexierMatrix3 operator*(const SexierMatrix3 &theMat) const;
	const SexierMatrix3& operator*=(const SexierMatrix3 &theMat);
};


                                                                               
                                                                               
class SexierTransform2D : public SexierMatrix3
{
public:
	SexierTransform2D();
	SexierTransform2D(bool loadIdentity);
	SexierTransform2D(const SexierMatrix3& theMatrix);

	const SexierTransform2D& operator=(const SexierMatrix3 &theMat);


	void Translate(float tx, float ty);

	                                           
	                                                                          
	                                                                                         
	void RotateRad(float rot); 
	void RotateDeg(float rot);
	void Scale(float sx, float sy);
};

                                                                               
                                                                               
class Transform
{
protected:
	mutable SexierTransform2D mMatrix;
	mutable bool mNeedCalcMatrix;
	void MakeComplex();
	void CalcMatrix() const;

public:
	bool mComplex, mHaveRot, mHaveScale;
	float mTransX1, mTransY1, mTransX2, mTransY2;
	float mScaleX, mScaleY;
	float mRot;

public:
	Transform();

	void Reset();

	void Translate(float tx, float ty);
	void RotateRad(float rot); 
	void RotateDeg(float rot);
	void Scale(float sx, float sy);

	const SexierTransform2D& GetMatrix() const;
};


}                  

#endif