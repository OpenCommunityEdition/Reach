#pragma once
#ifndef __HKPVEHICLEFRICTIONSOLVER_H__
#define __HKPVEHICLEFRICTIONSOLVER_H__

/* ---------- headers */

#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpconstraintsolver/hkpSolver.h"
#include "havok/hkpVehicle/hkpVehicleFrictionClass.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpVehicleFrictionSolverAxleParams
{
    void initialize();

    hkVector4 m_contactPoint;
    hkVector4 m_constraintNormal;
    hkVector4 m_forwardDir;
    hkpVelocityAccumulator * m_ground;
    hkpVelocityAccumulator * m_groundAtLastIntegration;
    float m_friction;
    float m_viscosityFriction;
    float m_maxFriction;
    float m_wheelDownForce;
    float m_forwardForce;
    float m_slipVelocity;
    bool m_wheelFixed;
};

struct hkpVehicleFrictionSolverParams
{
    hkpVehicleFrictionSolverParams();

    hkpVehicleFrictionSolverAxleParams m_axle[2];
    float m_maxVelocityForPositionalFriction;
    hkpVelocityAccumulator m_chassis;
    hkpVelocityAccumulator m_chassisAtLastIntegration;
};

struct hkpVehicleFrictionSolverStepInfo
{
    float m_deltaTime;
    float m_invDeltaTime;
};

class hkpVehicleFrictionAxisTmp
{
public:
    hkp1Lin2AngJacobian m_forwardJacobian;
    hkp1Lin2AngJacobian m_sideJacobian;
    float m_forwardVelocity;
    float m_forwardSlip;
    float m_sideVelocity;
    float m_downForce;
    float m_sideInvDiag;
    float m_sideDiag;
    float m_forwardInvDiag;
    float m_forwardDiag;
    float m_forwardImpulse;
    float m_sideImpulse;
    float m_maxForwardImpulse;
    float m_maxSideImpulse;
    float m_invMaxForwardImpulse;
    float m_invMaxSideImpulse;
    float m_forwardImpulseLoss;
};

/* ---------- prototypes */

namespace hkJacobianBuilder
{
    void buildLinearEnd(hkp1Lin2AngJacobian & jacobian);
    void exitBuilder();
    float getNonDiagSameObjects(hkpVelocityAccumulator const * a, hkpVelocityAccumulator const * b,
        hkp1Lin2AngJacobian & first, hkp1Lin2AngJacobian & second);
    float getNonDiagDifferentObjects(hkpVelocityAccumulator const * a,
        hkp1Lin2AngJacobian & first, hkp1Lin2AngJacobian & second);
}

namespace hkMath
{
    float pow(float base, float exponent);
    float clamp(float value, float minValue, float maxValue);
}

namespace hkMathUtil
{
    hkBool invert2x2Matrix(float const * matrix, float * inverse, float epsilon);
}

extern "C" void hkVehicleFrictionApplyVehicleFriction(hkpVehicleFrictionSolverStepInfo const & step,
    hkpVehicleFrictionDescription const & description, hkpVehicleFrictionSolverParams & params,
    hkpVehicleFrictionStatus & status);

/* ---------- globals */

/* ---------- public code */

inline void hkpVehicleFrictionSolverAxleParams::initialize()
{
    m_contactPoint.setZero4();
    m_constraintNormal.setZero4();
    m_forwardDir.setZero4();
    m_friction = 0.0f;
    m_viscosityFriction = 0.0f;
    m_maxFriction = 0.0f;
    m_wheelDownForce = 0.0f;
    m_forwardForce = 0.0f;
    m_wheelFixed = false;
    m_ground = 0;
    m_groundAtLastIntegration = 0;
    m_slipVelocity = 0.0f;
}

inline hkpVehicleFrictionSolverParams::hkpVehicleFrictionSolverParams()
{
}

#endif // __HKPVEHICLEFRICTIONSOLVER_H__

