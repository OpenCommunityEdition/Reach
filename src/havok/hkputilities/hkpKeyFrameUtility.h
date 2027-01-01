#pragma once
#ifndef __HKPKEYFRAMEUTILITY_H__
#define __HKPKEYFRAMEUTILITY_H__

/* ---------- headers */

#include "omaha/physics/havok.h"

/* ---------- constants */

/* ---------- definitions */

class hkpKeyFrameUtility
{
public:
    struct KeyFrameInfo
    {
        hkVector4 m_position;
        hkQuaternion m_rotation;
        hkVector4 m_linearVelocity;
        hkVector4 m_angularVelocity;

        void fastSetUsingPositionOrientationPair(hkVector4 const &, hkQuaternion const &, hkVector4 const &, hkQuaternion const &, float);
        void setUsingPositionOrientationPair(hkVector4 const &, hkQuaternion const &, hkVector4 const &, hkQuaternion const &, float);
    };

    struct AccelerationInfo
    {
        AccelerationInfo();
        hkVector4 m_linearPositionFactor;
        hkVector4 m_angularPositionFactor;
        hkVector4 m_linearVelocityFactor;
        hkVector4 m_angularVelocityFactor;
        float m_maxLinearAcceleration;
        float m_maxAngularAcceleration;
        float m_maxAllowedDistance;
    };

    static void applySoftKeyFrame(KeyFrameInfo const &, AccelerationInfo &, float, float, hkpRigidBody *);
    static void applyHardKeyFrame(hkVector4 const &, hkQuaternion const &, float, hkpRigidBody *);
    static void applyHardKeyFrameAsynchronously(hkVector4 const &, hkQuaternion const &, float, hkpRigidBody *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKEYFRAMEUTILITY_H__

