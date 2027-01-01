#pragma once
#ifndef __HKSWEPTTRANSFORM_H__
#define __HKSWEPTTRANSFORM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkQuaternion.h"



class hkSweptTransform
{
public:

    float getInterpolationValueHiAccuracy(float time, float tolerance) const;
    float getInterpolationValue(float time) const;
    float getInvDeltaTime() const;
    float getBaseTime() const;
    static hkClass const & staticClass();
    void approxTransformAt(float time, class hkTransform & result) const;
    void _approxTransformAt(float time, class hkTransform & result) const;
    void initSweptTransform(hkVector4 const & position, hkQuaternion const & rotation);

    hkVector4 m_centerOfMass0;
    hkVector4 m_centerOfMass1;
    hkQuaternion m_rotation0;
    hkQuaternion m_rotation1;
    hkVector4 m_centerOfMassLocal;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSWEPTTRANSFORM_H__

