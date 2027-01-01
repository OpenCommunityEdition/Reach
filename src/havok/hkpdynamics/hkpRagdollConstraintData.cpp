/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpRagdollConstraintData.h"

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkbase/hkQuaternion.h"
#include <stddef.h>

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\Ragdoll\\hkpRagdollConstraintData.cpp"

hkpConstraintData::hkpConstraintData() : m_userData(0)
{
}

hkpRagdollConstraintData::Atoms::Atoms()
{
}

hkpSetLocalTransformsConstraintAtom::hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS)
{
}

hkpBallSocketConstraintAtom::hkpBallSocketConstraintAtom()
    : hkpConstraintAtom(TYPE_BALL_SOCKET), m_bodiesToNotify(0), m_stabilizationFactor(1.0f), m_maxImpulse(3.40282e38f)
{
}

hkpTwistLimitConstraintAtom::hkpTwistLimitConstraintAtom() : hkpConstraintAtom(TYPE_TWIST_LIMIT), m_isEnabled(true)
{
}

hkpConeLimitConstraintAtom::hkpConeLimitConstraintAtom() : hkpConstraintAtom(TYPE_CONE_LIMIT), m_isEnabled(true), m_memOffsetToAngleOffset(0)
{
}

hkpAngFrictionConstraintAtom::hkpAngFrictionConstraintAtom()
    : hkpConstraintAtom(TYPE_ANG_FRICTION), m_isEnabled(true), m_numFrictionAxes(1)
{
}

hkpRagdollMotorConstraintAtom::hkpRagdollMotorConstraintAtom() : hkpConstraintAtom(TYPE_RAGDOLL_MOTOR)
{
    m_isEnabled = true;
    m_initializedOffset = 0;
    m_previousTargetAnglesOffset = 0;
}

hkpRagdollConstraintData::hkpRagdollConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_angFriction.m_firstFrictionAxis = 0;
    m_atoms.m_angFriction.m_numFrictionAxes = 3;
    m_atoms.m_angFriction.m_maxFrictionTorque = 0.0f;
    m_atoms.m_ragdollMotors.m_isEnabled = false;
    m_atoms.m_ragdollMotors.m_initializedOffset = offsetof(Runtime, m_initialized);
    m_atoms.m_ragdollMotors.m_previousTargetAnglesOffset = offsetof(Runtime, m_previousTargetAngles);
    m_atoms.m_ragdollMotors.m_target_bRca.setIdentity();
    m_atoms.m_ragdollMotors.m_motors[MOTOR_TWIST] = HK_NULL;
    m_atoms.m_ragdollMotors.m_motors[MOTOR_PLANE] = HK_NULL;
    m_atoms.m_ragdollMotors.m_motors[MOTOR_CONE] = HK_NULL;
    m_atoms.m_twistLimit.m_twistAxis = Atoms::AXIS_TWIST;
    m_atoms.m_twistLimit.m_refAxis = Atoms::AXIS_PLANES;
    m_atoms.m_twistLimit.m_minAngle = -0.5236f;
    m_atoms.m_twistLimit.m_maxAngle = 0.5236f;
    m_atoms.m_twistLimit.m_angularLimitsTauFactor = 0.8f;
    m_atoms.m_coneLimit.m_twistAxisInA = Atoms::AXIS_TWIST;
    m_atoms.m_coneLimit.m_refAxisInB = Atoms::AXIS_TWIST;
    m_atoms.m_coneLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_ALIGNED;
    m_atoms.m_coneLimit.m_minAngle = -100.0f;
    m_atoms.m_coneLimit.m_maxAngle = 1.0f;
    m_atoms.m_coneLimit.m_angularLimitsTauFactor = 0.8f;
    setConeLimitStabilization(true);
    m_atoms.m_planesLimit.m_twistAxisInA = Atoms::AXIS_TWIST;
    m_atoms.m_planesLimit.m_refAxisInB = Atoms::AXIS_PLANES;
    m_atoms.m_planesLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_PERPENDICULAR;
    m_atoms.m_planesLimit.m_minAngle = -0.025f;
    m_atoms.m_planesLimit.m_maxAngle = 0.025f;
    m_atoms.m_planesLimit.m_angularLimitsTauFactor = 0.8f;
}

hkpRagdollConstraintData::~hkpRagdollConstraintData()
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_atoms.m_ragdollMotors.m_motors[i])
            m_atoms.m_ragdollMotors.m_motors[i]->removeReference();
    }
}

void hkpRagdollConstraintData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & twistAxisW, hkVector4 const & planeAxisW)
{
#line 68
    HK_ASSERT2(0x77ad7e93, hkMath::equal( twistAxisW.dot3(planeAxisW), 0.0f), "twistAxisW && planeAxisW should be perpendicular");
    {
        hkVector4 constraintBaseInW[3];
        constraintBaseInW[0] = twistAxisW;
        constraintBaseInW[0].normalize3();
        constraintBaseInW[1] = planeAxisW;
        constraintBaseInW[1].normalize3();
        constraintBaseInW[2].setCross(constraintBaseInW[0], constraintBaseInW[1]);
        hkVector4Util::rotateInversePoints(bodyA.getRotation(), constraintBaseInW, 3, &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0));
        hkVector4Util::rotateInversePoints(bodyB.getRotation(), constraintBaseInW, 3, &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0));
    }
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyA, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyB, pivot);
    m_atoms.m_ragdollMotors.m_target_bRca = m_atoms.m_transforms.m_transformB.getRotation();
#line 88
    HK_ASSERT2(0xadea65ee, isValid(), "Members of ragdoll constraint inconsistent.");
}

void hkpRagdollConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & planeAxisA, hkVector4 const & planeAxisB, hkVector4 const & twistAxisA, hkVector4 const & twistAxisB)
{
    hkVector4 * baseA = &m_atoms.m_transforms.m_transformA.getColumn(0);
    baseA[0] = twistAxisA;
    baseA[0].normalize3();
    baseA[1] = planeAxisA;
    baseA[1].normalize3();
    baseA[2].setCross(baseA[0], baseA[1]);
    m_atoms.m_transforms.m_transformA.getTranslation() = pivotA;
    hkVector4 * baseB = &m_atoms.m_transforms.m_transformB.getColumn(0);
    baseB[0] = twistAxisB;
    baseB[0].normalize3();
    baseB[1] = planeAxisB;
    baseB[1].normalize3();
    baseB[2].setCross(baseB[0], baseB[1]);
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;
    m_atoms.m_ragdollMotors.m_target_bRca = m_atoms.m_transforms.m_transformB.getRotation();
#line 110
    HK_ASSERT2(0xadea65ef, isValid(), "Members of ragdoll constraint inconsistent.");
}

void hkpRagdollConstraintData::setMaxLinearImpulse(float impulse)
{
    m_atoms.m_ballSocket.m_maxImpulse = impulse;
}

float hkpRagdollConstraintData::getMaxLinearImpulse() const
{
    return m_atoms.m_ballSocket.m_maxImpulse;
}

void hkpRagdollConstraintData::setBodyToNotify(int bodyIdx)
{
#line 127
    HK_ASSERT2(0xad808071, bodyIdx >= 0 && bodyIdx <= 1, "Notify body index must be 0 or 1.");
    m_atoms.m_ballSocket.m_bodiesToNotify = static_cast<unsigned char>(1 << bodyIdx);
}

unsigned char hkpRagdollConstraintData::getNotifiedBodyIndex() const
{
#line 134
    HK_ASSERT2(0xad809032, m_atoms.m_ballSocket.m_bodiesToNotify & 0x3, "Body to be notified not set.");
    return static_cast<unsigned char>(m_atoms.m_ballSocket.m_bodiesToNotify >> 1);
}

void hkpRagdollConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

hkpConstraintAtom const * hkpRagdollConstraintData::Atoms::getAtoms() const
{
    return &m_transforms;
}

int hkpRagdollConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_ballSocket + 1);
}


void hkpRagdollConstraintData::getRuntimeInfo(hkBool, RuntimeInfo & info) const
{
    info.m_numSolverResults = 12;
    info.m_sizeOfExternalRuntime = sizeof(Runtime);
}

int hkpRagdollConstraintData::getType() const
{
    return CONSTRAINT_TYPE_RAGDOLL;
}

void hkpRagdollConstraintData::setMaxFrictionTorque(float torque)
{
    m_atoms.m_angFriction.m_maxFrictionTorque = torque;
}

void hkpRagdollConstraintData::setConeLimitStabilization(hkBool enabled)
{
    // The atom stores the byte offset relative to the cone solver result.
    enum { SOLVER_RESULT_CONE = 7, RUNTIME_ALIGNMENT = __alignof(Runtime) };
    int memOffset = offsetof(Runtime, m_coneAngleOffset) -
        (reinterpret_cast<int>(&reinterpret_cast<Runtime *>(RUNTIME_ALIGNMENT)->m_solverResults[SOLVER_RESULT_CONE]) - RUNTIME_ALIGNMENT);
#line 160
    HK_ASSERT2(0xad8755aa, memOffset == (memOffset & 0xff), "Offset doesn't fit into hkUint8.");
    m_atoms.m_coneLimit.m_memOffsetToAngleOffset = static_cast<hkUint8>(enabled * memOffset);
}

void hkpRagdollConstraintData::setAsymmetricConeAngle(float minAngle, float maxAngle)
{
    float offsetAngle = (maxAngle + minAngle) * 0.5f;
    float angle = (maxAngle - minAngle) * 0.5f;
    hkTransform & baseB = m_atoms.m_transforms.m_transformB;
    {
        hkQuaternion rotation(baseB.getColumn(1), -offsetAngle);
        baseB.getColumn(0).setRotatedDir(rotation, baseB.getColumn(0));
    }
    baseB.getColumn(2).setCross(baseB.getColumn(0), baseB.getColumn(1));
#line 174
    HK_ASSERT2(0xad67ddaa, baseB.getRotation().isOrthonormal(), "Base B is not orthonormal");
    setConeAngularLimit(angle);
}

hkBool hkpRagdollConstraintData::isValid() const
{
    hkBool valid = true;
    valid = valid && m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal();
    valid = valid && m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal();
    valid = valid && m_atoms.m_coneLimit.m_minAngle == -100.0f;
    valid = valid && m_atoms.m_coneLimit.m_maxAngle >= 0.0f;
    valid = valid && m_atoms.m_coneLimit.m_maxAngle < 3.14159265f;
    valid = valid && m_atoms.m_planesLimit.m_minAngle <= m_atoms.m_planesLimit.m_maxAngle;
    valid = valid && m_atoms.m_twistLimit.m_minAngle <= m_atoms.m_twistLimit.m_maxAngle;
    return valid;
}

void hkpRagdollConstraintData::getConstraintFrameA(hkMatrix3 & frame) const
{
    frame = m_atoms.m_transforms.m_transformA.getRotation();
}

void hkpRagdollConstraintData::getConstraintFrameB(hkMatrix3 & frame) const
{
    frame = m_atoms.m_transforms.m_transformB.getRotation();
}

void hkpRagdollConstraintData::setTarget(hkMatrix3 const & target)
{
    m_atoms.m_ragdollMotors.m_target_bRca.setMul(m_atoms.m_transforms.m_transformB.getRotation(), target);
}

void hkpRagdollConstraintData::setTargetRelativeOrientationOfBodies(hkRotation const & rotation)
{
#line 250
    HK_ASSERT2(0xad67dd88, hkpRagdollConstraintData::Atoms::AXIS_TWIST == 0, "Assuming twist axis has index 0 in base");
    m_atoms.m_ragdollMotors.m_target_bRca.setMul(rotation, m_atoms.m_transforms.m_transformA.getRotation());
}

void hkpRagdollConstraintData::getTarget(hkMatrix3 & target)
{
    target.setMulInverseMul(m_atoms.m_transforms.m_transformB.getRotation(), m_atoms.m_ragdollMotors.m_target_bRca);
}

void hkpRagdollConstraintData::setMotor(MotorIndex index, hkpConstraintMotor * motor)
{
    if (motor)
        motor->addReference();
    if (m_atoms.m_ragdollMotors.m_motors[index])
        m_atoms.m_ragdollMotors.m_motors[index]->removeReference();
    m_atoms.m_ragdollMotors.m_motors[index] = motor;
}

hkpConstraintMotor * hkpRagdollConstraintData::getTwistMotor() const
{
    return m_atoms.m_ragdollMotors.m_motors[MOTOR_TWIST];
}

void hkpRagdollConstraintData::setTwistMotor(hkpConstraintMotor * motor)
{
    setMotor(MOTOR_TWIST, motor);
}

hkpConstraintMotor * hkpRagdollConstraintData::getConeMotor() const
{
    return m_atoms.m_ragdollMotors.m_motors[MOTOR_CONE];
}

void hkpRagdollConstraintData::setConeMotor(hkpConstraintMotor * motor)
{
    setMotor(MOTOR_CONE, motor);
}

hkpConstraintMotor * hkpRagdollConstraintData::getPlaneMotor() const
{
    return m_atoms.m_ragdollMotors.m_motors[MOTOR_PLANE];
}

void hkpRagdollConstraintData::setPlaneMotor(hkpConstraintMotor * motor)
{
    setMotor(MOTOR_PLANE, motor);
}

hkBool hkpRagdollConstraintData::getMotorsActive() const
{
    return m_atoms.m_ragdollMotors.m_isEnabled;
}

void hkpRagdollConstraintData::setMotorsActive(hkpConstraintInstance * instance, hkBool active)
{
    m_atoms.m_ragdollMotors.m_isEnabled = active;
    m_atoms.m_angFriction.m_isEnabled = !active;
    if (instance && instance->m_internal && instance->getRuntime())
    {
        Runtime * runtime = getRuntime(instance->getRuntime());
        runtime->m_solverResults[3].m_impulse = 0.0f;
        runtime->m_solverResults[3].m_internalSolverData = 0.0f;
        runtime->m_solverResults[4].m_impulse = 0.0f;
        runtime->m_solverResults[4].m_internalSolverData = 0.0f;
        runtime->m_solverResults[5].m_impulse = 0.0f;
        runtime->m_solverResults[5].m_internalSolverData = 0.0f;
        runtime->m_solverResults[0].m_impulse = 0.0f;
        runtime->m_solverResults[0].m_internalSolverData = 0.0f;
        runtime->m_solverResults[1].m_impulse = 0.0f;
        runtime->m_solverResults[1].m_internalSolverData = 0.0f;
        runtime->m_solverResults[2].m_impulse = 0.0f;
        runtime->m_solverResults[2].m_internalSolverData = 0.0f;
    }
}
