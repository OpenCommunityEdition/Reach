#pragma once
#ifndef __HKPMOTORACTION_H__
#define __HKPMOTORACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpUnaryAction.h"
#include "havok/hkbase/hkVector4.h"

class hkpMotorAction : public hkpUnaryAction
{
public:
    hkpMotorAction(class hkpRigidBody * body, hkVector4 const & axis, float spinRate, float gain);
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpMotorAction(hkFinishLoadedObjectFlag flag)
        : hkpUnaryAction(flag)
    {
    }

    virtual void applyAction(hkStepInfo const & step);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const;

    hkVector4 m_axis;
    float m_spinRate;
    float m_gain;
    hkBool m_active;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOTORACTION_H__

