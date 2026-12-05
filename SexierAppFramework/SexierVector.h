#ifndef __SEXIERVECTOR_H__
#define __SEXIERVECTOR_H__

#include <math.h>

namespace Sexier
{

                                                                               
                                                                               
class SexierVector2
{
public:
	float x,y;

public:
	SexierVector2() : x(0), y(0) { }
	SexierVector2(float theX, float theY) : x(theX), y(theY) { }

	float Dot(const SexierVector2 &v) const { return x*v.x + y*v.y; }
	SexierVector2 operator+(const SexierVector2 &v) const { return SexierVector2(x+v.x, y+v.y); }
	SexierVector2 operator-(const SexierVector2 &v) const { return SexierVector2(x-v.x, y-v.y); }
	SexierVector2 operator-() const { return SexierVector2(-x, -y); }
	SexierVector2 operator*(float t) const { return SexierVector2(t*x, t*y); }
	SexierVector2 operator/(float t) const { return SexierVector2(x/t, y/t); }
	void operator+=(const SexierVector2 &v) { x+=v.x; y+=v.y; }
	void operator-=(const SexierVector2 &v) { x-=v.x; y-=v.y; }
	void operator*=(float t) { x*=t; y*=t; }
	void operator/=(float t) { x/=t; y/=t; }

	bool operator==(const SexierVector2 &v) { return x==v.x && y==v.y; }
	bool operator!=(const SexierVector2 &v) { return x!=v.x || y!=v.y; }

	float Magnitude() const { return sqrtf(x*x + y*y); }
	float MagnitudeSquared() const { return x*x+y*y; }

	SexierVector2 Normalize() const 
	{ 
		float aMag = Magnitude();
		return aMag!=0 ? (*this)/aMag : *this;
	}

	SexierVector2 Perp() const
	{
		return SexierVector2(-y, x);
	}
};

                                                                               
                                                                               
class SexierVector3
{
public:
	float x,y,z;

public:
	SexierVector3() : x(0), y(0), z(0) { }
	SexierVector3(float theX, float theY, float theZ) : x(theX), y(theY), z(theZ) { }

	float Dot(const SexierVector3 &v) const { return x*v.x + y*v.y + z*v.z; }
	SexierVector3 Cross(const SexierVector3 &v) const { return SexierVector3(y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x); }
	SexierVector3 operator+(const SexierVector3 &v) const { return SexierVector3(x+v.x, y+v.y, z+v.z); }
	SexierVector3 operator-(const SexierVector3 &v) const { return SexierVector3(x-v.x, y-v.y, z-v.z); }
	SexierVector3 operator*(float t) const { return SexierVector3(t*x, t*y, t*z); }
	SexierVector3 operator/(float t) const { return SexierVector3(x/t, y/t, z/t); }
	float Magnitude() const { return sqrtf(x*x + y*y + z*z); }

	SexierVector3 Normalize() const 
	{ 
		float aMag = Magnitude();
		return aMag!=0 ? (*this)/aMag : *this;
	}
};

};

#endif