#pragma once
#ifndef __HKPLISTAGENT3_H__
#define __HKPLISTAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

namespace hkListAgent3
{
    void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs);
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
    void * create(hkpAgent3Input const & input, hkpAgentEntry *, void * agentData);
    void destroy(hkpAgentEntry *, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * agentData, hkVector4 *, hkpProcessCollisionOutput & output);
    void updateFilter(hkpAgentEntry *, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void calcStatistics(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector);
    void invalidateTim(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input);
    void warpTime(hkpAgentEntry *, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLISTAGENT3_H__

