#pragma once
#ifndef __HKPBVAGENT_H__
#define __HKPBVAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"

class hkpCollisionDispatcher;

class hkpBvAgent
    : public hkpCollisionAgent
{
public:
    static void staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    static void staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    static void staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output);
    virtual void updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner);
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void invalidateTim(hkpCollisionInput const & input);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);
    virtual void removePoint(unsigned short id);
    virtual void commitPotential(unsigned short id);
    virtual void createZombie(unsigned short id);

protected:
    hkpBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    virtual ~hkpBvAgent();
    static hkpCollisionAgent * createBvShapeAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createShapeBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    hkpCollisionAgent * m_bvAgent;
    hkpCollisionAgent * m_childAgent;

public:

    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVAGENT_H__

