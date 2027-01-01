#pragma once
#ifndef __HKPBVTREEAGENT_H__
#define __HKPBVTREEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionAgent.h"

/* ---------- constants */

/* ---------- definitions */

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
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT_H__

