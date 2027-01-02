#pragma once
#ifndef __HKPCAPSULETRIANGLEAGENT3_H__
#define __HKPCAPSULETRIANGLEAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

struct hkpCapsuleTriangleCache3
{
    unsigned short m_contactPointIds[3];
    hkpCollideTriangleUtil::PointTriangleDistanceCache m_cache;
};

class hkpCollisionDispatcher;
class hkpContactMgr;
class hkpConstraintOwner;
class hkVector4;
struct hkpAgent3Input;
struct hkpAgent3ProcessInput;
struct hkpAgentEntry;
struct hkpProcessCollisionOutput;

namespace hkCapsuleTriangleAgent3
{
    void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * freeMemory);
    void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & result);
    void sepNormal(hkpAgent3Input const & input, hkpAgentEntry * entry, void * agentData, hkVector4 & separatingNormalOut);
    void * cleanup(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner);
    void removePoint(hkpAgentEntry * entry, void * agentData, unsigned short idToRemove);
    void commitPotential(hkpAgentEntry * entry, void * agentData, unsigned short idToCommit);
    void createZombie(hkpAgentEntry * entry, void * agentData, unsigned short idToConvert);
    void destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner, hkpCollisionDispatcher * dispatcher);
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCAPSULETRIANGLEAGENT3_H__

