#pragma once
#ifndef __HKQUATERNION_H__
#define __HKQUATERNION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

class hkQuaternion
{
public:
    float const & operator()(int index) const;
    void normalize();
    void setIdentity();
    void setAxisAngle(hkVector4 const & axis, float angle);
    void setMul(hkQuaternion const & a, hkQuaternion const & b);
    void setInverse(hkQuaternion const & rotation);
    hkVector4 const & getImag() const;

    void set(class hkRotation const & rotation);
    void setMulInverse(hkQuaternion const & a, hkQuaternion const & b);
    float getAngle() const;
    hkBool hasValidAxis() const;
    void getAxis(hkVector4 & axis) const;
    hkQuaternion(hkVector4 const & axis, float angle);
    hkQuaternion();
    explicit hkQuaternion(class hkRotation const & rotation);
    static hkQuaternion const & getIdentity();
    void operator=(hkQuaternion const & other);
    hkVector4 m_vec;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKQUATERNION_H__

