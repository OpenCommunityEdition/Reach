#pragma once
#ifndef __HKPCAPSULETRIANGLEAGENT_H__
#define __HKPCAPSULETRIANGLEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;
class hkContactPoint;

class hkpCapsuleTriangleAgent
    : public hkpIterativeLinearCastAgent
{
public:
    enum ClosestPointResult
    {
        ST_CP_MISS,
        ST_CP_HIT
    };

    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs & f);
    static void initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs & f);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void registerAgent2(hkpCollisionDispatcher * dispatcher);
    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & result);
    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & pointDetails);
    static void staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    static void staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    virtual void cleanup(hkpConstraintOwner & constraintOwner);
    static ClosestPointResult getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, hkContactPoint & cpoint);

protected:
    hkpCapsuleTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createCapsuleTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createTriangleCapsuleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

private:
    static void getClosestPointsPublic(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, int searchManifold, hkContactPoint * points);
    static void getClosestPointsInl(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, int searchManifold, hkContactPoint * points, hkpFeatureOutput * featureOutput = HK_NULL);
    static ClosestPointResult getClosestPointInternal(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, hkContactPoint & cpoint);

protected:
    unsigned short m_contactPointId[3];
    hkpCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCAPSULETRIANGLEAGENT_H__

