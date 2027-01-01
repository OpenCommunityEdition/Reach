#pragma once
#ifndef __HKPSPHERESPHEREAGENT_H__
#define __HKPSPHERESPHEREAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkContactPoint;

class hkpCollisionDispatcher;

class hkpSphereSphereAgent
    : public hkpIterativeLinearCastAgent
{
public:
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void registerAgent2(hkpCollisionDispatcher * dispatcher);

    virtual void cleanup(hkpConstraintOwner & owner);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);

protected:
    static hkpCollisionAgent * createSphereSphereAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);

private:
    explicit hkpSphereSphereAgent(hkpContactMgr * manager);
    static hkBool getClosestPoint(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkContactPoint &);
    unsigned short m_contactPointId;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPHERESPHEREAGENT_H__

