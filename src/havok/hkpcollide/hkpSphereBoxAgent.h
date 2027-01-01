#pragma once
#ifndef __HKPSPHEREBOXAGENT_H__
#define __HKPSPHEREBOXAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkpCollisionDispatcher;

class hkpSphereBoxAgent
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
    hkpSphereBoxAgent(hkpContactMgr * manager);
    static hkpCollisionAgent * createSphereBoxAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkpCollisionAgent * createBoxSphereAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);

private:
    static hkBool getClosestPoint(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, class hkContactPoint &);

    unsigned short m_contactPointId;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPHEREBOXAGENT_H__

