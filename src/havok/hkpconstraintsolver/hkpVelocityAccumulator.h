#pragma once

/* ---------- definitions */

#include "havok/hkbase/hkRotation.h"

class hkpVelocityAccumulator
{
public:
    hkVector4 const & getCenterOfMassInWorld() const;
    hkVector4 const & getScratch0() const;
    hkVector4 const & getScratch1() const;
    void setFixed();
    hkVector4 & getCenterOfMassInWorld();
    hkRotation & getCoreFromWorldMatrix();
    hkRotation const & getCoreFromWorldMatrix() const;
    hkpVelocityAccumulator();
    hkpVelocityAccumulator(hkpVelocityAccumulator const & other);
    hkpVelocityAccumulator & operator=(hkpVelocityAccumulator const & other);
    hkVector4 const & getSumAngularVel() const;
    hkVector4 & getSumAngularVel();
    hkVector4 const & getSumLinearVel() const;
    hkVector4 & getSumLinearVel();

    enum hkpAccumulatorType
    {
        HK_RIGID_BODY = 0,
        HK_KEYFRAMED_RIGID_BODY = 1,
        HK_NO_GRAVITY_RIGID_BODY = 2
    };

    hkEnum<hkpAccumulatorType, unsigned char> m_type;
    int m_deactivationClass;
    float m_gravityFactor;
    hkVector4 m_linearVel;
    hkVector4 m_angularVel;
    hkVector4 m_invMasses;
    hkVector4 m_scratch0;
    hkRotation m_coreFromWorldMatrix;
};
