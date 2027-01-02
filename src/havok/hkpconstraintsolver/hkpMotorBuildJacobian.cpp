#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include <ppcintrinsics.h>
#include <float.h>

#include "havok/hkpconstraintsolver/hkpMotorBuildJacobian.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpPositionConstraintMotor.h"
#include "havok/hkpdynamics/hkpVelocityConstraintMotor.h"
#include "havok/hkpdynamics/hkpSpringDamperConstraintMotor.h"
#include "havok/hkpdynamics/hkpCallbackConstraintMotor.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

extern __vector4 const hkQuadReal1111;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkSimdReal hkVector4::horizontalAdd4() const
{
    hkSimdReal result;
    result.getQuad() = __vdot4fp(*reinterpret_cast<__vector4 const *>(&m_quad), hkQuadReal1111);
    return result;
}

hkRotation const & hkpVelocityAccumulator::getCoreFromWorldMatrix() const
{
    return m_coreFromWorldMatrix;
}

void hkp1Lin2AngJacobian::setInvJacDiag(float value)
{
    m_angular0(3) = value;
}

void hkp1Lin2AngJacobian::setUserValue(float value)
{
    m_angular1(3) = value;
}

void hkp1Lin2AngJacobian::setRHS(float value)
{
    m_linear0(3) = value;
}

float hkp1Lin2AngJacobian::getInvJacDiag() const
{
    return m_angular0(3);
}

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl"
float hkp1Lin2AngJacobian::getDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b) const
{
    hkp1Lin2AngJacobian const * jac = this;
    float l = hkMath::fabs(static_cast<float>(m_linear0.length3()) - 1.0f);
#line 13
    HK_ASSERT2(0x75d662fb, l < 0.01f, "To call getDiag, the length of the linear part must be 1.0f");

    hkVector4 m0;
    m0.setMul4(jac->m_angular0, jac->m_angular0);
    hkVector4 sqB;
    sqB.setMul4(jac->m_angular1, jac->m_angular1);
    m0.mul4(a.m_invMasses);
    sqB.mul4(b.m_invMasses);
    m0.add4(sqB);
    hkVector4 totalMass;
    totalMass.setAdd4(a.m_invMasses, b.m_invMasses);
    m0.setW(totalMass);
    float dot = m0.horizontalAdd4();
    return dot + FLT_EPSILON;
}
#undef __FILE_HAVOK__

void hkJacobianBuilder::flush()
{
}

void hkJacobianBuilder::buildLinearEnd(hkp1Lin2AngJacobian & jac)
{
}

void hkJacobianBuilder::buildLinearBegin(
    hkpVelocityAccumulator const * accA,
    hkpVelocityAccumulator const * accB,
    hkVector4 const & pivot,
    hkVector4 const & direction,
    float virtualMassFactor,
    hkp1Lin2AngJacobian & jac)
{
    jac.m_linear0 = direction;

    hkVector4 armB;
    hkVector4 cA;
    hkVector4 dXrB;
    float diag;
    hkVector4 armA;

    armA.setSub4(pivot, accA->getCenterOfMassInWorld());
    armB.setSub4(pivot, accB->getCenterOfMassInWorld());

    cA.setCross(armA, direction);
    dXrB.setCross(direction, armB);

    jac.m_angular0._setRotatedDir(accA->getCoreFromWorldMatrix(), cA);
    jac.m_angular1._setRotatedDir(accB->getCoreFromWorldMatrix(), dXrB);

    diag = jac.getDiag(*accA, *accB);
    jac.setUserValue(diag);
    jac.setInvJacDiag(virtualMassFactor / diag);
}

hkp1dMotorSolverInfo & hkpJacobian1dLinearMotorSchema::init1dLinearMotor(hkp1Lin2AngJacobian const & jac)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_MOTOR);
    return m_motorInfo;
}

#define __FILE_HAVOK__ ".\\Constraint\\Motor\\hkpMotorBuildJacobian.cpp"
extern "C" void hkCalcMotorData(
    hkpConstraintMotor const * motor,
    hkpConstraintMotorInput const & input,
    hkpConstraintMotorOutput & output)
{
    float outMaxForce;
    float tau;
    float minForce;
    float targetPos;
    float motorDamping;
    float targetVel;

    switch (motor->getType())
    {
    case hkpConstraintMotor::TYPE_POSITION:
        {
            hkpPositionConstraintMotor const * motorPos = static_cast<hkpPositionConstraintMotor const *>(motor);
            float absPos;
            float constStep;
            float recovered;
            float deltaTarget = input.m_deltaTarget;
            float error = input.m_positionError;
            float desired = error * motorPos->m_proportionalRecoveryVelocity * input.m_stepInfo->m_subStepDeltaTime;
            recovered = error - desired;
            constStep = motorPos->m_constantRecoveryVelocity * input.m_stepInfo->m_subStepDeltaTime;
            if (hkMath::fabs(recovered) > constStep)
            {
                desired += (recovered > 0.0f) ? constStep : -constStep;
            }
            else
            {
                desired = error;
            }
            absPos = hkMath::fabs(error);
            desired = hkMath::clamp(
                desired,
                -absPos - input.m_lastResults.m_internalSolverData,
                absPos - input.m_lastResults.m_internalSolverData);
            targetVel = (deltaTarget + desired) * input.m_stepInfo->m_frameDeltaTime;
            targetPos = input.m_lastResults.m_internalSolverData;
            outMaxForce = motorPos->m_maxForce;
            minForce = -outMaxForce;
            tau = motorPos->m_tau;
            motorDamping = motorPos->m_damping;
        }
        break;

    case hkpConstraintMotor::TYPE_VELOCITY:
        {
            hkpVelocityConstraintMotor const * velMotor = static_cast<hkpVelocityConstraintMotor const *>(motor);
            if (velMotor->m_useVelocityTargetFromConstraintTargets)
            {
                targetVel = (input.m_deltaTarget + input.m_positionError) * input.m_stepInfo->m_frameDeltaTime;
            }
            else
            {
                targetVel = velMotor->m_velocityTarget;
            }
            targetPos = input.m_lastResults.m_internalSolverData;
            tau = velMotor->m_tau;
            motorDamping = velMotor->m_tau;
            outMaxForce = velMotor->m_maxForce;
            minForce = velMotor->m_minForce;
        }
        break;

    case hkpConstraintMotor::TYPE_SPRING_DAMPER:
        {
            hkpSpringDamperConstraintMotor const * spring = static_cast<hkpSpringDamperConstraintMotor const *>(motor);
            targetVel = 0.0f;
            targetPos = input.m_deltaTarget + input.m_positionError;
            float mEff = 1.0f / static_cast<float>(input.m_invJacDiag);
            float dt = input.m_stepInfo->m_invSubStepDeltaTime;
            float k = spring->m_springConstant * dt * dt * mEff;
            tau = hkMath::clamp(k, 0.0f, 1.0f);
            float rawDamping = spring->m_springDamping * dt * mEff;
            motorDamping = hkMath::clamp(rawDamping, 0.0f, 1.0f);
            outMaxForce = spring->m_maxForce;
            minForce = spring->m_minForce;
        }
        break;

    case hkpConstraintMotor::TYPE_CALLBACK:
        {
            hkpCallbackConstraintMotor const * cbMotor = static_cast<hkpCallbackConstraintMotor const *>(motor);
            cbMotor->m_callbackFunc(*cbMotor, &input, &output);
            return;
        }
        break;

    default:
#line 144
        HK_ASSERT2(0xaf74ef35, false, "Unknown motor type.");
        return;
    }

    output.m_maxForce = targetVel;
    output.m_targetVelocity = targetPos;
    output.m_minForce = outMaxForce;
    output.m_tau = minForce;
    output.m_damping = tau;
    output.m_invVirtualMass = motorDamping;
}
#undef __FILE_HAVOK__

extern "C" void hk1dLinearVelocityMotorBeginJacobian(
    hkVector4 const & dir,
    hkVector4 const & pivot,
    hkpConstraintQueryIn const & in,
    hkp1Lin2AngJacobian & jac,
    hkp1dBilateralConstraintStatus & status)
{
    hkpVelocityAccumulator const * bodyA = in.m_bodyA;
    hkpVelocityAccumulator const * bodyB = in.m_bodyB;
    hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, pivot, dir, 1.0f, jac);
    hkJacobianBuilder::buildLinearEnd(jac);
    hkJacobianBuilder::flush();
    status.m_invJacDiag = jac.getInvJacDiag();
}

extern "C" void hk1dLinearVelocityMotorCommitJacobian(
    hkp1dConstraintMotorInfo const & info,
    hkpConstraintQueryIn const & in,
    hkp1Lin2AngJacobian & jac,
    hkpConstraintQueryOut & out)
{
    float desiredRhs = info.m_targetVelocity * in.m_invMicroStepDeltaTime;
    jac.setRHS(desiredRhs);
    hkpJacobian1dLinearMotorSchema * jacobianSchema = reinterpret_cast<hkpJacobian1dLinearMotorSchema *>(out.m_jacobianSchemas.val());
    hkp1dMotorSolverInfo & infoOut = jacobianSchema->init1dLinearMotor(jac);
    infoOut.m_maxImpulse = info.m_minForce * in.m_microStepDeltaTime;
    infoOut.m_minImpulse = info.m_tau * in.m_microStepDeltaTime;
    infoOut.m_targetVelocity = info.m_maxForce;
    infoOut.m_tau = info.m_damping;
    infoOut.m_damping = info.m_invVirtualMass;
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(jacobianSchema + 1);
}

/* ---------- private code */
