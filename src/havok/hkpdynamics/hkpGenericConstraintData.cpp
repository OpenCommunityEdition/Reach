#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok/hkpdynamics/hkpGenericConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkUnionFind.h"

/* ---------- constants */

#define HK_REAL_PI 3.14159265358979323846f
#define HK_REAL_EPSILON 1.192092896e-07f

/* ---------- definitions */

namespace hkMath
{
    float atan2fApproximation(float y, float x);
}

static int s_mod3[5] = { 0, 1, 2, 0, 1 };

inline float hkVector4::dot3fpu(hkVector4 const & b) const
{
    hkVector4 const & a = *this;
    return a(0) * b(0) + a(1) * b(1) + a(2) * b(2);
}

/* ---------- public code */

hkpGenericConstraintData::hkpGenericConstraintData()
    : hkpConstraintData()
{
    m_scheme.m_solverInfo.clear();
    m_scheme.m_solverInfo.addHeader();
    m_atoms.m_bridgeAtom.init(this);
}

hkpGenericConstraintData::hkpGenericConstraintData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintData(flag)
    , m_atoms(flag)
    , m_scheme(flag)
{
    if (flag.m_finishing)
    {
        m_atoms.m_bridgeAtom.init(this);
    }
}

hkpGenericConstraintData::~hkpGenericConstraintData()
{
    for (int i = 0; i < m_scheme.m_motors.getSize(); ++i)
    {
        m_scheme.m_motors[i]->removeReference();
    }
}

void hkpGenericConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo & infoOut) const
{
    infoOut.m_atoms = m_atoms.getAtoms();
    infoOut.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
    infoOut.clear();
    static_cast<hkpConstraintInfo &>(infoOut) = m_scheme.m_solverInfo;
}

void hkpGenericConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo & infoOut) const
{
    infoOut.m_numSolverResults = m_scheme.m_info.m_numSolverResults;
    infoOut.m_sizeOfExternalRuntime = infoOut.m_numSolverResults * sizeof(hkpSolverResults);
}

void hkpGenericConstraintData::buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpSolverResults * solverResults = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    hkBeginConstraints(in, out, solverResults, sizeof(hkpSolverResults));
    hatchScheme(&m_scheme, in, out);
    hkEndConstraints();
}

hkVector4 * hkpGenericConstraintData::getParameters(int index)
{
    return &m_scheme.m_data[index];
}

void hkpGenericConstraintData::setParameters(int index, int numParameters, hkVector4 const * parameters)
{
    for (int i = index; i < index + numParameters; ++i, ++parameters)
    {
        m_scheme.m_data[i] = *parameters;
    }
}

hkpGenericConstraintDataScheme * hkpGenericConstraintData::getScheme()
{
    return &m_scheme;
}

hkBool hkpGenericConstraintData::isValid() const
{
    return true;
}

int hkpGenericConstraintData::getType() const
{
    return 10;
}

static float calcDeltaAngleAroundAxis(int axis, hkpGenericConstraintDataParameters const & params)
{
    hkVector4 const & vecA = params.m_angularBasisA.getColumn(s_mod3[axis + 1]);
    hkVector4 const & colB = params.m_angularBasisB.getColumn(s_mod3[axis + 2]);
    float cosVal = colB.dot3(vecA);
    hkVector4 const & vecB = params.m_angularBasisB.getColumn(s_mod3[axis + 1]);
    float dotC = vecB.dot3(vecA);
    return hkMath::atan2fApproximation(cosVal, dotC);
}

void hkpGenericConstraintData::constrainAllLinearW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkp1dLinearBilateralConstraintInfo info;
    info.m_pivotA = parameters.m_pivotA;
    info.m_pivotB = parameters.m_pivotB;
    info.m_direction.setZero4();
    info.m_direction(0) = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    info.m_direction(0) = 0.0f;
    info.m_direction(1) = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    info.m_direction(1) = 0.0f;
    info.m_direction(2) = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    parameters.m_currentResult += 3;
}

void hkpGenericConstraintData::constrainLinearW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkp1dLinearBilateralConstraintInfo info;
    info.m_direction = parameters.m_linearBasis.getColumn(*(++commands));
    info.m_pivotA = parameters.m_pivotA;
    info.m_pivotB = parameters.m_pivotB;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::constrainToAngularW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int axis = *(++commands);
    hkp1dAngularBilateralConstraintInfo angularInfo;
    angularInfo.m_constrainedAxis = parameters.m_angularBasisA.getColumn(s_mod3[axis + 1]);
    angularInfo.m_axisA = parameters.m_angularBasisA.getColumn(s_mod3[axis + 2]);
    angularInfo.m_axisB = parameters.m_angularBasisB.getColumn(axis);
    hk1dAngularBilateralConstraintBuildJacobian(angularInfo, in, out);
    hkVector4 negAxis;
    negAxis.setNeg4(angularInfo.m_constrainedAxis);
    angularInfo.m_constrainedAxis = angularInfo.m_axisA;
    angularInfo.m_axisA = negAxis;
    hk1dAngularBilateralConstraintBuildJacobian(angularInfo, in, out);
    parameters.m_currentResult += 2;
}

void hkpGenericConstraintData::constrainAllAngularW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkp1dAngularBilateralConstraintInfo info0;
    info0.m_axisA = parameters.m_angularBasisA.getColumn(0);
    info0.m_axisB = parameters.m_angularBasisB.getColumn(1);
    info0.m_constrainedAxis = parameters.m_angularBasisA.getColumn(2);
    hk1dAngularBilateralConstraintBuildJacobian(info0, in, out);

    hkp1dAngularBilateralConstraintInfo info1;
    info1.m_axisA = parameters.m_angularBasisA.getColumn(1);
    info1.m_axisB = parameters.m_angularBasisB.getColumn(2);
    info1.m_constrainedAxis = info0.m_axisA;
    hk1dAngularBilateralConstraintBuildJacobian(info1, in, out);

    info1.m_axisB = parameters.m_angularBasisB.getColumn(0);
    info1.m_constrainedAxis = info1.m_axisA;
    info1.m_axisA = info0.m_constrainedAxis;
    hk1dAngularBilateralConstraintBuildJacobian(info1, in, out);

    parameters.m_currentResult += 3;
}

void hkpGenericConstraintData::setLinearLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkp1dLinearLimitInfo limitInfo;
    limitInfo.m_direction = parameters.m_linearBasis.getColumn(*(++commands));
    limitInfo.m_pivotA = parameters.m_pivotA;
    limitInfo.m_pivotB = parameters.m_pivotB;
    hkVector4 const * dataPtr = data;
    ++data;
    limitInfo.m_min = (*dataPtr)(0);
    limitInfo.m_max = (*dataPtr)(1);
    hk1dLinearLimitBuildJacobian(reinterpret_cast<hkp1dLinearLimitConstraintInfo const &>(limitInfo), in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setAngularLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int axis = *(++commands);
    hkp1dAngularLimitInfo angInfo;
    angInfo.m_angularLimitsTauFactor = 0.5f;
    angInfo.m_constrainedAxis = parameters.m_angularBasisA.getColumn(axis);
    angInfo.m_currentAngle = calcDeltaAngleAroundAxis(axis, parameters);
    hkVector4 * dataPtr = data;
    ++data;
    angInfo.m_minAngle = (*dataPtr)(0);
    angInfo.m_maxAngle = (*dataPtr)(1);
    if (angInfo.m_currentAngle < 0.0f && (*dataPtr)(2) > 0.0f && ((*dataPtr)(2) - angInfo.m_currentAngle) > HK_REAL_PI)
    {
        angInfo.m_currentAngle = angInfo.m_currentAngle + 2.0f * HK_REAL_PI;
    }
    if (angInfo.m_currentAngle > 0.0f && (*dataPtr)(2) < 0.0f && (angInfo.m_currentAngle - (*dataPtr)(2)) > HK_REAL_PI)
    {
        angInfo.m_currentAngle = angInfo.m_currentAngle - 2.0f * HK_REAL_PI;
    }
    (*dataPtr)(2) = angInfo.m_currentAngle;
    hk1dAngularLimitBuildJacobian(angInfo, in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setConeLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int dofIdx = *(++commands);
    hkp1dAngularLimitInfo info;
    info.m_angularLimitsTauFactor = 0.5f;
    hkVector4 dirA;
    *reinterpret_cast<__vector4 *>(&dirA) = *reinterpret_cast<__vector4 const *>(&parameters.m_angularBasisA.getColumn(dofIdx));
    hkVector4 vecB;
    *reinterpret_cast<__vector4 *>(&vecB) = *reinterpret_cast<__vector4 const *>(&parameters.m_angularBasisB.getColumn(dofIdx));
    info.m_angularLimitsTauFactor = 0.5f;
    info.m_constrainedAxis.setCross(dirA, vecB);
    float sinSqr = info.m_constrainedAxis.lengthSquared3();
    if (sinSqr < HK_REAL_EPSILON)
    {
        return;
    }
    info.m_constrainedAxis.normalize3();
    info.m_currentAngle = dirA.dot3fpu(vecB);
    hkVector4 * param = data;
    ++data;
    info.m_minAngle = (*param)(0);
    info.m_maxAngle = (*param)(1);
    hk1dAngularLimitBuildJacobian(info, in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setTwistLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int twistAx = *(++commands);
    int refAx = *(++commands);
    hkp1dAngularLimitInfo twistInfo;
    twistInfo.m_angularLimitsTauFactor = 0.5f;
    hkVector4 const & vecA = parameters.m_angularBasisA.getColumn(twistAx);
    hkVector4 const & colA = parameters.m_angularBasisB.getColumn(twistAx);
    hkVector4 const & tA = parameters.m_angularBasisA.getColumn(refAx);
    hkVector4 const & rB = parameters.m_angularBasisB.getColumn(refAx);
    hkInternalConstraintUtils_calcRelativeAngle(vecA, colA, tA, rB, twistInfo.m_constrainedAxis, twistInfo.m_currentAngle);
    hkVector4 * paramPtr = data;
    ++data;
    twistInfo.m_minAngle = (*paramPtr)(0);
    twistInfo.m_maxAngle = (*paramPtr)(1);
    hk1dAngularLimitBuildJacobian(twistInfo, in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setAngularMotorW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int axis = *(++commands);
    hkVector4 * motorData = data;
    hkpSolverResults * solverResults = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    ++data;
    int mIndex = static_cast<int>((*motorData)(0));
    float lastAng = (*motorData)(1);
    float rotCount = (*motorData)(2);
    hkpConstraintMotor * pMotor = scheme.m_motors[mIndex];
    hkVector4 & axisVec = parameters.m_angularBasisA.getColumn(axis);
    float curAngle;
    {
        hkVector4 const & vecA = parameters.m_angularBasisA.getColumn(s_mod3[axis + 1]);
        hkVector4 const & colB = parameters.m_angularBasisB.getColumn(s_mod3[axis + 2]);
        float cosVal = colB.dot3(vecA);
        hkVector4 const & vecB = parameters.m_angularBasisB.getColumn(s_mod3[axis + 1]);
        float dotC = vecB.dot3(vecA);
        curAngle = hkMath::atan2fApproximation(-cosVal, -dotC) + HK_REAL_PI;
    }
    if (curAngle - lastAng < -HK_REAL_PI)
    {
        rotCount += 1.0f;
    }
    else if (curAngle - lastAng > HK_REAL_PI)
    {
        rotCount -= 1.0f;
    }
    lastAng = curAngle;
    curAngle = curAngle + 2.0f * HK_REAL_PI * rotCount;
    motorData->set((*motorData)(0), lastAng, rotCount, 0.0f);
    if (pMotor)
    {
        hkpConstraintMotorInput input;
        hkpJacobianSchema * schema = out.m_jacobianSchemas.val();
        hk1dAngularVelocityMotorBeginJacobian(axisVec, in, *reinterpret_cast<hkp2AngJacobian *>(schema), input);
        input.m_stepInfo = &in;
        input.m_lastResults = solverResults[parameters.m_currentResult];
        input.m_deltaTarget = 0.0f;
        input.m_positionError = -curAngle;
        hkpConstraintMotorOutput output;
        hkCalcMotorData(pMotor, input, output);
        hk1dAngularVelocityMotorCommitJacobian(output, in, *reinterpret_cast<hkp2AngJacobian *>(schema), out);
    }
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setLinearMotorW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    int axis = *(++commands);
    hkVector4 * dataPtr = data;
    hkpSolverResults * pResults = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    ++data;
    int motorIdx = static_cast<int>((*dataPtr)(0));
    hkpConstraintMotor * motor = scheme.m_motors[motorIdx];
    hkVector4 worldDir;
    *reinterpret_cast<__vector4 *>(&worldDir) = *reinterpret_cast<__vector4 const *>(&parameters.m_linearBasis.getColumn(axis));
    hkVector4 diff;
    diff.setSub4(parameters.m_pivotA, parameters.m_pivotB);
    float distance = diff.dot3(worldDir);
    if (motor)
    {
        hkpConstraintMotorInput input;
        hkpJacobianSchema * schema = out.m_jacobianSchemas.val();
        hk1dLinearVelocityMotorBeginJacobian(worldDir, parameters.m_pivotB, in, *reinterpret_cast<hkp1Lin2AngJacobian *>(schema), input);
        input.m_lastResults = pResults[parameters.m_currentResult];
        input.m_deltaTarget = 0.0f;
        input.m_positionError = -distance;
        input.m_stepInfo = &in;
        hkpConstraintMotorOutput output;
        hkCalcMotorData(motor, input, output);
        hk1dLinearVelocityMotorCommitJacobian(output, in, *reinterpret_cast<hkp1Lin2AngJacobian *>(schema), out);
    }
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setAngularFrictionW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkpSolverResults * solverResults = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    int axis = *(++commands);
    hkp1dAngularFrictionInfo info;
    info.m_axes = &parameters.m_angularBasisA.getColumn(axis);
    hkVector4 const * d = data;
    ++data;
    info.m_maxFrictionTorque = (*d)(0);
    info.m_numAxes = 1;
    info.m_results = &solverResults[parameters.m_currentResult];
    hk1dAngularFrictionBuildJacobian(info, in, out);
    parameters.m_currentResult += 1;
}

void hkpGenericConstraintData::setLinearFrictionW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const
{
    hkpSolverResults * resultPtr = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    hkp1dLinearFrictionInfo lInfo;
    lInfo.m_direction = parameters.m_linearBasis.getColumn(*(++commands));
    lInfo.m_pivot.setSub4(parameters.m_pivotA, parameters.m_pivotB);
    hkVector4 const * dataPtr = data;
    ++data;
    lInfo.m_maxFrictionForce = (*dataPtr)(0);
    lInfo.m_results = &resultPtr[parameters.m_currentResult];
    hk1dLinearFrictionBuildJacobian(lInfo, in, out);
    parameters.m_currentResult += 1;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\ConstraintKit\\hkpGenericConstraintData.cpp"
void hkpGenericConstraintData::hatchScheme(hkpGenericConstraintDataScheme * scheme, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpConstraintQueryIn queryIn = in;
    hkpGenericConstraintDataParameters pParams;
    pParams.m_currentResult = 0;
    pParams.m_transformA = queryIn.m_transformA;
    pParams.m_transformB = queryIn.m_transformB;
    int * cmds = scheme->m_commands.begin();
    hkVector4 * paramPtr = scheme->m_data.begin();
    hkpConstraintModifier ** pMods = scheme->m_modifiers.begin();
    for (;;)
    {
        switch (*cmds)
        {
        case hkpGenericConstraintDataScheme::e_setLinearDofA:
        {
            hkVector4 & col = pParams.m_linearBasis.getColumn(*(++cmds));
            col._setRotatedDir(pParams.m_transformA->getRotation(), *paramPtr);
            ++paramPtr;
            break;
        }
        case hkpGenericConstraintDataScheme::e_setLinearDofB:
        {
            hkVector4 & col = pParams.m_linearBasis.getColumn(*(++cmds));
            col._setRotatedDir(pParams.m_transformB->getRotation(), *paramPtr);
            ++paramPtr;
            break;
        }
        case hkpGenericConstraintDataScheme::e_setLinearDofWorld:
        {
            hkVector4 & col = pParams.m_linearBasis.getColumn(*(++cmds));
            col = *paramPtr;
            ++paramPtr;
            break;
        }
        case hkpGenericConstraintDataScheme::e_constrainLinearDof:
            constrainLinearW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_constrainAllLinearDof:
            constrainAllLinearW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularBasisA:
        {
            hkMatrix3 const * basis = reinterpret_cast<hkMatrix3 const *>(paramPtr);
            paramPtr += 3;
            pParams.m_angularBasisA.setMul(pParams.m_transformA->getRotation(), *basis);
            break;
        }
        case hkpGenericConstraintDataScheme::e_setAngularBasisB:
        {
            hkMatrix3 const * basis = reinterpret_cast<hkMatrix3 const *>(paramPtr);
            paramPtr += 3;
            pParams.m_angularBasisB.setMul(pParams.m_transformB->getRotation(), *basis);
            break;
        }
        case hkpGenericConstraintDataScheme::e_setAngularBasisABodyFrame:
            pParams.m_angularBasisA = pParams.m_transformA->getRotation();
            break;
        case hkpGenericConstraintDataScheme::e_setAngularBasisBBodyFrame:
            pParams.m_angularBasisB = pParams.m_transformB->getRotation();
            break;
        case hkpGenericConstraintDataScheme::e_constrainToAngularDof:
            constrainToAngularW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_constrainAllAngularDof:
            constrainAllAngularW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setLinearLimit:
            setLinearLimitW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularLimit:
            setAngularLimitW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setConeLimit:
            setConeLimitW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setTwistLimit:
            setTwistLimitW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularMotor:
            setAngularMotorW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setLinearMotor:
            setLinearMotorW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularFriction:
            setAngularFrictionW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setLinearFriction:
            setLinearFrictionW(cmds, paramPtr, *scheme, pParams, queryIn, out);
            break;
        case hkpGenericConstraintDataScheme::e_setPivotA:
            pParams.m_pivotA.setTransformedPos(*pParams.m_transformA, *paramPtr);
            ++paramPtr;
            break;
        case hkpGenericConstraintDataScheme::e_setPivotB:
            pParams.m_pivotB.setTransformedPos(*pParams.m_transformB, *paramPtr);
            ++paramPtr;
            break;
        case hkpGenericConstraintDataScheme::e_setStrength:
        {
            float strengthFactor = (*paramPtr)(0);
            ++paramPtr;
            queryIn.m_virtualMassFactor = queryIn.m_virtualMassFactor * strengthFactor;
            break;
        }
        case hkpGenericConstraintDataScheme::e_restoreStrength:
            queryIn.m_virtualMassFactor = in.m_virtualMassFactor;
            break;
        case hkpGenericConstraintDataScheme::e_addConstraintModifierCallback:
            (*pMods)->modifyConstraint(pParams, *(++cmds));
            ++pMods;
            break;
        case hkpGenericConstraintDataScheme::e_end:
            return;
        default:
#line 695
            HK_ASSERT2(0x1b6cd4a1, 0, "generic constraint: unknown opcode");
            break;
        }
        ++cmds;
    }
}
#undef __FILE_HAVOK__
