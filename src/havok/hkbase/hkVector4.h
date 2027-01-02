#pragma once
#ifndef __HKVECTOR4_H__
#define __HKVECTOR4_H__

/* ---------- headers */

#include <vectorintrinsics.h>

/* ---------- constants */

/* ---------- definitions */

class hkTransform;

class hkSimdReal;

class hkVector4Comparison;
#ifndef __HAVOK_BASE_H__
#include "havok/hkbase/hkVector4Comparison.h"
#endif

__declspec(align(16)) class hkVector4
{
public:
    hkVector4Comparison compareLessThan4(hkVector4 const & other) const;
    hkVector4Comparison compareGreaterThan4(hkVector4 const & other) const;
    hkVector4Comparison compareGreaterThanEqual4(hkVector4 const & other) const;
    void select32(hkVector4 const & a, hkVector4 const & b, hkVector4Comparison const & mask);
    hkVector4Comparison compareEqual4(hkVector4 const & other) const;
    int equals3(hkVector4 const & other, float tolerance) const;
    void _setMul3(class hkMatrix3 const & matrix, hkVector4 const & v);
    void _setMul4(class hkMatrix3 const & matrix, hkVector4 const & v);
    void _setMul4xyz1(hkTransform const & transform, hkVector4 const & v);
    int equals4(hkVector4 const & other, float tolerance) const;
    void setBroadcast(hkVector4 const & value, int component);
    hkSimdReal dot4(hkVector4 const & value) const;
    hkSimdReal normalizeWithLength3();
    hkSimdReal fastNormalizeWithLength3();
    hkSimdReal lengthSquared3() const;
    __vector4 & getQuad();
    __vector4 const & getQuad() const;

    operator __vector4() const;
    void operator=(__vector4 const & other);
    void setSqrtInverse4(hkVector4 const & v);
    void subMul4(hkVector4 const & a, hkVector4 const & b);
    int getInt24W() const;
    hkSimdReal lengthInverse3() const;
    int getMajorAxis() const;
    void fastNormalize3();
    class hkBool isOk3() const;
    void setMul3(class hkMatrix3 const & matrix, hkVector4 const & vector);
    void subMul4(hkSimdReal const & scale, hkVector4 const & vector);
    void setReciprocal4(hkVector4 const & source);
    hkSimdReal horizontalAdd3() const;
    hkSimdReal horizontalAdd4() const;
    float dot3fpu(hkVector4 const & other) const;
    class hkVector4Comparison compareLessThanZero4() const;
    hkVector4Comparison compareLessThanEqual4(hkVector4 const & other) const;

    hkSimdReal getSimdAt(int component) const;
    void setReciprocal3(hkVector4 const & value);
    void setNeg3(hkVector4 const & value);
    void setNeg4(hkVector4 const & value);
    void setAbs4(hkVector4 const & value);

    float & operator()(int index);
    void set(float x, float y, float z, float w);
    void setInterpolate4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & t);
    void setAdd4(hkVector4 const & a, hkVector4 const & b);
    void setRotatedDir(class hkQuaternion const & rotation, hkVector4 const & direction);
    void setRotatedDir(class hkRotation const & rotation, hkVector4 const & v);
    void zeroElement(int index);
    void add3clobberW(hkVector4 const & v);
    hkSimdReal lengthSquared4() const;
    void normalize4();
    void setInt24W(int value);
    void setAll3(float value);
    void setAll(hkSimdReal const & value);
    void _setTransformedPos(hkTransform const & transform, hkVector4 const & position);
    void setAll(float value);
    int allLessThan3(hkVector4 const & other) const;
    void setW(hkVector4 const & value);
    void setMax4(hkVector4 const & a, hkVector4 const & b);
    void setMin4(hkVector4 const & a, hkVector4 const & b);
    void setCross(hkVector4 const & a, hkVector4 const & b);
    void setBroadcast3clobberW(hkVector4 const & value, int component);
    void addMul4(hkVector4 const & a, hkVector4 const & b);
    void setMul4(hkVector4 const & a, hkVector4 const & b);
    void setMul4(hkSimdReal const & scale, hkVector4 const & value);
    void _setRotatedDir(class hkRotation const & rotation, hkVector4 const & direction);
    void _setRotatedInverseDir(hkRotation const & rotation, hkVector4 const & direction);
    hkSimdReal dot4xyz1(hkVector4 const & other) const;
    hkSimdReal dot3(hkVector4 const & value) const;
    float const & operator()(int index) const;
#if !defined(HK_DISABLE_MATH_CONSTRUCTORS)
    hkVector4(hkVector4 const & other);
    hkVector4();
    hkVector4(__vector4 const & q);
#endif
    hkSimdReal length3() const;
    void normalize3();
    void setRotatedInverseDir(hkRotation const & rotation, hkVector4 const & direction);

    hkSimdReal distanceTo3(hkVector4 const & v) const;
    hkSimdReal distanceToSquared3(hkVector4 const & p) const;
    void setDiv4(hkVector4 const & a, hkVector4 const & b);
    void setAddMul4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & scale);
    void setSub4(hkVector4 const & a, hkVector4 const & b);
    void setTransformedPos(hkTransform const & transform, hkVector4 const & position);
    void _setTransformedInversePos(hkTransform const & transform, hkVector4 const & position);
    void setTransformedInversePos(hkTransform const & transform, hkVector4 const & position);
    void setXYZ(hkVector4 const & value);
    void setXYZ0(hkVector4 const & value);
    void setXYZW(hkVector4 const & xyz, hkVector4 const & w);
    void setZero4();
    void sub4(hkVector4 const & other);
    void operator=(hkVector4 const & other);

    void add4(hkVector4 const & other);
    static hkVector4 const & getZero();
    void mul4(hkVector4 const & value);
    void mul4(class hkSimdReal const & scale);
    void addMul4(hkSimdReal const & scale, hkVector4 const & value);
    void storeUncached(void * dest) const;
    void load3(float const * values);
    class hkBool isOk4() const;
    class hkBool isNormalized3(float epsilon) const;
    class hkBool isNormalized4(float epsilon) const;
    void setTransformedPos(class hkQsTransform const & transform, hkVector4 const & position);
    void setTransformedInversePos(class hkQsTransform const & transform, hkVector4 const & position);
    void _setTransformedPos(class hkQsTransform const & transform, hkVector4 const & position);
    void _setTransformedInversePos(class hkQsTransform const & transform, hkVector4 const & position);
    void setRotatedInverseDir(class hkQuaternion const & rotation, hkVector4 const & dir);
    void setAddMul4(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c);
    void broadcast(int component);
    void load4a(float const * p);
    void store4a(float * p) const;

private:
    float m_quad[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4_H__

