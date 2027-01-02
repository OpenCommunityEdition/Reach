#pragma once
#ifndef __HKPBOXBOXAGENT3_H__
#define __HKPBOXBOXAGENT3_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;
struct hkpAgent3Input;
struct hkpAgent3ProcessInput;
struct hkpAgentEntry;
class hkpContactMgr;
class hkpConstraintOwner;
class hkVector4;
struct hkpProcessCollisionOutput;

namespace hkBoxBoxAgent3
{
    void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * agentData);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output);
    void * cleanup(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void removePoint(hkpAgentEntry * entry, void * agentData, unsigned short idToRemove);
    void commitPotential(hkpAgentEntry * entry, void * agentData, unsigned short idToCommit);
    void createZombie(hkpAgentEntry * entry, void * agentData, unsigned short idToConvert);
    void destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher);
    void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs);
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXBOXAGENT3_H__

