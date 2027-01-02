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
struct hkpProcessCdPoint;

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
    class hkpFeaturePointCache
    {
    public:
        hkVector4 m_vertexA;
        hkVector4 m_vertexB;
        hkVector4 m_edgeNormal;
        float m_sign;
        float m_distance;
        int m_featureA;
        int m_featureB;
    };

    static float const m_manifoldConsistencyCheckAngularCosTolerance;
    static float const m_coplanerAngularCosTolerance;
    static float const m_contactNormalAngularCosTolerance;
    static float const m_edgeEndpointTolerance;
    static int const m_maxFeaturesToReject;

    void initWorkVariables() const;
    void refreshManifold(hkpBoxBoxManifold &) const;
    void removePoint(hkpBoxBoxManifold &, int) const;
    void debugCheckManifold(hkpBoxBoxManifold &, hkpProcessCollisionOutput *) const;
    hkBool queryManifoldNormalConsistency(hkpBoxBoxManifold &) const;
    void checkManifoldNormalConsistency(hkpBoxBoxManifold &) const;
    int findClosestPoint(hkpBoxBoxManifold &, hkpFeatureContactPoint &, hkpFeaturePointCache &) const;
    void findAdditionalManifoldPoints(hkpBoxBoxManifold &, hkpFeatureContactPoint) const;
    void tryToAddPointFaceA(hkpBoxBoxManifold &, hkpFeatureContactPoint, unsigned short, float) const;
    void tryToAddPointFaceB(hkpBoxBoxManifold &, hkpFeatureContactPoint, unsigned short, float) const;
    void tryToAddPointOnEdge(hkpBoxBoxManifold &, int, int, int, int, hkVector4 const &, hkVector4 const &, float) const;
    void addAdditionalEdgeHelper(hkpBoxBoxManifold &, hkpFeatureContactPoint &, float) const;
    void checkCompleteness(hkpBoxBoxManifold &, int, int) const;
    hkResult addPoint(hkpBoxBoxManifold &, hkpFeaturePointCache const &, hkpFeatureContactPoint &) const;
    void calcManifoldNormal(hkVector4 &, hkpFeatureContactPoint const &, hkpFeaturePointCache &, hkBool) const;
    void contactPointFromFeaturePointCache(hkpProcessCdPoint &, hkpFeatureContactPoint const &, hkpFeaturePointCache const &) const;
    void faceAVertexBContactPointFromFeaturePointCache(hkpProcessCdPoint &, hkpFeatureContactPoint const &, hkpFeaturePointCache const &) const;
    void faceBVertexAContactPointFromFeaturePointCache(hkpProcessCdPoint &, hkpFeatureContactPoint const &, hkpFeaturePointCache const &) const;
    void edgeEdgeContactPointFromFeaturePointCache(hkpProcessCdPoint &, hkpFeatureContactPoint const &, hkpFeaturePointCache const &) const;
    void faceAVertexBValidationDataFromFeatureIndex(hkpFeaturePointCache &, int) const;
    void faceBVertexAValidationDataFromFeatureIndex(hkpFeaturePointCache &, int) const;
    void edgeEdgeValidationDataFromFeatureIndex(hkpFeaturePointCache &) const;
    void faceAVertexBValidationDataFromFeatureId(hkpFeaturePointCache &, hkpFeatureContactPoint const &) const;
    void faceBVertexAValidationDataFromFeatureId(hkpFeaturePointCache &, hkpFeatureContactPoint const &) const;
    void edgeEdgeValidationDataFromFeatureId(hkpFeaturePointCache &, hkpFeatureContactPoint const &) const;
    hkBool isValidFaceAVertexB(hkpFeaturePointCache &) const;
    hkBool isValidFaceBVertexA(hkpFeaturePointCache &) const;
    hkBool isValidEdgeEdge(hkpFeaturePointCache &) const;
    void setvdProj(hkRotation const &, int, int, hkVector4 &) const;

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

