/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD

#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldMemoryUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpDefaultWorldMaintenanceMgr.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpActionClass.h"

#include <math.h>

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\hkpSimulation.cpp"

#define HK_REAL_EPSILON 1.1920928955078125e-07f
#define HK_REAL_PI 3.14159265358979323846f

/* ---------- definitions */

namespace hkMath
{
    inline float asin(float r)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Functions/hkFpuMathFuncs.inl"
#line 86
        HK_ASSERT(0x286a6f5f, hkMath::fabs(r) < 1.001f);
#pragma pop_macro("__FILE_HAVOK__")
        if (hkMath::fabs(r) >= 1.0f)
        {
            r = (r > 0) ? 0.5f * HK_REAL_PI : -0.5f * HK_REAL_PI;
            return r;
        }
        return ::asinf(r);
    }
}

/* ---------- prototypes */

extern "C" void hkSolveUpload();
extern "C" void hkAgentNnMachine_ProcessTrack(hkpSimulationIsland * island, hkpAgentNnTrack & track, hkpProcessCollisionInput const & input);
extern "C" void hkRigidMotionUtilStep(hkStepInfo const & stepInfo, hkpEntity * const * entities, int numEntities, int entityStride);
extern "C" int hkRigidMotionUtilApplyForcesAndStep(hkpSolverInfo const & solverInfo, hkStepInfo const & stepInfo, hkVector4 const & gravity, hkpEntity * const * entities, int numEntities, int entityStride);
void setRotationAroundCentreOfMass(hkpRigidBody * body, hkQuaternion & rotation);

/* ---------- globals */

/* ---------- public code */

hkpSimulation::hkpSimulation(hkpWorld * world)
    : m_world(world)
    , m_currentTime(0.0f)
    , m_currentPsiTime(0.0f)
    , m_simulateUntilTime(-1.0f)
    , m_frameMarkerPsiSnap(0.0001f)
    , m_previousStepResult(HK_STEP_RESULT_SUCCESS)
{
    m_lastProcessingStep = COLLIDE;
    m_determinismCheckFrameCounter = 0;
}

hkpSimulation::~hkpSimulation()
{
}

void hkpSimulation::setFrameTimeMarker(float frameDeltaTime)
{
    m_world->markForWrite();
    m_simulateUntilTime = m_currentTime + frameDeltaTime;
    m_world->unmarkForWrite();
}

bool hkpSimulation::isSimulationAtMarker()
{
    return m_currentTime == m_simulateUntilTime;
}

bool hkpSimulation::isSimulationAtPsi() const
{
    return m_currentPsiTime == m_currentTime;
}

hkpStepResult hkpSimulation::integrate(float physicsDeltaTime)
{
    HK_MONITOR_TIMER("TtPhysics");
    hkTimeFunctionHelper timer;

#line 109
    HK_ASSERT2(0x9764ea25, m_lastProcessingStep == COLLIDE, "You must not call integrate twice without calling collide");
#line 110
    HK_ASSERT2(0xadfefed7, hkGetOutOfMemoryState() == hkMemoryRouter::Allocator::MEMORY_STATE_OK, "All memory exceptions must be handled and the memory state flag must be set back to hkMemoryRouter::MEMORY_STATE_OK");
#line 111
    HK_ASSERT2(0xad000070, !m_world->areCriticalOperationsLocked(), "The m_world cannot be locked when calling integrate()");
#line 112
    HK_ASSERT2(0xadef876d, !m_world->m_pendingOperationsCount, "No operations may be pending on the hkpWorld::m_pendingOperations queue when calling integrate");
#line 113
    HK_ASSERT2(0xa0750079, isSimulationAtPsi(), "You may only call integrate when the simulation is at a PSI. Use isSimulationAtPsi() to check for this. Common error: advanceTime() not called.");
#line 115
    HK_ASSERT2(0xcba47962, (m_previousStepResult == HK_STEP_RESULT_SUCCESS) || (physicsDeltaTime == m_physicsDeltaTime), "When recovering from a step failure, you must step with the same delta time");

    checkDeltaTimeIsOk(physicsDeltaTime);
    m_physicsDeltaTime = physicsDeltaTime;

    hkStepInfo stepInfo(m_currentPsiTime, m_currentPsiTime + m_physicsDeltaTime);
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;
    m_world->m_maintenanceMgr->performMaintenance(m_world, stepInfo);

    m_previousStepResult = integrateInternal(stepInfo);
    if (m_previousStepResult == HK_STEP_RESULT_SUCCESS)
    {
        m_lastProcessingStep = INTEGRATE;
    }
    return static_cast<hkpStepResult>(m_previousStepResult);
}

hkpStepResult hkpSimulation::collide()
{
    HK_MONITOR_TIMER("TtPhysics");
    hkTimeFunctionHelper timer;

#line 146
    HK_ASSERT2(0xadfefed7, hkGetOutOfMemoryState() == hkMemoryRouter::Allocator::MEMORY_STATE_OK, "All memory exceptions must be handled and the memory state flag must be set back to hkMemoryRouter::MEMORY_STATE_OK");
#line 147
    HK_ASSERT2(0xad000070, !m_world->areCriticalOperationsLocked(), "The m_world cannot be locked when calling collide()");
#line 148
    HK_ASSERT2(0xadef876d, !m_world->m_pendingOperationsCount, "No operations may be pending on the hkpWorld::m_pendingOperations queue when calling collide()");

    if (m_previousStepResult != HK_STEP_RESULT_SUCCESS)
    {
        return reCollideAfterStepFailure();
    }
    else
    {
#line 156
        HK_ASSERT2(0x9764ea25, m_lastProcessingStep == INTEGRATE, "You must call call collideSt after integrateSt");
#line 157
        HK_ASSERT2(0xa0750079, isSimulationAtPsi(), "You may only call collide when the simulation is at a PSI. Use isSimulationAtPsi() to check for this.");

        hkStepInfo stepInfo(m_currentPsiTime, m_currentPsiTime + m_physicsDeltaTime);
        collideInternal(stepInfo);

        if (hkMemoryStateIsOutOfMemory(10))
        {
            m_previousStepResult = HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE;
            return static_cast<hkpStepResult>(m_previousStepResult);
        }

        m_currentPsiTime += m_physicsDeltaTime;

        if (m_world->m_worldPostCollideListeners.getSize())
        {
            HK_MONITOR_TIMER("TtPostCollideCB");
            hkpWorldCallbackUtil::firePostCollideCallback(m_world, stepInfo);
            HK_MONITOR_TIMER("Et");
        }

#line 184
        HK_ASSERT(0xad000070, hkpDebugInfoOnPendingOperationQueues::areEmpty(m_world));

        m_lastProcessingStep = COLLIDE;
        m_previousStepResult = HK_STEP_RESULT_SUCCESS;
        return HK_STEP_RESULT_SUCCESS;
    }
}

void hkpSimulation::checkDeltaTimeIsOk(float deltaTime)
{
#line 197
    HK_ASSERT2(0x7486d67e, deltaTime > HK_REAL_EPSILON, "You are trying to step the simulation with a 0 delta time - this will lead to numerical problems, and is not allowed.");
    float maxRatio = 4.0f;
    if (deltaTime < m_world->m_dynamicsStepInfo.m_stepInfo.m_deltaTime / maxRatio)
    {
#line 202
        HK_WARN(0x2a2cde91, "Simulation may become unstable, the time step has decreased by more than a factor of " << maxRatio << " from the previous step");
    }
}

hkpStepResult hkpSimulation::reCollideAfterStepFailure()
{
#line 211
    HK_ASSERT2(0xadfefed7, hkGetOutOfMemoryState() == hkMemoryRouter::Allocator::MEMORY_STATE_OK, "All memory exceptions must be handled and the memory state flag must be set back to hkMemoryRouter::MEMORY_STATE_OK");
#line 212
    HK_ASSERT2(0xad000070, !m_world->areCriticalOperationsLocked(), "The m_world cannot be locked when calling collide()");
#line 213
    HK_ASSERT2(0xadef876d, !m_world->m_pendingOperationsCount, "No operations may be pending on the hkpWorld::m_pendingOperations queue when calling collide()");
#line 215
    HK_ASSERT2(0xeee97545, m_previousStepResult != HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION, "If integrate() fails, you must call integrate() again");

    m_world->updateCollisionFilterOnWorld(HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);

    hkStepInfo stepInfo;
    if (m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE)
    {
        stepInfo.set(m_currentTime, m_currentPsiTime);
    }
    else
    {
#line 232
        HK_ASSERT2(0xa0750079, isSimulationAtPsi(), "You may only call collide when the simulation is at a PSI. Use isSimulationAtPsi() to check for this.");
        stepInfo.set(m_currentPsiTime, m_currentPsiTime + m_physicsDeltaTime);
    }

    collideInternal(stepInfo);

    if (hkMemoryStateIsOutOfMemory(11))
    {
        HK_MONITOR_TIMER("Et");
        return static_cast<hkpStepResult>(m_previousStepResult);
    }

    if (m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE)
    {
        m_currentPsiTime += m_physicsDeltaTime;
        if (m_world->m_worldPostCollideListeners.getSize())
        {
            HK_MONITOR_TIMER("TtPostCollideCB");
            hkpWorldCallbackUtil::firePostCollideCallback(m_world, stepInfo);
            HK_MONITOR_TIMER("Et");
        }
#line 266
        HK_ASSERT(0xad000070, hkpDebugInfoOnPendingOperationQueues::areEmpty(m_world));
        m_lastProcessingStep = COLLIDE;
    }

    m_previousStepResult = HK_STEP_RESULT_SUCCESS;
    return static_cast<hkpStepResult>(m_previousStepResult);
}

float hkpSimulation::snapSimulateTimeAndGetTimeToAdvanceTo()
{
    m_world->markForWrite();
    if (m_simulateUntilTime != -1.0f && hkMath::fabs(m_simulateUntilTime - m_currentPsiTime) < m_frameMarkerPsiSnap)
    {
        m_simulateUntilTime = m_currentPsiTime;
    }
    m_world->unmarkForWrite();

    float timeToAdvanceTo;
    if (m_simulateUntilTime == -1.0f)
    {
        timeToAdvanceTo = m_currentPsiTime;
    }
    else
    {
#line 300
        HK_ASSERT2(0xaf687532, m_simulateUntilTime >= m_currentTime, "Once you start calling setStepMarkerSt you must continue to do so.");
        timeToAdvanceTo = hkMath::min2(m_currentPsiTime, m_simulateUntilTime);
    }
    return timeToAdvanceTo;
}

hkpStepResult hkpSimulation::advanceTime()
{
    m_currentTime = snapSimulateTimeAndGetTimeToAdvanceTo();
    if (m_currentTime >= m_simulateUntilTime)
    {
        if (m_world->m_worldPostSimulationListeners.getSize())
        {
            HK_MONITOR_TIMER("TtPostSimCb");
            hkTimeFunctionHelper timer;
            hkpWorldCallbackUtil::firePostSimulationCallback(m_world);
        }
    }
    m_previousStepResult = HK_STEP_RESULT_SUCCESS;
    return static_cast<hkpStepResult>(m_previousStepResult);
}

hkpStepResult hkpSimulation::stepDeltaTime(float physicsDeltaTime)
{
    if (m_previousStepResult == HK_STEP_RESULT_SUCCESS || m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION)
    {
        integrate(physicsDeltaTime);
    }
    if (m_previousStepResult == HK_STEP_RESULT_SUCCESS || m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE)
    {
        collide();
    }
    if (m_previousStepResult == HK_STEP_RESULT_SUCCESS || m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE)
    {
        advanceTime();
    }

    m_world->markForWrite();
    if (m_previousStepResult != HK_STEP_RESULT_SUCCESS && m_world->getMemoryWatchDog())
    {
        hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(m_world);
    }
    m_world->unmarkForWrite();

    return static_cast<hkpStepResult>(m_previousStepResult);
}

void hkpSimulation::collideEntitiesBroadPhaseDiscrete(hkpEntity ** entities, int numEntities, hkpWorld * world)
{
    HK_MONITOR_TIMER_LIST("LtBroadPhase", "StInitMem");

#line 365
    HK_ASSERT2(0xad63ee38, numEntities > 0, "No entities?");
#line 366
    HK_ASSERT(0xad63ee37, world->areCriticalOperationsLocked());

    world->m_simulation->assertThereIsNoCollisionInformationForEntities(entities, numEntities, world);

    hkLocalArray<hkpBroadPhaseHandlePair> newPairs(world->m_broadPhaseUpdateSize);
    hkLocalArray<hkpBroadPhaseHandlePair> delPairs(world->m_broadPhaseUpdateSize);

    {
        hkAabbUint32 * aabbs;
        int n;
        hkpBroadPhaseHandle ** hArray;
        aabbs = hkAllocateStack<hkAabbUint32>(numEntities, HK_NULL);
        hArray = hkAllocateStack<hkpBroadPhaseHandle *>(numEntities, HK_NULL);

        HK_MONITOR_TIMER("StCalcAabbs");
        n = numEntities;
        {
            hkpBroadPhaseHandle ** curHandle;
            hkpEntity ** curEntity;
            hkAabbUint32 * curAabb;
            curEntity = entities;
            curAabb = aabbs;
            curHandle = hArray;
            for (int i = n - 1; i >= 0; ++curEntity, --i)
            {
                hkpEntity * entity = *curEntity;
                hkpCollidable * collidable = entity->getCollidableRw();
                *curHandle = collidable->getBroadPhaseHandle();
                if (!collidable->m_boundingVolumeData.isValid())
                {
                    hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
                }
#line 401
                HK_ASSERT2(0x46aefcee, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
                *curAabb = reinterpret_cast<hkAabbUint32 const &>(collidable->m_boundingVolumeData);
                ++curAabb;
                ++curHandle;
            }
        }

        HK_MONITOR_TIMER("St3AxisSweep");
        world->m_broadPhase->updateAabbsUint32(hArray, aabbs, n, newPairs, delPairs);

        hkDeallocateStack(hArray);
        hkDeallocateStack(aabbs);
    }

    if (newPairs.getSize() + delPairs.getSize() > 0)
    {
        HK_MONITOR_TIMER("StRemoveDup");
        hkpTypedBroadPhaseDispatcher::removeDuplicates(newPairs, delPairs);

        HK_MONITOR_TIMER("StRemoveAgt");
        world->m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(delPairs.begin()), delPairs.getSize());

        int maxNewPairMem = 640;
        if (!hkHasMemoryAvailable(12, newPairs.getSize() * maxNewPairMem))
        {
            hkSetOutOfMemoryState(hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY);
            HK_MONITOR_TIMER("lt");
            return;
        }

        HK_MONITOR_TIMER("StAddAgt");
        world->m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(newPairs.begin()), newPairs.getSize(), world->getCollisionFilter());
    }

    HK_MONITOR_TIMER("lt");
}

void hkpSimulation::collideInternal(hkStepInfo const & stepInfoIn)
{
    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TtCollide");

    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfoIn;
    m_world->m_collisionInput->m_stepInfo = stepInfoIn;

    {
        hkpSolverInfo & solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
        solverInfo.m_deltaTime = stepInfoIn.m_deltaTime * solverInfo.m_invNumSteps;
        solverInfo.m_invDeltaTime = stepInfoIn.m_invDeltaTime * static_cast<float>(solverInfo.m_numSteps);
    }

    m_world->lockCriticalOperations();
    {
        hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            hkpSimulationIsland * island = activeIslands[i];
            collideEntitiesBroadPhaseDiscrete(&island->m_entities[0], island->m_entities.getSize(), m_world);
            if (hkMemoryStateIsOutOfMemory(13))
            {
                m_world->unlockAndAttemptToExecutePendingOperations();
                return;
            }
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();

    m_world->lockCriticalOperations();
    {
        hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            hkpSimulationIsland * island = activeIslands[i];
            collideIslandNarrowPhaseDiscrete(island, *m_world->m_collisionInput);
            if (hkMemoryStateIsOutOfMemory(14))
            {
                break;
            }
            if (m_world->m_islandPostCollideListeners.getSize())
            {
                HK_MONITOR_TIMER("TtIslandPostCollideCb");
                hkpWorldCallbackUtil::fireIslandPostCollideCallback(m_world, island, stepInfoIn);
                HK_MONITOR_TIMER("Et");
            }
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
}

hkpStepResult hkpSimulation::integrateInternal(hkStepInfo const & stepInfoIn)
{
#line 562
    HK_ASSERT(0xf0ff0061, !m_world->m_pendingOperationsCount);

    HK_MONITOR_TIMER_LIST("LtIntegrate", "StInit");

    {
        m_world->m_dynamicsStepInfo.m_stepInfo = stepInfoIn;

        hkpSolverInfo & solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
        solverInfo.m_deltaTime = stepInfoIn.m_deltaTime * solverInfo.m_invNumSteps;
        solverInfo.m_invDeltaTime = stepInfoIn.m_invDeltaTime * static_cast<float>(solverInfo.m_numSteps);
        solverInfo.m_globalAccelerationPerSubStep.setMul4(solverInfo.m_deltaTime, m_world->m_gravity);
        float deltaTime = stepInfoIn.m_deltaTime;
        solverInfo.m_globalAccelerationPerStep.setMul4(deltaTime, m_world->m_gravity);

        hkSolveUpload();

        hkpWorldOperationUtil::cleanupDirtyIslands(m_world);

        hkpWorld::MemUsageInfo memInfo;
        m_world->getMemUsageForIntegration(memInfo);
        if (!hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize))
        {
            if (m_world->getMemoryWatchDog())
            {
                bool wasLocked = m_world->areCriticalOperationsLocked() ? true : false;
                if (wasLocked)
                {
                    m_world->unlockAndAttemptToExecutePendingOperations();
                }
                m_world->unmarkForWrite();
                hkpWorldMemoryUtil::checkMemoryForIntegration(m_world);
                m_world->markForWrite();
                if (wasLocked)
                {
                    m_world->lockCriticalOperations();
                }
                m_world->getMemUsageForIntegration(memInfo);
#line 620
                HK_ASSERT2(0xad907071, hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize), "Still not enough memory for integration.");
            }
            else
            {
                m_world->unmarkForWrite();
                m_previousStepResult = HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION;
                return HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION;
            }
        }

        m_world->lockCriticalOperations();
        m_world->unlockCriticalOperationsForPhantoms();

        HK_MONITOR_TIMER("StActions");
        applyActions();

        m_world->lockCriticalOperationsForPhantoms();
        m_world->unlockAndAttemptToExecutePendingOperations();

        m_world->lockCriticalOperations();

        m_world->m_dynamicsStepInfo.m_solverInfo.incrementDeactivationFlags();

        hkpConstraintQueryIn constraintQueryIn;
        constraintQueryIn.set(m_world->m_dynamicsStepInfo.m_solverInfo, stepInfoIn);

        HK_MONITOR_TIMER("StIntegrate");
        hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
        for (int i = activeIslands.getSize() - 1; i >= 0; --i)
        {
            hkpSimulationIsland * activeIsland = activeIslands[i];
            hkCheckDeterminismUtil::checkMt<hkUint16>(0xf00000f0, activeIsland->m_storageIndex);
            hkCheckDeterminismUtil::checkMt<hkUint32>(0xf00000f2, activeIsland->m_entities[0]->getUid());
#line 659
            HK_ASSERT(0x3b3ca726, activeIsland->m_storageIndex == i);

            integrateIsland(activeIsland, m_world->m_dynamicsStepInfo, constraintQueryIn);

            if (m_world->m_islandPostIntegrateListeners.getSize())
            {
                HK_MONITOR_TIMER("StIslandPostIntegrateCb");
                hkpWorldCallbackUtil::fireIslandPostIntegrateCallback(m_world, activeIsland, stepInfoIn);
            }
        }

        m_world->unlockAndAttemptToExecutePendingOperations();

        if (m_world->m_worldPostIntegrateListeners.getSize())
        {
            HK_MONITOR_TIMER("TtWorldPostIntegrateCb");
            hkpWorldCallbackUtil::firePostIntegrateCallback(m_world, stepInfoIn);
            HK_MONITOR_TIMER("Et");
        }

        HK_MONITOR_TIMER("lt");
        return HK_STEP_RESULT_SUCCESS;
    }
}

void hkpSimulation::applyActions()
{
    hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
#line 703
        HK_ASSERT(0x3b3ca726, activeIslands[i]->m_storageIndex == i);
        hkArray<hkpAction *> const & actions = activeIslands[i]->m_actions;
        for (int j = 0; j < actions.getSize(); ++j)
        {
            hkpAction * action = const_cast<hkArray<hkpAction *> &>(actions)[j];
            action->applyAction(m_world->m_dynamicsStepInfo.m_stepInfo);
        }
    }
}

void hkpSimulation::collideEntitiesDiscrete(hkpEntity ** entities, int numEntities, hkpWorld * world, hkStepInfo const & stepInfo, FindContacts findExtraContacts)
{
#line 728
    HK_ASSERT2(0xad45ee3b, numEntities, "Must pass at least one hkpEntity when callling hkpSimulation::collideEntitiesDiscrete.");

    hkpProcessCollisionInput input(*world->getCollisionInput());
    input.m_stepInfo = stepInfo;

    world->lockCriticalOperations();
    collideEntitiesBroadPhaseDiscrete(entities, numEntities, world);
    collideEntitiesNarrowPhaseDiscrete(entities, numEntities, input, findExtraContacts);
    world->unlockAndAttemptToExecutePendingOperations();
}

void hkpSimulation::collideEntitiesNarrowPhaseDiscrete(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & input, FindContacts findExtraContacts)
{
#line 753
    HK_ASSERT2(0xadfe825d, numEntities, "Must call the function with a non-zero number of entities.");
#line 754
    HK_ASSERT2(0xadfe825d, entities[0]->getWorld()->areCriticalOperationsLocked(), "The hkpWorld must be locked when calling hkpSimulation::collideEntitiesNarrowPhaseDiscrete.");

    processAgentsOfEntities(entities, numEntities, input, &hkpSimulation::processAgentCollideDiscrete, findExtraContacts);
}

void hkpSimulation::processAgentCollideDiscrete(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & processInput, hkpProcessCollisionOutput & processOutput)
{
    processOutput.reset();
    const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo = processInput.m_dispatcher->getCollisionQualityInfo(processInput.m_dispatcher->COLLISION_QUALITY_PSI);
    const_cast<hkpProcessCollisionInput &>(processInput).m_createPredictiveAgents = processInput.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useContinuousPhysics;

    hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, entry->m_contactMgr);
    if (hkMemoryStateIsOutOfMemory(16))
    {
        return;
    }

    if (!processOutput.isEmpty())
    {
        hkpCollidable * collA = entry->getCollidableA();
        hkpCollidable * collB = entry->getCollidableB();
        entry->m_contactMgr->processContact(*collA, *collB, processInput, processOutput);
    }
}

void hkpSimulation::processAgentResetCollisionInformation(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & processInput, hkpProcessCollisionOutput & processOutput)
{
    hkAgentNnMachine_InvalidateTimInAgent(entry, processInput);
}

void hkpSimulation::resetCollisionInformationForEntities(hkpEntity ** entities, int numEntities, hkpWorld * world, ResetCollisionInformation resetInfo)
{
#line 805
    HK_ASSERT2(0xad4545dd, world->areCriticalOperationsLocked(), "This is an internal function. It requires the world to be locked.");

    if (resetInfo & RESET_TIM)
    {
        processAgentsOfEntities(entities, numEntities, *world->getCollisionInput(), &hkpSimulation::processAgentResetCollisionInformation, FIND_CONTACTS_DEFAULT);
    }
    if (resetInfo & RESET_AABB)
    {
        hkpEntityAabbUtil::entityBatchInvalidateAabb(entities, numEntities);
    }
}

void hkpSimulation::processAgentsOfEntities(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & input, AgentEntryProcessFunction processingFunction, FindContacts findExtraContacts)
{
    hkMap<hkUlong, hkUlong> processedEntities(numEntities);
    hkpProcessCollisionOutput output(HK_NULL);
    hkArray<hkpLinkedCollidable::CollisionEntry> collisionEntries;

    for (int i = 0; i < numEntities; ++i)
    {
        hkpEntity * entity = entities[i];
#line 849
        HK_ASSERT2(0xade278fd, entity->getWorld() == entities[0]->getWorld(), "All entities must belong to the same hkpWorld");

        hkpLinkedCollidable * linkedCollidable = entity->getLinkedCollidable();
        hkMap<hkUlong, hkUlong>::Iterator collIt = processedEntities.findKey(reinterpret_cast<hkUlong>(linkedCollidable));
#line 858
        HK_ASSERT2(0x0ad45db3, !processedEntities.isValid(collIt), "Same entity passed more than once to hkpSimulation::processAgentsOfEntities.");

        processedEntities.insert(reinterpret_cast<hkUlong>(linkedCollidable), 0);
        linkedCollidable->getCollisionEntriesSorted(collisionEntries);

        hkArray<hkpLinkedCollidable::CollisionEntry> const & entryArray = collisionEntries;
        for (int j = 0; j < entryArray.getSize(); ++j)
        {
            hkpLinkedCollidable::CollisionEntry const & cEntry = entryArray[j];
            hkpLinkedCollidable * partner = cEntry.m_partner;
#line 870
            HK_ASSERT2(0xf0321245, hkGetRigidBody(cEntry.m_partner), "Internal error, entity expected, something else found");

            hkMap<hkUlong, hkUlong>::Iterator it = processedEntities.findKey(reinterpret_cast<hkUlong>(partner));
            if (processedEntities.isValid(it))
            {
                continue;
            }

            do
            {
                hkpAgentNnEntry * pEntry = cEntry.m_agentEntry;
                hkpEntity * entityA = static_cast<hkpEntity *>(pEntry->getCollidableA()->getOwner());
                hkpEntity * entityB = static_cast<hkpEntity *>(pEntry->getCollidableB()->getOwner());
                hkpSimulationIsland * island = entityA->isFixed() ? entityB->getSimulationIsland() : entityA->getSimulationIsland();

                output.m_constraintOwner = island;

                hkAgentNnMachine_InvalidateTimInAgent(pEntry, input);
                (this->*processingFunction)(pEntry, input, output);

                if (findExtraContacts == FIND_CONTACTS_EXTRA && output.m_firstFreeContactPoint != &output.m_contactPoints[0])
                {
                    hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
                    hkQuaternion origRot = body->getRigidMotion()->getRotation();
                    hkTransform origXf(body->getTransform());

                    hkVector4 sepNorm;
                    reinterpret_cast<__vector4 &>(sepNorm) = reinterpret_cast<__vector4 const &>(
                        output.m_contactPoints[0].m_contact.getSeparatingNormal());
                    if (cEntry.m_agentEntry->getCollidableA() != entity->getCollidable())
                    {
                        sepNorm.setNeg4(sepNorm);
                    }

                    hkVector4 rVec;
                    rVec.setSub4(body->getCenterOfMassInWorld(), output.m_contactPoints[0].m_contact.getPosition());
                    hkVector4 turnAxis;
                    turnAxis.setCross(sepNorm, rVec);

                    float crossLen = turnAxis.length3();
                    float projLen = sepNorm.dot3(rVec);
                    float dist = rVec.length3();
                    float angleCos = projLen / dist;

                    if (crossLen > 0.00001f && angleCos < 0.9999f)
                    {
                        float scale = 20.0f;
                        float tol0 = input.m_tolerance;
                        float newTol = input.m_tolerance * scale;
                        float oldQ4d;
                        float oldCreate4dContact;
                        float sinTarget;
                        float angRot;

                        const_cast<hkpProcessCollisionInput &>(input).m_tolerance = newTol;

                        oldQ4d = input.m_collisionQualityInfo->m_create4dContact;
                        oldCreate4dContact = input.m_collisionQualityInfo->m_createContact;
                        input.m_collisionQualityInfo->m_create4dContact = newTol;
                        input.m_collisionQualityInfo->m_createContact = newTol;

                        sinTarget = hkMath::max2((projLen - newTol * (1.0f / scale)) / dist, 0.0f);
                        angRot = hkMath::asin(angleCos) - hkMath::asin(sinTarget);

                        turnAxis.mul4(1.0f / crossLen);
                        hkQuaternion qSpin(turnAxis, angRot);
                        hkQuaternion qResult;
                        qResult.setMul(qSpin, body->getRigidMotion()->getRotation());
                        setRotationAroundCentreOfMass(body, qResult);
                        hkAgentNnMachine_InvalidateTimInAgent(pEntry, input);
                        (this->*processingFunction)(pEntry, input, output);

                        hkVector4 axisPerp;
                        axisPerp.setCross(turnAxis, sepNorm);
                        axisPerp.normalize3();
                        hkQuaternion quatOrtho(axisPerp, angRot);
                        hkQuaternion secondRot;
                        secondRot.setMul(quatOrtho, origRot);
                        setRotationAroundCentreOfMass(body, secondRot);
                        hkAgentNnMachine_InvalidateTimInAgent(pEntry, input);
                        (this->*processingFunction)(pEntry, input, output);

                        secondRot.setInverseMul(quatOrtho, origRot);
                        setRotationAroundCentreOfMass(body, secondRot);
                        hkAgentNnMachine_InvalidateTimInAgent(pEntry, input);
                        (this->*processingFunction)(pEntry, input, output);

                        const_cast<hkpProcessCollisionInput &>(input).m_tolerance = tol0;
                        input.m_collisionQualityInfo->m_create4dContact = oldQ4d;
                        input.m_collisionQualityInfo->m_createContact = oldCreate4dContact;

                        body->getRigidMotion()->setTransform(origXf);
                        hkAgentNnMachine_InvalidateTimInAgent(pEntry, input);
                        (this->*processingFunction)(pEntry, input, output);
                    }
                }

                if (hkMemoryStateIsOutOfMemory(17))
                {
                    return;
                }
            } while (0);
        }
    }
}

void setRotationAroundCentreOfMass(hkpRigidBody * body, hkQuaternion & rotation)
{
    hkTransform & transform = body->getRigidMotion()->getMotionState()->getTransform();
    transform.setRotation(rotation);
    hkVector4 rotatedCom;
    rotatedCom._setRotatedDir(transform.getRotation(), body->getRigidMotion()->getCenterOfMassLocal());
    transform.getTranslation().setSub4(body->getRigidMotion()->getCenterOfMassInWorld(), rotatedCom);
}

void hkpSimulation::reintegrateAndRecollideEntities(hkpEntity ** entityBatch, int numEntities, hkpWorld * world, int reintegrateRecollideMode)
{
#line 1000
    HK_ASSERT2(0xf03f667d, !world->areCriticalOperationsLocked(), "invalid lockCriticalOperations()");

    world->lockCriticalOperations();

    hkStepInfo stepInfo(world->getCurrentTime(), world->getCurrentPsiTime());
    world->m_collisionInput->m_stepInfo = stepInfo;

    if (reintegrateRecollideMode & hkpWorld::RR_MODE_REINTEGRATE)
    {
        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity * entity = entityBatch[i];
            hkMotionState * motionState = static_cast<hkpRigidBody *>(entity)->getRigidMotion()->getMotionState();
            if (!entity->isFixed())
            {
                hkSweptTransformUtil::backStepMotionState(world->getCurrentTime(), *motionState);
            }
        }
        hkRigidMotionUtilStep(stepInfo, entityBatch, numEntities, 224);
        hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), entityBatch, numEntities);
    }

    if (reintegrateRecollideMode & hkpWorld::RR_MODE_RECOLLIDE_BROADPHASE)
    {
        collideEntitiesBroadPhaseDiscrete(entityBatch, numEntities, world);
    }

    if (reintegrateRecollideMode & hkpWorld::RR_MODE_RECOLLIDE_NARROWPHASE)
    {
        collideEntitiesNarrowPhaseDiscrete(entityBatch, numEntities, *world->getCollisionInput(), FIND_CONTACTS_DEFAULT);
    }
    else if (reintegrateRecollideMode & hkpWorld::RR_MODE_REINTEGRATE)
    {
        resetCollisionInformationForEntities(entityBatch, numEntities, world, RESET_TIM);
    }

    world->unlockAndAttemptToExecutePendingOperations();
}

void hkpSimulation::collideIslandNarrowPhaseDiscrete(hkpSimulationIsland * island, hkpProcessCollisionInput const & input)
{
    HK_MONITOR_TIMER("TtNarrowPhase");

    const_cast<hkpProcessCollisionInput &>(input).m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(1);
    const_cast<hkpProcessCollisionInput &>(input).m_createPredictiveAgents = 0;

    hkpAgentNnTrack & track = island->m_agentNnTrack;
    hkAgentNnMachine_ProcessTrack(island, track, input);

    HK_MONITOR_TIMER("Et");
}

void hkpConstraintQueryIn::set(hkpSolverInfo const & si, hkStepInfo const & stepInfo)
{
    m_invSubStepDeltaTime = si.m_deltaTime;
    m_microStepDeltaTime = si.m_deltaTime * si.m_invNumMicroSteps;
    m_invMicroStepDeltaTime = si.m_invDeltaTime;
    m_invFrameDeltaTime = si.m_invNumSteps;
    m_tauDivDamp = si.m_invNumSteps * si.m_invNumMicroSteps;
    m_maxConstraintViolation = si.m_tau;
    m_maxAngularConstraintViolation = si.m_damping;
    m_rhsFactor = si.m_tauDivDamp * si.m_invDeltaTime;
    m_virtualMassFactor = si.m_damping;
    m_tau = si.m_frictionTauDivDamp * si.m_invDeltaTime;
    m_subStepDeltaTime = stepInfo.m_deltaTime;
    m_frameDeltaTime = stepInfo.m_invDeltaTime;
}

void hkpWorld::lockCriticalOperationsForPhantoms()
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    m_criticalOperationsLockCountForPhantoms++;
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl"
#line 144
    HK_ASSERT2(0x7cd945a0, m_criticalOperationsLockCountForPhantoms == -1 || m_criticalOperationsLockCountForPhantoms == 0, "Internal Error: m_criticalOperationsLockCountForPhantoms corrupted.");
#pragma pop_macro("__FILE_HAVOK__")
}

void hkpWorld::unlockCriticalOperationsForPhantoms()
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    m_criticalOperationsLockCountForPhantoms--;
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl"
#line 151
    HK_ASSERT2(0x72141b94, m_criticalOperationsLockCountForPhantoms == -1 || m_criticalOperationsLockCountForPhantoms == 0, "Internal Error: m_criticalOperationsLockCountForPhantoms corrupted.");
#pragma pop_macro("__FILE_HAVOK__")
}

void hkpSolverInfo::incrementDeactivationFlags()
{
    m_deactivationIntegrateCounter++;
    if (((m_deactivationIntegrateCounter + 4) & 7) == 0)
    {
        m_deactivationNumInactiveFramesSelectFlag[0] ^= 0x01;
    }
    if ((m_deactivationIntegrateCounter & 7) == 0)
    {
        m_deactivationNumInactiveFramesSelectFlag[0] ^= 0x02;
    }
    if ((m_deactivationIntegrateCounter & 15) == 0)
    {
        m_deactivationNumInactiveFramesSelectFlag[1] = 1 - m_deactivationNumInactiveFramesSelectFlag[1];
        m_deactivationIntegrateCounter = 0;
    }
}

void hkpSimulation::integrateIsland(hkpSimulationIsland * island, hkpWorldDynamicsStepInfo const & stepInfo, hkpConstraintQueryIn & constraintQueryIn)
{
    int result;
    if (island->m_constraintInfo.m_sizeOfSchemas == 0)
    {
        HK_MONITOR_TIMER("TtSingleObj");
        result = hkRigidMotionUtilApplyForcesAndStep(stepInfo.m_solverInfo, stepInfo.m_stepInfo, stepInfo.m_solverInfo.m_globalAccelerationPerStep, island->m_entities.begin(), island->m_entities.getSize(), 224);
        hkpEntityAabbUtil::entityBatchRecalcAabb(island->getWorld()->getCollisionInput(), island->m_entities.begin(), island->m_entities.getSize());
        HK_MONITOR_TIMER("Et");
    }
    else
    {
        result = hkpConstraintSolverSetup::solve(stepInfo.m_stepInfo, stepInfo.m_solverInfo, constraintQueryIn, *island, HK_NULL, 0, &island->m_entities[0], island->m_entities.getSize());
    }

    if (result > 5)
    {
        if (island->m_activeMark && island->m_world->m_wantDeactivation)
        {
            hkpWorldOperationUtil::markIslandInactive(island->m_world, island);
        }
    }
}

/* ---------- private code */
