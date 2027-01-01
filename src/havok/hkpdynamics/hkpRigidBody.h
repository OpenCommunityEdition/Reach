#pragma once
#ifndef __HKPRIGIDBODY_H__
#define __HKPRIGIDBODY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpEntity.h"

class hkTransform;
class hkpCollidable;
class hkpRigidBodyCinfo;

class hkpRigidBody : public hkpEntity
{
public:
    void approxTransformAt(float time, hkTransform & transform) const;
    class hkpMotion * getRigidMotion() const;
    class hkVector4 const & getLinearVelocity() const;
    void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    explicit hkpRigidBody(hkFinishLoadedObjectFlag flag) : hkpEntity(flag) {}
    static hkClass const & staticClass();
    virtual hkWorldOperation::Result setShape(hkpShape const * shape);
    virtual hkpRigidBody * clone() const;
    float getMass() const;
    class hkVector4 const & getCenterOfMassInWorld() const;
    class hkTransform const & getTransform() const;
    explicit hkpRigidBody(hkpRigidBodyCinfo const & info);
    virtual ~hkpRigidBody();

protected:
    class hkMotionState * getMotionState();
};

hkpRigidBody * hkGetRigidBody(hkpCollidable const * collidable);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODY_H__

