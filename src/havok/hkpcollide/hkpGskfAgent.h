#pragma once
#ifndef __HKPGSKFAGENT_H__
#define __HKPGSKFAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpGskBaseAgent.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"

class hkpGskfAgent : public hkpGskBaseAgent
{
public:
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static hkpCollisionAgent * createGskfAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void removePoint(unsigned short id);
    virtual void commitPotential(unsigned short id);
    virtual void createZombie(unsigned short id);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);

protected:
    virtual ~hkpGskfAgent() {}
    hkpGskfAgent(hkpCdBody const &, hkpCdBody const &, hkpContactMgr *);
    void processCollisionNoTim(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);

    hkpGskManifold m_manifold;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKFAGENT_H__

