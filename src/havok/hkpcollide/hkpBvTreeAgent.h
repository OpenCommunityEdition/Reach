#pragma once
#ifndef __HKPBVTREEAGENT_H__
#define __HKPBVTREEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionAgent.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkTransform;
class hkVector4;
class hkAabb;

class hkpCollisionDispatcher;

class hkpBvTreeAgent
    : public hkpCollisionAgent
{
public:
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &);

    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    static hkResult calcAabbAndQueryTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & bTa,
        hkVector4 const & tim, hkpProcessCollisionInput const & input, hkAabb * cachedAabb, hkArray<unsigned int> & hits);

    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT_H__

