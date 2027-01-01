#pragma once
#ifndef __HKPRIGIDBODY_H__
#define __HKPRIGIDBODY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpEntity.h"

class hkpCollidable;
class hkpRigidBodyCinfo;

class hkpRigidBody : public hkpEntity
{
public:
    float getMass() const;
    class hkVector4 const & getCenterOfMassInWorld() const;
    class hkTransform const & getTransform() const;
    explicit hkpRigidBody(hkpRigidBodyCinfo const & info);
    virtual ~hkpRigidBody();
    class hkMotionState * getMotionState();
};

hkpRigidBody * hkGetRigidBody(hkpCollidable const * collidable);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODY_H__

