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
    hkBool isOk() const;
    float getReal() const;

    void set(class hkRotation const & rotation);
    void setAndNormalize(class hkRotation const & rotation);
    void setSlerp(hkQuaternion const & q0, hkQuaternion const & q1, float t);
    void removeAxisComponent(hkVector4 const & axis);
    void decomposeRestAxis(hkVector4 const & axis, hkQuaternion & restOut, float & angleOut) const;
    void setMulInverse(hkQuaternion const & a, hkQuaternion const & b);
    inline void setInverseMul(hkQuaternion const & a, hkQuaternion const & b);
    float getAngle() const;
    hkBool hasValidAxis() const;
    void getAxis(hkVector4 & axis) const;
    hkQuaternion(hkVector4 const & axis, float angle);
    hkQuaternion(float x, float y, float z, float w);
    hkQuaternion();
    explicit hkQuaternion(class hkRotation const & rotation);
    static hkQuaternion const & getIdentity();
    void operator=(hkQuaternion const & other);
    hkVector4 m_vec;

protected:
    void setFlippedRotation(hkVector4 const & from);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#include "havok/hkbase/hkMathTypes.h"

inline void hkQuaternion::setInverseMul(hkQuaternion const & q0, hkQuaternion const & q1)
{
    hkVector4 vec;
    vec.setCross(q1.getImag(), q0.getImag());
    vec.addMul4(q0.m_vec.getSimdAt(3), q1.getImag());
    vec.subMul4(q1.m_vec.getSimdAt(3), q0.getImag());
    hkVector4 w;
    w.setAll(q0.m_vec.dot4(q1.m_vec));
    m_vec.setXYZW(vec, w);
}

#endif // __HKQUATERNION_H__

