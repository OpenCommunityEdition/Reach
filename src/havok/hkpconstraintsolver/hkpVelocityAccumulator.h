#pragma once

/* ---------- definitions */

#include "havok/hkbase/hkRotation.h"

class hkpVelocityAccumulator
{
public:
    hkVector4 const & getCenterOfMassInWorld() const;
    hkVector4 & getCenterOfMassInWorld();
    hkRotation & getCoreFromWorldMatrix();

    hkUint8 m_type;
    hkUint8 m_context;
    hkUint16 m_deactivationClass;
    float m_gravityFactor;
    hkVector4 m_linearVel;
    hkVector4 m_angularVel;
    hkVector4 m_invMasses;
};
