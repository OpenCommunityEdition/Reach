#pragma once
#ifndef __HKPCOLLISIONAGENT_H__
#define __HKPCOLLISIONAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkpCdBody;
class hkpCdPointCollector;
class hkpCdBodyPairCollector;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpCollisionAgent : public hkReferencedObject
{
public:
    static void * operator new(unsigned int size);

    static void operator delete(void * p);

    virtual void getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &) = 0;
    virtual void getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &) = 0;
    virtual void linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *) = 0;
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &) = 0;
    virtual void cleanup(hkpConstraintOwner &) = 0;
    virtual void updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &);
    virtual void invalidateTim(hkpCollisionInput const &);
    virtual void warpTime(float oldTime, float newTime, hkpCollisionInput const & input);
    virtual void removePoint(unsigned short id);
    virtual void commitPotential(unsigned short id);
    virtual void createZombie(unsigned short id);

protected:
    explicit hkpCollisionAgent(hkpContactMgr * contactMgr);
    virtual ~hkpCollisionAgent();

    hkpContactMgr * m_contactMgr;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONAGENT_H__

