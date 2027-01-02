#pragma once
#ifndef __HKPBVTREEAGENT3_H__
#define __HKPBVTREEAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeContainer.h"

#include "havok/hkpcollide/hkpAgent1nMachine.h"

class hkpShapeCollection;
class hkAabb;

class hkpCdBody;
namespace hkBvTreeAgent3
{
    void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs);
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * agentData, hkVector4 *, hkpProcessCollisionOutput & output);
    void updateFilter(hkpAgentEntry *, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void calcStatistics(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector);
    void invalidateTim(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input);
    void warpTime(hkpAgentEntry *, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input);
    int calcAabbAndQueryTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & bTa,
        hkVector4 const & linearTimInfo, hkpProcessCollisionInput const & input, hkAabb * cachedAabb,
        unsigned int * hitList, int maxHits);
    hkpShapeCollection const * getShapeCollectionIfBvTreeSupportsAabbQueries(hkpCdBody const * body, hkpShapeBuffer & buffer);

    hkpShapeContainer const * getShapeContainerFrom(hkpCdBody const * parent, hkpShapeBuffer & buffer);
}

class hkpCollisionDispatcher;

namespace hkBvTreeAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT3_H__

