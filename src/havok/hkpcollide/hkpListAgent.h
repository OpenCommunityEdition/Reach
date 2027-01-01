#pragma once
#ifndef __HKPLISTAGENT_H__
#define __HKPLISTAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"

#include "havok/hkpcollide/hkpAgent1nMachine.h"

class hkpCollisionDispatcher;

class hkpListAgent
    : public hkpCollisionAgent
{
public:
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs);
    static void initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs & funcs);
    static hkpCollisionAgent * createListAAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createListBAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    hkpListAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void invalidateTim(hkpCollisionInput const & input);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);
    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output);
    virtual void updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    static void staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    static void staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    static void staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);

    hkpCollisionDispatcher * m_dispatcher;
    hkpAgent1nTrack m_track;

    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLISTAGENT_H__

