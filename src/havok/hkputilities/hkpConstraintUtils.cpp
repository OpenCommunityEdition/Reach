/* ---------- headers */

#include "havok/hkputilities/hkpConstraintUtils.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpBallAndSocketConstraintData.h"
#include "havok/hkpdynamics/hkpHingeConstraintData.h"
#include "havok/hkpdynamics/hkpLimitedHingeConstraintData.h"
#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkpdynamics/hkpHingeLimitsData.h"
#include "havok/hkpdynamics/hkpRagdollLimitsData.h"

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\hkpConstraintUtils.cpp"

void _copyAtoms(hkpRagdollConstraintData::Atoms const & source, hkpRagdollConstraintData::Atoms & destination)
{
    destination = source;
    for (int i = 0; i < 3; ++i)
    {
        if (destination.m_ragdollMotors.m_motors[i])
        {
            destination.m_ragdollMotors.m_motors[i]->addReference();
        }
    }
}

void _copyAtoms(hkpLimitedHingeConstraintData::Atoms const & source, hkpLimitedHingeConstraintData::Atoms & destination)
{
    destination = source;
    if (destination.m_angMotor.m_motor)
    {
        destination.m_angMotor.m_motor->addReference();
    }
}

hkpConstraintInstance * hkpConstraintUtils::convertToPowered(hkpConstraintInstance const * constraint,
    hkpConstraintMotor * motor, hkBool active)
{
    hkpConstraintInstance * instance = 0;
    hkpConstraintData const * originalData = constraint->getData();
    hkpEntity * rigidBodyA = constraint->getEntityA();
    hkpEntity * rigidBodyB = constraint->getEntityB();
    switch (originalData->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpLimitedHingeConstraintData const * unpowered = static_cast<hkpLimitedHingeConstraintData const *>(originalData);
            hkpLimitedHingeConstraintData * newData = new hkpLimitedHingeConstraintData;
            _copyAtoms(unpowered->m_atoms, newData->m_atoms);
            newData->setMotor(motor);
            newData->setMotorActive(0, active);
            instance = new hkpConstraintInstance(rigidBodyA, rigidBodyB, newData, constraint->getPriority());
            newData->removeReference();
            instance->setName(constraint->getName());
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData const * unpowered = static_cast<hkpRagdollConstraintData const *>(originalData);
            hkpRagdollConstraintData * newData = new hkpRagdollConstraintData;
            _copyAtoms(unpowered->m_atoms, newData->m_atoms);
            newData->setTwistMotor(motor);
            newData->setPlaneMotor(motor);
            newData->setConeMotor(motor);
            newData->setMotorsActive(0, active);
            instance = new hkpConstraintInstance(rigidBodyA, rigidBodyB, newData, constraint->getPriority());
            newData->removeReference();
            instance->setName(constraint->getName());
            break;
        }
    default:
#line 111
        HK_WARN(0xabba1b34, "Cannot convert constraint \"" << constraint->getName() << "\" to a powered constraint.");
        HK_WARN(0xabba1b34, "Only limited hinges and ragdoll constraints can be powered.");
        return 0;
    }
    return instance;
}

hkpConstraintInstance * hkpConstraintUtils::convertToLimits(hkpConstraintInstance * constraint)
{
    hkpConstraintData const * constraintData = constraint->getData();
    hkpConstraintData * newData = 0;
    switch (constraintData->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollLimitsData * ragdollLimits = new hkpRagdollLimitsData;
            hkpRagdollConstraintData const * ragdoll = static_cast<hkpRagdollConstraintData const *>(constraintData);
            newData = ragdollLimits;
            ragdollLimits->m_atoms.m_rotations.m_rotationA = ragdoll->m_atoms.m_transforms.m_transformA.getRotation();
            ragdollLimits->m_atoms.m_rotations.m_rotationB = ragdoll->m_atoms.m_transforms.m_transformB.getRotation();
            ragdollLimits->m_atoms.m_twistLimit = ragdoll->m_atoms.m_twistLimit;
            ragdollLimits->m_atoms.m_planesLimit = ragdoll->m_atoms.m_planesLimit;
            ragdollLimits->m_atoms.m_coneLimit = ragdoll->m_atoms.m_coneLimit;
            hkBool stabilize = ragdoll->getConeLimitStabilization();
            ragdollLimits->setConeLimitStabilization(stabilize);
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpHingeLimitsData * newHinge = new hkpHingeLimitsData;
            hkpLimitedHingeConstraintData const * oldHinge = static_cast<hkpLimitedHingeConstraintData const *>(constraintData);
            newData = newHinge;
            newHinge->m_atoms.m_rotations.m_rotationA = oldHinge->m_atoms.m_transforms.m_transformA.getRotation();
            newHinge->m_atoms.m_rotations.m_rotationB = oldHinge->m_atoms.m_transforms.m_transformB.getRotation();
            newHinge->m_atoms.m_angLimit = oldHinge->m_atoms.m_angLimit;
            newHinge->m_atoms.m_2dAng = oldHinge->m_atoms.m_2dAng;
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE_LIMITS:
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL_LIMITS:
#line 161
        HK_WARN(0xad67d7db, "The original constraint already is of the 'limits' type.");
        constraint->addReference();
        return constraint;
    default:
#line 168
        HK_ASSERT2(0xad67d7da, false, "Unsupported constraint type. Cannot generate limits constraints.");
        return 0;
    }
    if (newData)
    {
        hkpConstraintInstance * result = new hkpConstraintInstance(constraint->getEntityA(), constraint->getEntityB(),
            newData, constraint->getPriority());
        newData->removeReference();
        return result;
    }
    return 0;
}

hkResult hkpConstraintUtils::getConstraintPivots(hkpConstraintInstance const * constraint, hkVector4 & pivotA, hkVector4 & pivotB)
{
    hkpConstraintData const * data = constraint->getData();
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        {
            hkpBallAndSocketConstraintData const * ball = static_cast<hkpBallAndSocketConstraintData const *>(data);
            pivotA = ball->m_atoms.m_pivots.m_translationA;
            pivotB = ball->m_atoms.m_pivots.m_translationB;
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        {
            hkpHingeConstraintData const * hinge = static_cast<hkpHingeConstraintData const *>(data);
            pivotA = hinge->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotB = hinge->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpLimitedHingeConstraintData const * hinge = static_cast<hkpLimitedHingeConstraintData const *>(data);
            pivotA = hinge->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotB = hinge->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData const * ragdoll = static_cast<hkpRagdollConstraintData const *>(data);
            pivotA = ragdoll->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotB = ragdoll->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }
    default:
#line 226
        HK_WARN(0xabbabf3b, "Unsupported type of constraint in prepareSystemForRagdoll()");
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkResult hkpConstraintUtils::getConstraintMotors(hkpConstraintData const * data, hkpConstraintMotor * & twist,
    hkpConstraintMotor * & cone, hkpConstraintMotor * & plane)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpLimitedHingeConstraintData const * hinge = static_cast<hkpLimitedHingeConstraintData const *>(data);
            twist = hinge->getMotor();
            cone = 0;
            plane = 0;
            break;
        }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData const * ragdoll = static_cast<hkpRagdollConstraintData const *>(data);
            twist = ragdoll->getTwistMotor();
            cone = ragdoll->getConeMotor();
            plane = ragdoll->getPlaneMotor();
            break;
        }
    default:
        twist = cone = plane = 0;
#line 260
        HK_WARN(0xabbae233, "This type of constraint does not have motors");
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkBool hkpConstraintUtils::checkAndFixConstraint(hkpConstraintInstance const * constraint, float maxDistance, float factor)
{
    hkVector4 pivotLocalA;
    hkVector4 localB;
    hkResult pivotsResult = getConstraintPivots(constraint, pivotLocalA, localB);
    if (pivotsResult != HK_SUCCESS)
    {
        return false;
    }
    if (pivotLocalA.lengthSquared3() > 1e-6f)
    {
#line 285
        HK_WARN(0xabba5dff, "Pivot of child rigid body (A) is expected to be aligned with the constraint at setup time.");
    }
    hkpRigidBody * parentRb = constraint->getRigidBodyB();
    hkpRigidBody * childRigidBody = constraint->getRigidBodyA();
    hkTransform const & parentTransform = parentRb->getTransform();
    hkTransform const & aTransform = childRigidBody->getTransform();
    hkVector4 pivotBWorld;
    pivotBWorld.setTransformedPos(parentTransform, localB);
    hkVector4 worldA;
    worldA.setTransformedPos(aTransform, pivotLocalA);
    hkVector4 pivotDiff;
    pivotDiff.setSub4(pivotBWorld, worldA);
    if (pivotDiff.lengthSquared3() > maxDistance * maxDistance)
    {
        hkVector4 const & parentPosition = parentRb->getPosition();
        hkVector4 childPosition;
        childPosition.setInterpolate4(pivotBWorld, parentPosition, factor);
        childRigidBody->setPosition(childPosition);
        childRigidBody->setLinearVelocity(parentRb->getLinearVelocity());
        childRigidBody->setAngularVelocity(parentRb->getAngularVelocity());
        return true;
    }
    else
    {
        return false;
    }
}

void hkpConstraintUtils::setHingePivotToOptimalPosition(hkpConstraintInstance * constraint)
{
    hkpSetLocalTransformsConstraintAtom * localTransformsAtom = 0;
    {
        hkpConstraintData * data = constraint->getDataRw();
        switch (data->getType())
        {
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
            localTransformsAtom = &static_cast<hkpHingeConstraintData *>(data)->m_atoms.m_transforms;
            break;
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
            localTransformsAtom = &static_cast<hkpLimitedHingeConstraintData *>(data)->m_atoms.m_transforms;
            break;
        default:
#line 341
            HK_ASSERT2(0xad909031, false, "hkpConstraintUtils::setHingePivotToOptimalPosition() only supports hinge and limited-hinge constraints.");
            return;
        }
    }
    hkpRigidBody * bodyA = static_cast<hkpRigidBody *>(constraint->getEntityA());
    hkpRigidBody * bodyB = static_cast<hkpRigidBody *>(constraint->getEntityB());
    bool useMassRatio = false;
    float invInertiaA = 0.0f;
    {
        hkMatrix3 inertiaTensor;
        bodyA->getInertiaInvLocal(inertiaTensor);
        hkRotation frame = localTransformsAtom->m_transformA.getRotation();
        frame.transpose();
        inertiaTensor.changeBasis(frame);
        invInertiaA = (inertiaTensor(1, 1) + inertiaTensor(2, 1)) + (inertiaTensor(1, 2) + inertiaTensor(2, 2));
        if (useMassRatio && bodyA->getMassInv() > 1.192092896e-7f)
        {
            invInertiaA /= bodyA->getMassInv();
        }
    }
    float invInertiaB = 0.0f;
    {
        hkMatrix3 inertiaTensor;
        bodyB->getInertiaInvLocal(inertiaTensor);
        hkRotation frame = localTransformsAtom->m_transformB.getRotation();
        frame.transpose();
        inertiaTensor.changeBasis(frame);
        invInertiaB = (inertiaTensor(1, 1) + inertiaTensor(2, 1)) + (inertiaTensor(1, 2) + inertiaTensor(2, 2));
        if (useMassRatio && bodyB->getMassInv() > 1.192092896e-7f)
        {
            invInertiaB /= bodyB->getMassInv();
        }
    }
    hkVector4 const & axisInA = localTransformsAtom->m_transformA.getRotation().getColumn(0);
    hkVector4 pivotA;
    pivotA.setSub4(localTransformsAtom->m_transformA.getTranslation(), bodyA->getCenterOfMassLocal());
    float dA = pivotA.dot3(axisInA);
    hkVector4 const & hingeAxisB = localTransformsAtom->m_transformB.getRotation().getColumn(0);
    hkVector4 rB;
    rB.setSub4(localTransformsAtom->m_transformB.getTranslation(), bodyB->getCenterOfMassLocal());
    float projB = rB.dot3(hingeAxisB);
    float invTotalWeight = 1.0f / (invInertiaA + invInertiaB);
    float difference = dA - projB;
    float newDistA = difference * invInertiaB * invTotalWeight;
    float newDistB = -difference * invInertiaA * invTotalWeight;
    pivotA.addMul4(newDistA - dA, axisInA);
    rB.addMul4(newDistB - projB, hingeAxisB);
    localTransformsAtom->m_transformA.getTranslation().setAdd4(pivotA, bodyA->getCenterOfMassLocal());
    localTransformsAtom->m_transformB.getTranslation().setAdd4(rB, bodyB->getCenterOfMassLocal());
}

char const * hkpConstraintInstance::getName() const
{
    return m_name;
}

void hkpConstraintInstance::setName(char const * name)
{
    m_name = name;
}

hkpConstraintInstance::ConstraintPriority hkpConstraintInstance::getPriority() const
{
    return m_priority;
}

hkBool hkpRagdollConstraintData::getConeLimitStabilization() const
{
    return 0 != m_atoms.m_coneLimit.m_memOffsetToAngleOffset;
}

