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
enum hkpEntityActivation;
enum hkpUpdateCollisionFilterOnEntityMode;

class hkpRigidBody : public hkpEntity
{
public:
    void setPosition(hkVector4 const & position);
    void setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation);
    void getInertiaInvLocal(class hkMatrix3 & inertia) const;
    hkpMotion::MotionType getMotionType() const;
    void setMotionType(hkpMotion::MotionType newState, hkpEntityActivation initialActivationState, hkpUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode);
    static void updateBroadphaseAndResetCollisionInformationOfWarpedBody(hkpEntity * entity);
    hkVector4 const & getAngularVelocity() const;
    void setInertiaLocal(hkMatrix3 const & inertia);
    void getInertiaLocal(class hkMatrix3 & inertia) const;
    void applyTorque(float deltaTime, hkVector4 const & torque);
    void getPointVelocity(hkVector4 const & point, hkVector4 & velocity) const;
    void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point);
    class hkQuaternion const & getRotation() const;
    void applyAngularImpulse(hkVector4 const & impulse);
    void setTransform(hkTransform const & transform);
    void approxTransformAt(float time, hkTransform & transform) const;
    class hkpMotion * getStoredDynamicMotion();
    class hkpMotion * getRigidMotion() const;
    class hkVector4 const & getLinearVelocity() const;
    void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    explicit hkpRigidBody(hkFinishLoadedObjectFlag flag) : hkpEntity(flag) {}
    static hkClass const & staticClass();
    static void createDynamicRigidMotion(hkpMotion::MotionType type, hkVector4 const & position, hkQuaternion const & rotation, float mass, hkMatrix3 const & inertiaLocal, hkVector4 const & centerOfMassLocal, float linearDamping, float angularDamping, hkpMaxSizeMotion * storage);
    virtual hkWorldOperation::Result setShape(hkpShape const * shape);
    virtual hkpRigidBody * clone() const;
    void setMassInv(float massInv);
    hkVector4 const & getPosition() const;
    void applyLinearImpulse(hkVector4 const & imp);
    void applyForce(float deltaTime, hkVector4 const & force);
    void setLinearVelocity(hkVector4 const & velocity);
    void setAngularVelocity(hkVector4 const & velocity);
    void setQualityType(enum hkpCollidableQualityType quality);
    float getMass() const;
    float getLinearDamping() const;
    float getAngularDamping() const;
    float getMaxLinearVelocity() const;
    float getMaxAngularVelocity() const;
    void setLinearDamping(float damping);
    void setAngularDamping(float damping);
    void enableDeactivation(bool enable);
    bool isDeactivationEnabled() const;
    void updateCachedShapeInfo(hkpShape const * shape, hkVector4 & size);
    void getCinfo(hkpRigidBodyCinfo & info) const;
    void setCenterOfMassLocal(hkVector4 const & centerOfMass);
    hkpMotion const * getStoredDynamicMotion() const;
    void setRotation(hkQuaternion const & rotation);
    void setMass(float mass);
    void setFriction(float friction, float ignored = 0.0f);
    void setRestitution(float restitution);
    void setInertiaInvLocal(hkMatrix3 const & inertiaInv);
    void setPositionAndRotationAsCriticalOperation(hkVector4 const & position, hkQuaternion const & rotation);
    void setLinearVelocityAsCriticalOperation(hkVector4 const & newVel);
    void setAngularVelocityAsCriticalOperation(hkVector4 const & newVel);
    void applyLinearImpulseAsCriticalOperation(hkVector4 const & imp);
    void applyPointImpulseAsCriticalOperation(hkVector4 const & imp, hkVector4 const & p);
    void applyAngularImpulseAsCriticalOperation(hkVector4 const & imp);
    hkBool checkPerformance() const;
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
hkpRigidBody * hkGetRigidBodyUnchecked(hkpCollidable const * collidable);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


inline void hkpRigidBody::applyPointImpulse(hkVector4 const & imp, hkVector4 const & p)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"
#line 166
    HK_ASSERT2(0x69b4b47f, imp.isOk3(), "Impulse passed to hkpRigidBody::applyLinearImpulse is invalid.");
#line 167
    HK_ASSERT2(0x39557915, p.isOk3(), "Point passed to hkpRigidBody::applyPointImpulse is invalid.");
#pragma pop_macro("__FILE_HAVOK__")
    activate();
    getRigidMotion()->applyPointImpulse(imp, p);
}


inline void hkpRigidBody::applyForce(float deltaTime, hkVector4 const & force)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"
#line 189
    HK_ASSERT2(0x5caf01a5, force.isOk3(), "Force passed to hkpRigidBody::applyForce is invalid.");
#pragma pop_macro("__FILE_HAVOK__")
    activate();
    getRigidMotion()->applyForce(deltaTime, force);
}

#endif // __HKPRIGIDBODY_H__

