#pragma once
#ifndef __HKPSIMPLECONSTRAINTCONTACTMGR_H__
#define __HKPSIMPLECONSTRAINTCONTACTMGR_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpcollide/hkpContactMgrFactory.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpdynamics/hkpContinuousSimulation.h"

/* ---------- constants */

/* ---------- definitions */

#ifdef HK_LIBRARY_BUILD
class hkpWorld;
class hkpRigidBody;

void hkFireContactPointAddedCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactPointAddedEvent &);
void hkFireContactPointRemovedCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactPointRemovedEvent &);
void hkFireContactProcessCallback(hkpWorld *, hkpEntity *, hkpEntity *, hkpContactProcessEvent &);

class hkpSimpleConstraintContactMgr : public hkpDynamicsContactMgr
{
public:
    hkpSimpleConstraintContactMgr(hkpWorld * world, hkpRigidBody * bodyA, hkpRigidBody * bodyB);
    virtual ~hkpSimpleConstraintContactMgr();
    static hkClass const & staticClass();

    virtual unsigned short addContactPointImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionOutput & output, hkpGskCache const * cache, hkContactPoint & point);
    virtual hkResult reserveContactPointsImpl(int count);
    virtual void removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner);
    virtual void processContactImpl(hkpCollidable const & a, hkpCollidable const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionData & data);
    virtual ToiAccept addToiImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionOutput & output, float time, hkContactPoint & point, hkpGskCache const * cache, float & projectedVelocity,
        hkpContactPointProperties & properties);
    virtual void removeToiImpl(hkpConstraintOwner & owner, hkpContactPointProperties & properties);
    virtual void cleanup();
    virtual hkpContactPointProperties * getContactPointProperties(unsigned short id);
    virtual hkContactPoint * getContactPoint(unsigned short id);
    virtual void getAllContactPointIds(hkArray<unsigned short> & ids) const;
    virtual Type getType() const;
    virtual void toiCollisionResponseBeginCallback(hkContactPoint const & point, hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
        hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
    virtual void toiCollisionResponseEndCallback(hkContactPoint const & point, float impulse, hkpSimpleConstraintInfoInitInput & a,
        hkpBodyVelocity & va, hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
    virtual hkpConstraintInstance * getConstraintInstance();
    virtual void fireCallbacksForEarliestToi(hkpToiEvent & toi, float & rotateNormal);
    virtual void confirmToi(hkpToiEvent & toi, float rotateNormal, hkArray<hkpEntity *> & outEntities);

    hkpSimpleContactConstraintAtom * getAtom();

    class Factory : public hkpContactMgrFactory
    {
    public:
        explicit Factory(hkpWorld * world);
        virtual hkpContactMgr * createContactMgr(hkpCollidable const & a, hkpCollidable const & b, hkpCollisionInput const & input);
        hkpWorld * m_world;
    };

    hkpWorld * m_world;
    hkUint16 m_reservedContactPoints;
    hkUint16 m_contactPointCallbackDelay;
    hkpSimpleContactConstraintData m_contactConstraintData;
    hkpConstraintInstance m_constraint;
    hkUint32 m_pad[1];

protected:
    virtual hkClass const * getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    hkpRigidBody * setContactPointProperties(hkpCdBody const & a, hkpCdBody const & b, int maxNumExtraDataInEvent,
        hkpContactPointProperties * properties);
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECONSTRAINTCONTACTMGR_H__

