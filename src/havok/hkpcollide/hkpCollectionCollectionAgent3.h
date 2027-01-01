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
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLECTIONCOLLECTIONAGENT3_H__

