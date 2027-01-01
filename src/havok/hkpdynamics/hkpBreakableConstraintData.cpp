#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok\hkpdynamics\hkpBreakableConstraintData.h"
#include "havok\hkpdynamics\hkpBreakableConstraintDataClass.h"
#include "havok\hkpdynamics\hkpConstraintCallbackUtil.h"
#include "havok\hkpdynamics\hkpConstraintInstance.h"
#include "havok\hkpdynamics\hkpEntity.h"
#include "havok\hkpdynamics\hkpSimulationIsland.h"
#include "havok\hkpdynamics\hkpWorld.h"
#include "havok\hkpdynamics\hkpWorldCallbackUtil.h"
#include "havok\hkpconstraintsolver\hkp1dBilateralConstraintBuildJacobian.h"
#include "havok\hkpconstraintsolver\hkpBuildJacobianFromAtoms.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

#define HK_STORE_VELOCITY(dst, src) \
    do { \
        float * _dst = (dst); \
        hkVector4 const * _src = &(src); \
        _dst[0] = (*_src)(0); \
        _dst[1] = (*_src)(1); \
        _dst[2] = (*_src)(2); \
    } while (0)

#define HK_LOAD_VELOCITY(dst, src) \
    do { \
        float const * _src = (src); \
        (dst).set(_src[0], _src[1], _src[2], 0.0f); \
    } while (0)

#define HK_REVERT_VELOCITY(vel, oldVel, s) \
    do { \
        hkVector4 * _vel = const_cast<hkVector4 *>(&(vel)); \
        _vel->setInterpolate4((oldVel), *_vel, (s)); \
    } while (0)

/* ---------- globals */

/* ---------- public code */

hkpBreakableConstraintData::hkpBreakableConstraintData(hkpConstraintData * constraintData)
    : m_constraintData(constraintData),
      m_solverResultLimit(10.0f),
      m_removeWhenBroken(false)
{
    m_revertBackVelocityOnBreak = false;
    m_constraintData->addReference();
    RuntimeInfo info;
    m_constraintData->getRuntimeInfo(true, info);
    m_childRuntimeSize = static_cast<unsigned short>(info.m_sizeOfExternalRuntime);
    m_childNumSolverResults = static_cast<unsigned short>(info.m_numSolverResults);
    m_atoms.m_bridgeAtom.init(this);
}

hkpBreakableConstraintData::hkpBreakableConstraintData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintData(flag),
      m_atoms(flag)
{
    if (flag.m_finishing)
    {
        m_atoms.m_bridgeAtom.init(this);
    }
}

hkpBreakableConstraintData::~hkpBreakableConstraintData()
{
    m_constraintData->removeReference();
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Breakable\\hkpBreakableConstraintData.cpp"

void hkpBreakableConstraintData::buildJacobianCallback(hkpConstraintQueryIn const & in)
{
    hkpSolverResults * results = static_cast<hkpSolverResults *>(in.m_constraintRuntime.val());
    int numSolverResults = m_childNumSolverResults;
#line 56
    HK_ASSERT2(0xf06521fe, in.m_constraintRuntime, "The constraint which is wrapped by the hkpBreakableConstraintData does not support breaking");
    Runtime * runtime = getRuntime(in.m_constraintRuntime);
    if (!runtime->m_broken)
    {
        float totalImpulseSquared = 0.0f;
        for (int i = 0; i < numSolverResults; i++)
        {
            float impulse = results[i].m_impulseApplied;
            totalImpulseSquared += impulse * impulse;
        }
        if (totalImpulseSquared > m_solverResultLimit * m_solverResultLimit)
        {
            setBroken(in.m_constraintInstance, true, hkMath::sqrt(totalImpulseSquared));
            if (m_revertBackVelocityOnBreak)
            {
                hkSimdReal s(m_solverResultLimit * hkMath::sqrtInverse(totalImpulseSquared));
                hkVector4 linA;
                HK_LOAD_VELOCITY(linA, runtime->m_linearVelocityA);
                hkVector4 linB;
                HK_LOAD_VELOCITY(linB, runtime->m_linearVelocityB);
                hkVector4 angA;
                HK_LOAD_VELOCITY(angA, runtime->m_angularVelocityA);
                hkVector4 angB;
                HK_LOAD_VELOCITY(angB, runtime->m_angularVelocityB);

                hkpVelocityAccumulator const * bodyA = in.m_bodyA.val();
                hkpVelocityAccumulator const * bodyB = in.m_bodyB.val();

                HK_REVERT_VELOCITY(bodyA->m_linearVel, linA, s);
                HK_REVERT_VELOCITY(bodyB->m_linearVel, linB, s);
                HK_REVERT_VELOCITY(bodyA->m_angularVel, angA, s);
                HK_REVERT_VELOCITY(bodyB->m_angularVel, angB, s);
            }
        }
    }
    for (int i = 0; i < numSolverResults; i++)
    {
        results[i].m_impulseApplied = 0.0f;
    }
}

void hkpBreakableConstraintData::setBroken(hkpConstraintInstance * instance, hkBool broken, float impulse)
{
#line 102
    HK_ASSERT2(0x34322884, instance != HK_NULL, "Null instance pointer passed to setBroken");
    Runtime * runtime = getRuntime(instance->getRuntime());
#line 104
    HK_ASSERT2(0x34322883, runtime != HK_NULL, "Runtime must be non-null. This constraint may not be added to the world.");
    if (broken == runtime->m_broken)
    {
    }
    else
    {
        runtime->m_broken = broken;
        if (!broken)
        {
            instance->m_internal->m_callbackRequest |= hkConstraintInternal::CALLBACK_REQUEST_SETUP_CALLBACK;
        }
        else
        {
            instance->m_internal->m_callbackRequest &= ~hkConstraintInternal::CALLBACK_REQUEST_SETUP_CALLBACK;
        }
        hkpSimulationIsland * island = static_cast<hkpSimulationIsland *>(instance->getOwner());
        hkpWorld * world = island->getWorld();
        if (broken)
        {
            hkpConstraintBrokenEvent event(world, instance, &hkpBreakableConstraintDataClass, HK_NULL);
            event.m_actualImpulse = impulse;
            event.m_impulseLimit = m_solverResultLimit;
            if (instance->m_listeners.getSize() != 0)
            {
                hkpConstraintCallbackUtil::fireConstraintBroken(event);
            }
            hkpWorldCallbackUtil::fireConstraintBroken(world, event);
        }
        else
        {
            hkpConstraintRepairedEvent event(world, instance, &hkpBreakableConstraintDataClass, HK_NULL);
            if (instance->m_listeners.getSize() != 0)
            {
                hkpConstraintCallbackUtil::fireConstraintRepaired(event);
            }
            hkpWorldCallbackUtil::fireConstraintRepaired(world, event);
        }
    }
}

void hkpBreakableConstraintData::buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
#line 155
    HK_ASSERT2(0xf06521fe, in.m_constraintRuntime, "The constraint which is wrapped by the hkpBreakableConstraintData does not support breaking");
    Runtime * runtime = getRuntime(in.m_constraintRuntime);
    if (!runtime->m_broken)
    {
        hkpVelocityAccumulator const * bodyA = in.m_bodyA;
        hkpVelocityAccumulator const * bodyB = in.m_bodyB;
        HK_STORE_VELOCITY(runtime->m_linearVelocityA, bodyA->m_linearVel);
        HK_STORE_VELOCITY(runtime->m_linearVelocityB, bodyB->m_linearVel);
        HK_STORE_VELOCITY(runtime->m_angularVelocityA, bodyA->m_angularVel);
        HK_STORE_VELOCITY(runtime->m_angularVelocityB, bodyB->m_angularVel);
        ConstraintInfo info;
        m_constraintData->getConstraintInfo(info);
        hkSolverBuildJacobianFromAtoms(info.m_atoms, info.m_sizeOfAllAtoms, in, out);
    }
    else
    {
        buildNopJacobian(in, out);
        if (m_removeWhenBroken)
        {
            hkpConstraintInstance * instance = in.m_constraintInstance.val();
            hkpWorld * world = instance->getEntityA()->getWorld();
            world->removeConstraint(instance);
        }
    }
}

#pragma pop_macro("__FILE_HAVOK__")

void hkpBreakableConstraintData::buildNopJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkBeginConstraints(in, out, HK_NULL, sizeof(hkpSolverResults));
    hkEndConstraints();
}

void hkpBreakableConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    m_constraintData->getConstraintInfo(info);
    info.m_atoms = m_atoms.getAtoms();
    info.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
}

void hkpBreakableConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    info.m_numSolverResults = m_childNumSolverResults;
    info.m_sizeOfExternalRuntime = m_childRuntimeSize + sizeof(Runtime);
}

hkBool hkpBreakableConstraintData::isValid() const
{
    return m_constraintData->isValid();
}

int hkpBreakableConstraintData::getType() const
{
    return CONSTRAINT_TYPE_BREAKABLE;
}

hkBool hkpBreakableConstraintData::isBuildJacobianCallbackRequired() const
{
    return true;
}

hkpBreakableConstraintData::Runtime * hkpBreakableConstraintData::getRuntime(void * runtime)
{
    return static_cast<Runtime *>(hkAddByteOffset(runtime, m_childRuntimeSize));
}

/* ---------- private code */

/* ---------- reverse engineering */
