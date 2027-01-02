#pragma once
#ifndef __HKPBOXBOXCOLLISIONDETECTION_H__
#define __HKPBOXBOXCOLLISIONDETECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkpcollide/hkpBoxBoxManifold.h"

class hkContactPoint;
class hkpContactMgr;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpBoxBoxCollisionDetection
{
public:
    hkpBoxBoxCollisionDetection(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const *, hkpContactMgr *,
        hkpProcessCollisionOutput *, hkTransform const &, hkTransform const &, hkVector4 const &, hkTransform const &, hkVector4 const &, float);
    void calcManifold(hkpBoxBoxManifold &) const;
    hkBool calculateClosestPoint(hkContactPoint &) const;
    hkResult checkIntersection(hkVector4 const &) const;
    hkBool getPenetrations();

protected:
    void initWorkVariables() const;

    hkpCdBody const & m_bodyA;
    hkpCdBody const & m_bodyB;
    hkpProcessCollisionInput const * m_input;
    hkpContactMgr * m_contactMgr;
    hkpProcessCollisionOutput * m_output;
    hkTransform const & m_transformA;
    hkTransform const & m_transformB;
    hkTransform m_aTb;
    hkVector4 m_halfExtentsA;
    hkVector4 m_halfExtentsB;
    hkVector4 m_tolerance;
    hkVector4 m_halfExtentsAWithTolerance;
    hkVector4 m_halfExtentsBWithTolerance;
    float m_contactTolerance;
    float m_edgeTolerance;
    mutable hkVector4 m_translationA;
    mutable hkVector4 m_translationB;
    mutable hkVector4 m_faceSeparations[2];
    mutable hkVector4 m_edgeSeparations[3];
};

inline hkpBoxBoxCollisionDetection::hkpBoxBoxCollisionDetection(
    hkpCdBody const & bodyA,
    hkpCdBody const & bodyB,
    hkpProcessCollisionInput const * input,
    hkpContactMgr * mgr,
    hkpProcessCollisionOutput * output,
    hkTransform const & aTb,
    hkTransform const & transformA,
    hkVector4 const & halfExtentsA,
    hkTransform const & transformB,
    hkVector4 const & halfExtentsB,
    float tolerance)
    : m_bodyA(bodyA)
    , m_bodyB(bodyB)
    , m_input(input)
    , m_contactMgr(mgr)
    , m_output(output)
    , m_transformA(transformA)
    , m_transformB(transformB)
    , m_aTb(aTb)
{
    reinterpret_cast<__vector4 &>(m_halfExtentsA) = reinterpret_cast<__vector4 const &>(halfExtentsA);
    reinterpret_cast<__vector4 &>(m_halfExtentsB) = reinterpret_cast<__vector4 const &>(halfExtentsB);
    m_contactTolerance = tolerance;
    m_edgeTolerance = 0.01f;
    m_tolerance.setAll3(tolerance);
    m_halfExtentsAWithTolerance.setAdd4(m_tolerance, m_halfExtentsA);
    m_halfExtentsBWithTolerance.setAdd4(m_tolerance, m_halfExtentsB);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXBOXCOLLISIONDETECTION_H__

