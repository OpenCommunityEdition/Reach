#pragma once
#ifndef __HKPCONVEXLISTAGENT3_INTERNAL_H__
#define __HKPCONVEXLISTAGENT3_INTERNAL_H__

#ifdef HK_CONVEX_LIST_AGENT3_INTERNAL

#include "havok/hkpcollide/hkpConvexListAgent3.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpinternal/hkpGskCache.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"

struct hkPredGskAgent3Data
{
    hkpGskCache m_cache;
    hkpGskManifold m_manifold;
};

struct hkConvexListAgent3Data
{
    static void * operator new(unsigned int n, void * storage);
    hkConvexListAgent3Data();

    unsigned short m_streamCounter;
    hkpAgent1nTrack m_track;
};

namespace hkPredGskAgent3
{
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output);
}

namespace hkConvexListAgent3
{
    enum { FLAG_PROCESS_FUNCTION_CALLED = 0x40 };

    void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs);
    hkpAgent1nTrack * getAgent1nTrack(hkpAgentEntry const * entry, void * agentData);
    hkpAgent1nTrack const * getAgent1nTrack(hkpAgentEntry const * entry, void const * agentData);
    void updateFilter(hkpAgentEntry * entry, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void calcStatistics(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector);
    void invalidateTim(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input);
    void warpTime(hkpAgentEntry * entry, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input);
    void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * freeMemory);
    void destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher);
    void sepNormal(hkpAgent3Input const & input, hkpAgentEntry * entry, void * agentData, hkVector4 & separatingNormalOut);
    void * cleanup(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void removePoint(hkpAgentEntry * entry, void * agentData, unsigned short idToRemove);
    void commitPotential(hkpAgentEntry * entry, void * agentData, unsigned short idToCommit);
    void createZombie(hkpAgentEntry * entry, void * agentData, unsigned short idToConvert);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output);

    hkConvexListAgent3Data * getConvexListaData(hkpAgentEntry const * entry, void * data);
    hkPredGskAgent3Data * getPredGskData(hkpAgentEntry const * entry, void * data);
    void switchToStreamMode(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkpProcessCollisionOutput & output);
    void switchToGskMode(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkpProcessCollisionOutput & output);
    int isInGskMode(void const * data);
}

#endif // HK_CONVEX_LIST_AGENT3_INTERNAL

#endif // __HKPCONVEXLISTAGENT3_INTERNAL_H__
