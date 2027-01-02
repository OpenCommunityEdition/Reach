/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpdynamics/hkpResponseModifier.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\hkpResponseModifier.cpp"

/* ---------- constants */

unsigned short const hkpResponseModifier::tableOfAdditionalSchemaSizes[] =
{
    0,
    80,
    208,
    288,
    80,
    160,
    288,
    368
};

/* ---------- public code */

void hkpResponseModifier::setInvMassScalingForContact(
    hkpDynamicsContactMgr * manager,
    hkpRigidBody * bodyA,
    hkpRigidBody * bodyB,
    hkpConstraintOwner & constraintOwner,
    hkVector4 const & factorA,
    hkVector4 const & factorB)
{
#line 37
    HK_ASSERT2(0x1a6ebbda, !(bodyA->getMotionType()==hkpMotion::MOTION_FIXED && factorB.lengthSquared4() == 0.f), "Attempting to collide an object of infinite mass and inertia with a fixed object.");
#line 38
    HK_ASSERT2(0x21d19edd, !(bodyB->getMotionType()==hkpMotion::MOTION_FIXED && factorA.lengthSquared4() == 0.f), "Attempting to collide an object of infinite mass and inertia with a fixed object.");

    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetMassChang");

    hkpModifierConstraintAtom * modifier = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER);
    hkpMassChangerModifierConstraintAtom * massChanger = static_cast<hkpMassChangerModifierConstraintAtom *>(modifier);
    if (!massChanger)
    {
        massChanger = new hkpMassChangerModifierConstraintAtom();
        hkpWorldConstraintUtil::addModifier(instance, constraintOwner, massChanger);
    }

    if (bodyA == instance->getEntityA())
    {
        massChanger->m_factorA = factorA;
        massChanger->m_factorB = factorB;
    }
    else
    {
        massChanger->m_factorA = factorB;
        massChanger->m_factorB = factorA;
    }

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::setInvMassScalingForContact(
    hkpDynamicsContactMgr * manager,
    hkpRigidBody * body,
    hkpConstraintOwner & constraintOwner,
    hkVector4 const & factor)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetMassChang");

    hkpModifierConstraintAtom * modifier = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER);
    hkpMassChangerModifierConstraintAtom * massChanger = static_cast<hkpMassChangerModifierConstraintAtom *>(modifier);
    if (!massChanger)
    {
        massChanger = new hkpMassChangerModifierConstraintAtom();
        hkpWorldConstraintUtil::addModifier(instance, constraintOwner, massChanger);

        if (body == instance->getEntityA())
        {
            massChanger->m_factorA = factor;
            massChanger->m_factorB.setAll(1.0f);
        }
        else
        {
            massChanger->m_factorA.setAll(1.0f);
            massChanger->m_factorB = factor;
        }
    }
    else
    {
        if (body == instance->getEntityA())
        {
            massChanger->m_factorA = factor;
        }
        else
        {
            massChanger->m_factorB = factor;
        }

        if (massChanger->m_factorA(3) == 0.0f && massChanger->m_factorB(3) == 0.0f)
        {
            massChanger->m_factorA(3) = 1.0f;
            massChanger->m_factorB(3) = 1.0f;
        }
    }

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::setCenterOfMassDisplacementForContact(
    hkpDynamicsContactMgr * manager,
    hkpRigidBody * bodyA,
    hkpRigidBody * bodyB,
    hkpConstraintOwner & constraintOwner,
    hkVector4 const & displacementA,
    hkVector4 const & displacementB)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetMassChang");

    hkpModifierConstraintAtom * modifier = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_CENTER_OF_MASS_CHANGER);
    hkpCenterOfMassChangerModifierConstraintAtom * comChanger = static_cast<hkpCenterOfMassChangerModifierConstraintAtom *>(modifier);
    if (!comChanger)
    {
        comChanger = new hkpCenterOfMassChangerModifierConstraintAtom();
        hkpWorldConstraintUtil::addModifier(instance, constraintOwner, comChanger);
    }

    if (bodyA == instance->getEntityA())
    {
        comChanger->m_displacementA = displacementA;
        comChanger->m_displacementB = displacementB;
    }
    else
    {
        comChanger->m_displacementA = displacementB;
        comChanger->m_displacementB = displacementA;
    }

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::setImpulseScalingForContact(
    hkpDynamicsContactMgr * manager,
    hkpRigidBody * bodyA,
    hkpRigidBody * bodyB,
    hkpConstraintOwner & constraintOwner,
    float impulseScaling,
    float maxImpulse)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetSoftContact");

    do
    {
        if (hkpModifierConstraintAtom * existing = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT))
        {
            hkpSoftContactModifierConstraintAtom * modifier = static_cast<hkpSoftContactModifierConstraintAtom *>(existing);
            modifier->m_tau = impulseScaling;
            modifier->m_maxAcceleration = maxImpulse;
            break;
        }
        else
        {
            hkpSoftContactModifierConstraintAtom * modifier = new hkpSoftContactModifierConstraintAtom();
            modifier->m_tau = impulseScaling;
            modifier->m_maxAcceleration = maxImpulse;
            hkpWorldConstraintUtil::addModifier(instance, constraintOwner, modifier);
        }
    } while (0);

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::setSurfaceVelocity(
    hkpDynamicsContactMgr * manager,
    hkpRigidBody * body,
    hkpConstraintOwner & constraintOwner,
    hkVector4 const & velWorld)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetSurfVel");

    hkVector4 vel; reinterpret_cast<__vector4 &>(vel) = reinterpret_cast<__vector4 const &>(velWorld);
    if (instance->getEntityA() == body)
    {
        vel.setNeg4(vel);
    }

    do
    {
        if (hkpModifierConstraintAtom * existing = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE))
        {
            hkpMovingSurfaceModifierConstraintAtom * modifier = static_cast<hkpMovingSurfaceModifierConstraintAtom *>(existing);
            modifier->getVelocity() = vel;
            break;
        }
        else
        {
            hkpMovingSurfaceModifierConstraintAtom * modifier = new hkpMovingSurfaceModifierConstraintAtom();
            modifier->getVelocity() = vel;
            hkpWorldConstraintUtil::addModifier(instance, constraintOwner, modifier);
        }
    } while (0);

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::clearSurfaceVelocity(
    hkpDynamicsContactMgr * manager,
    hkpConstraintOwner & constraintOwner,
    hkpRigidBody * body)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtClrSurfVel");

    hkpWorldConstraintUtil::removeAndDeleteModifier(instance, constraintOwner, hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE);

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::setLowSurfaceViscosity(
    hkpDynamicsContactMgr * manager,
    hkpConstraintOwner & constraintOwner)
{
    hkpConstraintInstance * instance = manager->getConstraintInstance();
    if (!instance)
    {
        return;
    }

    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtSetSurfVisc");

    do
    {
        if (hkpModifierConstraintAtom * existing = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_VISCOUS_SURFACE))
        {
            break;
        }
        else
        {
            hkpViscousSurfaceModifierConstraintAtom * modifier = new hkpViscousSurfaceModifierConstraintAtom();
            hkpWorldConstraintUtil::addModifier(instance, constraintOwner, modifier);
        }
    } while (0);

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::disableConstraint(
    hkpConstraintInstance * instance,
    hkpConstraintOwner & constraintOwner)
{
    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtDsblConstr");

    hkpModifierConstraintAtom * existing = hkpWorldConstraintUtil::findModifier(instance, hkpConstraintAtom::TYPE_MODIFIER_IGNORE);
    if (!existing)
    {
        hkpIgnoreModifierConstraintAtom * modifier = new hkpIgnoreModifierConstraintAtom();
        hkpWorldConstraintUtil::addModifier(instance, constraintOwner, modifier);
    }
    else
    {
#line 356
        HK_WARN(0xad563388, "The constraint is already disabled.");
    }

    HK_MONITOR_TIMER("Et");
}

void hkpResponseModifier::enableConstraint(
    hkpConstraintInstance * instance,
    hkpConstraintOwner & constraintOwner)
{
    constraintOwner.checkAccessRw();
    HK_MONITOR_TIMER("TtEnblConstr");

    hkpWorldConstraintUtil::removeAndDeleteModifier(instance, constraintOwner, hkpConstraintAtom::TYPE_MODIFIER_IGNORE);

    void * runtime = instance->getRuntime();
    if (runtime)
    {
        hkBool wantRuntime = true;
        hkpConstraintData::RuntimeInfo info;
        instance->getData()->getRuntimeInfo(wantRuntime, info);
        for (int i = 0; i < info.m_numSolverResults; ++i)
        {
            static_cast<hkpSolverResults *>(runtime)[i].init();
        }
    }

    HK_MONITOR_TIMER("Et");
}
