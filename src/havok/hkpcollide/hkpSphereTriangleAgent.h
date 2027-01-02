#pragma once
#ifndef __HKPSPHERETRIANGLEAGENT_H__
#define __HKPSPHERETRIANGLEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

class hkContactPoint;
class hkpCollisionDispatcher;
struct hkpFeatureOutput;

class hkpSphereTriangleAgent : public hkpIterativeLinearCastAgent
{
public:
    enum ClosestPointResult
    {
        ST_CP_MISS,
        ST_CP_FACE,
        ST_CP_EDGE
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
    virtual void cleanup(hkpConstraintOwner & info);

    static ClosestPointResult getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::ClosestPointTriangleCache & cache, hkContactPoint & cpoint);
    static ClosestPointResult getClosestPointInl(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::ClosestPointTriangleCache & cache, hkContactPoint & cpoint, hkpFeatureOutput * featureOutput = HK_NULL);

protected:
    hkpSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    static hkpCollisionAgent * createSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createTriangleSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

public:
    unsigned short m_contactPointId;
    hkpCollideTriangleUtil::ClosestPointTriangleCache m_closestPointTriangleCache;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPHERETRIANGLEAGENT_H__
