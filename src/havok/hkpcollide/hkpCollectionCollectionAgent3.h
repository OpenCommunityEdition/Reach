#pragma once
#ifndef __HKPCOLLECTIONCOLLECTIONAGENT3_H__
#define __HKPCOLLECTIONCOLLECTIONAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

namespace hkpCollectionCollectionAgent3
{
    void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output);
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
    void updateFilter(hkpAgentEntry * entry, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner);
    void calcStatistics(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector);
    void invalidateTim(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input);
    void warpTime(hkpAgentEntry * entry, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input);
    extern bool g_agentRegistered;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLECTIONCOLLECTIONAGENT3_H__

