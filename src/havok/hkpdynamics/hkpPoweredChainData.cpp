/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpConstraintChainInstanceAction.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpconstraintsolver/hkpPoweredChainSolverUtil.h"
#include "havok/hkpconstraintsolver/hkpMotorBuildJacobian.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpPoweredChainData.h"



/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Chain\\Powered\\hkpPoweredChainData.cpp"

/* ---------- public code */

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

inline void hkp2AngJacobian::setAngularRhs(float value)
{
    m_angular1(3) = value;
}

namespace hkAlgorithm
{
    template<typename T>
    void swap(T & a, T & b)
    {
        T temp = a;
        a = b;
        b = temp;
    }
}

hkpPoweredChainData::hkpPoweredChainData()
{
    m_tau = 0.6f;
    m_damping = 1.0f;
    m_cfmLinAdd = 0.1f * 1.192092896e-7f;
    m_cfmLinMul = 1.0f;
    m_cfmAngAdd = 0.1f * 1.192092896e-7f;
    m_cfmAngMul = 1.0f;
    m_maxErrorDistance = 0.1f;
    m_atoms.m_bridgeAtom.init(this);
}

hkpPoweredChainData::hkpPoweredChainData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintChainData(flag), m_atoms(flag), m_infos(flag)
{
    if (flag.m_finishing)
    {
        m_atoms.m_bridgeAtom.init(this);
    }
}

hkpPoweredChainData::~hkpPoweredChainData()
{
    for (int i = 0; i < m_infos.getSize(); ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (m_infos[i].m_motors[j])
            {
                m_infos[i].m_motors[j]->removeReference();
            }
        }
    }
}

int hkpPoweredChainData::getType() const
{
    return CONSTRAINT_TYPE_POWERED_CHAIN;
}

void hkpPoweredChainData::addConstraintInfoInBodySpace(hkVector4 const & pivotInA, hkVector4 const & pivotInB,
    hkQuaternion const & aTc, hkpConstraintMotor * motorA, hkpConstraintMotor * motorB, hkpConstraintMotor * motorC)
{
    ConstraintInfo & info = m_infos.expandOne();
    info.m_pivotInA = pivotInA;
    info.m_pivotInB = pivotInB;
    info.m_aTc = aTc;
    info.m_motors[0] = motorA;
    motorA->addReference();
    info.m_motors[1] = motorB;
    motorB->addReference();
    info.m_motors[2] = motorC;
    motorC->addReference();
    info.m_switchBodies = false;
    info.m_bTc = hkQuaternion::getIdentity();
}

void hkpPoweredChainData::getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const
{
    info.m_atoms = m_atoms.getAtoms();
    info.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
    info.clear();
    info.addHeader();

    int numConstraints = m_infos.getSize();
    int sizeOfSchemas = sizeof(hkpJacobianPoweredChainSchema)
        + numConstraints * 3 * sizeof(hkp1Lin2AngJacobian)
        + numConstraints * 3 * sizeof(hkp2AngJacobian)
        + numConstraints * sizeof(hkpConstraintChainMatrix6Triple)
        + (numConstraints + 1) * sizeof(hkVector8)
        + numConstraints * sizeof(hkVector8)
        + (numConstraints + 1) * sizeof(hkpVelocityAccumulatorOffset)
        + numConstraints * sizeof(hkp3dAngularMotorSolverInfo);
    sizeOfSchemas = (sizeOfSchemas + 15) & ~15;
    int numSolverResults = numConstraints * 6;
    info.add(sizeOfSchemas, numSolverResults, numSolverResults);
}

void hkpPoweredChainData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    int numConstraints = m_infos.getSize();
    {
        int const resultsPerConstraint = 6;
        info.m_numSolverResults = numConstraints * resultsPerConstraint;
        info.m_sizeOfExternalRuntime = info.m_numSolverResults * sizeof(hkpSolverResults)
            + ((numConstraints + 3) & ~3) + numConstraints * sizeof(hkQuaternion);
    }
}

void hkpPoweredChainData::enableMotor(hkpConstraintChainInstance * instance, int constraintIndex, int motorIndex)
{
#line 140
    HK_ASSERT2(0xad7899dd, motorIndex >=0 && motorIndex < 3, "motorIndex must be in [1,3] range");
    hkpPoweredChainData * data = static_cast<hkpPoweredChainData *>(instance->getData());
    hkUint8 * statuses = data->getConstraintFlags(instance->getRuntime());
#line 144
    HK_ASSERT2(0xad8bdd9d, instance->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN && statuses && constraintIndex < instance->getNumConstraints(), "Wrong constraint type or no runtime or constraintIndex out of range.");
    hkUint8 mask = hkUint8(~(3 << (motorIndex * 2)));
    hkUint8 state = hkUint8(0 << (motorIndex * 2));
    statuses[constraintIndex] = statuses[constraintIndex] & mask;
    statuses[constraintIndex] = statuses[constraintIndex] | state;
}

void hkpPoweredChainData::disableMotor(hkpConstraintChainInstance * instance, int constraintIndex, int motorIndex)
{
#line 155
    HK_ASSERT2(0xad7899dd, motorIndex >=0 && motorIndex < 3, "motorIndex must be in [1,3] range");
    hkpPoweredChainData * data = static_cast<hkpPoweredChainData *>(instance->getData());
    hkUint8 * statuses = data->getConstraintFlags(instance->getRuntime());
#line 160
    HK_ASSERT2(0xad8bdd9d, instance->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN && statuses && constraintIndex < instance->getNumConstraints(), "Wrong constraint type or no runtime or constraintIndex out of range.");
    hkUint8 mask = hkUint8(~(3 << (motorIndex * 2)));
    hkUint8 state = hkUint8(2 << (motorIndex * 2));
    statuses[constraintIndex] = statuses[constraintIndex] & mask;
    statuses[constraintIndex] = statuses[constraintIndex] | state;
}

void estimateAngleToLs(hkQuaternion const & a, hkQuaternion const & b, hkVector4 & angle);
void hk1dAngularVelocityMotorCommitJacobianInMotorInfo(hkp1dConstraintMotorInfo & motorInfo, hkpConstraintQueryIn const & in, hkp2AngJacobian & jac, hkp1dMotorSolverInfo * solverInfo);

void hkpPoweredChainData::buildJacobian(hkpConstraintQueryIn const & inNotValid, hkpConstraintQueryOut & out)
{
    {
        hkpSolverResults * solverResults = static_cast<hkpSolverResults *>(inNotValid.m_constraintRuntime.val());
        hkBeginConstraints(inNotValid, out, solverResults, sizeof(hkpSolverResults));
    }
    hkpConstraintQueryIn newIn = inNotValid;
    newIn.m_constraintInstance = HK_NULL;
    newIn.m_constraintRuntime = HK_NULL;
    hkInplaceArray<hkpVelocityAccumulatorOffset, 32> accumulators;

    {
        hkpVelocityAccumulator const * base;
        hkpConstraintChainInstance * chainInstance;
        {
#line 223
            HK_ASSERT2(0xad677d6d, inNotValid.m_constraintInstance, "internal error");
            chainInstance = static_cast<hkpConstraintChainInstance *>(inNotValid.m_constraintInstance.val());
            hkpEntity * accumulatorBase = chainInstance->getEntityA();
            base = hkAddByteOffsetConst(inNotValid.m_bodyA.val(), -accumulatorBase->m_solverData);
#line 231
            HK_ASSERT2(0xad5677dd, chainInstance->m_action->getWorld() == static_cast<hkpSimulationIsland*>(reinterpret_cast<hkpConstraintChainInstance*>(inNotValid.m_constraintInstance.val())->getOwner())->getWorld(), "The action and the chain instance must be both added to the world before running simulation.");
            hkArray<hkpEntity *> const & entities = chainInstance->m_chainedEntities;
            int numConstraints = entities.getSize() - 1;
#line 236
            HK_ASSERT2(0xad567755, numConstraints <= m_infos.getSize(), "Not enough pivot sets are specified in the hkChainConstraintData to handle all entities referenced by the hkpConstraintChainInstance.");

            hkInplaceArray<hkp3dAngularMotorSolverInfo, 32> motorInfos;
            motorInfos.setSize(numConstraints);

            hkpEntity * rB = entities[0];
            hkpMotion * mB = rB->getMotion();
            newIn.m_bodyB = hkAddByteOffsetConst(base, rB->m_solverData);
            accumulators.pushBackUnchecked(hkpVelocityAccumulatorOffset(base, newIn.m_bodyB));
            newIn.m_transformB = &mB->getTransform();
#line 248
            HK_ASSERT(0xf0140201, &rB->getCollidable()->getTransform() == newIn.m_transformB);
            newIn.m_rhsFactor = newIn.m_invMicroStepDeltaTime;
            newIn.m_virtualMassFactor = 1.0f;

            hkp1Lin2AngJacobian * linearJacobiansBase = hkJacobianPoweredChainSchema_getLinearJacobians(out.m_jacobianSchemas.val());
            hkp2AngJacobian * angularJacobiansBase = hkJacobianPoweredChainSchema_getAngularJacobians(out.m_jacobianSchemas.val(), numConstraints);
            hkp1Lin2AngJacobian * linearJacobians = linearJacobiansBase;
            hkp2AngJacobian * angularJacobians = angularJacobiansBase;

            for (int i = 0; i < numConstraints; ++i)
            {
                newIn.m_bodyA = newIn.m_bodyB;
                newIn.m_transformA = newIn.m_transformB;
                rB = entities[i + 1];
                mB = rB->getMotion();
                newIn.m_bodyB = hkAddByteOffsetConst(base, rB->m_solverData);
                accumulators.pushBack(hkpVelocityAccumulatorOffset(base, newIn.m_bodyB));
                newIn.m_transformB = &mB->getTransform();
#line 273
                HK_ASSERT(0xf0140201, &rB->getCollidable()->getTransform() == newIn.m_transformB);

                hkVector4 pivotA, posB;
                pivotA._setTransformedPos(*newIn.m_transformA, m_infos[i].m_pivotInA);
                posB._setTransformedPos(*newIn.m_transformB, m_infos[i].m_pivotInB);
                hkLoadVelocityAccumulators(newIn);
                hkStabilizedBallSocketConstraintBuildJacobian_noSchema(pivotA, posB, m_maxErrorDistance, newIn, linearJacobians);
                linearJacobians += 3;

                hkQuaternion orientA;
                orientA.set(newIn.m_transformA->getRotation());
                hkQuaternion qBWorld;
                qBWorld.set(newIn.m_transformB->getRotation());
                if (m_infos[i].m_switchBodies)
                {
                    hkAlgorithm::swap(orientA, qBWorld);
                }
                hkQuaternion qMul;
                qMul.setMul(qBWorld, m_infos[i].m_bTc);
                qBWorld = qMul;

                hkQuaternion const & qRef = m_infos[i].m_aTc;
                float * storedQuat = getMotorRuntimeQuaternions(inNotValid.m_constraintRuntime) + i * 4;
                hkQuaternion lastATcVal;
                lastATcVal.m_vec.set(storedQuat[0], storedQuat[1], storedQuat[2], storedQuat[3]);
                if (lastATcVal.m_vec.lengthSquared4() == 0.0f)
                {
                    lastATcVal = qRef;
                }
                hkQuaternion qNewTarget;
                qNewTarget.setMul(orientA, qRef);
                hkQuaternion qOldTarget;
                qOldTarget.setMul(orientA, lastATcVal);

                storedQuat[0] = qRef.m_vec(0);
                storedQuat[1] = qRef.m_vec(1);
                storedQuat[2] = qRef.m_vec(2);
                storedQuat[3] = qRef.m_vec(3);

                hkVector4 dErr, angleError;
                estimateAngleToLs(qBWorld, qNewTarget, dErr);
                estimateAngleToLs(qBWorld, qOldTarget, angleError);
                dErr.sub4(angleError);
                if (m_infos[i].m_switchBodies)
                {
                    dErr.setNeg3(dErr);
                    angleError.setNeg3(angleError);
                }

                hkRotation rotMatB;
                rotMatB.set(qBWorld);
                for (int j = 0; j < 3; ++j)
                {
                    hkVector4 axis;
                    reinterpret_cast<__vector4 &>(axis) = reinterpret_cast<__vector4 const &>(rotMatB.getColumn(j));
                    hkpSolverResults * results = getSolverResults(chainInstance->getRuntime());
#line 346
                    HK_ASSERT2(0xf032ef45, m_infos[i].m_motors[j] != HK_NULL, "You must supply motors for this constraint to work");
                    hkpConstraintMotorInput motorInput;
                    hk1dAngularVelocityMotorBeginJacobian(axis, newIn, *angularJacobians, motorInput);
                    motorInput.m_stepInfo = &newIn;
                    motorInput.m_lastResults = results[i * 6 + 3 + j];
                    motorInput.m_deltaTarget = dErr(j);
                    motorInput.m_positionError = angleError(j);
                    hkpConstraintMotorOutput output;
                    hkCalcMotorData(m_infos[i].m_motors[j], motorInput, output);
                    hk1dAngularVelocityMotorCommitJacobianInMotorInfo(output, newIn, *angularJacobians, reinterpret_cast<hkp1dMotorSolverInfo *>(&motorInfos[i].m_axes[j]));
                    ++angularJacobians;
                }
            }

#line 369
            HK_ASSERT2(0xad6777dd, hkUlong(angularJacobiansBase) == hkUlong(linearJacobians), "Internal error: angular vs linear jacobians not properly placed.");
            {
#line 376
                HK_ASSERT2(0xad674d4d, numConstraints == accumulators.getSize() - 1, "Number of chained constraints and number of velocity accumulators don't match.");
                hkUint8 * statuses = getConstraintFlags(chainInstance->getRuntime());
                for (int i = 0; i < numConstraints; ++i)
                {
                    motorInfos[i].m_states = statuses[i];
                }

                hkpPoweredChainBuildJacobianParams params;
                params.m_numConstraints = numConstraints;
                params.m_tau = m_tau;
                params.m_damping = m_damping;
                params.m_cfm.m_linCfm = m_cfmLinAdd;
                params.m_cfm.m_linScale = m_cfmLinMul;
                params.m_cfm.m_angCfm = m_cfmAngAdd;
                params.m_cfm.m_angScale = m_cfmAngMul;
                params.m_accumulatorOffsets = accumulators.begin();
                params.m_accumulators = base;
                params.m_motorInfos = motorInfos.begin();
                params.m_cfmFactor = 0.0f;
                params.m_solverInfo = statuses;
                params.m_jacobiansEnd = angularJacobians;
                hkPoweredChainBuildJacobian(params, inNotValid, out);
            }
        }
    }
    hkEndConstraints();
}

namespace hkMath
{
    int isNegative(float value);
}

void estimateAngleToLs(hkQuaternion const & a, hkQuaternion const & b, hkVector4 & angle)
{
    angle.setCross(a.getImag(), b.getImag());
    angle.addMul4(b.m_vec.getSimdAt(3), a.getImag());
    angle.subMul4(a.m_vec.getSimdAt(3), b.getImag());
    angle.add4(angle);
    if (hkMath::isNegative(b.getImag().dot4(a.getImag())))
    {
        angle.setNeg4(angle);
    }
}

void hk1dAngularVelocityMotorCommitJacobianInMotorInfo(
    hkp1dConstraintMotorInfo & motorInfo,
    hkpConstraintQueryIn const & in,
    hkp2AngJacobian & jac,
    hkp1dMotorSolverInfo * solverInfo)
{
    float rhs;
    hkp1dMotorSolverInfo * info = solverInfo;
    info->m_maxImpulse = motorInfo.m_minForce * in.m_microStepDeltaTime;
    info->m_minImpulse = motorInfo.m_tau * in.m_microStepDeltaTime;
    info->m_targetVelocity = motorInfo.m_maxForce;
    info->m_tau = motorInfo.m_damping;
    info->m_damping = motorInfo.m_invVirtualMass;
    rhs = motorInfo.m_targetVelocity * in.m_invMicroStepDeltaTime;
    jac.setAngularRhs(rhs);
}

hkpConstraintChainData::hkpConstraintChainData()
{
}

hkpConstraintChainData::hkpConstraintChainData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintData(flag)
{
}

hkBool hkpPoweredChainData::isValid() const
{
    return true;
}

int hkpPoweredChainData::getNumConstraintInfos()
{
    return m_infos.getSize();
}

hkpSolverResults * hkpPoweredChainData::getSolverResults(void * runtime)
{
    return static_cast<hkpSolverResults *>(runtime);
}

extern hkQuaternion const hkQuaternionIdentity;

hkQuaternion const & hkQuaternion::getIdentity()
{
    return hkQuaternionIdentity;
}

hkUint8 * hkpPoweredChainData::getConstraintFlags(void * runtime)
{
    return static_cast<hkUint8 *>(hkAddByteOffset(runtime, m_infos.getSize() * 6 * sizeof(hkpSolverResults)));
}

float * hkpPoweredChainData::getMotorRuntimeQuaternions(void * runtime)
{
    return reinterpret_cast<float *>(hkAddByteOffset(getConstraintFlags(runtime), (m_infos.getSize() + 3) & ~3));
}

void hkEndConstraints()
{
}

hkp1dBilateralConstraintStatus::hkp1dBilateralConstraintStatus()
{
}

hkp1dConstraintMotorInfo::hkp1dConstraintMotorInfo()
{
}

hkpConstraintMotorInput::hkpConstraintMotorInput()
{
}

hkpConstraintMotorOutput::hkpConstraintMotorOutput()
{
}

void hkpConstraintInfo::addHeader()
{
    m_sizeOfSchemas += 16;
}

void hkpConstraintInfo::add(int schemaSize, int numSolverResults, int numSolverElemTemps)
{
    m_sizeOfSchemas += schemaSize;
    m_numSolverResults += numSolverResults;
    m_numSolverElemTemps += numSolverElemTemps;
}
