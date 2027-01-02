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

    static hkBool getUseAabbCaching();
    static void setUseAabbCaching(hkBool useIt);
    static hkBool m_useFastUpdate;

    struct hkpBvAgentEntryInfo
    {
        unsigned int m_key;
        int m_userInfo;
        hkpCollisionAgent * m_collisionAgent;

        unsigned int & getKey() { return m_key; }
        void setKey(unsigned int & key) { m_key = key; }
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
    static hkpCollisionAgent * defaultAgentCreate(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & env, hkpContactMgr * mgr);
    void prepareCollisionPartners(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & constraintOwner);
    void prepareCollisionPartnersProcess(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpConstraintOwner & constraintOwner);
    static void calcAabbLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkAabb & aabbOut);
    static void staticCalcAabb(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkAabb & aabbOut);
    static hkpCollisionAgent * createBvTreeShapeAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createShapeBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);
    static hkpCollisionAgent * createBvBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr);

    hkArray<hkpBvAgentEntryInfo> m_collisionPartners;
    hkAabb m_cachedAabb;

    static hkBool m_useAabbCaching;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT_H__

