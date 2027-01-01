#pragma once
#ifndef __HKPSPHERECAPSULEAGENT_H__
#define __HKPSPHERECAPSULEAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkpCollisionDispatcher;

class hkpSphereCapsuleAgent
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
    hkpSphereCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr * manager);
    static hkpCollisionAgent * createSphereCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkpCollisionAgent * createCapsuleSphereAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);

    enum ClosestPointResult
    {
        POINT_MISS,
        POINT_HIT
    };

    static ClosestPointResult getClosestPoint(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, class hkContactPoint &);

private:
    static ClosestPointResult getClosestPointInl(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkContactPoint &);

    unsigned short m_contactPointId;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPHERECAPSULEAGENT_H__

