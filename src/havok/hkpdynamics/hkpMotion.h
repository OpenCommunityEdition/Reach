#pragma once
#ifndef __HKPMOTION_H__
#define __HKPMOTION_H__

/* ---------- headers */

#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpMaxSizeMotion;

class hkpMotion : public hkReferencedObject
{
public:
    hkMotionState * getMotionState() { return &m_motionState; }
    enum MotionType
    {
        MOTION_INVALID,
        MOTION_DYNAMIC,
        MOTION_SPHERE_INERTIA,
        MOTION_BOX_INERTIA,
        MOTION_KEYFRAMED,
        MOTION_FIXED,
        MOTION_THIN_BOX_INERTIA,
        MOTION_CHARACTER,
        MOTION_MAX_ID
    };

    hkpMotion(hkVector4 const & position, hkQuaternion const & rotation, bool wantDeactivation);
    explicit hkpMotion(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMotion();
    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * object);
    hkTransform const & getTransform() const;
    hkVector4 const & getLinearVelocity() const;
    hkVector4 const & getAngularVelocity() const;
    hkVector4 const & getCenterOfMassInWorld() const;
    class hkSimdReal getMassInv() const;

    virtual void setMass(float mass);
    virtual void setMassInv(float massInv);
    virtual void getInertiaLocal(class hkMatrix3 & inertia) const;
    virtual void getInertiaWorld(hkMatrix3 & inertia) const;
    virtual void setInertiaLocal(hkMatrix3 const & inertia);
    virtual void setInertiaInvLocal(hkMatrix3 const & inertiaInv);
    virtual void getInertiaInvLocal(hkMatrix3 & inertiaInv) const;
    virtual void getInertiaInvWorld(hkMatrix3 & inertiaInv) const;
    virtual void setCenterOfMassInLocal(hkVector4 const & center);
    virtual void setPosition(hkVector4 const & position);
    virtual void setRotation(hkQuaternion const & rotation);
    virtual void setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation);
    virtual void setTransform(hkTransform const & transform);
    virtual void setLinearVelocity(hkVector4 const & velocity);
    virtual void setAngularVelocity(hkVector4 const & velocity);
    virtual void getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const;
    virtual void applyLinearImpulse(hkVector4 const & impulse);
    virtual void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point);
    virtual void applyAngularImpulse(hkVector4 const & impulse);
    virtual void applyForce(float deltaTime, hkVector4 const & force);
    virtual void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point);
    virtual void applyTorque(float deltaTime, hkVector4 const & torque);
    virtual void setStepPosition(float position, float deltaTime);
    virtual void getPositionAndVelocities(hkpMotion * motion);
    virtual void setStoredMotion(hkpMaxSizeMotion * motion);

    hkEnum<MotionType, hkUint8> m_type;
    hkUint8 m_deactivationIntegrateCounter;
    hkUint16 m_deactivationNumInactiveFrames[2];
    hkMotionState m_motionState;
    hkVector4 m_inertiaAndMassInv;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_deactivationRefPosition[2];
    unsigned int m_deactivationRefOrientation[2];
    hkpMaxSizeMotion * m_savedMotion;
    hkUint16 m_savedQualityTypeIndex;
    hkUint16 m_gravityFactor;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOTION_H__

