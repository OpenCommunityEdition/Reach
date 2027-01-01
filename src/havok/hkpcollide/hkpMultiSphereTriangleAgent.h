#pragma once
#ifndef __HKPMULTISPHERETRIANGLEAGENT_H__
#define __HKPMULTISPHERETRIANGLEAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

class hkpCollisionDispatcher;

class hkpMultiSphereTriangleAgent
    : public hkpIterativeLinearCastAgent
{
public:
    static void staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    static void staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output);
    virtual void cleanup(hkpConstraintOwner & owner);

protected:
    hkpMultiSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createMultiSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createTriangleMultiSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);


    hkpCollideTriangleUtil::ClosestPointTriangleCache m_cache;
    unsigned short m_contactPointIds[8];

public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMULTISPHERETRIANGLEAGENT_H__

