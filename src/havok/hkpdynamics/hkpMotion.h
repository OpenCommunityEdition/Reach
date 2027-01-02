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
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int size, void * storage);
    void setLinearDamping(float damping);
    void setAngularDamping(float damping);
    float getLinearDamping();
    float getAngularDamping();
    MotionType getType() const { return m_type; }
    hkVector4 const & getCenterOfMassLocal() const;
    hkQuaternion const & getRotation() const;
    hkVector4 const & getPosition() const;
    int getDeactivationClass();
    void incrementNumInactiveFramesMt(int select, int worldDeactivationNumInactiveFramesSelectFlag);
    void zeroNumInactiveFramesMt(int select, int worldDeactivationNumInactiveFramesSelectFlag);
    int getNumInactiveFrames(int index);
    int getNumInactiveFramesMt(int index, int worldDeactivationNumInactiveFramesSelectFlag);
    void setWorldSelectFlagsNeg(int index0, int index1, int flag);
    static void operator delete(void * object);
    hkTransform const & getTransform() const;
    hkVector4 const & getLinearVelocity() const;
    hkVector4 const & getAngularVelocity() const;
    hkVector4 const & getCenterOfMassInWorld() const;
    class hkSimdReal getMassInv() const;

    float getMass() const;
    void approxTransformAt(float time, hkTransform & result);
    void setDeactivationClass(int deactivationClass);
    bool isDeactivationEnabled() const;
    void enableDeactivation(bool enable, int random, int selectFlag0, int selectFlag1, int integrateCounter);
    virtual void setMass(float mass);
    virtual void setMassInv(float massInv);
    virtual void getInertiaLocal(class hkMatrix3 & inertia) const = 0;
    virtual void getInertiaWorld(hkMatrix3 & inertia) const = 0;
    virtual void setInertiaLocal(hkMatrix3 const & inertia) = 0;
    virtual void setInertiaInvLocal(hkMatrix3 const & inertiaInv) = 0;
    virtual void getInertiaInvLocal(hkMatrix3 & inertiaInv) const = 0;
    virtual void getInertiaInvWorld(hkMatrix3 & inertiaInv) const = 0;
    virtual void setCenterOfMassInLocal(hkVector4 const & center);
    virtual void setPosition(hkVector4 const & position);
    virtual void setRotation(hkQuaternion const & rotation);
    virtual void setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation);
    virtual void setTransform(hkTransform const & transform);
    virtual void setLinearVelocity(hkVector4 const & velocity);
    virtual void setAngularVelocity(hkVector4 const & velocity);
    virtual void getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const = 0;
    virtual void applyLinearImpulse(hkVector4 const & impulse);
    virtual void applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point) = 0;
    virtual void applyAngularImpulse(hkVector4 const & impulse) = 0;
    virtual void applyForce(float deltaTime, hkVector4 const & force) = 0;
    virtual void applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point) = 0;
    virtual void applyTorque(float deltaTime, hkVector4 const & torque) = 0;
    virtual void getMotionStateAndVelocitiesAndDeactivationType(hkpMotion * motion);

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
    hkHalf m_gravityFactor;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline int hkpMotion::getNumInactiveFrames(int index)
{
    return m_deactivationNumInactiveFrames[index] & 0x7f;
}

#endif // __HKPMOTION_H__

