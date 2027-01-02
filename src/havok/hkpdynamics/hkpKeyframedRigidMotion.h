#pragma once
#ifndef __HKPKEYFRAMEDRIGIDMOTION_H__
#define __HKPKEYFRAMEDRIGIDMOTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpMotion.h"

class hkpKeyframedRigidMotion : public hkpMotion
{
public:
    hkpKeyframedRigidMotion(hkVector4 const & position, hkQuaternion const & rotation);
    explicit hkpKeyframedRigidMotion(hkFinishLoadedObjectFlag flag) : hkpMotion(flag) {}
    static hkClass const & staticClass();
    virtual ~hkpKeyframedRigidMotion();
    virtual void setMass(float mass);
    virtual void setMassInv(float massInv);
    virtual void getInertiaLocal(hkMatrix3 & inertia) const;
    virtual void getInertiaWorld(hkMatrix3 & inertia) const;
    virtual void setInertiaLocal(hkMatrix3 const & inertia);
    virtual void setInertiaInvLocal(hkMatrix3 const & inertiaInv);
    virtual void getInertiaInvLocal(hkMatrix3 & inertiaInv) const;
    virtual void getInertiaInvWorld(hkMatrix3 & inertiaInv) const;
    virtual void applyLinearImpulse(hkVector4 const & impulse);
    virtual void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    virtual void applyAngularImpulse(hkVector4 const & impulse);
    virtual void applyForce(float deltaTime, hkVector4 const & force);
    virtual void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point);
    virtual void applyTorque(float deltaTime, hkVector4 const & torque);
    virtual void setStepPosition(float position, float deltaTime);
    virtual void setStoredMotion(hkpMaxSizeMotion * motion);
    virtual void getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const;
protected:
    hkpKeyframedRigidMotion() : hkpMotion(hkFinishLoadedObjectFlag())
    {
        m_savedMotion = HK_NULL;
    }
};

class hkpMaxSizeMotion : public hkpKeyframedRigidMotion
{
public:
    hkpMaxSizeMotion();
    explicit hkpMaxSizeMotion(hkFinishLoadedObjectFlag flag) : hkpKeyframedRigidMotion(flag) {}
    static hkClass const & staticClass();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkpMaxSizeMotion::hkpMaxSizeMotion()
    : hkpKeyframedRigidMotion()
{
}

#endif // __HKPKEYFRAMEDRIGIDMOTION_H__

