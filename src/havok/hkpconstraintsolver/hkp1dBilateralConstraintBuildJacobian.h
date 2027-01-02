#pragma once
#ifndef __HKP1DBILATERALCONSTRAINTBUILDJACOBIAN_H__
#define __HKP1DBILATERALCONSTRAINTBUILDJACOBIAN_H__

/* ---------- headers */

#include "havok/hkpconstraintsolver/hkpChainBuildJacobian.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConstraintInstance;

#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"

class hkpSolverResults
{
public:
    hkpSolverResults();
    void init();
    float getImpulseApplied() const
    {
        return m_impulseApplied;
    }

    float m_impulseApplied;
    float m_internalSolverData;
};

class hkpConstraintQueryStepInfo
{
public:
    hkpConstraintQueryStepInfo() {}
    hkPadSpu<float> m_invSubStepDeltaTime;
    hkPadSpu<float> m_microStepDeltaTime;
    hkPadSpu<float> m_invMicroStepDeltaTime;
    hkPadSpu<float> m_subStepDeltaTime;
    hkPadSpu<float> m_frameDeltaTime;
    hkPadSpu<float> m_invFrameDeltaTime;
    hkPadSpu<float> m_tauDivDamp;
    hkPadSpu<float> m_rhsFactor;
    hkPadSpu<float> m_virtualMassFactor;
    hkPadSpu<float> m_tau;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    hkpConstraintQueryIn() {}
    void set(struct hkpSolverInfo const & info, class hkStepInfo const & stepInfo);
    __declspec(align(16))
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyA;
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyB;
    hkPadSpu<hkTransform const *> m_transformA;
    hkPadSpu<hkTransform const *> m_transformB;
    hkPadSpu<float> m_maxConstraintViolation;
    hkPadSpu<float> m_maxAngularConstraintViolation;
    hkPadSpu<hkpConstraintInstance *> m_constraintInstance;
    hkPadSpu<void *> m_constraintRuntime;
    hkPadSpu<unsigned int> m_accumulatorAIndex;
    hkPadSpu<unsigned int> m_accumulatorBIndex;
    hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};

class hkp2AngJacobian
{
public:
    float getInvJacDiag() const;
    void setInvJacDiag(float value);
    void setAngularRhs(float value);
    float getNonDiagDifferentObjects_With2ndBodyFromFirstObject(hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const;
    float getNonDiagSameObjects(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const;
    float getNonDiagOptimized(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const;
    float getAngularRhs() const;
    float getAngularDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b) const;

    hkVector4 m_angular0;
    hkVector4 m_angular1;
};

class hkp1dLinearBilateralConstraintInfo
{
public:
    hkp1dLinearBilateralConstraintInfo();

    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_direction;
};

class hkp1dLinearBilateralUserTauConstraintInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
};

class hkp1dLinearLimitConstraintInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
    hkPadSpu<float> m_min;
    hkPadSpu<float> m_max;
};

class hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
    hkp1dLinearLimitInfo();

    hkPadSpu<float> m_min;
    hkPadSpu<float> m_max;
};

class hkp1dAngularBilateralConstraintInfo
{
public:
    hkp1dAngularBilateralConstraintInfo();
    hkVector4 m_axisA;
    hkVector4 m_constrainedAxis;
    hkVector4 m_axisB;
};

class hkp1dAngularLimitInfo
{
public:
    hkVector4 m_constrainedAxis;
    hkPadSpu<float> m_minAngle;
    hkPadSpu<float> m_maxAngle;
    hkPadSpu<float> m_currentAngle;
    hkPadSpu<float> m_angularLimitsTauFactor;
};

class hkp1dAngularFrictionInfo
{
public:
    hkPadSpu<hkVector4 const *> m_axes;
    hkPadSpu<hkpSolverResults *> m_results;
    hkPadSpu<float> m_maxFrictionTorque;
    hkPadSpu<int> m_numAxes;
};

class hkp1dLinearFrictionInfo
{
public:
    hkp1dLinearFrictionInfo();
    hkVector4 m_pivot;
    hkVector4 m_direction;
    hkPadSpu<float> m_maxFrictionForce;
    hkPadSpu<hkpSolverResults *> m_results;
};

class hkp1dBilateralConstraintStatus
{
public:
    hkp1dBilateralConstraintStatus();

    hkPadSpu<float> m_invJacDiag;
};

class hkp1dConstraintMotorInfo
{
public:
    hkp1dConstraintMotorInfo();

    hkPadSpu<float> m_targetVelocity;
    hkPadSpu<float> m_maxForce;
    hkPadSpu<float> m_minForce;
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
    hkPadSpu<float> m_invVirtualMass;
};

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus
{
public:
    hkpConstraintMotorInput();

    hkPadSpu<hkpConstraintQueryStepInfo const *> m_stepInfo;
    hkpSolverResults m_lastResults;
    hkPadSpu<float> m_deltaTarget;
    hkPadSpu<float> m_positionError;
};

class hkpConstraintMotorOutput : public hkp1dConstraintMotorInfo
{
public:
    hkpConstraintMotorOutput();
};

inline hkp1dLinearBilateralConstraintInfo::hkp1dLinearBilateralConstraintInfo() {}
inline hkp1dAngularBilateralConstraintInfo::hkp1dAngularBilateralConstraintInfo() {}
inline hkp1dLinearFrictionInfo::hkp1dLinearFrictionInfo() {}
inline hkp1dLinearLimitInfo::hkp1dLinearLimitInfo() {}

class hkpJacobian1dBilateralSchema
{
public:
    void init1dBilateral(hkp1Lin2AngJacobian const & jac, float maxImpulse);
    hkp1Lin2AngJacobian m_jacobian;
};

class hkpJacobian1dAngularSchema
{
public:
    void init(hkp2AngJacobian const & jac);

    hkp2AngJacobian m_jacobian;
};

class hkpJacobian1dAngularFrictionSchema
{
public:
    void init1dAngularFriction(hkp2AngJacobian const & jac, float maxImpulse);

    hkp2AngJacobian m_jacobian;
    float m_maxImpulse;
};

class hkpJacobian1dFrictionSchema
{
public:
    void init1dFriction(hkp1Lin2AngJacobian const & jac, float maxImpulse);

    hkp1Lin2AngJacobian m_jacobian;
    float m_maxImpulse;
};

class hkpJacobian1dBilateralUserTauSchema
{
public:
    void init1dBilateralUserTau(hkp1Lin2AngJacobian const & jac, float tau, float damping);

    hkp1Lin2AngJacobian m_jacobian;
    float m_tau;
    float m_damping;
};

class hkpJacobian1dLinearLimitsSchema
{
public:
    void init1dLinearLimits(hkp1Lin2AngJacobian const & jac, float minRhs, float maxRhs);

    hkp1Lin2AngJacobian m_jacobian;
    float m_minRhs;
    float m_maxRhs;
};

class hkpJacobianSetMassSchema
{
public:
    void initSetMass(hkVector4 const & invMassA, hkVector4 const & invMassB);

    hkVector4 m_invMassA;
    hkVector4 m_invMassB;
};

class hkpJacobianAddVelocitySchema
{
public:
    void initAddVelocity(hkVector4 const & velocity, int bodyIndex);

    hkVector4 m_velocity;
    int m_bodyIndex;
};

class hkpJacobianSetCenterOfMassSchema
{
public:
    void initAddAngularVelocity(hkMatrix3 const & transformA, hkMatrix3 const & transformB);

    hkMatrix3 m_transformA;
    hkMatrix3 m_transformB;
};

/* ---------- prototypes */

namespace hkMath
{
    float sqrt(float value);
}

namespace hkJacobianBuilder
{
    void initBuilder(hkpVelocityAccumulator const *, hkpVelocityAccumulator const *, float);
    void buildAngularBegin(hkpVelocityAccumulator const *, hkpVelocityAccumulator const *, hkVector4 const &, float, hkp2AngJacobian &);
    void buildAngularEnd(hkp2AngJacobian &, float, float);
    void buildAngularEnd(hkp2AngJacobian &);
    void buildLinearAndRhs(hkpVelocityAccumulator const *, hkpVelocityAccumulator const *, hkVector4 const &, hkVector4 const &, hkVector4 const &, float, float, hkp1Lin2AngJacobian &);
    void buildLinearBegin(hkpVelocityAccumulator const *, hkpVelocityAccumulator const *, hkVector4 const &, hkVector4 const &, float, hkp1Lin2AngJacobian &);
    void buildLinearEnd(hkp1Lin2AngJacobian &, float, float);
    void buildLinearEnd(hkp1Lin2AngJacobian &);
    void flush();
}

extern "C" void hkBallSocketConstraintBuildJacobian_noSchema(hkVector4 const & pivotA, hkVector4 const & pivotB, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian * jacobians);

extern "C" void hkSetInvMassBuildJacobian(hkVector4 const & invMassA, hkVector4 const & invMassB, hkpConstraintQueryOut & out);

extern "C" void hkAddVelocityBuildJacobian(hkVector4 const & velocity, int bodyIndex, hkpConstraintQueryOut & out);

extern "C" void hkSetCenterOfMassBuildJacobian(hkMatrix3 const & transformA, hkMatrix3 const & transformB, hkpConstraintQueryOut & out);

extern "C" void hkBeginConstraints(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, hkpSolverResults * results, int stride);
void hkEndConstraints();

extern "C" void hkLoadVelocityAccumulators(hkpConstraintQueryIn const & in);

extern "C" void hk1dAngularBilateralConstraintBuildJacobian(hkp1dAngularBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dAngularFrictionBuildJacobian(hkp1dAngularFrictionInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dLinearFrictionBuildJacobian(hkp1dLinearFrictionInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, float rhs);

extern "C" void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, float rhs);

extern "C" void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, float rhs);

extern "C" void hk1dLinearBilateralConstraintUserTauBuildJacobian(hkp1dLinearBilateralUserTauConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dLinearLimitBuildJacobian(hkp1dLinearLimitConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dAngularLimitBuildJacobian(hkp1dAngularLimitInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

extern "C" void hk1dAngularVelocityMotorBeginJacobian(hkVector4 const & axis, hkpConstraintQueryIn const & in, hkp2AngJacobian & jac, hkp1dBilateralConstraintStatus & status);

extern "C" void hk1dAngularVelocityMotorCommitJacobian(hkp1dConstraintMotorInfo const & info, hkpConstraintQueryIn const & in, hkp2AngJacobian & jac, hkpConstraintQueryOut & out);

extern "C" void hk1dLinearVelocityMotorBeginJacobian(hkVector4 const & dir, hkVector4 const & pivot, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, hkp1dBilateralConstraintStatus & status);

extern "C" void hk1dLinearVelocityMotorCommitJacobian(hkp1dConstraintMotorInfo const & info, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, hkpConstraintQueryOut & out);

class hkpConstraintMotor;
extern "C" void hkCalcMotorData(hkpConstraintMotor const * motor, hkpConstraintMotorInput const & input, hkpConstraintMotorOutput & output);

extern "C" void hkInternalConstraintUtils_calcRelativeAngle(hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & refAxisA, hkVector4 const & refAxisB, hkVector4 & resultAxis, hkPadSpu<float> & angleOut);

extern "C" void hkStabilizedBallSocketConstraintBuildJacobian_noSchema(hkVector4 const & pivotA, hkVector4 const & pivotB,
    float maxDistance, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian * jacobians);

/* ---------- globals */

/* ---------- public code */

#endif // __HKP1DBILATERALCONSTRAINTBUILDJACOBIAN_H__

