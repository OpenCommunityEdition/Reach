#pragma once
#ifndef __HKPCONVEXLISTAGENT_H__
#define __HKPCONVEXLISTAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpPredGskfAgent.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"

class hkpCollisionDispatcher;

class hkpConvexListAgent
    : public hkpPredGskfAgent
{
public:
    static hkpCollisionAgent * createConvexConvexListAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkpCollisionAgent * createConvexListConvexAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkpCollisionAgent * createConvexListConvexListAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    static void staticLinearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);

    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &);
    virtual void invalidateTim(hkpCollisionInput const &);
    virtual void warpTime(float, float, hkpCollisionInput const &);
    virtual void removePoint(unsigned short id);
    virtual void commitPotential(unsigned short id);
    virtual void createZombie(unsigned short id);
    virtual void calcContentStatistics(hkStatisticsCollector *, hkClass const *) const;
    static void registerAgent(hkpCollisionDispatcher * dispatcher);

protected:
    virtual ~hkpConvexListAgent() {}
    struct StreamData
    {
        hkpAgent1nTrack m_track;
        float m_distance;
    };

    hkpConvexListAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    void switchToStreamMode(hkpConstraintOwner & owner);
    void switchToGskMode(hkpConstraintOwner & owner);
    StreamData & getStream();
    StreamData const & getStreamConst() const;

    hkpCollisionDispatcher * m_dispatcher;
    hkBool m_inGskMode;
    hkBool m_processCalled;
    short m_streamCounter;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXLISTAGENT_H__

