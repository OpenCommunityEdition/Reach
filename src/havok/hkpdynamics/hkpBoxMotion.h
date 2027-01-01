#pragma once
#ifndef __HKPBOXMOTION_H__
#define __HKPBOXMOTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpMotion.h"

class hkpBoxMotion : public hkpMotion
{
public:
    static hkClass const & staticClass();
    explicit hkpBoxMotion(hkFinishLoadedObjectFlag flag);
    hkpBoxMotion(hkVector4 const & position, hkQuaternion const & rotation);
    virtual void setMass(float mass);
    virtual void getInertiaLocal(hkMatrix3 & inertia) const;
    virtual void getInertiaWorld(hkMatrix3 & inertia) const;
    virtual void setInertiaLocal(hkMatrix3 const & inertia);
    virtual void setInertiaInvLocal(hkMatrix3 const & inertiaInv);
    virtual void getInertiaInvLocal(hkMatrix3 & inertiaInv) const;
    virtual void getInertiaInvWorld(hkMatrix3 & inertiaInv) const;
    virtual void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    virtual void applyAngularImpulse(hkVector4 const & impulse);
    virtual void applyForce(float deltaTime, hkVector4 const & force);
    virtual void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point);
    virtual void applyTorque(float deltaTime, hkVector4 const & torque);
    virtual void getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const;
    virtual ~hkpBoxMotion();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXMOTION_H__

