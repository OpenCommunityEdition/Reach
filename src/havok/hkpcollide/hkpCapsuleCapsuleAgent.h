#pragma once
#ifndef __HKPCAPSULECAPSULEAGENT_H__
#define __HKPCAPSULECAPSULEAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkpCollisionDispatcher;

class hkpCapsuleCapsuleAgent
    : public hkpIterativeLinearCastAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);

protected:
    hkpCapsuleCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr * manager);
    static hkpCollisionAgent * createCapsuleCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    unsigned short m_contactPointId[3];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCAPSULECAPSULEAGENT_H__

