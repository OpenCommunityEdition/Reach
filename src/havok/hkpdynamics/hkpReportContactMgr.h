#pragma once
#ifndef __HKPREPORTCONTACTMGR_H__
#define __HKPREPORTCONTACTMGR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpContinuousSimulation.h"

struct hkpCollisionInput;
class hkpWorld;

#ifndef __HKPCONTACTMGRFACTORY_DEFINED__
#define __HKPCONTACTMGRFACTORY_DEFINED__
class hkpContactMgrFactory : public hkReferencedObject
{
public:
    hkpContactMgrFactory();
    virtual ~hkpContactMgrFactory();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    static void operator delete(void * p);
    virtual hkpContactMgr * createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &) = 0;
};
#endif

class hkpReportContactMgr : public hkpDynamicsContactMgr
{
public:
    hkpReportContactMgr(hkpWorld * world, hkpRigidBody * a, hkpRigidBody * b);
    virtual ~hkpReportContactMgr();

    virtual unsigned short addContactPointImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &,
        hkpProcessCollisionOutput &, hkpGskCache const *, hkContactPoint &);
    virtual hkResult reserveContactPointsImpl(int count);
    virtual void removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner);
    virtual void processContactImpl(hkpCollidable const &, hkpCollidable const &, hkpProcessCollisionInput const &,
        hkpProcessCollisionData &);
    virtual ToiAccept addToiImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &,
        float, hkContactPoint &, hkpGskCache const *, float &, hkpContactPointProperties &);
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &);
    virtual void cleanup();
    virtual Type getType() const;
    virtual void confirmToi(hkpToiEvent &, float, hkArray<hkpEntity *> &);

    class Factory : public hkpContactMgrFactory
    {
    public:
        explicit Factory(hkpWorld * world);
        virtual hkpContactMgr * createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &);
        hkpWorld * m_world;
    };

    hkpWorld * m_world;
    hkpRigidBody * m_bodyA;
    hkpRigidBody * m_bodyB;
    unsigned short m_contactPointCallbackDelay;
};

void hkFireContactPointAddedCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactPointAddedEvent &);
void hkFireContactPointRemovedCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactPointRemovedEvent &);
void hkFireContactProcessCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactProcessEvent &);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPREPORTCONTACTMGR_H__

