#pragma once
#ifndef __HKPSIMPLECONSTRAINTCONTACTMGR_H__
#define __HKPSIMPLECONSTRAINTCONTACTMGR_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"

/* ---------- constants */

/* ---------- definitions */

#ifdef HK_LIBRARY_BUILD
class hkpWorld;
class hkpRigidBody;

class hkpSimpleConstraintContactMgr : public hkpDynamicsContactMgr
{
public:
    hkpSimpleConstraintContactMgr(hkpWorld * world, hkpRigidBody * bodyA, hkpRigidBody * bodyB);
    virtual ~hkpSimpleConstraintContactMgr();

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

    hkpWorld * m_world;
    hkUint16 m_reservedContactPoints;
    hkUint16 m_contactPointCallbackDelay;
    hkpSimpleContactConstraintData m_contactConstraintData;
    hkpConstraintInstance m_constraint;
    hkUint32 m_pad[1];
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECONSTRAINTCONTACTMGR_H__

