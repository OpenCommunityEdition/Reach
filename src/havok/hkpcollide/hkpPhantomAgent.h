#pragma once
#ifndef __HKPPHANTOMAGENT_H__
#define __HKPPHANTOMAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpShapeType.h"

class hkpCollidable;
class hkpPhantomCallbackShape;
class hkpCollisionDispatcher;

class hkpPhantomAgent
    : public hkpCollisionAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    static void staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    virtual void linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);

protected:
    hkpPhantomAgent(hkpCdBody const & a, hkpCdBody const & b, hkpContactMgr * mgr);
    static hkpCollisionAgent * createPhantomAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    static hkpCollisionAgent * createNoPhantomAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);

    hkpCollidable const * m_collidableA;
    hkpCollidable const * m_collidableB;
    hkpPhantomCallbackShape * m_phantomA;
    hkpPhantomCallbackShape * m_phantomB;
    hkpShapeType m_typeA;
    hkpShapeType m_typeB;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOMAGENT_H__

