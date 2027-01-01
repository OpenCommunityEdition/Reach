#pragma once
#ifndef __HKPPOSITIONCONSTRAINTMOTOR_H__
#define __HKPPOSITIONCONSTRAINTMOTOR_H__

/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    static hkClass const & staticClass();

    explicit hkpPositionConstraintMotor(hkFinishLoadedObjectFlag flag)
        : hkpLimitedForceConstraintMotor(flag)
    {
    }

    explicit hkpPositionConstraintMotor(float position);
    virtual hkpConstraintMotor * clone() const;

    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOSITIONCONSTRAINTMOTOR_H__

