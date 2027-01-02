#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_BUILD_JACOBIAN_FROM_ATOMS_INTERNAL

/* ---------- headers */

#include <float.h>

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpconstraintsolver/hkpBuildJacobianFromAtoms.h"
#include "havok/hkpconstraintsolver/hkpSimpleContactConstraintInfo.h"
#include "havok/hkpconstraintsolver/hkpBuildJacobianFromAtomsInternal.h"

/* ---------- constants */

static hkUint8 const s_axisByteOffsets[9] = { 0, 16, 32, 0, 16, 32, 0, 16, 32 };
static float const HK_REAL_MAX_VAL = 3.40282e38f;
static float const HK_REAL_PI_VAL = 3.14159265358979323846f;
static float const HK_REAL_TWO_PI_VAL = 6.28318530717958647692f;

#define __FILE_HAVOK__ ".\\Constraint\\Atom\\hkpBuildJacobianFromAtoms.cpp"

/* ---------- prototypes */

static void hkSkipSolverResults(unsigned char numResults, hkpConstraintQueryOut & out);
static void hkUndoBeginConstraints(hkpConstraintQueryOut & out);
static void hkInitHeader(hkpConstraintQueryIn const & in, hkpSolverResults * results, int stride, hkpConstraintQueryOut & out);
static void _hkBeginConstraints(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, hkpSolverResults * results, int stride);
static void _hk1dAngularLimitBuildJacobian(hkp1dAngularLimitInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);
static void _hk1dAngularVelocityMotorBeginJacobian(hkVector4 const & axis, hkpConstraintQueryIn const & in, hkp2AngJacobian & jac, hkp1dBilateralConstraintStatus & status);
static void _hk1dAngularVelocityMotorCommitJacobian(hkp1dConstraintMotorInfo & info, hkpConstraintQueryIn const & in, hkp2AngJacobian & jac, hkpConstraintQueryOut & out);
static void _hkBallSocketConstraintComputeStabilizedRhs(
    hkpVelocityAccumulator const * accA,
    hkpVelocityAccumulator const * accB,
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    float rhsFactor,
    float stabilizationFactor,
    hkVector4 & rhsOut);
static void _hkBallSocketConstraintBuildJacobian(
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out,
    float maxImpulse,
    float stabilizationFactor);
static void setLocalTransform(hkTransform const & local, hkTransform const & body, hkTransform & out);
static hkpSimpleContactConstraintAtom * getContactAtom(hkpModifierConstraintAtom const & atom);
static void hkPulleyConstraintBuildJacobian(hkpPulleyConstraintInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

/* ---------- helpers / inlines emitted in this TU */

hkpVelocityAccumulator::hkpVelocityAccumulator(hkpVelocityAccumulator const & other)
    : m_type(other.m_type),
      m_deactivationClass(other.m_deactivationClass),
      m_gravityFactor(other.m_gravityFactor),
      m_coreFromWorldMatrix((
          reinterpret_cast<__vector4 &>(m_linearVel) = reinterpret_cast<__vector4 const &>(other.m_linearVel),
          reinterpret_cast<__vector4 &>(m_angularVel) = reinterpret_cast<__vector4 const &>(other.m_angularVel),
          reinterpret_cast<__vector4 &>(m_invMasses) = reinterpret_cast<__vector4 const &>(other.m_invMasses),
          reinterpret_cast<__vector4 &>(m_scratch0) = reinterpret_cast<__vector4 const &>(other.m_scratch0),
          other.m_coreFromWorldMatrix))
{
}

void hkpJacobianShiftSolverResultsPointerSchema::initShiftSolverResultsPointer(unsigned char numSolverResults)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS);
    m_numSolverResults = numSolverResults;
}

void hkpJacobian1dBilateralSchema::init1dBilateral(hkp1Lin2AngJacobian const & jac, float maxImpulse)
{
    if (maxImpulse == HK_REAL_MAX_VAL)
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL);
    }
    else
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL_WITH_IMPULSE_LIMIT);
        m_jacobian.setUserValue(maxImpulse);
    }
}

void hkpJacobian1dAngularLimitsSchema::init1dAngularLimits(hkp2AngJacobian const & jac, float minRhs, float maxRhs, float tauFactor)
{
    m_minRhs = minRhs;
    m_maxRhs = maxRhs;
    m_tauFactor = tauFactor;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_LIMITS);
}

hkp1dMotorSolverInfo & hkpJacobian1dAngularMotorSchema::init1dAngularMotor(hkp2AngJacobian const & jac)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_MOTOR);
    return m_motorInfo;
}

void hkpJacobian1dPulleySchema::init1dPulleySchema(hkp2Lin2AngJacobian const & jac)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_PULLEY);
}

void hkp2AngJacobian::setInvJacDiag(float value)
{
    m_angular0(3) = value;
}

float hkp2AngJacobian::getInvJacDiag() const
{
    return m_angular0(3);
}

float hkp2AngJacobian::getAngularDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b) const
{
    hkp2AngJacobian const * jac = this;
    hkVector4 m0;
    m0.setMul4(jac->m_angular0, jac->m_angular0);
    hkVector4 m1;
    m1.setMul4(jac->m_angular1, jac->m_angular1);
    m0.mul4(a.m_invMasses);
    m1.mul4(b.m_invMasses);
    m0.add4(m1);
    float minDiag;
    float diagSum;
    minDiag = FLT_EPSILON;
    diagSum = m0.horizontalAdd3();
    return diagSum + minDiag;
}

void hkp2Lin2AngJacobian::setRHS(float value)
{
    m_linear0(3) = value;
}

void hkp2Lin2AngJacobian::setInvJacDiag(float value)
{
    m_angular0(3) = value;
}

float hkp2Lin2AngJacobian::getDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, float leverageOnBodyB) const
{
    hkp2Lin2AngJacobian const * jac = this;
    hkVector4 m0;
    m0.setMul4(jac->m_angular0, jac->m_angular0);
    hkVector4 m1;
    m1.setMul4(jac->m_angular1, jac->m_angular1);
    m0.mul4(a.m_invMasses);
    m1.mul4(b.m_invMasses);
    leverageOnBodyB *= leverageOnBodyB;
    m0.add4(m1);
    float wDot;
    float dot;
    wDot = a.m_invMasses(3) + b.m_invMasses(3) * leverageOnBodyB + FLT_EPSILON;
    dot = m0.horizontalAdd3();
    return dot + wDot;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianHeaderSchema.h"
void hkpJacobianHeaderSchema::initHeader(
    hkpConstraintInstance * instance,
    int bodyA,
    int bodyB,
    hkpSolverResults * results,
    int solverResultStriding)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_HEADER);
    m_bodyA = static_cast<unsigned short>(bodyA);
    m_bodyB = static_cast<unsigned short>(bodyB);
    m_results = results;
    m_constraintInstance = instance;
#line 72
    HK_ASSERT2(0xad789ddd, solverResultStriding < 0xf00, "Solver results striding to large.");
#line 73
    HK_ASSERT2(0xad7866dd, (solverResultStriding & 0x3) == 0, "Solver results strinding not a multiple of 4!");
    reinterpret_cast<unsigned char *>(this)[1] = static_cast<unsigned char>(solverResultStriding);
}
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Atom\\hkpBuildJacobianFromAtoms.cpp"

/* ---------- hkJacobianBuilder */

void hkJacobianBuilder::initBuilder(hkpVelocityAccumulator const * accA, hkpVelocityAccumulator const * accB, float virtMassFactor)
{
    hkVector4Util::reserveRegisters(0x0fff0000);
}

void hkJacobianBuilder::buildLinearAndRhs(
    hkpVelocityAccumulator const * accA,
    hkpVelocityAccumulator const * accB,
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    hkVector4 const & direction,
    float rhsFactor,
    float virtualMassFactor,
    hkp1Lin2AngJacobian & jac)
{
    jac.m_linear0 = direction;

    hkVector4 armA;
    armA.setSub4(pivotA, accA->getCenterOfMassInWorld());
    hkVector4 armB;
    armB.setSub4(pivotB, accB->getCenterOfMassInWorld());

    hkVector4 delta;
    hkVector4 aCrossD;
    aCrossD.setCross(armA, direction);
    hkVector4 dCrossB;
    dCrossB.setCross(direction, armB);

    jac.m_angular0._setRotatedDir(accA->getCoreFromWorldMatrix(), aCrossD);
    jac.m_angular1._setRotatedDir(accB->getCoreFromWorldMatrix(), dCrossB);

    float diag = jac.getDiag(*accA, *accB);
    jac.setUserValue(diag);
    jac.setInvJacDiag(virtualMassFactor / diag);

    delta.setSub4(pivotB, pivotA);
    float rhs = static_cast<float>(delta.dot3(direction)) * rhsFactor;
    jac.setRHS(rhs);
}

void hkJacobianBuilder::buildLinearEnd(hkp1Lin2AngJacobian & jac, float error, float rhsFactor)
{
    jac.setRHS(error * rhsFactor);
}

void hkJacobianBuilder::buildAngularBegin(
    hkpVelocityAccumulator const * accA,
    hkpVelocityAccumulator const * accB,
    hkVector4 const & axis,
    float virtualMassFactor,
    hkp2AngJacobian & jac)
{
    hkVector4Util::reserveRegisters(0xf0000000);
    hkVector4 negAxis;
    negAxis.setNeg4(axis);
    jac.m_angular0._setRotatedDir(accA->getCoreFromWorldMatrix(), axis);
    jac.m_angular1._setRotatedDir(accB->getCoreFromWorldMatrix(), negAxis);
    float diag = jac.getAngularDiag(*accA, *accB);
    jac.setInvJacDiag(virtualMassFactor / diag);
}

void hkJacobianBuilder::buildAngularEnd(hkp2AngJacobian & jac, float error, float rhsFactor)
{
    jac.setAngularRhs(error * rhsFactor);
    hkVector4Util::releaseRegisters(0xf0000000);
}

void hkJacobianBuilder::buildAngularEnd(hkp2AngJacobian & jac)
{
    hkVector4Util::releaseRegisters(0xf0000000);
}

void hkJacobianBuilder::build2LinearAndRhs(build2LinearAndRhsInfo const & info, hkp2Lin2AngJacobian & jac)
{
    hkVector4 crossVecB;
    hkVector4 arm0;
    hkVector4 dLen;
    hkVector4 angV0;
    hkVector4 crossVecA;
    hkVector4 matB;
    hkVector4 armB;
    float lenPul;
    float rhsA;

    crossVecB.setMul4(hkSimdReal::create(info.m_leverageOnBodyB), info.m_directionB);
    jac.m_linear0 = info.m_directionA;
    jac.m_linear1 = crossVecB;

    arm0.setSub4(info.m_pivotA, info.m_accA->getCenterOfMassInWorld());
    armB.setSub4(info.m_pivotB, info.m_accB->getCenterOfMassInWorld());

    crossVecA.setCross(arm0, info.m_directionA);
    angV0.setCross(crossVecB, armB);

    jac.m_angular0._setRotatedDir(info.m_accA->getCoreFromWorldMatrix(), crossVecA);
    jac.m_angular1._setRotatedDir(info.m_accB->getCoreFromWorldMatrix(), angV0);

    float jacDiag = jac.getDiag(*info.m_accA, *info.m_accB, info.m_leverageOnBodyB);
    jac.setInvJacDiag(info.m_virtualMassFactor / jacDiag);

    matB.setSub4(info.m_fixedPivotA, info.m_pivotA);
    dLen.setSub4(info.m_pivotB, info.m_fixedPivotB);

    lenPul = static_cast<float>(matB.length3());
    lenPul += static_cast<float>(dLen.length3()) * info.m_leverageOnBodyB;
    lenPul -= info.m_ropeLength;
    rhsA = lenPul * info.m_rhsFactor;
    jac.setRHS(rhsA);
}

/* ---------- utility functions */

void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    hkVector4 const & twistAxisAinWorld,
    hkVector4 const & twistAxisBinWorld,
    hkVector4 const & planeAxisAinWorld,
    hkVector4 const & planeAxisBinWorld,
    hkVector4 & axisOut,
    hkPadSpu<float> & angleOut,
    hkPadSpu<float> & tauMaxOut)
{
    float lenTwist;
    hkVector4 dLen;

    dLen.setAdd4(twistAxisBinWorld, twistAxisAinWorld);
    lenTwist = dLen.length3();
    if (lenTwist > 1e-16f)
    {
        tauMaxOut = lenTwist * 0.5f;
        dLen.mul4(1.0f / lenTwist);
    }
    else
    {
        tauMaxOut = 0.0f;
        dLen = twistAxisBinWorld;
    }

    hkRotation colA0;
    {
        hkVector4 & rhsOut = colA0.getColumn(0);
        hkVector4 & angle = colA0.getColumn(1);
        hkVector4 & rhsA = colA0.getColumn(2);
        rhsOut = dLen;
        angle.setCross(dLen, planeAxisBinWorld);
        rhsA.setCross(angle, rhsOut);
    }

    float curError;
    float colA1;
    float colA2;
    colA2 = colA0.getColumn(1).dot3(planeAxisAinWorld);
    colA1 = colA0.getColumn(2).dot3(planeAxisAinWorld);
    curError = hkMath_atan2fApproximation(colA2, colA1);
    angleOut = curError;
    axisOut = dLen;
}

static void hkSkipSolverResults(unsigned char numResults, hkpConstraintQueryOut & out)
{
    hkpJacobianShiftSolverResultsPointerSchema * schema =
        reinterpret_cast<hkpJacobianShiftSolverResultsPointerSchema *>(out.m_jacobianSchemas.val());
    schema->initShiftSolverResultsPointer(numResults);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) + 16);
}

static void hkUndoBeginConstraints(hkpConstraintQueryOut & out)
{
    hkpJacobianSchema * schema = out.m_jacobianSchemas.val();
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) - 16);
}

static void hkInitHeader(hkpConstraintQueryIn const & in, hkpSolverResults * results, int stride, hkpConstraintQueryOut & out)
{
    hkpJacobianHeaderSchema * schema = reinterpret_cast<hkpJacobianHeaderSchema *>(out.m_jacobianSchemas.val());
    schema->initHeader(in.m_constraintInstance, in.m_accumulatorAIndex, in.m_accumulatorBIndex, results, stride);
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) + 16);
}

static void _hkBeginConstraints(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, hkpSolverResults * results, int solverResultStriding)
{
    hkpJacobianHeaderSchema * schema = reinterpret_cast<hkpJacobianHeaderSchema *>(out.m_jacobianSchemas.val());
#line 1450
    HK_ASSERT2(0xad789aeb, solverResultStriding <= 0xffff, "Solver results striding too large");
    schema->initHeader(in.m_constraintInstance, in.m_accumulatorAIndex, in.m_accumulatorBIndex, results, static_cast<unsigned short>(solverResultStriding));
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) + 16);
    hkJacobianBuilder::initBuilder(in.m_bodyA, in.m_bodyB, in.m_invMicroStepDeltaTime);
}

extern "C" void hkBeginConstraints(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out, hkpSolverResults * results, int stride)
{
    _hkBeginConstraints(in, out, results, stride);
}

/* ---------- angular limit / motor helpers */

static void _hk1dAngularLimitBuildJacobian(hkp1dAngularLimitInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkp2AngJacobian * jac = reinterpret_cast<hkp2AngJacobian *>(out.m_jacobianSchemas.val());
    float linDiag;
    float angDiag;
    hkpJacobian1dAngularLimitsSchema * outSchema;
    float tauFactor = info.m_angularLimitsTauFactor;
    float rhsCurr;
    float maxRhs;

    hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, info.m_constrainedAxis, tauFactor, *jac);

    linDiag = -static_cast<float>(in.m_invMicroStepDeltaTime);
    angDiag = info.m_minAngle * linDiag * tauFactor;
    maxRhs = info.m_maxAngle * linDiag * tauFactor;
    rhsCurr = info.m_currentAngle * linDiag;

    hkJacobianBuilder::buildAngularEnd(*jac, rhsCurr, 1.0f);

    outSchema = reinterpret_cast<hkpJacobian1dAngularLimitsSchema *>(out.m_jacobianSchemas.val());
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(outSchema) + 48);
    hkJacobianBuilder::flush();
    outSchema->init1dAngularLimits(*jac, angDiag, maxRhs, tauFactor);
}

extern "C" void hk1dAngularLimitBuildJacobian(hkp1dAngularLimitInfo const & info, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    _hk1dAngularLimitBuildJacobian(info, in, out);
}

static void _hk1dAngularVelocityMotorBeginJacobian(
    hkVector4 const & axis,
    hkpConstraintQueryIn const & in,
    hkp2AngJacobian & jac,
    hkp1dBilateralConstraintStatus & status)
{
    hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, axis, 1.0f, jac);
    hkJacobianBuilder::buildAngularEnd(jac);
    hkJacobianBuilder::flush();
    status.m_invJacDiag = jac.getInvJacDiag();
}

extern "C" void hk1dAngularVelocityMotorBeginJacobian(
    hkVector4 const & axis,
    hkpConstraintQueryIn const & in,
    hkp2AngJacobian & jac,
    hkp1dBilateralConstraintStatus & status)
{
    _hk1dAngularVelocityMotorBeginJacobian(axis, in, jac, status);
}

static void _hk1dAngularVelocityMotorCommitJacobian(
    hkp1dConstraintMotorInfo & info,
    hkpConstraintQueryIn const & in,
    hkp2AngJacobian & jac,
    hkpConstraintQueryOut & out)
{
    float targetVel = info.m_targetVelocity * in.m_invMicroStepDeltaTime;
    jac.setAngularRhs(targetVel);

    hkpJacobian1dAngularMotorSchema * jSchema = reinterpret_cast<hkpJacobian1dAngularMotorSchema *>(out.m_jacobianSchemas.val());
    hkp1dMotorSolverInfo * results = &jSchema->init1dAngularMotor(jac);
    results->m_maxImpulse = info.m_minForce * in.m_microStepDeltaTime;
    results->m_minImpulse = info.m_tau * in.m_microStepDeltaTime;
    results->m_targetVelocity = info.m_maxForce;
    results->m_tau = info.m_damping;
    results->m_damping = info.m_invVirtualMass;
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(jSchema) + 64);
}

extern "C" void hk1dAngularVelocityMotorCommitJacobian(
    hkp1dConstraintMotorInfo const & info,
    hkpConstraintQueryIn const & in,
    hkp2AngJacobian & jac,
    hkpConstraintQueryOut & out)
{
    _hk1dAngularVelocityMotorCommitJacobian(const_cast<hkp1dConstraintMotorInfo &>(info), in, jac, out);
}

/* ---------- ball socket / stiff spring / bridge */

extern "C" void hkBallSocketConstraintBuildJacobian_noSchema(
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    hkpConstraintQueryIn const & in,
    hkp1Lin2AngJacobian * jacobians)
{
    hkVector4 const * dir;
    hkpVelocityAccumulator const * accumulatorB;
    hkpVelocityAccumulator const * accA;
    accA = in.m_bodyA;
    accumulatorB = in.m_bodyB;
    dir = &hkTransform::getIdentity().getRotation().getColumn(0);
    for (int i = 0; i < 3; ++i)
    {
        hkJacobianBuilder::buildLinearAndRhs(accA, accumulatorB, pivotA, pivotB, *dir, in.m_rhsFactor, in.m_virtualMassFactor, jacobians[i]);
        ++dir;
    }
    hkJacobianBuilder::flush();
}

static void _hkBallSocketConstraintComputeStabilizedRhs(
    hkpVelocityAccumulator const * accA,
    hkpVelocityAccumulator const * accB,
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    float rhsFactor,
    float stabilizationFactor,
    hkVector4 & rhsOut)
{
    hkVector4 arm0;
    hkVector4 angV1;
    hkVector4 deltaVecA;
    hkSimdReal arm1(1.0f / rhsFactor * stabilizationFactor);
    hkVector4 angV0;
    hkVector4 dCrossB;
    hkVector4 prevTarget;

    rhsOut.setSub4(pivotB, pivotA);

    arm0.setSub4(pivotA, accA->getCenterOfMassInWorld());
    angV0.setSub4(pivotB, accB->getCenterOfMassInWorld());

    hkRotation const & rotMatB = accA->getCoreFromWorldMatrix();
    prevTarget.setRotatedInverseDir(rotMatB, accA->m_angularVel);
    hkRotation const & rotMatA = accB->getCoreFromWorldMatrix();
    deltaVecA.setRotatedInverseDir(rotMatA, accB->m_angularVel);

    dCrossB.setCross(arm0, prevTarget);
    angV1.setCross(angV0, deltaVecA);

    rhsOut.addMul4(arm1, angV1);
    rhsOut.subMul4(arm1, dCrossB);
}

static void _hkBallSocketConstraintBuildJacobian(
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out,
    float maxImpulse,
    float stabilizationFactor)
{
    hkpVelocityAccumulator const * pAccB;
    hkpJacobianSchema * schema;
    hkpVelocityAccumulator const * pAccA;
    hkVector4 rhsVec;
    hkVector4 const * dir;

    pAccA = in.m_bodyA;
    pAccB = in.m_bodyB;
    schema = out.m_jacobianSchemas.val();
#line 92
    HK_ASSERT2(0xad567dbb, 0 == (hkUlong(schema) & 0xf), "Schema buffer entry is not 16-byte aligned.");

    _hkBallSocketConstraintComputeStabilizedRhs(pAccA, pAccB, pivotA, pivotB, in.m_rhsFactor, stabilizationFactor, rhsVec);

    dir = &hkTransform::getIdentity().getRotation().getColumn(0);
    for (int i = 0; i < 3; ++i)
    {
        hkp1Lin2AngJacobian * jac = reinterpret_cast<hkp1Lin2AngJacobian *>(schema);
        hkJacobianBuilder::buildLinearAndRhs(pAccA, pAccB, pivotA, pivotB, *dir, in.m_rhsFactor, in.m_virtualMassFactor, *jac);
        hkJacobianBuilder::buildLinearEnd(*jac, rhsVec(i), in.m_rhsFactor);
        hkJacobianBuilder::flush();
        reinterpret_cast<hkpJacobian1dBilateralSchema *>(schema)->init1dBilateral(*jac, maxImpulse);
        schema = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) + 48);
        ++dir;
    }
    out.m_jacobianSchemas = schema;
}

static void buildJacobianFromBallSocketAtom(
    hkpBallSocketConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    _hkBallSocketConstraintBuildJacobian(bodyA.getTranslation(), bodyB.getTranslation(), in, out, atom.m_maxImpulse, atom.m_stabilizationFactor);
}

static void buildJacobianFromStiffSpringAtom(
    hkpStiffSpringConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    float length;
    hkp1dLinearBilateralConstraintInfo sInfo;
    hkVector4 delta;

    sInfo.m_pivotA = bodyA.getTranslation();
    sInfo.m_pivotB = bodyB.getTranslation();

    delta.setSub4(sInfo.m_pivotA, sInfo.m_pivotB);
    length = delta.length3();
    if (length <= FLT_EPSILON)
    {
        sInfo.m_direction = hkTransform::getIdentity().getColumn(0);
        length = 0.0f;
    }
    else
    {
        sInfo.m_direction = delta;
        sInfo.m_direction.mul4(1.0f / length);
    }

    float springRhs = atom.m_length - length;
    hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs(sInfo, in, out, springRhs);
}

static void callBridgeFromAtom(
    hkpBridgeConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform & bodyA,
    hkTransform & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUndoBeginConstraints(out);
    atom.m_buildJacobianFunc(atom.m_constraintData, in, out);
}

/* ---------- local transform atoms */

static void setLocalTransform(hkTransform const & local, hkTransform const & body, hkTransform & out)
{
    hkVector4Util::rotatePoints(body.getRotation(), &local.getColumn(0), 4, &out.getColumn(0));
    out.getTranslation().add4(body.getTranslation());
}

static void setLocalTransformsFromAtom(
    hkpSetLocalTransformsConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform & bodyA,
    hkTransform & bodyB,
    hkpConstraintQueryOut const & out)
{
    setLocalTransform(atom.m_transformA, *in.m_transformA.val(), bodyA);
    setLocalTransform(atom.m_transformB, *in.m_transformB.val(), bodyB);
}

static void setLocalTranslationsFromAtom(
    hkpSetLocalTranslationsConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform & bodyA,
    hkTransform & bodyB,
    hkpConstraintQueryOut const & out)
{
    bodyA.getTranslation()._setTransformedPos(*in.m_transformA.val(), atom.m_translationA);
    bodyB.getTranslation()._setTransformedPos(*in.m_transformB.val(), atom.m_translationB);
}

static void setLocalRotationsFromAtom(
    hkpSetLocalRotationsConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform & bodyA,
    hkTransform & bodyB,
    hkpConstraintQueryOut const & out)
{
    hkVector4Util::rotatePoints(in.m_transformA.val()->getRotation(), &atom.m_rotationA.getColumn(0), 4, &bodyA.getRotation().getColumn(0));
    hkVector4Util::rotatePoints(in.m_transformB.val()->getRotation(), &atom.m_rotationB.getColumn(0), 4, &bodyB.getRotation().getColumn(0));
}

/* ---------- linear & angular bilateral / limit / friction / motor atoms */

static void buildJacobianFromLinAtom(
    hkpLinConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkp1dLinearBilateralConstraintInfo info;
    info.m_pivotA = bodyA.getTranslation();
    info.m_pivotB = bodyB.getTranslation();
    info.m_direction = bodyB.getColumn(atom.m_axisIndex);
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
}

static void buildJacobianFromLinSoftAtom(
    hkpLinSoftConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkp1dLinearBilateralUserTauConstraintInfo info;
    info.m_pivotA = bodyA.getTranslation();
    info.m_pivotB = bodyB.getTranslation();
    info.m_direction = bodyB.getColumn(atom.m_axisIndex);
    info.m_tau = atom.m_tau;
    info.m_damping = atom.m_damping;
    hk1dLinearBilateralConstraintUserTauBuildJacobian(info, in, out);
}

static void buildJacobianFromLinLimitAtom(
    hkpLinLimitConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkp1dLinearLimitInfo info;
    info.m_pivotA = bodyA.getTranslation();
    info.m_pivotB = bodyB.getTranslation();
    info.m_min = atom.m_min;
    info.m_max = atom.m_max;
    info.m_direction = bodyB.getColumn(atom.m_axisIndex);
    hk1dLinearLimitBuildJacobian(reinterpret_cast<hkp1dLinearLimitConstraintInfo const &>(info), in, out);
}

static void buildJacobianFrom2dAngAtom(
    hkp2dAngConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    int freeAxisIdx = atom.m_freeRotationAxis;
    int freeAxis0;
    int offset2;
    freeAxis0 = s_axisByteOffsets[atom.m_freeRotationAxis + 1];
    offset2 = s_axisByteOffsets[atom.m_freeRotationAxis + 2];
    hkp1dAngularBilateralConstraintInfo info;
    info.m_axisA = bodyA.getColumn(freeAxisIdx);
    info.m_axisB = *hkAddByteOffsetConst(&bodyB.getColumn(0), freeAxis0);
    info.m_constrainedAxis = *hkAddByteOffsetConst(&bodyB.getColumn(0), offset2);
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);

    info.m_axisB = *hkAddByteOffsetConst(&bodyB.getColumn(0), offset2);
    info.m_constrainedAxis.setNeg4(*hkAddByteOffsetConst(&bodyB.getColumn(0), freeAxis0));
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
}

static void buildJacobianFromAngAtom(
    hkpAngConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkp1dAngularBilateralConstraintInfo info;
    for (int i = atom.m_firstConstrainedAxis; i < atom.m_firstConstrainedAxis + atom.m_numConstrainedAxes; ++i)
    {
        info.m_constrainedAxis = *hkAddByteOffsetConst(&bodyA.getColumn(0), s_axisByteOffsets[i]);
        info.m_axisA = *hkAddByteOffsetConst(&bodyA.getColumn(0), s_axisByteOffsets[i + 1]);
        info.m_axisB = *hkAddByteOffsetConst(&bodyB.getColumn(0), s_axisByteOffsets[i + 2]);
        hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    }
}

static hkResult buildJacobianFromAngLimitAtom(
    hkpAngLimitConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkp1dAngularLimitInfo & info,
    hkpConstraintQueryOut & out)
{
    if (atom.m_isEnabled)
    {
        int offB = atom.m_limitAxis;
        int angle = s_axisByteOffsets[atom.m_limitAxis + 1];
        int dErr = s_axisByteOffsets[atom.m_limitAxis + 2];

        info.m_angularLimitsTauFactor = in.m_maxConstraintViolation * atom.m_angularLimitsTauFactor;
        info.m_constrainedAxis = bodyA.getColumn(offB);

        hkVector4 aAxis;
        aAxis = *hkAddByteOffsetConst(&bodyA.getColumn(0), angle);
        hkVector4 axisA1;
        axisA1 = *hkAddByteOffsetConst(&bodyB.getColumn(0), dErr);
        hkVector4 vecB;
        vecB = bodyB.getColumn(offB);

        info.m_minAngle = atom.m_minAngle;
        info.m_maxAngle = atom.m_maxAngle;

        float sinVal = axisA1.dot3(aAxis);
        hkVector4 axisW;
        axisW.setCross(axisA1, vecB);
        float sqSin = axisW.dot3(aAxis);

        info.m_currentAngle = hkMath_atan2fApproximation(sinVal, sqSin);

        float lAng = -1.0f * reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val())->m_internalSolverData;

        while (lAng - info.m_currentAngle > HK_REAL_PI_VAL)
        {
            info.m_currentAngle = info.m_currentAngle + HK_REAL_TWO_PI_VAL;
        }
        while (info.m_currentAngle - lAng > HK_REAL_PI_VAL)
        {
            info.m_currentAngle = info.m_currentAngle - HK_REAL_TWO_PI_VAL;
        }
        return HK_SUCCESS;
    }
    else
    {
        return HK_FAILURE;
    }
}

static hkResult bulidJacobianFromTwistLimitAtom(
    hkpTwistLimitConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkp1dAngularLimitInfo & info,
    hkpConstraintQueryOut & out)
{
    info.m_constrainedAxis = bodyA.getColumn(atom.m_twistAxis);
    info.m_minAngle = atom.m_minAngle;
    info.m_maxAngle = atom.m_maxAngle;
    hkPadSpu<float> tauMax;
    hkInternalConstraintUtils_inlineCalcRelativeAngle(
        bodyA.getColumn(atom.m_twistAxis),
        bodyB.getColumn(atom.m_twistAxis),
        bodyA.getColumn(atom.m_refAxis),
        bodyB.getColumn(atom.m_refAxis),
        info.m_constrainedAxis,
        info.m_currentAngle,
        tauMax);
    info.m_angularLimitsTauFactor = in.m_maxConstraintViolation * atom.m_angularLimitsTauFactor * tauMax * tauMax;
    return HK_SUCCESS;
}

static hkResult buildJacobianFromConeLimitAtom(
    hkpConeLimitConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkp1dAngularLimitInfo & info,
    hkpConstraintQueryOut & out)
{
    hkVector4 const & aAxis = bodyA.getColumn(atom.m_twistAxisInA);
    hkVector4 const & axA = bodyB.getColumn(atom.m_refAxisInB);

    float factor;
    float angle;
    float angSin;
    float cosAng;
    hkVector4 crossVec;
    float cosAngle;

    crossVec.setCross(aAxis, axA);
    angle = crossVec.lengthSquared3();
    if (angle < FLT_EPSILON)
    {
        return HK_FAILURE;
    }

    angSin = hkMath::sqrt(angle);
    cosAng = aAxis.dot3(axA);

    static float const offset[2] = { 0.0f, 1.5707963705062866f };
    static float const sign[2] = { 1.0f, -1.0f };

    cosAngle = sign[atom.m_angleMeasurementMode] * hkMath_atan2fApproximation(angSin, cosAng) + offset[atom.m_angleMeasurementMode];
    factor = sign[1 - atom.m_angleMeasurementMode];

    info.m_angularLimitsTauFactor = in.m_maxConstraintViolation * atom.m_angularLimitsTauFactor;
    crossVec.mul4(hkMath::sqrtInverse(angle));
    info.m_constrainedAxis.setMul4(factor, crossVec);
    info.m_currentAngle = cosAngle;
    info.m_minAngle = atom.m_minAngle;
    info.m_maxAngle = atom.m_maxAngle;
    return HK_SUCCESS;
}

static hkResult buildJacobianFromStabilizedConeLimitAtom(
    hkpConeLimitConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkp1dAngularLimitInfo & info,
    hkpConstraintQueryOut & out)
{
    hkResult res = buildJacobianFromConeLimitAtom(atom, in, bodyA, bodyB, info, out);
    if (res == HK_SUCCESS && atom.m_memOffsetToAngleOffset > 1)
    {
        float minStepFactor;
        float hDt;
        float errLast;
        float lastErr;
        float hFac;
        float halfFac;
        float offAng;
        float mFac;
        float dtHalf;

        halfFac = *reinterpret_cast<float *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_memOffsetToAngleOffset));
        lastErr = -reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val())->m_internalSolverData;
        offAng = info.m_currentAngle - halfFac;
        hFac = 0.5f;
        dtHalf = 0.05f;
        errLast = lastErr - offAng;
        minStepFactor = in.m_subStepDeltaTime * hFac;
        hDt = hkMath::max2(halfFac * dtHalf, minStepFactor);
        halfFac -= hDt;
        offAng += hDt;
        mFac = 0.5f;
        if (-errLast > mFac * (minStepFactor + hDt * 2.0f) && lastErr != 0.0f)
        {
            halfFac -= errLast;
            offAng += errLast;
        }
        halfFac = hkMath::max2(halfFac, FLT_EPSILON);
        *reinterpret_cast<float *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_memOffsetToAngleOffset)) = halfFac;
        info.m_currentAngle = offAng;
    }
    return res;
}

static void buildJacobianFromAngFrictionAtom(
    hkpAngFrictionConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    if (atom.m_isEnabled && atom.m_maxFrictionTorque != 0.0f)
    {
        hkp1dAngularFrictionInfo afi;
#line 550
        HK_ASSERT2(0xad67bb7a, atom.m_firstFrictionAxis + atom.m_numFrictionAxes <= 3, "afi.m_constraintedDofW will not be properly initialized");
        afi.m_axes = &bodyA.getColumn(atom.m_firstFrictionAxis);
        afi.m_maxFrictionTorque = atom.m_maxFrictionTorque;
        afi.m_numAxes = atom.m_numFrictionAxes;
        afi.m_results = reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
        hk1dAngularFrictionBuildJacobian(afi, in, out);
    }
    else
    {
        hkSkipSolverResults(atom.m_numFrictionAxes, out);
    }
}

static void buildJacobianFromLinMotorAtom(
    hkpLinMotorConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUint8 * curDist = reinterpret_cast<hkUint8 *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_initializedOffset));
    float * sqSin = reinterpret_cast<float *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_previousTargetPositionOffset));

    if (atom.m_isEnabled && atom.m_motor != HK_NULL)
    {
        hkpConstraintMotor const * angCos = atom.m_motor;
        if (!*curDist)
        {
            *sqSin = atom.m_targetPosition;
        }

        hkp1Lin2AngJacobian * mJac = reinterpret_cast<hkp1Lin2AngJacobian *>(out.m_jacobianSchemas.val());
        hkVector4 pMotor;
        hkpConstraintMotorInput cAtom;
        hk1dLinearVelocityMotorBeginJacobian(bodyB.getColumn(atom.m_motorAxis), bodyA.getTranslation(), in, *mJac, cAtom);

        pMotor.setSub4(bodyA.getTranslation(), bodyB.getTranslation());
        cAtom.m_stepInfo = &in;
        cAtom.m_lastResults = *reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
        cAtom.m_deltaTarget = atom.m_targetPosition - *sqSin;
        cAtom.m_positionError = *sqSin - static_cast<float>(pMotor.dot3(bodyB.getColumn(atom.m_motorAxis)));

        hkpConstraintMotorOutput output;
        hkCalcMotorData(angCos, cAtom, output);
        hk1dLinearVelocityMotorCommitJacobian(output, in, *mJac, out);

        if (*sqSin != atom.m_targetPosition || !*curDist)
        {
            *sqSin = atom.m_targetPosition;
            *curDist = 1;
        }
    }
    else
    {
        hkSkipSolverResults(1, out);
    }
}

static void buildJacobianFromAngMotorAtom(
    hkpAngMotorConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUint8 * initialized = reinterpret_cast<hkUint8 *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_initializedOffset));
    float * previousTarget = reinterpret_cast<float *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_previousTargetAngleOffset));

    if (atom.m_motor != HK_NULL && atom.m_isEnabled)
    {
        hkpConstraintMotor const * pMotor = atom.m_motor;
        float c2;
        hkVector4 const * propStream;
        hkVector4 const * properties;
        float negInvDt;
        int rotA;
        int factor;
        int cAtom;

        cAtom = atom.m_motorAxis;
        rotA = s_axisByteOffsets[atom.m_motorAxis + 1];
        factor = s_axisByteOffsets[atom.m_motorAxis + 2];

        propStream = hkAddByteOffsetConst(&bodyA.getColumn(0), rotA);
        properties = hkAddByteOffsetConst(&bodyB.getColumn(0), factor);
        c2 = properties->dot3(*propStream);
        hkVector4 targetAngle;
        targetAngle.setCross(*properties, bodyB.getColumn(cAtom));
        negInvDt = targetAngle.dot3(*propStream);
        float curAngle = hkMath_atan2fApproximation(c2, negInvDt);

        if (atom.m_correspondingAngLimitSolverResultOffset != 0)
        {
            float lastAngle = -1.0f * reinterpret_cast<hkpSolverResults *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_correspondingAngLimitSolverResultOffset))->m_internalSolverData;
#line 671
            HK_ASSERT2(0xad678daa, hkMath::fabs(lastAngle) < 1e14, "The motor used rhs of a limit that has not been used in the solver prior to the motor.");
            while (lastAngle - curAngle > HK_REAL_PI_VAL)
            {
                curAngle += HK_REAL_TWO_PI_VAL;
            }
            while (curAngle - lastAngle > HK_REAL_PI_VAL)
            {
                curAngle -= HK_REAL_TWO_PI_VAL;
            }
        }

        if (!*initialized)
        {
            *previousTarget = curAngle;
        }

        hkpConstraintMotorInput input;
        hkp2AngJacobian * jac = reinterpret_cast<hkp2AngJacobian *>(out.m_jacobianSchemas.val());
        _hk1dAngularVelocityMotorBeginJacobian(bodyA.getColumn(atom.m_motorAxis), in, *jac, input);

        input.m_stepInfo = &in;
        input.m_lastResults = *reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
        input.m_deltaTarget = atom.m_targetAngle - *previousTarget;
        input.m_positionError = *previousTarget - curAngle;

        hkpConstraintMotorOutput output;
        hkCalcMotorData(pMotor, input, output);
        _hk1dAngularVelocityMotorCommitJacobian(output, in, *jac, out);

        if (*previousTarget != atom.m_targetAngle || !*initialized)
        {
            *previousTarget = atom.m_targetAngle;
            *initialized = 1;
        }
    }
    else
    {
        hkSkipSolverResults(1, out);
    }
}

static void buildJacobianFromRagdollMotorAtom(
    hkpRagdollMotorConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUint8 * initialized = reinterpret_cast<hkUint8 *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_initializedOffset));
    float * previousTargetAngles = reinterpret_cast<float *>(hkAddByteOffset(in.m_constraintRuntime.val(), atom.m_previousTargetAnglesOffset));

    if (atom.m_isEnabled)
    {
        hkMatrix3 mJac;
        hkMatrix3_setMulMat3Mat3(&mJac, &in.m_transformB->getRotation(), &atom.m_target_bRca);

        hkpConstraintMotorInput curTwist;
        curTwist.m_stepInfo = &in;

        int const colA0[3] = { 0, 1, 2 };
        int const angV1[3] = { 1, 0, 0 };

        for (int arm1 = 0; arm1 < 3; ++arm1)
        {
            if (atom.m_motors[arm1] != HK_NULL)
            {
                hkpConstraintMotor const * lenTwist = atom.m_motors[arm1];
                hkVector4 axisW;
                hkPadSpu<float> distLen;
                hkPadSpu<float> axA;
                hkPadSpu<float> sinSq;

                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    bodyA.getColumn(colA0[arm1]),
                    bodyB.getColumn(colA0[arm1]),
                    bodyA.getColumn(angV1[arm1]),
                    bodyB.getColumn(angV1[arm1]),
                    axisW,
                    distLen,
                    sinSq);

                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    mJac.getColumn(colA0[arm1]),
                    bodyB.getColumn(colA0[arm1]),
                    mJac.getColumn(angV1[arm1]),
                    bodyB.getColumn(angV1[arm1]),
                    axisW,
                    axA,
                    sinSq);

                if (!initialized[arm1])
                {
                    previousTargetAngles[arm1] = distLen;
                    initialized[arm1] = 1;
                }

                hkp2AngJacobian * cPts = reinterpret_cast<hkp2AngJacobian *>(out.m_jacobianSchemas.val());
                _hk1dAngularVelocityMotorBeginJacobian(axisW, in, *cPts, curTwist);

                curTwist.m_lastResults = reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val())[arm1];
                curTwist.m_deltaTarget = axA - previousTargetAngles[arm1];
                curTwist.m_positionError = previousTargetAngles[arm1] - distLen;

                hkpConstraintMotorOutput output;
                hkCalcMotorData(lenTwist, curTwist, output);
                _hk1dAngularVelocityMotorCommitJacobian(output, in, *cPts, out);

                if (previousTargetAngles[arm1] != axA)
                {
                    previousTargetAngles[arm1] = axA;
                }
            }
            else
            {
                hkSkipSolverResults(1, out);
            }
        }
    }
    else
    {
        hkSkipSolverResults(3, out);
    }
}

static void buildJacobianFromLinFrictionAtom(
    hkpLinFrictionConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    if (atom.m_isEnabled && atom.m_maxFrictionForce > 0.0f)
    {
        hkp1dLinearFrictionInfo info;
        info.m_pivot = bodyA.getTranslation();
        info.m_direction = bodyB.getColumn(atom.m_frictionAxis);
        info.m_maxFrictionForce = atom.m_maxFrictionForce;
        info.m_results = reinterpret_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
        hk1dLinearFrictionBuildJacobian(info, in, out);
    }
    else
    {
        hkSkipSolverResults(1, out);
    }
}

/* ---------- pulley */

static void hkPulleyConstraintBuildJacobian(
    hkpPulleyConstraintInfo const & info,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out)
{
    hkJacobianBuilder::build2LinearAndRhsInfo binfo;
    hkpVelocityAccumulator const * accA = in.m_bodyA;
    hkpVelocityAccumulator const * bodyAccB = in.m_bodyB;
    hkp2Lin2AngJacobian * jac = reinterpret_cast<hkp2Lin2AngJacobian *>(out.m_jacobianSchemas.val());

    binfo.m_directionA.setSub4(info.m_fixedPivotA, info.m_pivotA);
    binfo.m_directionB.setSub4(info.m_pivotB, info.m_fixedPivotB);

    if (static_cast<float>(binfo.m_directionA.lengthSquared3()) > FLT_EPSILON)
    {
        binfo.m_directionA.normalize3();
    }
    else
    {
        binfo.m_directionA = hkTransform::getIdentity().getColumn(0);
    }

    if (static_cast<float>(binfo.m_directionB.lengthSquared3()) > FLT_EPSILON)
    {
        binfo.m_directionB.normalize3();
    }
    else
    {
        binfo.m_directionB.setNeg4(hkTransform::getIdentity().getColumn(0));
    }

    binfo.m_accA = accA;
    binfo.m_accB = bodyAccB;
    binfo.m_pivotA = info.m_pivotA;
    binfo.m_pivotB = info.m_pivotB;
    binfo.m_fixedPivotA = info.m_fixedPivotA;
    binfo.m_fixedPivotB = info.m_fixedPivotB;
    binfo.m_ropeLength = info.m_ropeLength;
    binfo.m_leverageOnBodyB = info.m_leverageOnBodyB;
    binfo.m_rhsFactor = in.m_invMicroStepDeltaTime;
    binfo.m_virtualMassFactor = in.m_virtualMassFactor;

    hkJacobianBuilder::build2LinearAndRhs(binfo, *jac);

    hkpJacobian1dPulleySchema * schema = reinterpret_cast<hkpJacobian1dPulleySchema *>(out.m_jacobianSchemas.val());
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(reinterpret_cast<char *>(schema) + 64);
    hkJacobianBuilder::flush();
    schema->init1dPulleySchema(*jac);
}

static void buildJacobianFromPulleyAtom(
    hkpPulleyConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkpPulleyConstraintInfo info;
    info.m_pivotA = bodyA.getTranslation();
    info.m_pivotB = bodyB.getTranslation();
    info.m_fixedPivotA = atom.m_fixedPivotAinWorld;
    info.m_fixedPivotB = atom.m_fixedPivotBinWorld;
    info.m_ropeLength = atom.m_ropeLength;
    info.m_leverageOnBodyB = atom.m_leverageOnBodyB;
    hkPulleyConstraintBuildJacobian(info, in, out);
}

/* ---------- modifiers */

static hkpSimpleContactConstraintAtom * getContactAtom(hkpModifierConstraintAtom const & atom)
{
    hkpConstraintAtom const * child = &atom;
    do
    {
        hkpModifierConstraintAtom const * mod = static_cast<hkpModifierConstraintAtom const *>(child);
        child = mod->m_child;
    } while (child->isModifierType());

#line 1000
    HK_ASSERT2(0xf02e3d56, child->getType() == hkpConstraintAtom::TYPE_CONTACT, "The modifier cannot find the contact atom.");
    return const_cast<hkpSimpleContactConstraintAtom *>(static_cast<hkpSimpleContactConstraintAtom const *>(child));
}

static void buildJacobianFromSoftContactModifier(
    hkpSoftContactModifierConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUndoBeginConstraints(out);
    int childMod;
    hkpConstraintQueryIn matA;
    hkpConstraintAtom * curTwist;
    hkpSimpleContactConstraintAtom * contactAtom;
    float inLocal;
    int numPts;
    hkpContactPointPropertiesStream * cAtom;
    int outSchema;
    hkContactPoint * cpPtr;

    inLocal = atom.m_tau;
    matA = in;
    matA.m_virtualMassFactor = in.m_virtualMassFactor * inLocal;
    matA.m_maxConstraintViolation = in.m_maxConstraintViolation * inLocal;
    matA.m_maxAngularConstraintViolation = in.m_maxAngularConstraintViolation * inLocal;

    childMod = atom.m_childSize;
    contactAtom = getContactAtom(atom);
    numPts = contactAtom->m_numContactPoints;
    cpPtr = contactAtom->getContactPoints();
    cAtom = contactAtom->getContactPointPropertiesStream();
    outSchema = contactAtom->getContactPointPropertiesStriding();

    for (int i = 0; i < numPts; ++i)
    {
        float deltaB;
        float dist;
        float dMax;
        dist = cpPtr[i].getDistance();
        deltaB = cAtom->asProperties()->m_internalData;
        dMax = atom.m_maxAcceleration * in.m_microStepDeltaTime * in.m_invSubStepDeltaTime / atom.m_tau;
        if (dist + dMax < deltaB)
        {
            cAtom->asProperties()->m_internalData = dist + dMax;
        }
        cAtom = hkAddByteOffset(cAtom, outSchema);
    }

    curTwist = atom.m_child;
    hkSolverBuildJacobianFromAtoms(curTwist, childMod, matA, out);
}

static void buildJacobianFromIgnoreModifier(
    hkpIgnoreModifierConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUndoBeginConstraints(out);
}

static void buildJacobianFromMassChangerModifier(
    hkpMassChangerModifierConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkpConstraintQueryIn buildInfo = in;
    hkpConstraintAtom * curTwist;
    hkVector4 arm1;
    int numPts;
    hkVector4 mFactorB;

    reinterpret_cast<__vector4 &>(arm1) = reinterpret_cast<__vector4 const &>(atom.m_factorA);
    reinterpret_cast<__vector4 &>(mFactorB) = reinterpret_cast<__vector4 const &>(atom.m_factorB);
    curTwist = atom.m_child;
    numPts = atom.m_childSize;

    hkpVelocityAccumulator velAccA(*in.m_bodyA);
    hkpVelocityAccumulator bodyPtrA(*in.m_bodyB);
    velAccA.m_invMasses.mul4(arm1);
    bodyPtrA.m_invMasses.mul4(mFactorB);
    buildInfo.m_bodyA = &velAccA;
    buildInfo.m_bodyB = &bodyPtrA;

    hkSetInvMassBuildJacobian(velAccA.m_invMasses, bodyPtrA.m_invMasses, out);
    hkSolverBuildJacobianFromAtoms(curTwist, numPts, buildInfo, out);
    hkSetInvMassBuildJacobian(in.m_bodyA->m_invMasses, in.m_bodyB->m_invMasses, out);
}

static void buildJacobianFromCenterOfMassChangerModifier(
    hkpCenterOfMassChangerModifierConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkpConstraintQueryIn lenTwist = in;
    hkpConstraintAtom * pMotor = atom.m_child;
    int numPts = atom.m_childSize;

    hkVector4 cAtom;
    cAtom.setRotatedDir(in.m_transformA->getRotation(), atom.m_displacementA);
    hkVector4 inLocal;
    inLocal.setRotatedDir(in.m_transformB->getRotation(), atom.m_displacementB);

    hkpVelocityAccumulator stabRhs(*in.m_bodyA);
    hkpVelocityAccumulator halfStep(*in.m_bodyB);
    hkVector4 & localQueryIn = stabRhs.getCenterOfMassInWorld();
    hkVector4 & outSchema = halfStep.getCenterOfMassInWorld();
    localQueryIn.add4(cAtom);
    outSchema.add4(inLocal);
    lenTwist.m_bodyA = &stabRhs;
    lenTwist.m_bodyB = &halfStep;

    hkMatrix3 halfFac;
    hkMatrix3 crossVecA;
    halfFac.setCrossSkewSymmetric(cAtom);
    crossVecA.setCrossSkewSymmetric(inLocal);
    hkMatrix3 rhsCurr(halfFac);
    halfFac.setMulInverse(rhsCurr, stabRhs.getCoreFromWorldMatrix());
    rhsCurr = crossVecA;
    crossVecA.setMulInverse(rhsCurr, halfStep.getCoreFromWorldMatrix());

    hkMatrix3 armVecB(halfFac);
    float ptDist = -1.0f;
    hkSimdReal axisW(ptDist);
    armVecB.mul(axisW);
    hkMatrix3 dtHalf(crossVecA);
    float atomChild = -1.0f;
    hkSimdReal angV1(atomChild);
    dtHalf.mul(angV1);

    hkVector4 crossVecB;
    crossVecB.setMul3(armVecB, stabRhs.m_angularVel);
    hkVector4 rhsOut;
    rhsOut.setMul3(dtHalf, halfStep.m_angularVel);
    stabRhs.m_linearVel.add4(crossVecB);
    halfStep.m_linearVel.add4(rhsOut);

    hkSetCenterOfMassBuildJacobian(armVecB, dtHalf, out);
    hkSolverBuildJacobianFromAtoms(pMotor, numPts, lenTwist, out);
    hkSetCenterOfMassBuildJacobian(halfFac, crossVecA, out);
}

static void buildJacobianFromViscousSurfaceModifier(
    hkpViscousSurfaceModifierConstraintAtom const & atom,
    hkpConstraintQueryIn const & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkUndoBeginConstraints(out);
    int atomSize;
    hkpConstraintQueryIn localIn = in;
    hkpConstraintAtom * curAtom;
    hkpSimpleContactConstraintAtom * nextAtom;
    atomSize = atom.m_childSize;
    nextAtom = getContactAtom(atom);
    hkSimpleContactConstraintDataAddALittleSurfaceViscosity(&nextAtom->m_info);
    curAtom = atom.m_child;
    hkSolverBuildJacobianFromAtoms(curAtom, atomSize, localIn, out);
}

static void buildJacobianFromMovingSurfaceModifier(
    hkpMovingSurfaceModifierConstraintAtom const & atom,
    hkpConstraintQueryIn & in,
    hkTransform const & bodyA,
    hkTransform const & bodyB,
    hkpConstraintQueryOut & out)
{
    hkVector4 angV0;
    reinterpret_cast<__vector4 &>(angV0) = reinterpret_cast<__vector4 const &>(atom.getVelocity());
    hkpConstraintQueryIn matWsUs = in;
    hkpConstraintAtom * child = atom.m_child;

#line 1337
    HK_ASSERT(0xf023edde, child->m_type == child->TYPE_CONTACT);
    hkpSimpleContactConstraintAtom * lastAngle = static_cast<hkpSimpleContactConstraintAtom *>(child);
    hkUndoBeginConstraints(out);
    hkpContactPointPropertiesStream * armVecB = lastAngle->getContactPointPropertiesStream();
    int halfFac = lastAngle->getContactPointPropertiesStriding();
    hkpContactPointPropertiesStream * rhsA = armVecB;
    hkInitHeader(in, rhsA->asProperties(), halfFac, out);

    hkBool rhsOut(in.m_accumulatorAIndex == 0);
    hkpVelocityAccumulator dist;
    if (!rhsOut)
    {
        dist = *in.m_bodyA;
        in.m_bodyA = &dist;
    }
    else
    {
        dist = *in.m_bodyB;
        in.m_bodyB = &dist;
        angV0.setNeg3(angV0);
    }

    hkVector4 dtHalf;
    reinterpret_cast<__vector4 &>(dtHalf) = reinterpret_cast<__vector4 const &>(lastAngle->getContactPoints()->getNormal());
    hkSimdReal dot1 = dtHalf.dot3(angV0);
    hkVector4 cAtom;
    cAtom = angV0;
    cAtom.subMul4(dot1, dtHalf);
    cAtom.setNeg4(cAtom);

    hkAddVelocityBuildJacobian(cAtom, rhsOut, out);
    dist.m_linearVel.add4(cAtom);

    hkBool atomChild(false);
#line 1394
    HK_ASSERT2(0xad8765dd, child->m_type == hkpConstraintAtom::TYPE_CONTACT, "Surface velocity modifier must be the last modifier.");
    hkpSimpleContactConstraintAtom const * ptDist = static_cast<hkpSimpleContactConstraintAtom const *>(child);
    hkSimpleContactConstraintDataBuildJacobian(ptDist, matWsUs, atomChild, out);

    cAtom.setNeg4(cAtom);
    hkAddVelocityBuildJacobian(cAtom, rhsOut, out);
}

/* ---------- main atom dispatcher */

extern "C" void hkSolverBuildJacobianFromAtomsNotContact(
    hkpConstraintAtom const * atoms,
    int sizeOfAllAtoms,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out)
{
    hkpConstraintAtom const * currentAtom = atoms;
#line 1470
    HK_ASSERT(0xf023ed34, currentAtom->m_type != hkpConstraintAtom::TYPE_CONTACT);

    hkp1dAngularLimitInfo * tauF;
    hkpSolverResults * mChild;
    hkpConstraintQueryIn rhsCurr = in;
    hkpConstraintAtom const * atomChild = hkAddByteOffsetConst<hkpConstraintAtom const>(currentAtom, sizeOfAllAtoms);
    hkTransform crossVecB(*rhsCurr.m_transformA.val());
    __declspec(align(16)) hkUint8 ptDist[sizeof(hkp1dAngularLimitInfo)];
    hkTransform angEps(*rhsCurr.m_transformB.val());

    tauF = reinterpret_cast<hkp1dAngularLimitInfo *>(ptDist);
    mChild = reinterpret_cast<hkpSolverResults *>(rhsCurr.m_constraintRuntime.val());
    _hkBeginConstraints(rhsCurr, out, mChild, sizeof(hkpSolverResults));

    while (currentAtom < atomChild)
    {
        switchStart:
        switch (currentAtom->m_type)
        {
        case hkpConstraintAtom::TYPE_INVALID:
            currentAtom = reinterpret_cast<hkpConstraintAtom const *>((reinterpret_cast<hkUlong>(currentAtom) + 15) & ~15);
            goto switchStart;

        case hkpConstraintAtom::TYPE_BRIDGE:
        {
            hkpBridgeConstraintAtom const * atom = static_cast<hkpBridgeConstraintAtom const *>(currentAtom);
            callBridgeFromAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSFORMS:
        {
            hkpSetLocalTransformsConstraintAtom const * atom = static_cast<hkpSetLocalTransformsConstraintAtom const *>(currentAtom);
            setLocalTransformsFromAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSLATIONS:
        {
            hkpSetLocalTranslationsConstraintAtom const * atom = static_cast<hkpSetLocalTranslationsConstraintAtom const *>(currentAtom);
            setLocalTranslationsFromAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_SET_LOCAL_ROTATIONS:
        {
            hkpSetLocalRotationsConstraintAtom const * atom = static_cast<hkpSetLocalRotationsConstraintAtom const *>(currentAtom);
            setLocalRotationsFromAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_BALL_SOCKET:
        {
            hkpBallSocketConstraintAtom const * atom = static_cast<hkpBallSocketConstraintAtom const *>(currentAtom);
            buildJacobianFromBallSocketAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_STIFF_SPRING:
        {
            hkpStiffSpringConstraintAtom const * atom = static_cast<hkpStiffSpringConstraintAtom const *>(currentAtom);
            buildJacobianFromStiffSpringAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_LIN:
        {
            hkpLinConstraintAtom const * atom = static_cast<hkpLinConstraintAtom const *>(currentAtom);
            buildJacobianFromLinAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_LIN_SOFT:
        {
            hkpLinSoftConstraintAtom const * atom = static_cast<hkpLinSoftConstraintAtom const *>(currentAtom);
            buildJacobianFromLinSoftAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_LIN_LIMIT:
        {
            hkpLinLimitConstraintAtom const * atom = static_cast<hkpLinLimitConstraintAtom const *>(currentAtom);
            buildJacobianFromLinLimitAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_LIN_FRICTION:
        {
            hkpLinFrictionConstraintAtom const * atom = static_cast<hkpLinFrictionConstraintAtom const *>(currentAtom);
            buildJacobianFromLinFrictionAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_LIN_MOTOR:
        {
            hkpLinMotorConstraintAtom const * atom = static_cast<hkpLinMotorConstraintAtom const *>(currentAtom);
            buildJacobianFromLinMotorAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_2D_ANG:
        {
            hkp2dAngConstraintAtom const * atom = static_cast<hkp2dAngConstraintAtom const *>(currentAtom);
            buildJacobianFrom2dAngAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_ANG:
        {
            hkpAngConstraintAtom const * atom = static_cast<hkpAngConstraintAtom const *>(currentAtom);
            buildJacobianFromAngAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_ANG_LIMIT:
        {
            hkpAngLimitConstraintAtom const * atom = static_cast<hkpAngLimitConstraintAtom const *>(currentAtom);
            hkResult result = buildJacobianFromAngLimitAtom(*atom, rhsCurr, crossVecB, angEps, *tauF, out);
            currentAtom = atom + 1;
            int atomSize = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), atomSize);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), atomSize);
            if (result == HK_SUCCESS)
            {
                goto limit_ok;
            }
            goto limit_skip;
        }

        case hkpConstraintAtom::TYPE_CONE_LIMIT:
        {
            hkpConeLimitConstraintAtom const * atom = static_cast<hkpConeLimitConstraintAtom const *>(currentAtom);
            hkResult result = buildJacobianFromStabilizedConeLimitAtom(*atom, rhsCurr, crossVecB, angEps, *tauF, out);
            currentAtom = atom + 1;
            int atomSize = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), atomSize);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), atomSize);
            if (result == HK_SUCCESS)
            {
                goto limit_ok;
            }
            goto limit_skip;
        }

        case hkpConstraintAtom::TYPE_TWIST_LIMIT:
        {
            hkpTwistLimitConstraintAtom const * atom = static_cast<hkpTwistLimitConstraintAtom const *>(currentAtom);
            hkResult result = bulidJacobianFromTwistLimitAtom(*atom, rhsCurr, crossVecB, angEps, *tauF, out);
            currentAtom = atom + 1;
            int atomSize = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), atomSize);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), atomSize);
            if (result == HK_SUCCESS)
            {
                goto limit_ok;
            }
            goto limit_skip;
        }

        case hkpConstraintAtom::TYPE_ANG_FRICTION:
        {
            hkpAngFrictionConstraintAtom const * atom = static_cast<hkpAngFrictionConstraintAtom const *>(currentAtom);
            buildJacobianFromAngFrictionAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_ANG_MOTOR:
        {
            hkpAngMotorConstraintAtom const * atom = static_cast<hkpAngMotorConstraintAtom const *>(currentAtom);
            buildJacobianFromAngMotorAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_RAGDOLL_MOTOR:
        {
            hkpRagdollMotorConstraintAtom const * atom = static_cast<hkpRagdollMotorConstraintAtom const *>(currentAtom);
            buildJacobianFromRagdollMotorAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_PULLEY:
        {
            hkpPulleyConstraintAtom const * atom = static_cast<hkpPulleyConstraintAtom const *>(currentAtom);
            buildJacobianFromPulleyAtom(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_CENTER_OF_MASS_CHANGER:
        {
            hkpCenterOfMassChangerModifierConstraintAtom const * atom = static_cast<hkpCenterOfMassChangerModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromCenterOfMassChangerModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT:
        {
            hkpSoftContactModifierConstraintAtom const * atom = static_cast<hkpSoftContactModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromSoftContactModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_VISCOUS_SURFACE:
        {
            hkpViscousSurfaceModifierConstraintAtom const * atom = static_cast<hkpViscousSurfaceModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromViscousSurfaceModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER:
        {
            hkpMassChangerModifierConstraintAtom const * atom = static_cast<hkpMassChangerModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromMassChangerModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE:
        {
            hkpMovingSurfaceModifierConstraintAtom const * atom = static_cast<hkpMovingSurfaceModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromMovingSurfaceModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        case hkpConstraintAtom::TYPE_MODIFIER_IGNORE:
        {
            hkpIgnoreModifierConstraintAtom const * atom = static_cast<hkpIgnoreModifierConstraintAtom const *>(currentAtom);
            buildJacobianFromIgnoreModifier(*atom, rhsCurr, crossVecB, angEps, out);
            currentAtom = atom + 1;
            int shift = atom->numSolverResults() * sizeof(hkpSolverResults);
            rhsCurr.m_constraintRuntime = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntime.val(), shift);
            rhsCurr.m_constraintRuntimeInMainMemory = hkAddByteOffsetCpuPtr(rhsCurr.m_constraintRuntimeInMainMemory.val(), shift);
            break;
        }

        default:
#line 1545
            HK_ASSERT2(0xad67de77, 0, "Illegal atom.");
            break;

        limit_ok:
            _hk1dAngularLimitBuildJacobian(*tauF, rhsCurr, out);
            break;

        limit_skip:
            hkSkipSolverResults(1, out);
            break;
        }
    }

    hkEndConstraints();
}
