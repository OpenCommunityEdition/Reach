#pragma once
#ifndef __HKPBVTREESTREAMAGENT_H__
#define __HKPBVTREESTREAMAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkbase/hkAabb.h"

class hkpCollisionDispatcher;

class hkpBvTreeStreamAgent
    : public hkpCollisionAgent
{
public:

    static hkpCollisionAgent * createBvTreeShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent * createShapeBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static void registerConvexListAgent(hkpCollisionDispatcher * dispatcher);
    static hkpCollisionAgent * dispatchBvTreeConvexList(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * dispatchConvexListBvTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector);
    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector);
    virtual void linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output);
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void invalidateTim(hkpCollisionInput const & input);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);
    virtual void updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner);

protected:
    hkpBvTreeStreamAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    virtual ~hkpBvTreeStreamAgent();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    hkpCollisionDispatcher * m_dispatcher;
    hkAabb m_cachedAabb;
    hkpAgent1nTrack m_track;

public:

    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void registerMultiRayAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREESTREAMAGENT_H__

