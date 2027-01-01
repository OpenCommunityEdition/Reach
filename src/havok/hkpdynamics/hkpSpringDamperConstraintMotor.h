#pragma once
#ifndef __HKPSPRINGDAMPERCONSTRAINTMOTOR_H__
#define __HKPSPRINGDAMPERCONSTRAINTMOTOR_H__

/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    static hkClass const & staticClass();

    explicit hkpSpringDamperConstraintMotor(hkFinishLoadedObjectFlag flag)
        : hkpLimitedForceConstraintMotor(flag)
    {
    }

    hkpSpringDamperConstraintMotor();
    hkpSpringDamperConstraintMotor(float springConstant, float springDamping, float maxForce);
    virtual hkpConstraintMotor * clone() const;

    float m_springConstant;
    float m_springDamping;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPRINGDAMPERCONSTRAINTMOTOR_H__

