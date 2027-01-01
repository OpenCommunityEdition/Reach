#pragma once
#ifndef __HKPSIMPLECONSTRAINTUTIL_H__
#define __HKPSIMPLECONSTRAINTUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpBodyVelocity
{
    hkVector4 m_linear;
    hkVector4 m_angular;
};

struct hkpSimpleConstraintInfoInitInput
{
    hkVector4 m_massRelativePos;
    hkMatrix3 m_inertiaInv;
    hkVector4 m_inertiaAndMassInv;
    hkTransform const * m_transform;
};

struct hkpSimpleConstraintInfo
{
    struct BodyInfo
    {
        float getEnergy(hkpBodyVelocity const & velocity) const;

        hkRotation m_jacobianTranspose;
        hkMatrix3 m_invInertiaJacobian;
        hkVector4 m_invInertiaAndMass;
        float m_mass;
        hkTransform const * m_transform;
    };

    float & getMass00();
    float & getInvDetM12();
    float getMass00() const;
    float getInvDetM12() const;

    BodyInfo m_body[2];
    hkRotation m_contactBasis;
    hkMatrix3 m_invMass;
    hkMatrix3 m_mass;
};

struct hkpSimpleConstraintUtilCollideParams
{
    float m_friction;
    float m_restitution;
    float m_maxImpulse;
    float m_externalSeparatingVelocity;
    float m_extraSeparatingVelocity;
    float m_extraSlope;
    hkBool m_contactImpulseLimitBreached;
};

/* ---------- prototypes */

namespace hkVector4Util
{
    void rotatePoints(hkMatrix3 const & matrix, hkVector4 const * points, int count, hkVector4 * out);
    void setMul(hkMatrix3 const & aTb, hkMatrix3 const & bTc, hkMatrix3 & aTcOut);
    void transpose(hkMatrix3 & matrix);
    void add(hkMatrix3 & matrix, hkMatrix3 const & other);
    void invertSymmetric(hkMatrix3 const & matrix, float epsilon, hkMatrix3 & result);
}

namespace hkMath
{
    float sqrt(float value);
}

hkSimdReal const operator/(hkSimdReal a, hkSimdReal b);
void hkSimdReal_setMax(hkSimdReal const & a, hkSimdReal const & b, hkSimdReal & output);

extern "C" void hkpProcessFlyingColors(hkBool & validated);
extern "C" void hkSimpleConstraintUtil_InitInfo(hkpSimpleConstraintInfoInitInput const & a,
    hkpSimpleConstraintInfoInitInput const & b, hkMatrix3 const & basis, hkpSimpleConstraintInfo & info);
extern "C" void hkSimpleConstraintUtil_applyImpulse(hkpSimpleConstraintInfo const & info,
    hkVector4 const & impulse, hkpBodyVelocity & a, hkpBodyVelocity & b);
extern "C" void hkSimpleConstraintUtil_getPointVelocity(hkpSimpleConstraintInfo const & info,
    hkpBodyVelocity const & a, hkpBodyVelocity const & b, hkVector4 & velocity);
extern "C" float hkSimpleConstraintUtil_Collide(hkpSimpleConstraintInfo const & info,
    hkpSimpleConstraintUtilCollideParams & input, hkpBodyVelocity & a, hkpBodyVelocity & b);

/* ---------- globals */

extern __vector4 const hkQuadReal1111;
extern __vector4 const hkQuadRealEps;

/* ---------- public code */

#endif // __HKPSIMPLECONSTRAINTUTIL_H__

