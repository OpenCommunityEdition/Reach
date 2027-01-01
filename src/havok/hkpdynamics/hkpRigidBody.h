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
    void setPosition(hkVector4 const & position);
    void getInertiaInvLocal(class hkMatrix3 & inertia) const;
    hkpMotion::MotionType getMotionType() const;
    hkVector4 const & getAngularVelocity() const;
    void getInertiaLocal(class hkMatrix3 & inertia) const;
    void applyTorque(float deltaTime, hkVector4 const & torque);
    void getPointVelocity(hkVector4 const & point, hkVector4 & velocity) const;
    void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point);
    class hkQuaternion const & getRotation() const;
    void applyAngularImpulse(hkVector4 const & impulse);
    void setTransform(hkTransform const & transform);
    void approxTransformAt(float time, hkTransform & transform) const;
    class hkpMotion * getRigidMotion() const;
    class hkVector4 const & getLinearVelocity() const;
    void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    explicit hkpRigidBody(hkFinishLoadedObjectFlag flag) : hkpEntity(flag) {}
    static hkClass const & staticClass();
    virtual hkWorldOperation::Result setShape(hkpShape const * shape);
    virtual hkpRigidBody * clone() const;
    void setMassInv(float massInv);
    hkVector4 const & getPosition() const;
    void applyLinearImpulse(hkVector4 const & imp);
    void setLinearVelocity(hkVector4 const & velocity);
    void setAngularVelocity(hkVector4 const & velocity);
    void setQualityType(enum hkpCollidableQualityType quality);
    float getMass() const;
    float getMassInv() const;
    class hkVector4 const & getCenterOfMassLocal() const;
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

