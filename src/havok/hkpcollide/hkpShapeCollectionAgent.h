#pragma once
#ifndef __HKPSHAPECOLLECTIONAGENT_H__
#define __HKPSHAPECOLLECTIONAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"

#include "havok/hkbase/hkArrayInline.h"

class hkpCollisionDispatcher;

class hkpShapeCollectionAgent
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
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void invalidateTim(hkpCollisionInput const & input);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);
    virtual void updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner);

    hkpShapeCollectionAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createListAAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createListBAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    static void registerAgent(hkpCollisionDispatcher * dispatcher);

protected:
    struct KeyAgentPair
    {
        unsigned int m_key;
        hkpCollisionAgent * m_agent;
    };

    int getAgentIndex(unsigned int key);
    hkInplaceArray<KeyAgentPair, 4> m_agentArray;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECOLLECTIONAGENT_H__

