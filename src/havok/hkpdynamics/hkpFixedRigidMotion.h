#pragma once
#ifndef __HKPFIXEDRIGIDMOTION_H__
#define __HKPFIXEDRIGIDMOTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpKeyframedRigidMotion.h"

class hkpFixedRigidMotion : public hkpKeyframedRigidMotion
{
public:
    static hkClass const & staticClass();
    explicit hkpFixedRigidMotion(hkFinishLoadedObjectFlag flag) : hkpKeyframedRigidMotion(flag) {}
    hkpFixedRigidMotion(hkVector4 const & position, hkQuaternion const & rotation);
    virtual void setStepPosition(float position, float deltaTime);
    virtual void getPositionAndVelocities(hkpMotion * motion);
    virtual void setLinearVelocity(hkVector4 const & velocity);
    virtual void setAngularVelocity(hkVector4 const & velocity);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIXEDRIGIDMOTION_H__

