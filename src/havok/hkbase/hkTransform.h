#pragma once
#ifndef __HKTRANSFORM_H__
#define __HKTRANSFORM_H__

/* ---------- headers */

#include "havok/hkbase/hkRotation.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"

class hkTransform
{
public:
    void set4x4ColumnMajor(float const * matrix);
    hkTransform(class hkRotation const & rotation, hkVector4 const & translation);
    hkTransform(hkTransform const & other);
    void setMulEq(hkTransform const & other);
    class hkRotation const & getRotation() const;
    static hkTransform const & getIdentity();
    void setTranslation(hkVector4 const & v);
    hkTransform();
    void setMulInverseMul(hkTransform const & a, hkTransform const & b);
    void set(class hkQuaternion const & rotation, hkVector4 const & translation);
    void setInverse(hkTransform const & other);

    void setIdentity();
    hkRotation & getRotation();
    void setRotation(hkRotation const & rotation);
    void setRotation(class hkQuaternion const & rotation);
    hkVector4 & getColumn(int index);
    hkVector4 const & getColumn(int column) const;
    hkTransform & operator=(hkTransform const & other);
    hkVector4 & getTranslation();
    float & operator()(int row, int column);
    float const & operator()(int row, int column) const;
    hkVector4 const & getTranslation() const;
    void setMul(hkTransform const & a, hkTransform const & b);
    void setRows4(hkVector4 const & r0, hkVector4 const & r1, hkVector4 const & r2, hkVector4 const & r3);
    void get4x4ColumnMajor(float * d) const;
    void setMul(class hkQsTransform const & a, hkTransform const & b);
    class hkBool isOk() const;
    void setMulMulInverse(hkTransform const & a, hkTransform const & b);
    class hkBool isApproximatelyEqual(hkTransform const & t, float epsilon = 1e-3f) const;

    hkRotation m_rotation;
    hkVector4 m_translation;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTRANSFORM_H__

