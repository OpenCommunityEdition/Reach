#pragma once
#ifndef __HKPVELOCITYCONSTRAINTMOTOR_H__
#define __HKPVELOCITYCONSTRAINTMOTOR_H__

/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

// The serialized motor uses one byte for this flag.
struct hkBool8
{
    hkUint8 m_bool;
};

class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    static hkClass const & staticClass();
    explicit hkpVelocityConstraintMotor(hkFinishLoadedObjectFlag flag);
    virtual hkpConstraintMotor * clone() const;

    float m_tau;
    float m_velocityTarget;
    hkBool m_useVelocityTargetFromConstraintTargets;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVELOCITYCONSTRAINTMOTOR_H__

