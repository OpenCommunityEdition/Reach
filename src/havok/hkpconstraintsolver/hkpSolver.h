#pragma once
#ifndef __HKPSOLVER_H__
#define __HKPSOLVER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpSolverElemTemp
{
    float m_impulseApplied;
};

struct hkpSolverInfo;
class hkpJacobianSchema;
class hkSimdReal;
class hkpVelocityAccumulator;
class hkp1Lin2AngJacobian;

namespace hkSolver
{
    void loadVelocityAccumulators(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b);
    void loadFixedRegisters();
    void popVelocityAccumulators();
    void storeVelocityAccumulators(hkpVelocityAccumulator & a, hkpVelocityAccumulator & b);
    void applyImpulse(hkSimdReal const & impulse, hkp1Lin2AngJacobian const & jacobian,
        hkpVelocityAccumulator & a, hkpVelocityAccumulator & b, hkpSolverElemTemp & result);
    hkSimdReal getVelocity(hkp1Lin2AngJacobian const & jacobian,
        hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b);
}

/* ---------- prototypes */

extern "C"
{
    int hkSolveConstraints(hkpSolverInfo const & info, hkpJacobianSchema const * schemas,
        hkpVelocityAccumulator * accumulators, hkpSolverElemTemp * elemTemp);
    void hkSolveApplyGravityByTheSteps(hkpSolverInfo const & info,
        hkpVelocityAccumulator * accumulators, hkpVelocityAccumulator * accumulatorsEnd);
    int hkSolveConstraintsByTheSteps(hkpSolverInfo const & info, int stepIndex, int numSteps,
        hkpJacobianSchema const * schemas, hkpVelocityAccumulator * accumulators, hkpSolverElemTemp * elemTemp);
    int hkSolveIntegrateVelocitiesByTheSteps(hkpSolverInfo const & info, int stepIndex,
        hkpVelocityAccumulator * accumulators, hkpVelocityAccumulator * accumulatorsEnd, class hkBool & isLastStep);
}

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSOLVER_H__

