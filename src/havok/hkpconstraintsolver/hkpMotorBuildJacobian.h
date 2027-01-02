#pragma once
#ifndef __HKPMOTORBUILDJACOBIAN_H__
#define __HKPMOTORBUILDJACOBIAN_H__

/* ---------- headers */

#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

/* ---------- constants */

/* ---------- definitions */

struct hkp1dMotorSolverInfo
{
    float m_maxImpulse;
    float m_minImpulse;
    float m_targetVelocity;
    float m_tau;
    float m_damping;
};

class hkpJacobian1dLinearMotorSchema
{
public:
    hkp1dMotorSolverInfo & init1dLinearMotor(hkp1Lin2AngJacobian const & jac);

    hkp1Lin2AngJacobian m_jacobian;
    hkp1dMotorSolverInfo m_motorInfo;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOTORBUILDJACOBIAN_H__

