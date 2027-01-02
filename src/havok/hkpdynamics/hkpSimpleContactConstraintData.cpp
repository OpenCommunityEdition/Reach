#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define __FILE_HAVOK__ ".\\Constraint\\Contact\\hkpSimpleContactConstraintData.cpp"

#include <stddef.h>
#include <ppcintrinsics.h>
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkpdynamics/hkpConstraintAtomUtil.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpSimpleCollisionResponse.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"
#include "havok/hkpconstraintsolver/hkpSimpleConstraintUtil.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkRadixSort.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Contact\\hkpSimpleContactConstraintData.cpp"

namespace hkMath
{
inline float fselectGreaterZero(float a, float trueValue, float falseValue)
{
    return __fsel(-a, falseValue, trueValue);
}
}

unsigned short hkpSimpleContactConstraintData::allocateContactPoint(
    hkpConstraintOwner & constraintOwner,
    hkContactPoint * * cpOut,
    hkpContactPointProperties * * cpPropsOut)
{
    hkpSimpleContactConstraintAtom * pAtom = m_atom;
    pAtom->m_info.m_flags |= hkpSimpleContactConstraintInfo::RECOMPUTE_RADIUS;

    int nPoints = pAtom->m_numContactPoints;
    hkpConstraintAtom * oldA = m_atom;
    hkPadSpu<hkBool> atomMoved = hkBool(false);
    m_atom = hkpSimpleContactConstraintAtomUtil::expandOne(m_atom, atomMoved);
    pAtom = m_atom;

    hkContactPoint * contactPoint = &pAtom->getContactPoints()[nPoints];
    int propStride = pAtom->getContactPointPropertiesStriding();
    hkpContactPointPropertiesStream * pCpp = hkAddByteOffset(pAtom->getContactPointPropertiesStream(), nPoints * propStride);
    hkpContactPointPropertiesStream * oldCpp = hkAddByteOffset(pCpp, -propStride);
    pCpp->asProperties()->init();
    unsigned char * matFlags = &pCpp->asProperties()->m_flags;
    *matFlags = hkContactPointMaterial::CONTACT_IS_NEW;
    if (nPoints > 0 && !(oldCpp->asProperties()->m_flags & hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2) && oldCpp->asProperties()->m_maxImpulse.m_value == 0)
    {
        *matFlags |= hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2;
    }

    *cpOut = contactPoint;
    *cpPropsOut = pCpp->asProperties();

    hkpConstraintInfo localInfo;
    localInfo.clear();
    int np = nPoints + 1;
    localInfo.m_maxSizeOfSchema = 16 + (np >> 1) * 112 + (np & 1) * 48 + 144;
    if (nPoints == 1)
    {
        localInfo.add(32, 1, 1);
    }
    if ((np & 1) != 0)
    {
        localInfo.add(48, 1, 1);
    }
    else
    {
        localInfo.add(64, 1, 1);
    }
    constraintOwner.addConstraintInfo(m_constraint, localInfo);

    if (atomMoved.val())
    {
        hkpWorldConstraintUtil::updateFatherOfMovedAtom(m_constraint, oldA, m_atom, pAtom->m_sizeOfAllAtoms);
        m_atomSize = pAtom->m_sizeOfAllAtoms;
    }

    return static_cast<unsigned short>(m_idMgrA.newId(nPoints));
}

hkpSimpleContactConstraintData::hkpSimpleContactConstraintData(
    hkpConstraintInstance * constraint,
    hkpRigidBody * bodyA,
    hkpRigidBody * bodyB)
    : m_constraint(constraint)
{
    int numExtraA = bodyA->m_numShapeKeysInContactPointProperties;
    int numExtraB = bodyB->m_numShapeKeysInContactPointProperties;
    const int maxSize = 13312;
    int contactSize = sizeof(hkContactPoint) + sizeof(hkpContactPointProperties) + (numExtraA + numExtraB) * sizeof(unsigned int);
    int numMaxContactPoints = static_cast<unsigned short>(maxSize / contactSize);
    m_atom = hkpSimpleContactConstraintAtomUtil::allocateAtom(1, numExtraA, numExtraB, numMaxContactPoints);
    m_atom->m_info.init();
    m_atomSize = m_atom->m_sizeOfAllAtoms;
}

void hkpSimpleContactConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    hkpConstraintData::getConstraintInfoUtil(m_atom, m_atom->m_sizeOfAllAtoms, info);
}

void hkpSimpleContactConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    info.m_sizeOfExternalRuntime = 0;
    info.m_numSolverResults = 0;
}

hkpSolverResults * hkpSimpleContactConstraintData::getSolverResults(void * runtime)
{
    return HK_NULL;
}

hkpSimpleConstraintContactMgr * hkpSimpleContactConstraintData::getSimpleConstraintContactMgr() const
{
    int offset = offsetof(hkpSimpleConstraintContactMgr, m_contactConstraintData);
    hkpSimpleContactConstraintData const * data = hkAddByteOffsetConst(this, -static_cast<long>(offsetof(hkpSimpleConstraintContactMgr, m_contactConstraintData)));
    hkpSimpleConstraintContactMgr const * mgr = reinterpret_cast<hkpSimpleConstraintContactMgr const *>(data);
    hkpSimpleConstraintContactMgr * contactMgr = const_cast<hkpSimpleConstraintContactMgr *>(mgr);
    return contactMgr;
}

static void checkVelocitiesUpdated(hkpRigidBody * body, hkpVelocityAccumulator * accum, hkVector4 & savedLinVel, hkVector4 & savedAngVel)
{
    hkpMotion * motion = body->getMotion();
    if (!savedLinVel.equals3(motion->m_linearVelocity, 1e-3f) || !savedAngVel.equals3(motion->m_angularVelocity, 1e-3f))
    {
        if (!motion->m_linearVelocity.equals3(accum->m_linearVel, 1e-3f))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "motion->m_linearVelocity.equals3( accum->m_linearVel )" << "\n";
            ostr << "You modified the linear velocity of a body during a callback without calling accessVelocities/updateVelocities.";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45f29ace, buf, __FILE_HAVOK__, 171))
            {
                __debugbreak();
            }
        }
        if (motion->getType() == hkpMotion::MOTION_BOX_INERTIA || motion->getType() == hkpMotion::MOTION_THIN_BOX_INERTIA)
        {
            hkVector4 angVel;
            angVel._setRotatedDir(motion->getTransform().getRotation(), accum->m_angularVel);
            if (!motion->m_angularVelocity.equals3(angVel, 1e-3f))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "motion->m_angularVelocity.equals3( angVel )" << "\n";
                ostr << "You modified the angular velocity of a body during a callback without calling accessVelocities/updateVelocities.";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45f29ace, buf, __FILE_HAVOK__, 176))
                {
                    __debugbreak();
                }
            }
        }
        else
        {
            if (!motion->m_angularVelocity.equals3(accum->m_angularVel, 1e-3f))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "motion->m_angularVelocity.equals3( accum->m_angularVel )" << "\n";
                ostr << "You modified the angular velocity of a body during a callback without calling accessVelocities/updateVelocities.";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45f29ace, buf, __FILE_HAVOK__, 180))
                {
                    __debugbreak();
                }
            }
        }
    }
}

void hkSimpleContactConstraintData_fireCallbacks(
    hkpSimpleContactConstraintData * data,
    hkpConstraintQueryIn const * in,
    hkpSimpleContactConstraintAtom * contactAtom,
    hkpContactPointEvent::Type type)
{
    if (!((type == hkpContactPointEvent::TYPE_EXPAND_MANIFOLD) || (type == hkpContactPointEvent::TYPE_MANIFOLD)))
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "( type == hkpContactPointEvent::TYPE_MANIFOLD ) || ( type == hkpContactPointEvent::TYPE_EXPAND_MANIFOLD )" << "\n";
        ostr << "This method is only intended for manifold events";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x10de67ab, buf, __FILE_HAVOK__, 188))
        {
            __debugbreak();
        }
    }

    hkpConstraintInstance * cInst = in->m_constraintInstance;
    hkpRigidBody * bodyA = cInst->getRigidBodyA();
    hkpRigidBody * bodyB = cInst->getRigidBodyB();
    hkpWorld * curWorld = bodyA->getWorld();
    hkpVelocityAccumulator * acc0 = const_cast<hkpVelocityAccumulator *>(in->m_bodyA.val());
    hkpVelocityAccumulator * accB = const_cast<hkpVelocityAccumulator *>(in->m_bodyB.val());

    hkBool fireManifold = (cInst->m_internal->m_callbackRequest & 8) > 0;

    if (!bodyA->isFixed())
    {
        hkMultiThreadCheck::accessCheckWithParent(
            bodyA->getWorld() ? &bodyA->getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE,
            bodyA->getMultiThreadCheck(),
            hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (!bodyB->isFixed())
    {
        hkMultiThreadCheck::accessCheckWithParent(
            bodyB->getWorld() ? &bodyB->getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE,
            bodyB->getMultiThreadCheck(),
            hkMultiThreadCheck::HK_ACCESS_RW);
    }

    hkpContactPointPropertiesStream * pCpp = contactAtom->getContactPointPropertiesStream();
    hkpContactPointPropertiesStream * lastCpp = HK_NULL;
    int cppStriding = contactAtom->getContactPointPropertiesStriding();
    hkContactPoint * cp = contactAtom->getContactPoints();
    int count = contactAtom->m_numContactPoints;

    for (int i = count - 1; i >= 0; ++cp, lastCpp = pCpp, pCpp = hkAddByteOffset(pCpp, cppStriding), --i)
    {
        unsigned char * flags = &pCpp->asProperties()->m_flags;
        if (*flags & hkContactPointMaterial::CONTACT_IS_NEW)
        {
            float sVel = hkpSimpleContactConstraintUtil::calculateSeparatingVelocity(
                bodyA, bodyB, in->m_bodyA->getCenterOfMassInWorld(), in->m_bodyB->getCenterOfMassInWorld(), cp);

            hkVector4 prevLinVelA;
            prevLinVelA = bodyA->getMotion()->m_linearVelocity;
            hkVector4 curLinVelB;
            curLinVelB = bodyB->getMotion()->m_linearVelocity;
            hkVector4 curAngVelA;
            curAngVelA = bodyA->getMotion()->m_angularVelocity;
            hkVector4 oldAngVelB;
            oldAngVelB = bodyB->getMotion()->m_angularVelocity;

            unsigned int * shapeKeyPtr = pCpp->asProperties()->getStartOfExtendedUserData(contactAtom);
            hkpContactPointEvent callbackEvent(
                hkpCollisionEvent::SOURCE_WORLD, bodyA, bodyB, data->getSimpleConstraintContactMgr(),
                type, cp, pCpp->asProperties(), &sVel, HK_NULL,
                fireManifold, i == count - 1, i == 0, shapeKeyPtr, acc0, accB);

            hkpWorldCallbackUtil::fireContactPointCallback(curWorld, callbackEvent);
            callbackEvent.m_source = hkpCollisionEvent::SOURCE_A;
            hkpEntityCallbackUtil::fireContactPointCallback(bodyA, callbackEvent);
            callbackEvent.m_source = hkpCollisionEvent::SOURCE_B;
            hkpEntityCallbackUtil::fireContactPointCallback(bodyB, callbackEvent);

            checkVelocitiesUpdated(bodyA, acc0, prevLinVelA, curAngVelA);
            checkVelocitiesUpdated(bodyB, accB, curLinVelB, oldAngVelB);

            if (i < count - 1 && lastCpp->asProperties()->m_maxImpulse.m_value != 0)
            {
                *flags &= ~hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2;
            }

            if (*flags & hkContactPointMaterial::CONTACT_IS_DISABLED)
            {
                cp->setDistance(3.40282e+38f * 0.5f);
                pCpp->asProperties()->m_impulseApplied = 0.0f;
                pCpp->asProperties()->m_internalSolverData = 0.0f;
                pCpp->asProperties()->m_internalData = 0.0f;
            }
            else
            {
                hkpWorldDynamicsStepInfo * dynStepInfo = curWorld->getCollisionInput()->m_dynamicsStepInfo;
                float restitution = pCpp->asProperties()->getRestitution();
                float restitutionLimit = 0.3f;
                if (sVel < -dynStepInfo->m_solverInfo.m_contactRestingVelocity && restitution > restitutionLimit)
                {
                    hkpSimpleConstraintUtilCollideParams params;
                    params.m_friction = pCpp->asProperties()->getFriction();
                    params.m_restitution = restitution;
                    params.m_extraSeparatingVelocity = 0.0f;
                    params.m_extraSlope = 0.0f;
                    params.m_externalSeparatingVelocity = sVel;
                    params.m_maxImpulse = 3.40282e+38f;
                    if (pCpp->asProperties()->m_maxImpulse.m_value != 0)
                    {
                        params.m_maxImpulse = pCpp->asProperties()->getMaxImpulsePerStep();
                    }
                    hkpVelocityAccumulator * accumA2 = const_cast<hkpVelocityAccumulator *>(in->m_bodyA.val());
                    hkpVelocityAccumulator * pAccB2 = const_cast<hkpVelocityAccumulator *>(in->m_bodyB.val());
                    hkpSimpleCollisionResponse::SolveSingleOutput2 out;
                    hkpSimpleCollisionResponse::solveSingleContact2(
                        data, *cp, params, bodyA, bodyB, accumA2, pAccB2, out);
                    hkpContactPointProperties * props = pCpp->asProperties();
                    if (params.m_contactImpulseLimitBreached)
                    {
                        hkpContactImpulseLimitBreachedListenerInfo info;
                        info.set(in->m_constraintInstance, props, cp, false);
                        hkpWorldCallbackUtil::fireContactImpulseLimitBreached(curWorld, &info, 1);
                    }
                    pCpp->asProperties()->m_impulseApplied = 0.0f;
                    pCpp->asProperties()->m_internalData = 0.0f;
                }
                else
                {
                    float sumMassInv = bodyA->getMassInv() + bodyB->getMassInv();
                    float virtualMass = 1.0f / (sumMassInv + 1e-10f);
                    pCpp->asProperties()->m_impulseApplied = (-0.2f) * virtualMass * sVel * (1.0f + pCpp->asProperties()->getRestitution());
                    float d = restitution * sVel * in->m_invSubStepDeltaTime;
                    d *= -1.3f;
                    pCpp->asProperties()->m_internalSolverData = d;
                    float predDist = cp->getDistance() + d;
                    pCpp->asProperties()->m_internalData = hkMath::fselectGreaterZero(restitution, predDist, 0.0f);
                }
            }
            *flags &= ~hkContactPointMaterial::CONTACT_IS_NEW;
        }
        else if (fireManifold)
        {
            hkVector4 prevLinVelA;
            prevLinVelA = bodyA->getMotion()->m_linearVelocity;
            hkVector4 curLinVelB;
            curLinVelB = bodyB->getMotion()->m_linearVelocity;
            hkVector4 curAngVelA;
            curAngVelA = bodyA->getMotion()->m_angularVelocity;
            hkVector4 oldAngVelB;
            oldAngVelB = bodyB->getMotion()->m_angularVelocity;

            unsigned int * shapeKeyPtr = pCpp->asProperties()->getStartOfExtendedUserData(contactAtom);
            hkpContactPointEvent callbackEvent(
                hkpCollisionEvent::SOURCE_WORLD, bodyA, bodyB, data->getSimpleConstraintContactMgr(),
                type, cp, pCpp->asProperties(), HK_NULL, HK_NULL,
                true, i == count - 1, i == 0, shapeKeyPtr, acc0, accB);

            hkpWorldCallbackUtil::fireContactPointCallback(curWorld, callbackEvent);
            callbackEvent.m_source = hkpCollisionEvent::SOURCE_A;
            hkpEntityCallbackUtil::fireContactPointCallback(bodyA, callbackEvent);
            callbackEvent.m_source = hkpCollisionEvent::SOURCE_B;
            hkpEntityCallbackUtil::fireContactPointCallback(bodyB, callbackEvent);

            checkVelocitiesUpdated(bodyA, acc0, prevLinVelA, curAngVelA);
            checkVelocitiesUpdated(bodyB, accB, curLinVelB, oldAngVelB);

            if (i < count - 1 && lastCpp->asProperties()->m_maxImpulse.m_value != 0)
            {
                *flags &= ~hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2;
            }
        }
    }

    cInst->m_internal->m_callbackRequest &= ~(1 | 8);
}

void hkpSimpleContactConstraintData::collisionResponseBeginCallback(
    hkContactPoint const & cp,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkpConstraintInstance * constraint = m_constraint;
    if (constraint->m_constraintModifiers == HK_NULL)
    {
        return;
    }
    hkpConstraintAtom * atom = constraint->m_constraintModifiers;
    while (atom->isModifierType())
    {
        switch (atom->getType())
        {
        case hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER:
        {
            hkpMassChangerModifierConstraintAtom * massChanger = static_cast<hkpMassChangerModifierConstraintAtom *>(atom);
            massChanger->collisionResponseBeginCallback(cp, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT:
        {
            hkpSoftContactModifierConstraintAtom * softContact = static_cast<hkpSoftContactModifierConstraintAtom *>(atom);
            softContact->collisionResponseBeginCallback(cp, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE:
        {
            hkpMovingSurfaceModifierConstraintAtom * movingSurface = static_cast<hkpMovingSurfaceModifierConstraintAtom *>(atom);
            movingSurface->collisionResponseBeginCallback(cp, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_CENTER_OF_MASS_CHANGER:
        {
            hkpCenterOfMassChangerModifierConstraintAtom * comChanger = static_cast<hkpCenterOfMassChangerModifierConstraintAtom *>(atom);
            comChanger->collisionResponseBeginCallback(cp, inA, velA, inB, velB);
            break;
        }
        }
        atom = static_cast<hkpModifierConstraintAtom *>(atom)->m_child;
    }
}

void hkpSimpleContactConstraintData::collisionResponseEndCallback(
    hkContactPoint const & cp,
    float impulse,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkpConstraintInstance * constraint = m_constraint;
    if (constraint->m_constraintModifiers == HK_NULL)
    {
        return;
    }
    hkInplaceArray<hkpConstraintAtom *, 16> modifierArray;
    for (hkpConstraintAtom * atom = constraint->m_constraintModifiers; atom->isModifierType(); atom = static_cast<hkpModifierConstraintAtom *>(atom)->m_child)
    {
        modifierArray.pushBack(atom);
    }
    for (int i = modifierArray.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintAtom * modifier = modifierArray[i];
        switch (modifier->getType())
        {
        case hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER:
        {
            hkpMassChangerModifierConstraintAtom * massChanger = static_cast<hkpMassChangerModifierConstraintAtom *>(modifier);
            massChanger->collisionResponseEndCallback(cp, impulse, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT:
        {
            hkpSoftContactModifierConstraintAtom * softContact = static_cast<hkpSoftContactModifierConstraintAtom *>(modifier);
            softContact->collisionResponseEndCallback(cp, impulse, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE:
        {
            hkpMovingSurfaceModifierConstraintAtom * movingSurface = static_cast<hkpMovingSurfaceModifierConstraintAtom *>(modifier);
            movingSurface->collisionResponseEndCallback(cp, impulse, inA, velA, inB, velB);
            break;
        }
        case hkpConstraintAtom::TYPE_MODIFIER_CENTER_OF_MASS_CHANGER:
        {
            hkpCenterOfMassChangerModifierConstraintAtom * comChanger = static_cast<hkpCenterOfMassChangerModifierConstraintAtom *>(modifier);
            comChanger->collisionResponseEndCallback(cp, impulse, inA, velA, inB, velB);
            break;
        }
        }
    }
}

hkBool hkpSimpleContactConstraintData::isValid() const
{
    return true;
}

int hkpSimpleContactConstraintData::getType() const
{
    return CONSTRAINT_TYPE_CONTACT;
}

hkpDynamicsCpIdMgr::hkpDynamicsCpIdMgr()
    : m_values(0)
{
}

int hkpDynamicsCpIdMgr::newId(int value)
{
    for (int i = m_values.getSize() - 1; i >= 0; --i)
    {
        if (m_values[i] == FREE_VALUE)
        {
            m_values[i] = static_cast<unsigned char>(value);
            return i;
        }
    }
    m_values.pushBack(static_cast<unsigned char>(value));
    return m_values.getSize() - 1;
}

hkVector4 const & hkpVelocityAccumulator::getCenterOfMassInWorld() const
{
    return getScratch0();
}

float hkContactPointMaterial::getMaxImpulsePerStep()
{
    return *reinterpret_cast<hkUFloat8 *>(&m_maxImpulse);
}

void _forceInstantiations(
    hkPadSpu<hkpVelocityAccumulator const *> const & accPad,
    hkpConstraintAtom * atom,
    hkpRigidBody * body,
    hkpVelocityAccumulator * acc,
    hkVector4 & v1,
    hkVector4 & v2,
    hkContactPointMaterial & mat,
    float a, float b, float c)
{
    (void)accPad->getCenterOfMassInWorld();
    (void)mat.getMaxImpulsePerStep();
    (void)hkMath::fselectGreaterZero(a, b, c);
    checkVelocitiesUpdated(body, acc, v1, v2);
    hkInplaceArray<hkpConstraintAtom *, 16> atoms;
    atoms.pushBack(atom);
    for (int i = atoms.getSize() - 1; i >= 0; --i)
    {
        (void)atoms[i];
    }
}
