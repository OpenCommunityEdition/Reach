#pragma once
#ifndef __HKMOTIONSTATE_H__
#define __HKMOTIONSTATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkSweptTransform.h"
#include "havok/hkbase/hkVector4.h"

class hkQuaternion;
extern hkClass const hkSweptTransformClass;

class hkMotionState
{
public:
    void initMotionState(hkVector4 const & position, hkQuaternion const & rotation);
    hkMotionState(hkMotionState const & other);
    hkMotionState();
    hkTransform & getTransform();
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkTransform m_transform;
    hkSweptTransform m_sweptTransform;
    hkVector4 m_deltaAngle;
    float m_objectRadius;
    float m_linearDamping;
    float m_angularDamping;
    unsigned char m_maxLinearVelocity;
    unsigned char m_maxAngularVelocity;
    unsigned char m_deactivationClass;
    hkSweptTransform const & getSweptTransform() const;
    hkSweptTransform & getSweptTransform();
    hkTransform const & getTransform() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMOTIONSTATE_H__

