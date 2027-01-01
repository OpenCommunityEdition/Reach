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
    virtual ~hkpVelocityConstraintMotor();
    virtual hkpConstraintMotor * clone() const;

    float m_tau;
    float m_velocityTarget;
    hkBool8 m_useVelocityTargetFromConstraintTargets;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVELOCITYCONSTRAINTMOTOR_H__

