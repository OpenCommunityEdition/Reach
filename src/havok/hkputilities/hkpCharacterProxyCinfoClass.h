#pragma once
#ifndef __HKPCHARACTERPROXYCINFOCLASS_H__
#define __HKPCHARACTERPROXYCINFOCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"

extern hkClass const hkpCharacterProxyCinfoClass;
extern hkTypeInfo const hkpCharacterProxyCinfoTypeInfo;
extern hkClass const hkpShapePhantomClass;

class hkpShapePhantom;

class hkpCharacterProxyCinfo
{
public:
    static hkClass const & staticClass();

    hkVector4 m_position;
    hkVector4 m_velocity;
    float m_dynamicFriction;
    float m_staticFriction;
    float m_keepContactTolerance;
    hkVector4 m_up;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    hkpShapePhantom * m_shapePhantom;
    float m_keepDistance;
    float m_contactAngleSensitivity;
    unsigned int m_userPlanes;
    float m_maxCharacterSpeedForSolver;
    float m_characterStrength;
    float m_characterMass;
    float m_maxSlope;
    float m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    bool m_refreshManifoldInCheckSupport;
};

struct hkpCharacterProxyCinfoDefaultStruct
{
    int offsets[19];
    float contactAngleSensitivity;
    int maxCastIterations;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCHARACTERPROXYCINFOCLASS_H__

