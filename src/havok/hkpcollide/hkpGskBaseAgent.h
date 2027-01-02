#pragma once
#ifndef __HKPGSKBASEAGENT_H__
#define __HKPGSKBASEAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpIterativeLinearCastAgent.h"
#include "havok/hkpinternal/hkpGskCache.h"

class hkpGsk;
struct hkpExtendedGskOut;

class hkpGskBaseAgent : public hkpIterativeLinearCastAgent
{
public:
    hkpGskBaseAgent(hkpCdBody const &, hkpCdBody const &, hkpContactMgr *);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);

protected:
    hkBool _getClosestPoint(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpExtendedGskOut &);
    static void calcSeparatingNormal(hkpCdBody const &, hkpCdBody const &, float, hkpGsk &, hkVector4 &);
    hkBool getClosestPoint(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpExtendedGskOut &);
    static hkBool staticGetClosestPoint(hkpCdBody const &, hkpCdBody const &, hkTransform const &, hkpCollisionInput const &, hkpGskCache &, hkpExtendedGskOut &);
    virtual ~hkpGskBaseAgent() {}
    virtual void invalidateTim(hkpCollisionInput const &);
    virtual void warpTime(float, float, hkpCollisionInput const &);

    hkpGskCache m_cache;
    float m_timeOfSeparatingNormal;
    float m_allowedPenetration;
    hkVector4 m_separatingNormal;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKBASEAGENT_H__

