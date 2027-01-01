#pragma once

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- definitions */

struct hkpSolverInfo
{
public:
    enum DeactivationClass
    {
        DEACTIVATION_CLASSES_END = 6
    };

    struct DeactivationInfo
    {
        float m_invVelocityThreshold;
        float m_invAngularVelocityThreshold;
        float m_slowObjectVelocityMultiplier;
        float m_relativeSleepVelocityThreshold;
        float m_maxDistSqrd[2];
        hkHalf m_maxRotSqrd[2];
    };

    void setTauAndDamping(float tau, float damping);
    void incrementDeactivationFlags();

    float m_one;
    float m_tau;
    float m_damping;
    float m_frictionTau;
    hkVector4 m_globalAccelerationPerSubStep;
    hkVector4 m_globalAccelerationPerStep;
    hkVector4 m_integrateVelocityFactor;
    hkVector4 m_invIntegrateVelocityFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
    float m_contactRestingVelocity;
    DeactivationInfo m_deactivationInfo[DEACTIVATION_CLASSES_END];
    float m_deltaTime;
    float m_invDeltaTime;
    int m_numSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_invNumSteps;
    hkBool m_forceCoherentConstraintOrderingInSolver;
    hkUint8 m_deactivationNumInactiveFramesSelectFlag[2];
    hkUint8 m_deactivationIntegrateCounter;
};
