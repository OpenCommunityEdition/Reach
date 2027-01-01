#pragma once
#ifndef __HKPBVTREEAGENT_H__
#define __HKPBVTREEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionAgent.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"

class hkTransform;
class hkVector4;
class hkAabb;

class hkpCollisionDispatcher;

class hkpBvTreeAgent
    : public hkpCollisionAgent
{
public:
    explicit hkpBvTreeAgent(hkpContactMgr * manager);

    struct hkpBvAgentEntryInfo
    {
        unsigned int m_key;
        int m_userInfo;
        hkpCollisionAgent * m_collisionAgent;
    };

    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &);
    virtual void invalidateTim(hkpCollisionInput const &);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);

    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    static hkResult calcAabbAndQueryTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & bTa,
        hkVector4 const & tim, hkpProcessCollisionInput const & input, hkAabb * cachedAabb, hkArray<unsigned int> & hits);

    static void registerAgent(hkpCollisionDispatcher * dispatcher);

protected:
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual ~hkpBvTreeAgent();
    static hkpCollisionAgent * createBvTreeShapeAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createShapeBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    hkArray<hkpBvAgentEntryInfo> m_collisionPartners;
    hkAabb m_cachedAabb;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT_H__

