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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXBOXCOLLISIONDETECTION_H__

