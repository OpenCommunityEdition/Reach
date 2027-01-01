#pragma once
#ifndef __HKPAGENT3BRIDGE_H__
#define __HKPAGENT3BRIDGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkbase/hkStatisticsCollector.h"

namespace hkAgent3Bridge
{
    int registerAgent3(hkpCollisionDispatcher * dispatcher);
    hkpCollisionAgent * & getChildAgent(void * data);
    void * getAgentDataEnd(void * data);
    void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * data, hkVector4 *, hkpProcessCollisionOutput & output);
    void destroy(hkpAgentEntry *, void * data, hkpContactMgr *, hkpConstraintOwner & owner, hkpCollisionDispatcher *);
    void updateFilter(hkpAgentEntry *, void * data, hkpCdBody const & a, hkpCdBody const & b,
        hkpCollisionInput const & input, hkpContactMgr *, hkpConstraintOwner & owner);
    void invalidateTim(hkpAgentEntry *, void * data, hkpCollisionInput const & input);
    void warpTime(hkpAgentEntry *, void * data, float oldTime, float newTime, hkpCollisionInput const & input);
    void removePoint(hkpAgentEntry *, void * data, unsigned short id);
    void commitPotential(hkpAgentEntry *, void * data, unsigned short id);
    void createZombie(hkpAgentEntry *, void * data, unsigned short id);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENT3BRIDGE_H__

