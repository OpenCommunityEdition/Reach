#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpconstraintsolver\hkp1dBilateralConstraintBuildJacobian.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float & hkp1Lin2AngJacobian::getRHS()
{
    return m_linear0(3);
}

void hkpJacobian1dAngularSchema::init(hkp2AngJacobian const & jac)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR);
}

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobian1dAngularFrictionSchema.h"
void hkpJacobian1dAngularFrictionSchema::init1dAngularFriction(hkp2AngJacobian const & jac, float maxImpulse)
{
#line 25
    HK_ASSERT2(0x346a190b, maxImpulse >= 0, "Friction with negative maximal impulse not allowed");
    m_maxImpulse = maxImpulse;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_FRICTION);
}
#undef __FILE_HAVOK__

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobian1dFrictionSchema.h"
void hkpJacobian1dFrictionSchema::init1dFriction(hkp1Lin2AngJacobian const & jac, float maxImpulse)
{
#line 23
    HK_ASSERT(0x59e11648, maxImpulse > 0.0f);
    m_maxImpulse = maxImpulse;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_FRICTION);
}
#undef __FILE_HAVOK__

void hkpJacobian1dBilateralUserTauSchema::init1dBilateralUserTau(hkp1Lin2AngJacobian const & jac, float tau, float damping)
{
    m_tau = tau;
    m_damping = damping;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL_USER_TAU);
}

void hkpJacobian1dLinearLimitsSchema::init1dLinearLimits(hkp1Lin2AngJacobian const & jac, float minRhs, float maxRhs)
{
    m_minRhs = minRhs;
    m_maxRhs = maxRhs;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_LIMITS);
}

void hkpJacobianSetMassSchema::initSetMass(hkVector4 const & invMassA, hkVector4 const & invMassB)
{
    m_invMassA = invMassA;
    m_invMassB = invMassB;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SET_MASS);
}

extern "C" void hkSetInvMassBuildJacobian(hkVector4 const & invMassA, hkVector4 const & invMassB, hkpConstraintQueryOut & out)
{
    hkpJacobianSetMassSchema * schema = reinterpret_cast<hkpJacobianSetMassSchema *>(out.m_jacobianSchemas.val());
    schema->initSetMass(invMassA, invMassB);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}

void hkpJacobianAddVelocitySchema::initAddVelocity(hkVector4 const & velocity, int bodyIndex)
{
    m_velocity = velocity;
    m_bodyIndex = bodyIndex;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_ADD_VELOCITY);
}

extern "C" void hkAddVelocityBuildJacobian(hkVector4 const & velocity, int bodyIndex, hkpConstraintQueryOut & out)
{
    hkpJacobianAddVelocitySchema * schema = reinterpret_cast<hkpJacobianAddVelocitySchema *>(out.m_jacobianSchemas.val());
    schema->initAddVelocity(velocity, bodyIndex);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}

void hkpJacobianSetCenterOfMassSchema::initAddAngularVelocity(hkMatrix3 const & transformA, hkMatrix3 const & transformB)
{
    m_transformA = transformA;
    m_transformB = transformB;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SET_CENTER_OF_MASS);
}

extern "C" void hkSetCenterOfMassBuildJacobian(hkMatrix3 const & transformA, hkMatrix3 const & transformB, hkpConstraintQueryOut & out)
{
    hkpJacobianSetCenterOfMassSchema * schema = reinterpret_cast<hkpJacobianSetCenterOfMassSchema *>(out.m_jacobianSchemas.val());
    schema->initAddAngularVelocity(transformA, transformB);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}

extern "C" void hkLoadVelocityAccumulators(hkpConstraintQueryIn const & in)
{
    hkJacobianBuilder::initBuilder(in.m_bodyA, in.m_bodyB, in.m_invMicroStepDeltaTime);
}

extern "C" void hk1dAngularBilateralConstraintBuildJacobian(hkp1dAngularBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkp2AngJacobian & jac = *reinterpret_cast<hkp2AngJacobian *>(out.m_jacobianSchemas.val());
    hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, info.m_constrainedAxis, in.m_virtualMassFactor, jac);
    float rhs = -info.m_axisA.dot3fpu(info.m_axisB);
    hkJacobianBuilder::buildAngularEnd(jac, rhs, in.m_rhsFactor);
    hkpJacobian1dAngularSchema * angularSchema = reinterpret_cast<hkpJacobian1dAngularSchema *>(out.m_jacobianSchemas.val());
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(angularSchema + 1);
    hkJacobianBuilder::flush();
    angularSchema->init(jac);
}

extern "C" void hk1dAngularFrictionBuildJacobian(hkp1dAngularFrictionInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkVector4 const * axis = info.m_axes;
    hkpSolverResults * results = info.m_results.val();
    hkpJacobian1dAngularFrictionSchema * schema = reinterpret_cast<hkpJacobian1dAngularFrictionSchema *>(out.m_jacobianSchemas.val());
    for (int i = info.m_numAxes - 1; i >= 0; --i)
    {
        hkp2AngJacobian & jac = schema->m_jacobian;
        hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, *axis, 1.0f, jac);
        float rhs = results->m_internalSolverData;
        hkJacobianBuilder::buildAngularEnd(jac, rhs, in.m_invMicroStepDeltaTime);
        hkJacobianBuilder::flush();
        {
            float maxImpulse = info.m_maxFrictionTorque * in.m_microStepDeltaTime;
            schema->init1dAngularFriction(jac, maxImpulse);
        }
        ++schema;
        ++axis;
        results = hkAddByteOffset(results, sizeof(hkpSolverResults));
    }
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema);
}

extern "C" void hk1dLinearFrictionBuildJacobian(hkp1dLinearFrictionInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpVelocityAccumulator const * accA = in.m_bodyA;
    hkpVelocityAccumulator const * velB = in.m_bodyB;
    hkp1Lin2AngJacobian & jac = *reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());

    hkJacobianBuilder::buildLinearBegin(accA, velB, info.m_pivot, info.m_direction, in.m_virtualMassFactor, jac);
    float linearRhs = info.m_results->m_internalSolverData;
    hkJacobianBuilder::buildLinearEnd(jac, linearRhs, in.m_rhsFactor);
    hkpJacobian1dFrictionSchema * jacobianSchema = reinterpret_cast<hkpJacobian1dFrictionSchema *>(out.m_jacobianSchemas.val());
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(jacobianSchema + 1);
    float maxFrictionImpulse = info.m_maxFrictionForce * in.m_microStepDeltaTime;
    hkJacobianBuilder::flush();
    jacobianSchema->init1dFriction(jac, maxFrictionImpulse);
}

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkp1Lin2AngJacobian & jac = *reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());
    hkpJacobian1dBilateralSchema * outputSchema;
    {
        hkpVelocityAccumulator const * accumulatorA = in.m_bodyA;
        hkpVelocityAccumulator const * accumulatorB = in.m_bodyB;

        hkJacobianBuilder::buildLinearAndRhs(accumulatorA, accumulatorB, info.m_pivotA, info.m_pivotA, info.m_direction, in.m_rhsFactor, in.m_virtualMassFactor, jac);
        hkVector4 delta;
        delta.setSub4(info.m_pivotB, info.m_pivotA);
        float rhs = delta.dot3(info.m_direction);
        hkJacobianBuilder::buildLinearEnd(jac, rhs, in.m_rhsFactor);
        hkJacobianBuilder::flush();
    }
    outputSchema = reinterpret_cast<hkpJacobian1dBilateralSchema *>(out.m_jacobianSchemas.val());
    outputSchema->init1dBilateral(jac, 3.40282e38f);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(outputSchema + 1);
}

void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, float rhs)
{
    hkpVelocityAccumulator const * bodyA = in.m_bodyA;
    hkpVelocityAccumulator const * bodyB = in.m_bodyB;

    hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, info.m_pivotA, info.m_direction, in.m_virtualMassFactor, jac);
    hkJacobianBuilder::buildLinearEnd(jac, rhs, in.m_rhsFactor);
    hkJacobianBuilder::flush();
}

extern "C" void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian & jac, float rhs)
{
    hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(info, in, jac, rhs);
}

extern "C" void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs(hkp1dLinearBilateralConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, float rhs)
{
    hkp1Lin2AngJacobian & linearJac = *reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());
    hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(info, in, linearJac, rhs);
    hkpJacobian1dBilateralSchema * nextSchema = reinterpret_cast<hkpJacobian1dBilateralSchema *>(out.m_jacobianSchemas.val());
    nextSchema->init1dBilateral(linearJac, 3.40282e38f);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(nextSchema + 1);
}

extern "C" void hk1dLinearBilateralConstraintUserTauBuildJacobian(hkp1dLinearBilateralUserTauConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpVelocityAccumulator const * bodyA = in.m_bodyA;
    hkpVelocityAccumulator const * accB = in.m_bodyB;
    hkp1Lin2AngJacobian & linearJac = *reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());

    hkJacobianBuilder::buildLinearAndRhs(bodyA, accB, info.m_pivotA, info.m_pivotB, info.m_direction, in.m_rhsFactor, 1.0f, linearJac);
    hkJacobianBuilder::flush();
    hkpJacobian1dBilateralUserTauSchema * nextSchema = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema *>(out.m_jacobianSchemas.val());
    nextSchema->init1dBilateralUserTau(linearJac, info.m_tau, info.m_damping);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(nextSchema + 1);
}

extern "C" void hk1dLinearLimitBuildJacobian(hkp1dLinearLimitConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkp1Lin2AngJacobian * jac;
    {
        hkpVelocityAccumulator const * accumulatorA = in.m_bodyA;
        hkpVelocityAccumulator const * accumulatorB = in.m_bodyB;
        jac = reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());

        hkJacobianBuilder::buildLinearAndRhs(accumulatorA, accumulatorB, info.m_pivotA, info.m_pivotB, info.m_direction, in.m_rhsFactor, in.m_virtualMassFactor, *jac);
        float factor = -in.m_rhsFactor;
        float minRhs = info.m_min * factor;
        {
            float maxRhs = info.m_max * factor;
            hkpJacobian1dLinearLimitsSchema * schema = reinterpret_cast<hkpJacobian1dLinearLimitsSchema *>(out.m_jacobianSchemas.val());
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
            hkJacobianBuilder::flush();
            schema->init1dLinearLimits(*jac, minRhs, maxRhs);
        }
    }
}

extern "C" void hkStabilizedBallSocketConstraintBuildJacobian_noSchema(hkVector4 const & pivotA, hkVector4 const & pivotB,
    float maxDistance, hkpConstraintQueryIn const & in, hkp1Lin2AngJacobian * jacobians)
{
    hkpVelocityAccumulator const * bodyA = in.m_bodyA;
    hkpVelocityAccumulator const * bodyB = in.m_bodyB;

    hkBallSocketConstraintBuildJacobian_noSchema(pivotA, pivotB, in, jacobians);
    {
        hkVector4 rhs;
        rhs(0) = jacobians[0].getRHS();
        rhs(1) = jacobians[1].getRHS();
        rhs(2) = jacobians[2].getRHS();
        float length = rhs.length3();
        float maxLength = maxDistance * in.m_rhsFactor;
        if (length > maxLength)
        {
            hkVector4 pivotAAdjusted;
            hkVector4 newPivotB;
            {
                float scale;
                float rhsMultiplier;
                {
                    float lengthRatio = maxLength / length;
                    scale = hkMath::sqrt(lengthRatio);
                    scale = hkMath::sqrt(scale);
                    pivotAAdjusted.setInterpolate4(bodyA->getCenterOfMassInWorld(), pivotA, scale);
                    newPivotB.setInterpolate4(bodyB->getCenterOfMassInWorld(), pivotB, scale);
                    hkVector4 const * axes = &hkTransform::getIdentity().getRotation().getColumn(0);
                    for (int i = 0; i < 3; ++i)
                    {
                        hkJacobianBuilder::buildLinearAndRhs(bodyA, bodyB, pivotAAdjusted, newPivotB, *axes, in.m_rhsFactor, in.m_virtualMassFactor, jacobians[i]);
                        ++axes;
                    }
                }
                rhsMultiplier = scale;
                jacobians[0].setRHS(rhs(0) * rhsMultiplier);
                jacobians[1].setRHS(rhs(1) * rhsMultiplier);
                jacobians[2].setRHS(rhs(2) * rhsMultiplier);
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkLoadVelocityAccumulators;
// hk1dAngularBilateralConstraintBuildJacobian;
// hk1dAngularFrictionBuildJacobian;
// hk1dLinearFrictionBuildJacobian;
// hk1dLinearBilateralConstraintBuildJacobian;
// hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs;
// void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(class hkp1dLinearBilateralConstraintInfo const &, class hkpConstraintQueryIn const &, class hkp1Lin2AngJacobian &, float);
// hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema;
// hk1dLinearBilateralConstraintUserTauBuildJacobian;
// hk1dLinearLimitBuildJacobian;
// hkStabilizedBallSocketConstraintBuildJacobian_noSchema;
// hkSetInvMassBuildJacobian;
// hkAddVelocityBuildJacobian;
// hkSetCenterOfMassBuildJacobian;
// public: void hkpJacobian1dAngularSchema::init(class hkp2AngJacobian const &);
// public: void hkpJacobian1dAngularFrictionSchema::init1dAngularFriction(class hkp2AngJacobian const &, float);
// public: void hkpJacobian1dFrictionSchema::init1dFriction(class hkp1Lin2AngJacobian const &, float);
// public: void hkpJacobian1dBilateralUserTauSchema::init1dBilateralUserTau(class hkp1Lin2AngJacobian const &, float, float);
// public: void hkpJacobian1dLinearLimitsSchema::init1dLinearLimits(class hkp1Lin2AngJacobian const &, float, float);
// public: float & hkp1Lin2AngJacobian::getRHS(void);
// public: void hkpJacobianSetMassSchema::initSetMass(class hkVector4const &, class hkVector4const &);
// public: void hkpJacobianAddVelocitySchema::initAddVelocity(class hkVector4const &, int);
// public: void hkpJacobianSetCenterOfMassSchema::initAddAngularVelocity(class hkMatrix3const &, class hkMatrix3const &);
// public: class hkVector4const * hkPadSpu<class hkVector4const *>::operator class hkVector4const *(void) const;
// public: class hkpSolverResults * hkPadSpu<class hkpSolverResults *>::val(void) const;
// public: class hkpSolverResults * hkPadSpu<class hkpSolverResults *>::operator->(void) const;
// public: class hkVector4const * hkPadSpu<class hkVector4const *>::val(void) const;
// class hkpSolverResults * hkAddByteOffset<class hkpSolverResults>(class hkpSolverResults *, long);

//hkLoadVelocityAccumulators
//{
//    mangled_ppc("hkLoadVelocityAccumulators");
//};

//hk1dAngularBilateralConstraintBuildJacobian
//{
//    mangled_ppc("hk1dAngularBilateralConstraintBuildJacobian");
//};

//hk1dAngularFrictionBuildJacobian
//{
//    mangled_ppc("hk1dAngularFrictionBuildJacobian");
//};

//hk1dLinearFrictionBuildJacobian
//{
//    mangled_ppc("hk1dLinearFrictionBuildJacobian");
//};

//hk1dLinearBilateralConstraintBuildJacobian
//{
//    mangled_ppc("hk1dLinearBilateralConstraintBuildJacobian");
//};

//hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs
//{
//    mangled_ppc("hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs");
//};

//void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(class hkp1dLinearBilateralConstraintInfo const &, class hkpConstraintQueryIn const &, class hkp1Lin2AngJacobian &, float)
//{
//    mangled_ppc("?hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline@@YAXABVhkp1dLinearBilateralConstraintInfo@@ABVhkpConstraintQueryIn@@AAVhkp1Lin2AngJacobian@@M@Z");
//};

//hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema
//{
//    mangled_ppc("hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema");
//};

//hk1dLinearBilateralConstraintUserTauBuildJacobian
//{
//    mangled_ppc("hk1dLinearBilateralConstraintUserTauBuildJacobian");
//};

//hk1dLinearLimitBuildJacobian
//{
//    mangled_ppc("hk1dLinearLimitBuildJacobian");
//};

//hkStabilizedBallSocketConstraintBuildJacobian_noSchema
//{
//    mangled_ppc("hkStabilizedBallSocketConstraintBuildJacobian_noSchema");
//};

//hkSetInvMassBuildJacobian
//{
//    mangled_ppc("hkSetInvMassBuildJacobian");
//};

//hkAddVelocityBuildJacobian
//{
//    mangled_ppc("hkAddVelocityBuildJacobian");
//};

//hkSetCenterOfMassBuildJacobian
//{
//    mangled_ppc("hkSetCenterOfMassBuildJacobian");
//};

//public: void hkpJacobian1dAngularSchema::init(class hkp2AngJacobian const &)
//{
//    mangled_ppc("?init@hkpJacobian1dAngularSchema@@QAAXABVhkp2AngJacobian@@@Z");
//};

//public: void hkpJacobian1dAngularFrictionSchema::init1dAngularFriction(class hkp2AngJacobian const &, float)
//{
//    mangled_ppc("?init1dAngularFriction@hkpJacobian1dAngularFrictionSchema@@QAAXABVhkp2AngJacobian@@M@Z");
//};

//public: void hkpJacobian1dFrictionSchema::init1dFriction(class hkp1Lin2AngJacobian const &, float)
//{
//    mangled_ppc("?init1dFriction@hkpJacobian1dFrictionSchema@@QAAXABVhkp1Lin2AngJacobian@@M@Z");
//};

//public: void hkpJacobian1dBilateralUserTauSchema::init1dBilateralUserTau(class hkp1Lin2AngJacobian const &, float, float)
//{
//    mangled_ppc("?init1dBilateralUserTau@hkpJacobian1dBilateralUserTauSchema@@QAAXABVhkp1Lin2AngJacobian@@MM@Z");
//};

//public: void hkpJacobian1dLinearLimitsSchema::init1dLinearLimits(class hkp1Lin2AngJacobian const &, float, float)
//{
//    mangled_ppc("?init1dLinearLimits@hkpJacobian1dLinearLimitsSchema@@QAAXABVhkp1Lin2AngJacobian@@MM@Z");
//};

//public: float & hkp1Lin2AngJacobian::getRHS(void)
//{
//    mangled_ppc("?getRHS@hkp1Lin2AngJacobian@@QAAAAMXZ");
//};

//public: void hkpJacobianSetMassSchema::initSetMass(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?initSetMass@hkpJacobianSetMassSchema@@QAAXABVhkVector4@@0@Z");
//};

//public: void hkpJacobianAddVelocitySchema::initAddVelocity(class hkVector4const &, int)
//{
//    mangled_ppc("?initAddVelocity@hkpJacobianAddVelocitySchema@@QAAXABVhkVector4@@H@Z");
//};

//public: void hkpJacobianSetCenterOfMassSchema::initAddAngularVelocity(class hkMatrix3const &, class hkMatrix3const &)
//{
//    mangled_ppc("?initAddAngularVelocity@hkpJacobianSetCenterOfMassSchema@@QAAXABVhkMatrix3@@0@Z");
//};

//public: class hkVector4const * hkPadSpu<class hkVector4const *>::operator class hkVector4const *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PBVhkVector4@@@@QBAPBVhkVector4@@XZ");
//};

//public: class hkpSolverResults * hkPadSpu<class hkpSolverResults *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAVhkpSolverResults@@@@QBAPAVhkpSolverResults@@XZ");
//};

//public: class hkpSolverResults * hkPadSpu<class hkpSolverResults *>::operator->(void) const
//{
//    mangled_ppc("??C?$hkPadSpu@PAVhkpSolverResults@@@@QBAPAVhkpSolverResults@@XZ");
//};

//public: class hkVector4const * hkPadSpu<class hkVector4const *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PBVhkVector4@@@@QBAPBVhkVector4@@XZ");
//};

//class hkpSolverResults * hkAddByteOffset<class hkpSolverResults>(class hkpSolverResults *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@VhkpSolverResults@@@@YAPAVhkpSolverResults@@PAV0@J@Z");
//};

