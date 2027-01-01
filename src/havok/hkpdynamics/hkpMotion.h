#pragma once
#ifndef __HKPMOTION_H__
#define __HKPMOTION_H__

/* ---------- headers */

#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMaxSizeMotion;

class hkpMotion : public hkReferencedObject
{
public:
    enum MotionType
    {
        MOTION_INVALID,
        MOTION_DYNAMIC,
        MOTION_SPHERE_INERTIA,
        MOTION_BOX_INERTIA,
        MOTION_KEYFRAMED,
        MOTION_FIXED,
        MOTION_THIN_BOX_INERTIA,
        MOTION_CHARACTER,
        MOTION_MAX_ID
    };

    hkEnum<MotionType, hkUint8> m_type;
    hkUint8 m_deactivationIntegrateCounter;
    hkUint16 m_deactivationNumInactiveFrames[2];
    hkMotionState m_motionState;
    hkVector4 m_inertiaAndMassInv;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_deactivationRefPosition[2];
    unsigned int m_deactivationRefOrientation[2];
    hkpMaxSizeMotion * m_savedMotion;
    hkUint16 m_savedQualityTypeIndex;
    hkUint16 m_gravityFactor;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOTION_H__

