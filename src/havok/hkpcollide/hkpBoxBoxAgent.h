#pragma once
#ifndef __HKPBOXBOXAGENT_H__
#define __HKPBOXBOXAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpBoxBoxManifold.h"

class hkpCollisionDispatcher;

class hkpBoxBoxAgent
    : public hkpIterativeLinearCastAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs &);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);

protected:
    explicit hkpBoxBoxAgent(hkpContactMgr *);
    static hkpCollisionAgent * createBoxBoxAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkBool m_attemptToFindAllEdges;
    hkpBoxBoxManifold m_manifold;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXBOXAGENT_H__

