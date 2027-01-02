#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD
#define HK_CONTINUOUS_SIMULATION_INTERNAL
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpContinuousSimulation.h"
#include "havok/hkpdynamics/hkpContinuousSimulationInternal.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkTraceStream.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldMemoryUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpinternal/hkpDefaultToiResourceMgr.h"
#include "havok/hkpconstraintsolver/hkpSolver.h"
#include "havok/hkpconstraintsolver/hkpSolverGetToiVelocities.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"
#include "havok/hkpconstraintsolver/hkpSimpleConstraintUtil.h"
#include "havok/hkpdynamics/hkpSimpleCollisionResponse.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkStringBuf.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Continuous\\hkpContinuousSimulation.cpp"

extern "C" void hkRigidMotionUtilStep(hkStepInfo const & stepInfo, hkpEntity * const * entities, int numEntities, int entityStride);
extern "C" void hkSolveUpload();
extern "C" void hkSolveStepJacobians(hkpSolverInfo const & info, hkpJacobianSchema const * schemas, hkpVelocityAccumulator * accumulators, hkpSolverElemTemp * elemTemp);
extern void flushSolverDebugOstream();
typedef unsigned char hkUchar;
extern hkClass const hkpSimulationClass;

// Inline definitions needed by hkpContinuousSimulation.cpp
inline hkpProcessCollisionInput * hkpWorld::getCollisionInputRw()
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    return m_collisionInput;
}

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::hkPointerMap()
{
}

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::~hkPointerMap()
{
}

template<typename Key, typename Value, typename Allocator>
inline int hkPointerMap<Key, Value, Allocator>::getSize() const
{
    return m_map.getSize();
}

hkpContinuousSimulation::LockCriticalOperationsScope::LockCriticalOperationsScope(hkpWorld * world)
    : m_world(world)
{
    world->lockCriticalOperations();
}

hkpContinuousSimulation::LockCriticalOperationsScope::~LockCriticalOperationsScope()
{
    m_world->unlockAndAttemptToExecutePendingOperations();
}

hkpContinuousSimulation::hkpContinuousSimulation(hkpWorld * world)
    : hkpSimulation(world)
{
    m_lastProcessingStep = COLLIDE;
    m_toiResourceMgr = new hkpDefaultToiResourceMgr();
    m_numToisProcessed = 0;
    m_numTois = 0;
    m_toiEvents.reserve(world->m_sizeOfToiEventQueue);
}

hkpContinuousSimulation::~hkpContinuousSimulation()
{
    delete m_toiResourceMgr;
}

hkBool hkpContinuousSimulation::fireEarliestToiCallbacksAndCheckEnabled(hkpToiEvent & event, float & rotateNormal)
{
    event.m_properties.m_flags |= hkContactPointMaterial::CONTACT_IS_NEW;
    event.m_contactMgr->fireCallbacksForEarliestToi(event, rotateNormal);
    return (event.m_properties.m_flags & hkContactPointMaterial::CONTACT_IS_DISABLED) == 0;
}

hkpStepResult hkpContinuousSimulation::handleAllToisTill(float endTime)
{
    while (true)
    {
        int toiIndex = -1;
        float minTime = endTime;
#line 291
        HK_ASSERT(0xad000070, hkpDebugInfoOnPendingOperationQueues::areEmpty(m_world));
        LockCriticalOperationsScope lockScope(m_world);
        float rotateNormal;
        while (true)
        {
            rotateNormal = m_world->m_toiCollisionResponseRotateNormal;
            for (int i = 0; i < m_toiEvents.getSize(); ++i)
            {
                hkpToiEvent & ev = m_toiEvents[i];
                if (ev.m_time < minTime)
                {
                    toiIndex = i;
                    minTime = ev.m_time;
                }
                else if (ev.m_time == minTime && toiIndex != -1)
                {
                    unsigned int curA = ev.m_entities[0]->getUid();
                    unsigned int curB = ev.m_entities[1]->getUid();
                    unsigned int bestUidA = m_toiEvents[toiIndex].m_entities[0]->getUid();
                    unsigned int bestUidB = m_toiEvents[toiIndex].m_entities[1]->getUid();
                    if (curA < bestUidA || (curA == bestUidA && curB < bestUidB))
                    {
                        toiIndex = i;
                        minTime = ev.m_time;
                    }
                }
            }
            if (toiIndex < 0)
            {
                return HK_STEP_RESULT_SUCCESS;
            }
            else if (fireEarliestToiCallbacksAndCheckEnabled(m_toiEvents[toiIndex], rotateNormal))
            {
                break;
            }
            else
            {
                m_toiEvents.removeAt(toiIndex);
                toiIndex = -1;
                minTime = endTime;
            }
        }
        {
            hkpToiEvent event = m_toiEvents[toiIndex];
#line 350
            HK_ASSERT(0x4147c4a1, m_currentTime <= event.m_time);
            m_toiEvents.removeAt(toiIndex);
            m_currentTime = event.m_time;
            hkStepInfo stepInfo(m_currentTime, m_currentPsiTime);
            m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
            m_world->m_collisionInput->m_stepInfo = stepInfo;
            if (!event.m_useSimpleToiHandling)
            {
                simulateToi(m_world, event, m_physicsDeltaTime, rotateNormal);
            }
            else
            {
                handleSimpleToi(m_world, event, m_physicsDeltaTime, rotateNormal);
            }
            ++m_numToisProcessed;
            if (hkMemoryStateIsOutOfMemory(20))
            {
                return HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE;
            }
        }
    }
}

void hkpContinuousSimulation::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("toiEvents", m_toiEvents);
    collector->addReferencedObject("toiResourceManager", m_toiResourceMgr, 0);
    collector->addPointerMap("entitiesNeedingPsiCollisionDetection", m_toiEntities);
    hkReferencedObject::calcContentStatistics(collector, &hkpSimulationClass);
}

hkpStepResult hkpContinuousSimulation::advanceTime()
{
    hkpStepResult res = advanceTimeInternal();
    if (m_world)
    {
        m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (m_currentTime >= m_simulateUntilTime)
    {
        if (m_toiEntities.getSize() != 0)
        {
            collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(*m_world->getCollisionInput(), m_toiEntities);
        }
        if (hkMemoryStateIsOutOfMemory(28))
        {
            return HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE;
        }
        if (m_world->m_worldPostSimulationListeners.getSize() != 0)
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtPostSimCb");
            hkpWorldCallbackUtil::firePostSimulationCallback(m_world);
        }
    }
    return res;
}

hkpStepResult hkpContinuousSimulation::advanceTimeInternal()
{
    HK_MONITOR_TIMER("TtPhysics");
    hkTimeFunctionHelper timer;
    {
        if (m_world)
        {
            m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
        }
        if (m_previousStepResult != HK_STEP_RESULT_SUCCESS)
        {
            HK_MONITOR_TIMER("TtreCollideAfterStepFailure");
            hkTimeFunctionHelper timerReCollide;
            hkpStepResult res = reCollideAfterStepFailure();
            if (res != HK_STEP_RESULT_SUCCESS)
            {
                return res;
            }
        }
        float advanceTo = snapSimulateTimeAndGetTimeToAdvanceTo();
        if (m_toiEvents.getSize() != 0)
        {
            HK_MONITOR_TIMER("TtTOIs");
            hkTimeFunctionHelper timerTois;
            hkpStepResult result = handleAllToisTill(advanceTo);
            if (result != HK_STEP_RESULT_SUCCESS)
            {
                m_previousStepResult = result;
                return result;
            }
        }
        m_currentTime = advanceTo;
    }
    m_previousStepResult = HK_STEP_RESULT_SUCCESS;
    return HK_STEP_RESULT_SUCCESS;
}

void hkpContinuousSimulation::resetCollisionInformationForEntities(hkpEntity ** entities, int numEntities, hkpWorld * world, hkpSimulation::ResetCollisionInformation resetType)
{
#line 470
    HK_ASSERT2(0xad4545dd, world->areCriticalOperationsLocked(), "This is an internal function. It requires the world to be locked.");
    hkpSimulation::resetCollisionInformationForEntities(entities, numEntities, world, resetType);
    if (resetType & RESET_TOI)
    {
        if (numEntities != 1)
        {
            removeToiEventsOfEntities(entities, numEntities);
        }
        else
        {
            removeToiEventsOfEntity(entities[0]);
        }
    }
}

void hkpContinuousSimulation::reintegrateAndRecollideEntities(hkpEntity ** entities, int numEntities, hkpWorld * world, int flags)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 491
    HK_ASSERT2(0xf03f667e, !world->areCriticalOperationsLocked(), "invalid lockCriticalOperations()");
    world->lockCriticalOperations();
    hkStepInfo savedStepInfo = world->m_collisionInput->m_stepInfo;
    hkStepInfo stepInfo(m_currentTime, m_currentPsiTime);
    world->m_collisionInput->m_stepInfo = stepInfo;
    if (flags & 1)
    {
        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity * entity = entities[i];
            hkMotionState * ms = static_cast<hkpRigidBody *>(entity)->getRigidMotion()->getMotionState();
            if (!entity->isFixed())
            {
                hkSweptTransformUtil::backStepMotionState(m_currentTime, *ms);
            }
        }
        hkRigidMotionUtilStep(stepInfo, entities, numEntities, 224);
        hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), entities, numEntities);
    }
    {
        ResetCollisionInformation resetType = RESET_TOI;
#line 522
        HK_ASSERT(0xf0df2323, resetType == hkpSimulation::RESET_TOI);
        resetCollisionInformationForEntities(entities, numEntities, world, resetType);
    }
    if (flags & 2)
    {
        collideEntitiesBroadPhaseContinuous(entities, numEntities, world, HK_NULL);
    }
    if (flags & 4)
    {
        collideEntitiesNarrowPhaseContinuous(entities, numEntities, *world->m_collisionInput);
    }
    else if (flags & 1)
    {
        resetCollisionInformationForEntities(entities, numEntities, world, RESET_TIM);
    }
    world->unlockAndAttemptToExecutePendingOperations();
    world->m_collisionInput->m_stepInfo = savedStepInfo;
}

void hkpContinuousSimulation::assertThereIsNoCollisionInformationForEntities(hkpEntity ** entities, int numEntities, hkpWorld * world)
{
#line 559
    HK_ASSERT(0xad44bb3e, numEntities && entities[0]->getWorld());
    if (m_toiEvents.getSize() != 0)
    {
        hkMap<unsigned long, unsigned long> entitiesMap(numEntities);
        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity * e = entities[i];
            hkMap<unsigned long, unsigned long>::Iterator it = entitiesMap.findKey(reinterpret_cast<unsigned long>(e));
#line 574
            HK_ASSERT2(0x0ad45db3, !entitiesMap.isValid(it), "Same entity passed more than once to hkpContinuousSimulation::removeToiEventsOfEntities.");
            entitiesMap.insert(reinterpret_cast<unsigned long>(e), 0);
        }
        for (int i = 0; i < m_toiEvents.getSize(); ++i)
        {
            hkpToiEvent & event = m_toiEvents[i];
            hkMap<unsigned long, unsigned long>::Iterator it0 = entitiesMap.findKey(reinterpret_cast<unsigned long>(event.m_entities[0]));
            hkMap<unsigned long, unsigned long>::Iterator it1 = entitiesMap.findKey(reinterpret_cast<unsigned long>(event.m_entities[1]));
#line 588
            HK_ASSERT2(0xad67dd8a, !entitiesMap.isValid(it0) && !entitiesMap.isValid(it1), "Toi found for one of the checked entities.");
        }
    }
}

void hkpContinuousSimulation::removeCollisionInformationForAgent(hkpAgentNnEntry * agent)
{
    if (hkGetRigidBody(agent->m_collidable[0])->getWorld())
    {
        hkGetRigidBody(agent->m_collidable[0])->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    for (int i = m_toiEvents.getSize() - 1; i >= 0; --i)
    {
        if (m_toiEvents[i].m_contactMgr == agent->m_contactMgr)
        {
            m_toiEvents.removeAt(i);
        }
    }
}

void hkpContinuousSimulation::assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry * agent)
{
    for (int i = 0; i < m_toiEvents.getSize(); ++i)
    {
#line 613
        HK_ASSERT2(0xad789dda, m_toiEvents[i].m_contactMgr != agent->m_contactMgr, "Toi events relating to the agent were found on the toi-events list.");
    }
}

void hkpContinuousSimulation::warpTime(float deltaTime)
{
#line 623
    HK_ASSERT2(0xad33ba11, m_world->m_simulationType >= hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS, "hkpContinuousSimulation::warpTime called incorrectly.");
    hkpContinuousSimulation * sim = static_cast<hkpContinuousSimulation *>(m_world->m_simulation);
    for (int i = 0; i < sim->m_toiEvents.getSize(); ++i)
    {
        sim->m_toiEvents[i].m_time += deltaTime;
    }
}

void hkpContinuousSimulation::fireToiEventRemoved(hkpToiEvent & event)
{
    hkpSimulationIsland * island = !event.m_entities[0]->isFixed()
        ? event.m_entities[0]->getSimulationIsland()
        : event.m_entities[1]->getSimulationIsland();
    event.m_contactMgr->removeToi(*island, event.m_properties);
}

void hkpContinuousSimulation::waitForSolverExport(signed char * waitFlag)
{
    if (waitFlag && (*waitFlag != 1 || *waitFlag != 2))
    {
        signed char volatile * volatileFlag;
        {
            HK_MONITOR_TIMER("TtWaitForExport");
            hkTimeFunctionHelper timer;
            volatileFlag = waitFlag;
            while (*volatileFlag != 1 && *volatileFlag != 2)
            {
            }
        }
    }
}

// Wave 2 implementations
void hkpContinuousSimulation::collideInternal(hkStepInfo const & stepInfo)
{
    HK_MONITOR_TIMER("TtCollide");
    if (m_previousStepResult != HK_STEP_RESULT_SUCCESS)
    {
        for (int i = m_toiEvents.getSize() - 1; i >= 0; --i)
        {
            fireToiEventRemoved(m_toiEvents[i]);
        }
        m_toiEvents.clear();
    }
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;
    {
        hkpSolverInfo & solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
        solverInfo.m_deltaTime = stepInfo.m_deltaTime * solverInfo.m_invNumSteps;
        solverInfo.m_invDeltaTime = stepInfo.m_invDeltaTime * float(solverInfo.m_numSteps);
    }

    m_world->lockCriticalOperations();
    {
        hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            hkpSimulationIsland * island = activeIslands[i];
            collideEntitiesBroadPhaseContinuous(island->m_entities.begin(), island->m_entities.getSize(), m_world, HK_NULL);
            if (hkMemoryStateIsOutOfMemory(21))
            {
                m_world->unlockAndAttemptToExecutePendingOperations();
                HK_MONITOR_TIMER("Et");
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
            collideIslandNarrowPhaseContinuous(island, *m_world->m_collisionInput);
            if (hkMemoryStateIsOutOfMemory(22))
            {
                m_world->unlockAndAttemptToExecutePendingOperations();
                HK_MONITOR_TIMER("Et");
                return;
            }
            if (m_world->m_islandPostCollideListeners.getSize() != 0)
            {
                HK_MONITOR_TIMER("TtIslandPostCollideCb");
                hkpWorldCallbackUtil::fireIslandPostCollideCallback(m_world, island, stepInfo);
                HK_MONITOR_TIMER("Et");
            }
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::collideEntitiesBroadPhaseContinuousFindPairs(hkpEntity ** entities, int numEntities, hkpWorld * world, hkArray<hkpBroadPhaseHandlePair> & newPairs, hkArray<hkpBroadPhaseHandlePair> & removedPairs)
{
    if (numEntities == 0)
    {
        return;
    }
#line 733
    HK_ASSERT2(0x3454285e, numEntities > 0, "No entities in an island?");
#line 734
    HK_ASSERT(0xad63ee35, world->areCriticalOperationsLocked());
    assertThereIsNoCollisionInformationForEntities(entities, numEntities, world);
    hkpSimulationIsland * island = HK_NULL;
    HK_MONITOR_TIMER_LIST("LtBroadPhase", "StGatherAabbs");
    {
        hkAabbUint32 * aabbs;
        int n;
        hkpBroadPhaseHandle const ** hArray;
        aabbs = hkAllocateStack<hkAabbUint32>(numEntities, HK_NULL);
        hArray = hkAllocateStack<hkpBroadPhaseHandle const *>(numEntities, HK_NULL);
        n = numEntities;
        {
            hkpEntity ** curEntity = entities;
            hkAabbUint32 * curAabb = aabbs;
            hkpBroadPhaseHandle const ** curHandle = hArray;
            for (int i = n - 1; i >= 0; ++curEntity, --i)
            {
                hkpEntity * entity = *curEntity;
                hkCheckDeterminismUtil::checkMt(0xad000300, entity->getUid());
                hkCheckDeterminismUtil::checkMt(0xad000302, static_cast<hkpRigidBody *>(entity)->getTransform());
#line 766
                HK_ASSERT2(0xad33e242, entity->getWorld() == world, "Entities don't belong to the world being processed.");
                hkCheckDeterminismUtil::checkMt(0xad000001, entity->getUid());
                if (!world->m_multiThreadCheck.isMarkedForWrite())
                {
#line 771
                    HK_ASSERT(0xf023ed45, island==HK_NULL || island == entity->getSimulationIsland());
                    island = entity->getSimulationIsland();
                }
                hkpCollidable const * collidable = entity->getCollidable();
                *curHandle = collidable->getBroadPhaseHandle();
                if (!collidable->m_boundingVolumeData.isValid())
                {
                    hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
                }
#line 791
                HK_ASSERT2(0x46aefcee, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
                hkAabbUint32 const & bv = reinterpret_cast<hkAabbUint32 const &>(collidable->m_boundingVolumeData);
                hkVector4Util::uncompressExpandedAabbUint32(bv, *curAabb);
                ++curAabb;
                ++curHandle;
            }
        }
        HK_MONITOR_TIMER("St3AxisSweep");
        world->m_broadPhase->lock();
        {
            hkpBroadPhaseHandle ** h = const_cast<hkpBroadPhaseHandle **>(hArray);
            world->m_broadPhase->updateAabbsUint32(h, aabbs, n, newPairs, removedPairs);
        }
        world->m_broadPhase->unlock();
        hkDeallocateStack(hArray);
        hkDeallocateStack(aabbs);
    }
    if (newPairs.getSize() + removedPairs.getSize() > 0)
    {
        HK_MONITOR_TIMER("StRemoveDup");
        hkpTypedBroadPhaseDispatcher::removeDuplicates(newPairs, removedPairs);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpContinuousSimulation::collideEntitiesBroadPhaseContinuous(hkpEntity ** entities, int numEntities, hkpWorld * world, signed char * waitFlag)
{
    if (numEntities == 0)
    {
        return;
    }
#line 835
    HK_ASSERT2(0x3454285e, numEntities > 0, "No entities in an island?");
#line 836
    HK_ASSERT(0xad63ee35, world->areCriticalOperationsLocked());
    assertThereIsNoCollisionInformationForEntities(entities, numEntities, world);
    hkpSimulationIsland * island = HK_NULL;
    HK_MONITOR_TIMER_LIST("LtBroadPhase", "StGatherAabbs");
    hkLocalArray<hkpBroadPhaseHandlePair> newPairs(world->m_broadPhaseUpdateSize);
    hkLocalArray<hkpBroadPhaseHandlePair> delPairs(world->m_broadPhaseUpdateSize);
    {
        hkAabbUint32 * aabbs;
        int n;
        hkpBroadPhaseHandle const ** hArray;
        aabbs = hkAllocateStack<hkAabbUint32>(numEntities, HK_NULL);
        hArray = hkAllocateStack<hkpBroadPhaseHandle const *>(numEntities, HK_NULL);
        n = numEntities;
        {
            hkpEntity ** curEntity = entities;
            hkAabbUint32 * curAabb = aabbs;
            hkpBroadPhaseHandle const ** curHandle = hArray;
            for (int i = n - 1; i >= 0; ++curEntity, --i)
            {
                hkpEntity * entity = *curEntity;
#line 866
                HK_ASSERT2(0xad33e242, entity->getWorld() == world, "Entities don't belong to the world being processed.");
                hkCheckDeterminismUtil::checkMt(0xf00001e0, entity->getUid());
                if (!world->m_multiThreadCheck.isMarkedForWrite())
                {
#line 871
                    HK_ASSERT(0xf023ed45, island==HK_NULL || island == entity->getSimulationIsland());
                    island = entity->getSimulationIsland();
                }
                entity->markForRead();
                hkpCollidable const * collidable = entity->getCollidable();
                *curHandle = collidable->getBroadPhaseHandle();
                if (!collidable->m_boundingVolumeData.isValid())
                {
                    hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
                }
#line 893
                HK_ASSERT2(0x46aefcee, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
                hkAabbUint32 const & bv = reinterpret_cast<hkAabbUint32 const &>(collidable->m_boundingVolumeData);
                hkVector4Util::uncompressExpandedAabbUint32(bv, *curAabb);
                ++curAabb;
                ++curHandle;
            }
        }
        HK_MONITOR_TIMER("St3AxisSweep");
        world->m_broadPhase->lock();
        {
            hkpBroadPhaseHandle ** h = const_cast<hkpBroadPhaseHandle **>(hArray);
            world->m_broadPhase->updateAabbsUint32(h, aabbs, n, newPairs, delPairs);
        }
        world->m_broadPhase->unlock();
        hkDeallocateStack(hArray);
        hkDeallocateStack(aabbs);
    }
    if (newPairs.getSize() + delPairs.getSize() > 0)
    {
        HK_MONITOR_TIMER("StRemoveDup");
        hkpTypedBroadPhaseDispatcher::removeDuplicates(newPairs, delPairs);
    }
    waitForSolverExport(waitFlag);
    removeAndAddPairs(world, entities, delPairs, newPairs);
    for (int i = 0; i < numEntities; ++i)
    {
        entities[i]->unmarkForRead();
    }
    HK_MONITOR_TIMER("lt");
}

void hkpContinuousSimulation::collideIslandNarrowPhaseContinuous(hkpSimulationIsland * isle, hkpProcessCollisionInput const & input)
{
#line 941
    HK_ASSERT(0xad63ee34, isle->getWorld()->areCriticalOperationsLocked() && isle->m_isInActiveIslandsArray);
    HK_MONITOR_TIMER("TtNarrowPhase");
    {
        hkpProcessCollisionOutput processOutput(isle);
        hkpAgentNnTrack & track = isle->m_agentNnTrack;
        for (int sectorIndex = 0; sectorIndex < track.m_sectors.getSize(); )
        {
            hkpAgentNnSector * sector = track.m_sectors[sectorIndex];
            hkpAgentNnEntry * e = sector->getBegin();
            ++sectorIndex;
            hkpAgentNnEntry * end = (sectorIndex == track.m_sectors.getSize()) ? hkAddByteOffset(e, track.m_bytesUsedInLastSector) : sector->getEnd();
            for ( ; e < end; e = hkAddByteOffset(e, e->m_size))
            {
                hkpCollidable * a = e->getCollidableA();
                hkpCollidable * b = e->getCollidableB();
                hkMath::prefetch128(e->m_contactMgr);
                hkMath::prefetch128(hkAddByteOffset(e, 128));
                const_cast<hkpProcessCollisionInput &>(input).m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(e->m_collisionQualityIndex);
                const_cast<hkpProcessCollisionInput &>(input).m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
                processOutput.reset();
                hkAgentNnMachine_ProcessAgent(e, input, processOutput, e->m_contactMgr);
                if (hkMemoryStateIsOutOfMemory(23))
                {
                    HK_MONITOR_TIMER("Et");
                    return;
                }
                if (!processOutput.isEmpty())
                {
                    e->m_contactMgr->processContact(*a, *b, input, processOutput);
                }
                if (processOutput.hasToi())
                {
#line 982
                    HK_ASSERT(0xf0324354, input.m_stepInfo.m_startTime <= processOutput.m_toi.m_time);
#line 983
                    HK_ASSERT2(0xad8765dd, processOutput.m_toi.m_time >= m_currentTime, "Generating a TOI event before hkpWorld->m_currentTime.");
                    addToiEvent(processOutput, *e);
                }
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::collideEntitiesNarrowPhaseContinuous(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & processInput)
{
#line 1007
    HK_ASSERT2(0xadfe825d, numEntities, "Must call the function with a non-zero number of entities.");
#line 1008
    HK_ASSERT2(0xadfe825e, entities[0]->getWorld()->areCriticalOperationsLocked(), "World must be locked when calling hkpContinuousSimulation::collideEntitiesNarrowPhaseContinuous.");
    processAgentsOfEntities(entities, numEntities, processInput, static_cast<AgentEntryProcessFunction>(&hkpContinuousSimulation::processAgentCollideContinuous), FIND_CONTACTS_DEFAULT);
}

void hkpContinuousSimulation::processAgentCollideContinuous(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & processInput, hkpProcessCollisionOutput & processOutput)
{
    processOutput.reset();
    const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo = const_cast<hkpProcessCollisionInput &>(processInput).m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
    const_cast<hkpProcessCollisionInput &>(processInput).m_createPredictiveAgents = const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo->m_useContinuousPhysics;
    hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, entry->m_contactMgr);
    if (hkMemoryStateIsOutOfMemory(24))
    {
        return;
    }
    if (!processOutput.isEmpty())
    {
        hkpCollidable * a = entry->getCollidableA();
        hkpCollidable * b = entry->getCollidableB();
        entry->m_contactMgr->processContact(*a, *b, processInput, processOutput);
    }
    if (processOutput.hasToi())
    {
#line 1065
        HK_ASSERT(0xf0324354, processInput.m_stepInfo.m_startTime <= processOutput.m_toi.m_time);
        hkpRigidBody * body = hkGetRigidBody(entry->getCollidableA());
#line 1067
        HK_ASSERT2(0xad8765dd, body && body->getWorld() && processOutput.m_toi.m_time >= m_currentTime, "Generating a TOI event before hkpWorld->m_currentTime.");
        addToiEvent(processOutput, *entry);
    }
}

void hkpContinuousSimulation::addToiEvent(hkpProcessCollisionOutput const & processOutput, hkpAgentNnEntry const & entry)
{
    if (m_toiEvents.getSize() == m_toiEvents.getCapacity())
    {
#line 1086
        HK_WARN(0xf0323454, "Toi event queue full, consider using HK_COLLIDABLE_QUALITY_DEBRIS for some objects or increase hkpWorldCinfo::m_sizeOfToiEventQueue");
        return;
    }
    hkpToiEvent * ev = m_toiEvents.expandByUnchecked(1);
    if (m_numTois < m_toiEvents.getSize())
    {
        m_numTois = m_toiEvents.getSize();
    }
    ev->m_time = processOutput.m_toi.m_time;
    ev->m_useSimpleToiHandling = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry.m_collisionQualityIndex)->m_useSimpleToiHandling;
    ev->m_separatingVelocity = processOutput.m_toi.m_separatingVelocity;
    ev->m_contactPoint = processOutput.m_toi.m_contactPoint;
    ev->m_entities[0] = static_cast<hkpRigidBody *>(entry.m_collidable[0]->getOwner());
    ev->m_entities[1] = static_cast<hkpRigidBody *>(entry.m_collidable[1]->getOwner());
    ev->m_properties = processOutput.m_toi.m_properties;
    ev->m_contactMgr = static_cast<hkpDynamicsContactMgr *>(entry.m_contactMgr);
    hkString::memCpy4(ev->m_extendedUserData, processOutput.m_toi.m_properties.m_extendedUserData, 7);
    if (0)
    {
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("add.toi.event", "#    add  TOI     @ %2.7f: %-6s %-6s \n", ev->m_time, ev->m_entities[0]->getName(), ev->m_entities[1]->getName());
        }
    }
}

void hkpContinuousSimulation::removeToiEventsOfEntities(hkpEntity ** entities, int numEntities)
{
#line 1116
    HK_ASSERT2(0xad34bb3e, numEntities && entities[0]->getWorld() && entities[0]->getWorld()->areCriticalOperationsLocked(), "The world must be locked when removing TOI events with hkpContinuousSimulation::removeToiEventsOfEntities().");
    if (entities[0]->getWorld())
    {
        entities[0]->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (m_toiEvents.getSize() != 0)
    {
        hkMap<unsigned long, unsigned long> entitiesMap(numEntities);
        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity * e = entities[i];
            hkMap<unsigned long, unsigned long>::Iterator it = entitiesMap.findKey(reinterpret_cast<unsigned long>(e));
#line 1133
            HK_ASSERT2(0x0ad45db3, !entitiesMap.isValid(it), "Same entity passed more than once to hkpContinuousSimulation::removeToiEventsOfEntities.");
            entitiesMap.insert(reinterpret_cast<unsigned long>(e), 0);
        }
        for (int i = 0; i < m_toiEvents.getSize(); ++i)
        {
            hkpToiEvent & event = m_toiEvents[i];
            hkMap<unsigned long, unsigned long>::Iterator it0 = entitiesMap.findKey(reinterpret_cast<unsigned long>(event.m_entities[0]));
            hkMap<unsigned long, unsigned long>::Iterator it1 = entitiesMap.findKey(reinterpret_cast<unsigned long>(event.m_entities[1]));
            if (entitiesMap.isValid(it0) || entitiesMap.isValid(it1))
            {
                fireToiEventRemoved(event);
                m_toiEvents.removeAt(i--);
            }
        }
    }
}

void hkpContinuousSimulation::removeToiEventsOfEntity(hkpEntity * entity)
{
    if (entity->getWorld())
    {
        entity->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    for (int i = 0; i < m_toiEvents.getSize(); ++i)
    {
        hkpToiEvent & ev = m_toiEvents[i];
        if (ev.m_entities[0] == entity || ev.m_entities[1] == entity)
        {
            fireToiEventRemoved(m_toiEvents[i]);
            m_toiEvents.removeAt(i--);
        }
    }
}

void hkpContinuousSimulation::collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & input, hkPointerMap<unsigned int, hkpEntity *> & entitiesMap)
{
#line 1185
    HK_ASSERT(0xf0ff0044, numEntities > 0);
#line 1186
    HK_ASSERT(0xad63ee33, entities[0]->getWorld()->areCriticalOperationsLocked());
    hkpSimulationIsland * island = entities[0]->getSimulationIsland();
    for (int i = 0; i < numEntities; ++i)
    {
#line 1192
        HK_ASSERT(0xf0ff0045, entities[i]->getSimulationIsland() == island);
    }
    int numEntitiesInIsland = island->m_entities.getSize();
    hkLocalArray<hkBool> visited(numEntitiesInIsland);
    visited.setSizeUnchecked(numEntitiesInIsland);
    hkString::memSet(visited.begin(), 0, numEntitiesInIsland);
    hkpProcessCollisionOutput processOutput(island);
    HK_MONITOR_TIMER("TtNarrowPhaseTOI");
    for (int i = 0; i < numEntities; ++i)
    {
        hkpEntity * entity = entities[i];
        hkpLinkedCollidable * linkedCollidable = entity->getLinkedCollidable();
#line 1214
        if (!(entity->getSimulationIsland() == island)) { if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad0987fe, "entity.getSimulationIsland() == island", __FILE_HAVOK__, __LINE__)) { __debugbreak(); } }
        visited[entity->m_storageIndex] = true;
        hkArray<hkpLinkedCollidable::CollisionEntry> entries;
        linkedCollidable->getCollisionEntriesSorted(entries);
        hkArray<hkpLinkedCollidable::CollisionEntry> const & collisionEntries = entries;
        for (int j = 0; j < collisionEntries.getSize(); ++j)
        {
            hkpLinkedCollidable::CollisionEntry const & centry = collisionEntries[j];
            hkpEntity * partner = static_cast<hkpEntity *>(centry.m_partner->getOwner());
#line 1228
            HK_ASSERT2(0xf0321245, hkGetRigidBody(centry.m_partner), "Internal error, entity expected, something else found");
            if (partner->getSimulationIsland() == island && visited[partner->m_storageIndex])
            {
                continue;
            }
            hkpAgentNnEntry * entry = centry.m_agentEntry;
            int useContinuous = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useContinuousPhysics;
            hkBool simpleToi = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useSimpleToiHandling;
            if (useContinuous && !simpleToi)
            {
                processOutput.reset();
                const_cast<hkpProcessCollisionInput &>(input).m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
                const_cast<hkpProcessCollisionInput &>(input).m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
                hkAgentNnMachine_ProcessAgent(entry, input, processOutput, entry->m_contactMgr);
                if (hkMemoryStateIsOutOfMemory(25))
                {
                    goto toiNarrowPhaseDone;
                }
                if (!processOutput.isEmpty())
                {
                    hkpCollidable * a = entry->getCollidableA();
                    hkpCollidable * b = entry->getCollidableB();
                    entry->m_contactMgr->processContact(*a, *b, input, processOutput);
                }
                if (processOutput.hasToi())
                {
#line 1263
                    HK_ASSERT(0xf0324354, input.m_stepInfo.m_startTime <= processOutput.m_toi.m_time);
#line 1264
                    HK_ASSERT2(0xad8765dd, processOutput.m_toi.m_time >= m_currentTime, "Generating a TOI event before hkpWorld->m_currentTime.");
                    addToiEvent(processOutput, *entry);
                }
            }
            else
            {
                if (entitiesMap.getWithDefault(entity->getUid(), HK_NULL) == HK_NULL)
                {
                    entity->addReference();
                    entitiesMap.insert(entity->getUid(), entity);
                }
            }
        }
    }
    toiNarrowPhaseDone:
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(hkpProcessCollisionInput const & processInput, hkPointerMap<unsigned int, hkpEntity *> & entitiesMap)
{
    HK_MONITOR_TIMER("TtRecollide PSI");
    m_world->lockCriticalOperations();
    hkPointerMap<hkpAgentNnEntry *, int> doneEntries;
    hkArray<EntryAndIsland> processedEntries;
    {
        hkPointerMap<unsigned int, hkpEntity *>::Iterator it = entitiesMap.getIterator();
        while (entitiesMap.isValid(it))
        {
            hkpEntity const * entity;
            entity = entitiesMap.getValue(it);
            hkCheckDeterminismUtil::checkMt(0xad000002, entity->getUid());
            hkCheckDeterminismUtil::checkMt(0xad000003, entity->m_storageIndex);
#line 1310
            HK_ASSERT2(0xad763234, !entity->isFixed() || m_world->m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS, "The entity cannot be fixed if we're using hkpMultithreadedSimulation, or we need to sort the collision entries in the next line.");
            hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = entity->getLinkedCollidable()->getCollisionEntriesDeterministicUnchecked();
            int size = entries.getSize();
            for (int j = 0; j < size; ++j)
            {
                hkpAgentNnEntry * entry = entries[j].m_agentEntry;
                if (doneEntries.getWithDefault(entry, 0) == 0)
                {
                    bool isResting;
                    int isContinuous;
                    {
                        hkpCollisionQualityInfo * qi = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry->m_collisionQualityIndex);
                        isContinuous = qi->m_useContinuousPhysics;
                        hkBool useSimple = qi->m_useSimpleToiHandling;
                        isResting = (static_cast<hkpRigidBody const *>(entity)->getRigidMotion()->getMotionState()->getSweptTransform().getInvDeltaTime() == 0.0f);
                        if (!isContinuous || (useSimple && isResting))
                        {
                            hkpSimulationIsland * island = entity->getSimulationIsland();
                            if (entity->isFixed())
                            {
                                hkpEntity * bodyA = hkGetRigidBodyUnchecked(entry->m_collidable[0]);
                                hkpEntity * bodyB = hkGetRigidBodyUnchecked(entry->m_collidable[1]);
                                hkpEntity const * other = hkSelectOther<hkpEntity const *>(entity, bodyA, bodyB);
                                island = other->getSimulationIsland();
#line 1335
                                do { if (!(hkAgentNnMachine_IsEntryOnTrack(island->m_agentNnTrack, entry))) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "hkAgentNnMachine_IsEntryOnTrack(island->m_agentTrack, entry)" << "\n"; ostr << "Agent entry not found in the island, as expected."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad903062, buf, __FILE_HAVOK__, __LINE__)) { __debugbreak(); } } } while (0);
                            }
                            doneEntries.insert(entry, 0);
                            EntryAndIsland & ei = processedEntries.expandOne();
                            ei.m_entry = entry;
                            ei.m_island = island;
                        }
                    }
                }
            }
            entity->removeReference();
            it = entitiesMap.getNext(it);
        }
    }
    entitiesMap.clear();
    for (int i = 0; i < processedEntries.getSize(); ++i)
    {
        hkpAgentNnEntry * entry = processedEntries[i].m_entry;
        hkpSimulationIsland * island = processedEntries[i].m_island;
#line 1362
        do { if (!(hkAgentNnMachine_IsEntryOnTrack(island->m_agentNnTrack, entry))) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "hkAgentNnMachine_IsEntryOnTrack(island->m_agentTrack, entry)" << "\n"; ostr << "Agent entry not found in the island, as expected."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad903061, buf, __FILE_HAVOK__, __LINE__)) { __debugbreak(); } } } while (0);
        hkpProcessCollisionOutput processOutput(island);
        processOutput.reset();
        const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo = processInput.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
        const_cast<hkpProcessCollisionInput &>(processInput).m_createPredictiveAgents = processInput.m_collisionQualityInfo->m_useContinuousPhysics;
        hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, entry->m_contactMgr);
        if (hkMemoryStateIsOutOfMemory(26))
        {
            break;
        }
        if (!processOutput.isEmpty())
        {
            hkpCollidable * a = entry->getCollidableA();
            hkpCollidable * b = entry->getCollidableB();
            entry->m_contactMgr->processContact(*a, *b, processInput, processOutput);
        }
#line 1385
        HK_ASSERT2(0xad810151, !processOutput.hasToi(), "No Toi's allowed in this function.");
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::processAgentNnEntries(hkpAgentNnEntry * const * entries, int numEntries, hkpProcessCollisionInput const & processInput, hkpSimulationIsland * island, hkBool forceSimple)
{
    HK_MONITOR_TIMER("TtNarrowPhaseTOI");
    for (int i = 0; i < numEntries; ++i)
    {
        hkpAgentNnEntry * entry = entries[i];
        hkpProcessCollisionOutput processOutput(island);
        processOutput.reset();
        if (forceSimple)
        {
            const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo = processInput.m_dispatcher->getCollisionQualityInfo(7);
        }
        else
        {
            const_cast<hkpProcessCollisionInput &>(processInput).m_collisionQualityInfo = processInput.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
        }
        hkpCollisionQualityInfo * qi = processInput.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
        const_cast<hkpProcessCollisionInput &>(processInput).m_createPredictiveAgents = qi->m_useContinuousPhysics;
        hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, entry->m_contactMgr);
        if (!processOutput.isEmpty())
        {
            entry->m_contactMgr->processContact(*entry->getCollidableA(), *entry->getCollidableB(), processInput, processOutput);
            if (0)
            {
                hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.man", "#      sub.toi.entMan    --manifold present \n");
            }
        }
        else
        {
            if (0)
            {
                hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.man", "#      sub.toi.entMan    --NO manifold  \n");
            }
        }
        if (processOutput.hasToi())
        {
            addToiEvent(processOutput, *entry);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::removeAndAddPairs(hkpWorld * world, hkpEntity ** entities, hkArray<hkpBroadPhaseHandlePair> & removedPairs, hkArray<hkpBroadPhaseHandlePair> & newPairs)
{
    if (newPairs.getSize() + removedPairs.getSize() > 0)
    {
        hkCheckDeterminismUtil::checkMt(0xf00001e1, 0xadadadadU);
        HK_MONITOR_TIMER("StRemoveAgt");
        world->lockIslandForConstraintUpdate(entities[0]->getSimulationIsland());
        world->m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(removedPairs.begin()), removedPairs.getSize());
        hkCheckDeterminismUtil::checkMt(0xf00001e2, 0xdbdbdbdbU);
        if (!hkHasMemoryAvailable(28, newPairs.getSize() << 10))
        {
            world->unlockIslandForConstraintUpdate(entities[0]->getSimulationIsland());
            return;
        }
        HK_MONITOR_TIMER("StAddAgt");
        world->m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(newPairs.begin()), newPairs.getSize(), world->getCollisionFilter());
        world->unlockIslandForConstraintUpdate(entities[0]->getSimulationIsland());
        hkCheckDeterminismUtil::checkMt(0xf00001e3, 0xacacacacU);
    }
}

void hkpContinuousSimulation::collideEntitiesOfOneIslandContinuous_toiOnly(hkpEntity ** entities, int numEntities, hkpWorld * world, hkpProcessCollisionInput const & processInput, hkPointerMap<unsigned int, hkpEntity *> & entitiesMap)
{
    if (numEntities != 0)
    {
#line 1402
        HK_ASSERT2(0xad4d4d32, entities[0]->getWorld()->areCriticalOperationsLocked(), "Internal error: world must be locked when calling hkpContinuousSimulation::collideEntitiesOfOneIslandContinuous_toiOnly(...).");
        collideEntitiesBroadPhaseContinuous(entities, numEntities, world, HK_NULL);
        if (hkMemoryStateIsOutOfMemory(27))
        {
            return;
        }
        collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(entities, numEntities, processInput, entitiesMap);
    }
}

void hkpContinuousSimulation::deleteToiEventsForActiveEntitiesInIsland(hkpSimulationIsland const * island, hkFixedArray<unsigned char> const & entityFlags, hkArray<hkpToiEvent> & toiEvents)
{
#line 1416
    HK_ASSERT2(0xad3dfb3f, island->m_world && island->m_world->areCriticalOperationsLocked(), "The world must be locked when removing TOI events with hkpContinuousSimulation::deleteToiEventsForActiveEntitiesInIsland.");
    for (int i = toiEvents.getSize() - 1; i >= 0; --i)
    {
        hkpToiEvent & ev = toiEvents[i];
        if ((ev.m_entities[0]->getSimulationIsland() == island && entityFlags[ev.m_entities[0]->m_storageIndex] == 16) ||
            (ev.m_entities[1]->getSimulationIsland() == island && entityFlags[ev.m_entities[1]->m_storageIndex] == 16))
        {
            if (0)
            {
                if (0)
                {
                    hkSingleton<hkTraceStream>::getInstance().dontPrintf("Toi.del", "#    Del  TOI     @ %2.7f: %-6s %-6s \n", toiEvents[i].m_time, ev.m_entities[0]->getName(), ev.m_entities[1]->getName());
                }
            }
            fireToiEventRemoved(toiEvents[i]);
            toiEvents.removeAt(i);
        }
    }
}

#define ENTITY_STATE(e) entityFlags[(e)->m_storageIndex]

static void hkLs_buildStepInfos(hkpWorld * world, hkpToiEvent const & event, float deltaTime, hkStepInfo & stepInfo, hkpSolverInfo & solverInfo, hkpConstraintQueryIn & constraintQueryIn)
{
    stepInfo.m_startTime = event.m_time;
    stepInfo.m_endTime = world->getCurrentPsiTime();
    stepInfo.m_deltaTime = stepInfo.m_endTime - stepInfo.m_startTime;
    stepInfo.m_invDeltaTime = 1.0f / stepInfo.m_deltaTime;

    solverInfo = world->m_dynamicsStepInfo.m_solverInfo;
    solverInfo.m_numSteps = 1;
    solverInfo.m_invNumSteps = 1.0f;
    solverInfo.m_numMicroSteps = 1;
    solverInfo.m_invNumSteps = 1.0f;
    solverInfo.m_deltaTime = deltaTime;
    solverInfo.m_invDeltaTime = 1.0f / deltaTime;
    solverInfo.m_globalAccelerationPerSubStep.setZero4();
    solverInfo.m_globalAccelerationPerStep.setZero4();
    solverInfo.setTauAndDamping(0.5f, 1.4f);

    constraintQueryIn.set(solverInfo, stepInfo);
}

static void hkLs_updateTransformIfNeeded(hkpEntity * entity, float time, hkFixedArray<unsigned char> & entityFlags)
{
#line 1521
    HK_ASSERT(0xf0ff0047, !entity->isFixed());
    if (ENTITY_STATE(entity) == HK_TOI_ENTITY_STATE_UNVISITED)
    {
        ENTITY_STATE(entity) = HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED;
        hkpRigidBody * rb = static_cast<hkpRigidBody *>(entity);
        hkMotionState & ms = rb->getRigidMotion()->m_motionState;
        hkSweptTransformUtil::lerp2(ms.getSweptTransform(), time, ms.getTransform());
    }
}

static void hkLs_updateTransform(hkpEntity * entity, float time)
{
#line 1533
    HK_ASSERT(0xf0ff0047, !entity->isFixed());
    hkpRigidBody * rb = static_cast<hkpRigidBody *>(entity);
    hkMotionState & ms = rb->getRigidMotion()->m_motionState;
    hkSweptTransformUtil::lerp2(ms.getSweptTransform(), time, ms.getTransform());
}

static hkBool hkLs_isConstraintInteresting(hkpConstraintInstance * constraint, hkpConstraintInstance::ConstraintPriority minPriorityToProcess)
{
    if (minPriorityToProcess == hkpConstraintInstance::PRIORITY_PSI)
    {
#line 1543
        HK_WARN_ONCE(0xadbdd88d, "You should not process PRIORITY_PSI constraints in TOI events..");
    }
#line 1545
    HK_ASSERT2(0xadbc7ddd, constraint->getType() == hkpConstraintInstance::TYPE_NORMAL || (constraint->getPriority() == hkpConstraintInstance::PRIORITY_PSI && constraint->getPriority() < minPriorityToProcess), "Only hkpConstraintInstance::TYPE_NORMAL constraints can be processed in TOI events. (Processing constraint chains will very likely cause a crash.)");
    return minPriorityToProcess <= constraint->getPriority();
}

static hkBool hkLs_isAgentInteresting(hkpAgentNnEntry * entry, hkpConstraintInstance::ConstraintPriority minPriorityToProcess)
{
#line 1552
    HK_ASSERT(0xad000061, entry->m_collisionQualityIndex >= hkpCollisionDispatcher::COLLISION_QUALITY_PSI && entry->m_collisionQualityIndex <= hkpCollisionDispatcher::COLLISION_QUALITY_CHARACTER);
#line 1561
    HK_ASSERT2(0xad54d4d2, ( ( minPriorityToProcess == hkpConstraintInstance::PRIORITY_TOI && entry->m_collisionQualityIndex >= hkUchar(hkpCollisionDispatcher::COLLISION_QUALITY_TOI) ) || ( minPriorityToProcess == hkpConstraintInstance::PRIORITY_TOI_HIGHER && entry->m_collisionQualityIndex >= hkUchar(hkpCollisionDispatcher::COLLISION_QUALITY_TOI_HIGHER) ) || ( minPriorityToProcess == hkpConstraintInstance::PRIORITY_TOI_FORCED && entry->m_collisionQualityIndex >= hkUchar(hkpCollisionDispatcher::COLLISION_QUALITY_TOI_FORCED) ) || minPriorityToProcess == hkpConstraintInstance::PRIORITY_PSI ) == (minPriorityToProcess <= entry->m_collisionQualityIndex), "Enumeration values corrupted.");
    return minPriorityToProcess <= entry->m_collisionQualityIndex;
}

void hkSweptTransformUtil::getVelocity(hkMotionState const & ms, hkVector4 & linearVelOut, hkVector4 & angularVelOut)
{
    linearVelOut.setSub4(ms.getSweptTransform().m_centerOfMass1, ms.getSweptTransform().m_centerOfMass0);
    linearVelOut.mul4(ms.getSweptTransform().getInvDeltaTime());
    angularVelOut.setMul4(ms.getSweptTransform().getInvDeltaTime(), ms.m_deltaAngle);
}

void hkLs_doSimpleCollisionResponse(hkpWorld * world, hkpToiEvent const & event, float extraSeparatingVelocity, hkArray<hkpEntity *> & toBeActivated)
{
    hkpRigidBody * body[2] = { static_cast<hkpRigidBody *>(event.m_entities[0]), static_cast<hkpRigidBody *>(event.m_entities[1]) };
    hkpMotion * motion[2] = { body[0]->getRigidMotion(), body[1]->getRigidMotion() };

    hkpSimpleConstraintUtilCollideParams p;
    p.m_externalSeparatingVelocity = event.m_separatingVelocity;
    p.m_extraSeparatingVelocity = 0.1f;
    p.m_extraSlope = extraSeparatingVelocity;
    p.m_friction = event.m_properties.getFriction();
    p.m_restitution = event.m_properties.getRestitution();
    if (event.m_properties.m_maxImpulse.m_value == 0)
    {
        p.m_maxImpulse = 3.40282e38f;
    }
    else
    {
        p.m_maxImpulse = event.m_properties.m_maxImpulse;
    }

    hkpSimpleCollisionResponse::SolveSingleOutput result;
    hkpSimpleCollisionResponse::solveSingleContact(event.m_contactPoint, event.m_time, p, motion[0], motion[1], event.m_contactMgr, result);

    if (p.m_contactImpulseLimitBreached)
    {
        hkpDynamicsContactMgr * mgr = event.m_contactMgr;
#line 1801
        HK_ASSERT2(0xf02dfe45, mgr->getType() == hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR, "You can only use limiting of contact impulses when using the default hkpSimpleConstraintContactMgr");
        hkpContactImpulseLimitBreachedListenerInfo info;
        info.set(
            &static_cast<hkpSimpleConstraintContactMgr *>(mgr)->m_constraint,
            const_cast<hkpContactPointProperties *>(&event.m_properties),
            const_cast<hkContactPoint *>(&event.m_contactPoint),
            true);
        hkpWorldCallbackUtil::fireContactImpulseLimitBreached(world, &info, 1);
        return;
    }

#line 1808
    HK_ASSERT2(0xad000040, !body[0]->isFixedOrKeyframed() || !body[1]->isFixedOrKeyframed(), "Havok's continuous collision resolution does not allow for TOI events between keyframed body pairs or fixed/keyframed pairs. Change the body quality types to prevent this.");

    if (result.m_velocityKeyframedA < 0.0f && result.m_velocityKeyframedB < 0.0f)
    {
        if (!body[0]->isFixedOrKeyframed())
        {
            toBeActivated.pushBackUnchecked(body[0]);
        }
        if (!body[1]->isFixedOrKeyframed())
        {
            toBeActivated.pushBackUnchecked(body[1]);
        }
    }
    else if (result.m_velocityKeyframedA < 0.0f && result.m_velocityKeyframedB >= 0.0f)
    {
        if (!body[0]->isFixedOrKeyframed())
        {
            toBeActivated.pushBackUnchecked(body[0]);
        }
        else
        {
            toBeActivated.pushBackUnchecked(body[1]);
        }
    }
    else if (result.m_velocityKeyframedA >= 0.0f && result.m_velocityKeyframedB < 0.0f)
    {
        if (!body[1]->isFixedOrKeyframed())
        {
            toBeActivated.pushBackUnchecked(body[1]);
        }
        else
        {
            toBeActivated.pushBackUnchecked(body[0]);
        }
    }
    else
    {
#line 1843
        HK_ASSERT(0xad000011, result.m_velocityKeyframedA >= 0.0f && result.m_velocityKeyframedB >= 0.0f);
        if (body[0]->isFixedOrKeyframed() || (!body[1]->isFixedOrKeyframed() && result.m_velocityKeyframedA > result.m_velocityKeyframedB))
        {
#line 1852
            HK_ASSERT(0xad000016, !body[1]->isFixedOrKeyframed());
            toBeActivated.pushBackUnchecked(body[1]);
        }
        else
        {
#line 1857
            HK_ASSERT(0xad000017, !body[0]->isFixedOrKeyframed());
            toBeActivated.pushBackUnchecked(body[0]);
        }
    }

    for (int i = 0; i < toBeActivated.getSize(); ++i)
    {
#line 1861
        HK_ASSERT(0xad000012, !static_cast<hkpRigidBody*>(toBeActivated[i])->isFixedOrKeyframed());
    }
}

static void hkLs_collectAgentEntriesToProcess(hkpEntity const * entity, hkpConstraintInstance::ConstraintPriority minPriorityToProcess, float time, hkFixedArray<unsigned char> & entityFlags, hkLocalArray<hkpAgentNnEntry *> & entriesOut)
{
    if (0)
    {
        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.entMan", "#      sub.toi.entMan  for %s -- updateEntityManifolds\n", HK_NULL);
    }
    hkArray<hkpLinkedCollidable::CollisionEntry> entries;
    entity->getLinkedCollidable()->getCollisionEntriesSorted(entries);
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entryList = entries;
    for (int i = 0; i < entryList.getSize(); ++i)
    {
        hkpLinkedCollidable::CollisionEntry const & ce = entryList[i];
        if (hkLs_isAgentInteresting(ce.m_agentEntry, minPriorityToProcess))
        {
            hkpCollidable * otherCollidable = ce.m_partner;
            hkpEntity * otherEntity = static_cast<hkpEntity *>(otherCollidable->getOwner());
            if (otherEntity->isFixed() || ENTITY_STATE(otherEntity) < HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED)
            {
                if (0)
                {
                    hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.entMan", "#      sub.toi.entMan    to %s \n", HK_NULL);
                }
                if (!otherEntity->isFixed())
                {
#line 1950
                    HK_ASSERT(0xf0ff0046, otherEntity->getSimulationIsland() == entity->getSimulationIsland());
                    hkLs_updateTransformIfNeeded(otherEntity, time, entityFlags);
                }
                entriesOut.pushBack(ce.m_agentEntry);
            }
            else
            {
                if (0)
                {
                    hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.entMan", "#      sub.toi.entMan    to %s (manifold already updated)\n", HK_NULL);
                }
            }
        }
    }
}

static int hkLs_areVelocitiesOk(float deltaTime, hkpConstraintSchemaInfo const & info, float const * velocities, int numVelocities, hkpProcessCollisionInput const & input)
{
    hkpConstraintInstance::ConstraintPriority idx = info.m_constraint->getPriority();
#line 2013
    switch (idx)
    {
    case hkpConstraintInstance::PRIORITY_PSI:
#line 2013
        HK_ASSERT2(0xad5bb332, idx == hkpCollisionDispatcher::COLLISION_QUALITY_PSI, "Internal error: ConstraintPriority and CollisionQuality enumerations must have properly assigned, correlated values.");
        break;
    case hkpConstraintInstance::PRIORITY_TOI:
#line 2013
        HK_ASSERT2(0xad5bb333, idx == hkpCollisionDispatcher::COLLISION_QUALITY_TOI, "Internal error: ConstraintPriority and CollisionQuality enumerations must have properly assigned, correlated values.");
        break;
    case hkpConstraintInstance::PRIORITY_TOI_HIGHER:
#line 2013
        HK_ASSERT2(0xad5bb334, idx == hkpCollisionDispatcher::COLLISION_QUALITY_TOI_HIGHER, "Internal error: ConstraintPriority and CollisionQuality enumerations must have properly assigned, correlated values.");
        break;
    case hkpConstraintInstance::PRIORITY_TOI_FORCED:
#line 2013
        HK_ASSERT2(0xad5bb335, idx == hkpCollisionDispatcher::COLLISION_QUALITY_TOI_FORCED, "Internal error: ConstraintPriority and CollisionQuality enumerations must have properly assigned, correlated values.");
        break;
    default:
#line 2013
        HK_ASSERT2(0xf0ff0048, 0, "Unknown or invalid constraint priority");
        break;
    }

    hkpCollisionQualityInfo const * qi = input.m_dispatcher->getCollisionQualityInfo(static_cast<signed char>(idx));
    float maxViol = info.m_maxAllowedVelocity * qi->m_maxConstraintViolation;
    int violationIdx = -1;
    for (int i = 0; i < numVelocities; ++i)
    {
        float dist = hkMath::fabs(velocities[i]) * deltaTime;
        if (dist > maxViol)
        {
            maxViol = dist;
            violationIdx = i;
        }
    }
    return violationIdx;
}

static void hkLs_toiCheckValidityOfConstraints(
    hkpConstraintSolverResources & solverRes,
    hkpProcessCollisionInput & input,
    hkArray<hkpConstraintSchemaInfo> & constraintStatus,
    int & firstNonActiveConstraintStatus,
    hkpConstraintInstance::ConstraintPriority minPriorityToProcess,
    hkFixedArray<unsigned char> & entityFlags,
    hkArray<hkpEntity *> const & touchedEntities,
    hkArray<hkpEntity *> & toBeActivated)
{
#line 2053
    HK_ASSERT(0xad000015, !toBeActivated .getSize());
#line 2054
    HK_ASSERT(0xad000016, touchedEntities.getSize());
#line 2055
    HK_ASSERT(0xad000014, firstNonActiveConstraintStatus < constraintStatus.getSize());

    hkVector4 * backup = hkAllocateStack<hkVector4>(touchedEntities.getSize() * 2, HK_NULL);
    hkVector4 * curBackup = backup;
    for (int i = 0; i < touchedEntities.getSize(); ++i)
    {
        hkpEntity * entity = touchedEntities[i];
        hkpVelocityAccumulator * accumulator = hkAddByteOffset(solverRes.m_accumulatorsBase, entity->m_solverData);
        hkpMotion * motion = entity->getMotion();
        *curBackup++ = accumulator->m_linearVel;
        *curBackup++ = accumulator->m_angularVel;
        hkSweptTransformUtil::getVelocity(motion->m_motionState, accumulator->m_linearVel, accumulator->m_angularVel);
    }

    for (int i = firstNonActiveConstraintStatus; i < constraintStatus.getSize(); ++i)
    {
        hkpConstraintSchemaInfo & status = constraintStatus[i];
        char constraintName[1];
        if (hkLs_isConstraintInteresting(status.m_constraint, minPriorityToProcess))
        {
            hkpEntity * const * e = status.m_constraint->getInternal()->m_entities;
#line 2101
            HK_ASSERT(0xf0ff0050, !e[0]->isFixed() && !e[1]->isFixed() && !e[0]->isFixedOrKeyframed() && !e[1]->isFixedOrKeyframed());
#line 2103
            HK_ASSERT(0xad56bfea, ENTITY_STATE(e[0]) != HK_TOI_ENTITY_STATE_ACTIVE || ENTITY_STATE(e[1]) != HK_TOI_ENTITY_STATE_ACTIVE);
            int tmpIdx = (ENTITY_STATE(e[0]) == HK_TOI_ENTITY_STATE_ACTIVE) ? 1 : 0;
            hkpEntity * entity = e[tmpIdx];
#line 2109
            HK_ASSERT(0xf0ff0051, e[1-tmpIdx]->isFixed() || ENTITY_STATE(e[1-tmpIdx]) == HK_TOI_ENTITY_STATE_ACTIVE);
#line 2110
            HK_ASSERT(0xf0ff0052, ENTITY_STATE(entity) != HK_TOI_ENTITY_STATE_ACTIVE);
            if (ENTITY_STATE(entity) & HK_TOI_ENTITY_STATE_PENDING_FLAG)
            {
                hkAlgorithm::swap(constraintStatus[firstNonActiveConstraintStatus++], constraintStatus[i]);
                continue;
            }

            {
                float velocities[256];
                int numVelocities = hkSolveGetToiViolatingConstraintVelocity(*solverRes.m_solverInfo, status.m_schema, solverRes.m_accumulatorsBase, 256, velocities);
                hkBool valid(-1 == hkLs_areVelocitiesOk(solverRes.m_stepInfo->m_deltaTime, status, velocities, numVelocities, input));
                if (!valid)
                {
#line 2141
                    HK_ASSERT(0xf0ff0053, ENTITY_STATE(entity) == HK_TOI_ENTITY_STATE_TOUCHED || ENTITY_STATE(entity) == HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED || ENTITY_STATE(entity) == HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED);
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.conVer", "#      sub.toi.conver    constraint violated : %s \n", constraintName);
                    }
                    ENTITY_STATE(entity) |= HK_TOI_ENTITY_STATE_PENDING_FLAG;
                    toBeActivated.pushBack(entity);
                    hkAlgorithm::swap(constraintStatus[firstNonActiveConstraintStatus++], constraintStatus[i]);
                }
                else
                {
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.conVer", "#      sub.toi.conver    constraint ok       : %s \n", constraintName);
                    }
                }
            }
        }
        else
        {
            if (0)
            {
                hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.conVer", "#      sub.toi.conver    constraint not interesting: %s \n", constraintName);
            }
        }
    }

    {
        hkVector4 * cur = backup;
        for (int i = 0; i < touchedEntities.getSize(); ++i)
        {
            hkpEntity * entity = touchedEntities[i];
            hkpVelocityAccumulator * acc = hkAddByteOffset(solverRes.m_accumulatorsBase, entity->m_solverData);
            acc->m_linearVel = *cur++;
            acc->m_angularVel = *cur++;
        }
    }
    hkDeallocateStack(backup);
}

hkBool less_EntityPtr(hkpEntity const * a, hkpEntity const * b)
{
    return a->getUid() < b->getUid();
}

hkBool less_ConstraintPtr(hkpConstraintInstance const * a, hkpConstraintInstance const * b)
{
#line 2230
    HK_ASSERT2(0xad567bdc, a->getSlaveEntity() == b->getSlaveEntity(), "Slave entity must be shared between constraints.");
    if (a->getMasterEntity()->getUid() < b->getMasterEntity()->getUid())
    {
        return true;
    }
    if (a->getMasterEntity()->getUid() == b->getMasterEntity()->getUid())
    {
        return a->m_internal < b->m_internal;
    }
    return false;
}

static void hkLs_toiActivateEntitiesAndCheckConstraints(
    hkpProcessCollisionInput & input,
    hkpConstraintInstance::ConstraintPriority minPriorityToProcess,
    float time,
    hkArray<hkpEntity *> const & toBeActivated,
    hkFixedArray<unsigned char> & entityFlags,
    hkArray<hkpEntity *> & newTouchedEntities,
    hkArray<hkpConstraintInstance *> & newTouchedConstraints)
{
#line 2251
    HK_ASSERT(0xf0ff0054, toBeActivated.getSize());
#line 2252
    HK_ASSERT(0xf0ff0055, !newTouchedEntities .getSize());
#line 2253
    HK_ASSERT(0xf0ff0056, !newTouchedConstraints.getSize());

    {
        hkLocalArray<hkpAgentNnEntry *> entriesToProcess(1000);
        for (int i = 0; i < toBeActivated.getSize(); ++i)
        {
            hkpEntity * entity = toBeActivated[i];
            hkLs_updateTransformIfNeeded(entity, time, entityFlags);
#line 2273
            HK_ASSERT2(0xad763432, ENTITY_STATE(entity) & HK_TOI_ENTITY_STATE_PENDING_FLAG, "All entities to be activated are expected to be pending.");
            ENTITY_STATE(entity) = HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED;
            hkLs_collectAgentEntriesToProcess(entity, minPriorityToProcess, time, entityFlags, entriesToProcess);
        }

        for (int i = 0; i < entriesToProcess.getSize(); ++i)
        {
            hkpAgentNnEntry * entryA = entriesToProcess[i];
            for (int j = i + 1; j < entriesToProcess.getSize(); ++j)
            {
                hkpAgentNnEntry * entryB = entriesToProcess[j];
#line 2290
                HK_ASSERT(0xaf341e32, entryA != entryB);
            }
        }

        {
            hkStepInfo savedStepInfo = input.m_stepInfo;
            input.m_stepInfo.m_endTime = time;
            input.m_stepInfo.m_deltaTime = time - input.m_stepInfo.m_startTime;
            input.m_stepInfo.m_invDeltaTime = (input.m_stepInfo.m_deltaTime > 0.0f) ? (1.0f / input.m_stepInfo.m_deltaTime) : 0.0f;

            hkpContinuousSimulation * sim = static_cast<hkpContinuousSimulation *>(toBeActivated[0]->getWorld()->m_simulation);
            sim->processAgentNnEntries(
                entriesToProcess.begin(),
                entriesToProcess.getSize(),
                input,
                toBeActivated[0]->getSimulationIsland(),
                true);
            input.m_stepInfo = savedStepInfo;
        }
    }

    for (int i = 0; i < toBeActivated.getSize(); ++i)
    {
        hkpEntity * entity = toBeActivated[i];
        ENTITY_STATE(entity) = HK_TOI_ENTITY_STATE_ACTIVE;

        {
            hkSmallArray<hkConstraintInternal> const & masters = entity->getConstraintMasters();
            for (int j = 0; j < masters.getSize(); ++j)
            {
                hkConstraintInternal const & ci = masters[j];
                char conName[1];
                if (!hkLs_isConstraintInteresting(ci.m_constraint, minPriorityToProcess))
                {
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  constr not interesting : %s \n", conName);
                    }
                    continue;
                }
                hkpEntity * otherEntity = ci.getOtherEntity(entity);
                if (otherEntity->isFixed())
                {
                    newTouchedConstraints.pushBack(ci.m_constraint);
#line 2341
                    HK_ASSERT(0xf0212345, otherEntity->m_solverData == 0);
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched constraint : %s \n", conName);
                    }
                }
                else if (ENTITY_STATE(otherEntity) != HK_TOI_ENTITY_STATE_ACTIVE)
                {
                    if (otherEntity->getCollidable()->getQualityType() == 3)
                    {
#line 2349
                        HK_WARN_ONCE(0xad810213, "An entity of quality type HK_COLLIDABLE_QUALITY_DEBRIS_SIMPLE_TOI gets included in full toi solving (caused by other non-simplified-toi interaction). This is likely to cause penetrations for collisions of simplified-toi quality. Adjust your constraint priorities or change minimum quality of constraints to be included in toi solving.");
                    }
                    newTouchedConstraints.pushBack(ci.m_constraint);
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched constraint : %s \n", conName);
                    }
                    if (ENTITY_STATE(otherEntity) < HK_TOI_ENTITY_STATE_TOUCHED)
                    {
                        newTouchedEntities.pushBack(otherEntity);
                        hkLs_updateTransformIfNeeded(otherEntity, time, entityFlags);
                        if (0)
                        {
                            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched entity     : %s \n", HK_NULL);
                        }
#line 2359
                        HK_ASSERT(0x514613b4, ENTITY_STATE(otherEntity) == HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED);
                        ENTITY_STATE(otherEntity) = HK_TOI_ENTITY_STATE_TOUCHED;
                    }
                }
            }
        }

        {
            hkArray<hkpConstraintInstance *> const & slaves = entity->getConstraintSlaves();
#line 2367
            HK_ASSERT(0xf0323454, !entity->isFixed());
            int oldNumCons = newTouchedConstraints.getSize();
            int oldNumEnts = newTouchedEntities.getSize();
            for (int j = 0; j < slaves.getSize(); ++j)
            {
                hkConstraintInternal * ci = slaves[j]->getInternal();
                char conName[1];
                if (!hkLs_isConstraintInteresting(ci->m_constraint, minPriorityToProcess))
                {
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  constr not interesting : %s \n", conName);
                    }
                    continue;
                }
                hkpEntity * otherEntity = ci->getOtherEntity(entity);
                if (otherEntity->isFixed())
                {
                    newTouchedConstraints.pushBack(ci->m_constraint);
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched constraint : %s \n", conName);
                    }
                }
                else if (ENTITY_STATE(otherEntity) != HK_TOI_ENTITY_STATE_ACTIVE)
                {
                    newTouchedConstraints.pushBack(ci->m_constraint);
                    if (0)
                    {
                        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched constraint : %s \n", conName);
                    }
                    if (ENTITY_STATE(otherEntity) < HK_TOI_ENTITY_STATE_TOUCHED)
                    {
                        newTouchedEntities.pushBack(otherEntity);
                        hkLs_updateTransformIfNeeded(otherEntity, time, entityFlags);
                        if (0)
                        {
                            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.newcon", "#      sub.toi.newcon  new touched entity     : %s \n", HK_NULL);
                        }
#line 2401
                        HK_ASSERT(0x693ab4aa, ENTITY_STATE(otherEntity) == HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED);
                        ENTITY_STATE(otherEntity) = HK_TOI_ENTITY_STATE_TOUCHED;
                    }
                }
            }
            hkAlgorithm::quickSort(newTouchedConstraints.begin() + oldNumCons, newTouchedConstraints.getSize() - oldNumCons, less_ConstraintPtr);
            hkAlgorithm::quickSort(newTouchedEntities.begin() + oldNumEnts, newTouchedEntities.getSize() - oldNumEnts, less_EntityPtr);
        }
    }
}

static void hkLs_toiActivateConstraintsLinkingToFixedAndKeyframedEntities(
    hkArray<hkpConstraintSchemaInfo> & constraintStatus,
    int & firstNonActiveConstraintStatus,
    int numOfConstraintsToCheckAtTheEndOfTheList)
{
#line 2419
    HK_ASSERT(0xf0ff0056, firstNonActiveConstraintStatus <= constraintStatus.getSize() - numOfConstraintsToCheckAtTheEndOfTheList);
    for (int i = constraintStatus.getSize() - numOfConstraintsToCheckAtTheEndOfTheList; i < constraintStatus.getSize(); ++i)
    {
        hkpEntity * const * e = constraintStatus[i].m_constraint->getInternal()->m_entities;
        if (e[0]->isFixedOrKeyframed() || e[1]->isFixedOrKeyframed())
        {
            hkAlgorithm::swap(constraintStatus[firstNonActiveConstraintStatus++], constraintStatus[i]);
        }
    }
}

static void hkLs_toiActivateConstraintsLinkingActivatedEntities(
    hkArray<hkpConstraintSchemaInfo> & constraintStatus,
    int & firstNonActiveConstraintStatus,
    hkFixedArray<unsigned char> & entityFlags)
{
    for (int i = firstNonActiveConstraintStatus; i < constraintStatus.getSize(); ++i)
    {
        hkpEntity * const * e = constraintStatus[i].m_constraint->getInternal()->m_entities;
        if (ENTITY_STATE(e[0]) == HK_TOI_ENTITY_STATE_ACTIVE && ENTITY_STATE(e[1]) == HK_TOI_ENTITY_STATE_ACTIVE)
        {
            int oldIdx = firstNonActiveConstraintStatus++;
            hkAlgorithm::swap(constraintStatus[oldIdx], constraintStatus[i]);
        }
    }
}

static void hkLs_toiResetVelocityAccumulatorsForEntities(
    hkpConstraintSolverResources & solverRes,
    hkArray<hkpEntity *> const & entities)
{
    for (int i = 0; i < entities.getSize(); ++i)
    {
        hkpEntity * entity = entities[i];
        hkVector4 savedSumAngularVel;
        {
            hkpVelocityAccumulator * acc = hkAddByteOffset(solverRes.m_accumulatorsBase, entity->m_solverData);
            hkpMotion * mot = entity->getMotion();
            acc->m_linearVel = mot->m_linearVelocity;
            hkpVelocityAccumulatorBackup * backup = reinterpret_cast<hkpVelocityAccumulatorBackup *>(
                reinterpret_cast<char *>(solverRes.m_accumulatorsBackupBase) + (entity->m_solverData / 128) * sizeof(hkpVelocityAccumulatorBackup));
            reinterpret_cast<__vector4 &>(savedSumAngularVel) = reinterpret_cast<__vector4 const &>(acc->getSumAngularVel());
            acc->getSumAngularVel() = backup->m_angularVel;
            acc->m_angularVel.setRotatedDir(acc->getCoreFromWorldMatrix(), mot->m_angularVelocity);
            acc->getSumAngularVel() = savedSumAngularVel;
        }
    }
}

static void hkLs_backstepAndFreezeEntireIsland(
    float time,
    hkpSimulationIsland * island,
    hkFixedArray<unsigned char> & entityFlags,
    hkArray<hkpEntity *> & activeEntities)
{
    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        hkpRigidBody & body = *static_cast<hkpRigidBody *>(island->m_entities[i]);
        hkMotionState & motionState = body.getRigidMotion()->m_motionState;
#line 2487
        HK_ASSERT2(0xf0ff009d, !hkMath::equal( time, motionState.getSweptTransform().getBaseTime() + 1.0f / motionState.getSweptTransform().getInvDeltaTime() ), "Internal: Optimization note: Backstepping for this entity might alrady have been performed.");
        hkSweptTransformUtil::backStepMotionState(time, motionState);
        if (entityFlags[i] != HK_TOI_ENTITY_STATE_ACTIVE)
        {
#line 2493
            HK_ASSERT(0xf0ff005a, activeEntities.indexOf(&body) < 0);
            activeEntities.pushBack(&body);
            entityFlags[i] = HK_TOI_ENTITY_STATE_ACTIVE;
        }
#line 2498
        HK_ASSERT(0xf0ff005b, activeEntities.indexOf(&body) >= 0);
        motionState.getSweptTransform().m_centerOfMass0 = motionState.getSweptTransform().m_centerOfMass1;
        motionState.getSweptTransform().m_rotation0 = motionState.getSweptTransform().m_rotation1;
        motionState.getSweptTransform().m_centerOfMass0(3) = time;
        motionState.getSweptTransform().m_centerOfMass1(3) = 1.0f / (island->m_world->getCurrentPsiTime() - time);
    }
}

static void hkLs_restoreTransformOnBodiesWithUpdatedTransform(
    hkpSimulationIsland * island,
    hkFixedArray<unsigned char> & entityFlags,
    hkpConstraintSolverResources & solverRes)
{
    if (island->m_entities.getSize())
    {
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub-upd", "#    updating transforms\r\n");
        }
    }
    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        int state = entityFlags[i];
        if (state == HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED || state == HK_TOI_ENTITY_STATE_TOUCHED)
        {
            hkpEntity * body = island->m_entities[i];
            hkMotionState & ms = static_cast<hkpRigidBody *>(body)->getRigidMotion()->m_motionState;
            hkSweptTransformUtil::calcTransAtT1(ms.getSweptTransform(), ms.getTransform());
        }
        if (state == HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED || state == HK_TOI_ENTITY_STATE_TOUCHED)
        {
            hkpEntity * entity = island->m_entities[i];
            hkpVelocityAccumulatorBackup * backup = reinterpret_cast<hkpVelocityAccumulatorBackup *>(
                reinterpret_cast<char *>(solverRes.m_accumulatorsBackupBase) + (entity->m_solverData / 128) * sizeof(hkpVelocityAccumulatorBackup));
            hkpVelocityAccumulator * acc = hkAddByteOffset(solverRes.m_accumulatorsBase, entity->m_solverData);
            acc->getSumAngularVel() = backup->m_angularVel;
            hkpMotion * mot = entity->getMotion();
            mot->m_linearVelocity = acc->m_linearVel;
            mot->m_angularVelocity._setRotatedInverseDir(acc->getCoreFromWorldMatrix(), acc->m_angularVel);
        }
    }
}

static hkBool hkLs_toiCheckFinalValidityOfCriticalConstraints(
    hkpConstraintSolverResources & solverRes,
    hkArray<hkpConstraintSchemaInfo> const & constraintStatus,
    hkpProcessCollisionInput & input,
    hkArray<hkpToiResourceMgr::ConstraintViolationInfo> * violationsOut)
{
#line 2548
    HK_ASSERT(0xf0ff0057, constraintStatus.getSize());
    hkBool allOk = true;
    for (int i = 0; i < constraintStatus.getSize(); ++i)
    {
        hkpConstraintSchemaInfo const & status = constraintStatus[i];
        if (status.m_constraint->getPriority() != hkpConstraintInstance::PRIORITY_TOI_FORCED)
        {
            continue;
        }
        {
            float velocities[256];
            int numVelocities = hkSolveGetToiViolatingConstraintVelocity(*solverRes.m_solverInfo, status.m_schema, solverRes.m_accumulatorsBase, 256, velocities);
            int violatingIdx = hkLs_areVelocitiesOk(solverRes.m_stepInfo->m_deltaTime, status, velocities, numVelocities, input);
            if (violatingIdx >= 0)
            {
                if (!violationsOut)
                {
                    return false;
                }
                allOk = false;
                hkpToiResourceMgr::ConstraintViolationInfo & info = violationsOut->expandOne();
                info.m_constraint = status.m_constraint;
                if (status.m_constraint->getData()->getType() == 11)
                {
                    hkpSimpleContactConstraintData const * data = static_cast<hkpSimpleContactConstraintData const *>(status.m_constraint->getData());
                    info.m_contactPoint = data->m_atom->getContactPoints() + violatingIdx;
                    info.m_contactPointProperties = data->m_atom->getContactPointPropertiesStream(violatingIdx)->asProperties();
                }
                else
                {
                    info.m_contactPoint = HK_NULL;
                    info.m_contactPointProperties = HK_NULL;
                }
            }
        }
    }
    return allOk;
}

static hkResult hkLs_localizedSolveToi(
    hkpToiResources const & resources,
    hkpConstraintSolverResources & solverRes,
    hkpToiEvent & event,
    hkpToiResourceMgr & toiResourceMgr,
    hkpWorld * world,
    hkArray<hkpEntity *> & activeEntities,
    hkFixedArray<unsigned char> & entityFlags,
    float extraSeparatingVelocity)
{
#line 2621
    HK_ASSERT(0xf0ff0058, !activeEntities.getSize());
    hkInplaceArray<hkpConstraintSchemaInfo, 64> constraintStatus;
    int firstNonActiveConstraintStatus = 0;
    hkpSimulationIsland * island = !event.m_entities[0]->isFixed() ? event.m_entities[0]->getSimulationIsland() : event.m_entities[1]->getSimulationIsland();
    hkLocalArray<hkpEntity *> touchedEntities(island->m_entities.getSize());

    if (!event.m_entities[0]->isFixed())
    {
        touchedEntities.pushBackUnchecked(reinterpret_cast<hkpEntity * const &>(event.m_entities[0]));
        hkLs_updateTransform(event.m_entities[0], event.m_time);
        ENTITY_STATE(event.m_entities[0]) = HK_TOI_ENTITY_STATE_TOUCHED;
    }
    if (!event.m_entities[1]->isFixed())
    {
        touchedEntities.pushBackUnchecked(reinterpret_cast<hkpEntity * const &>(event.m_entities[1]));
        hkLs_updateTransform(event.m_entities[1], event.m_time);
        ENTITY_STATE(event.m_entities[1]) = HK_TOI_ENTITY_STATE_TOUCHED;
    }

    hkInplaceArray<hkpEntity *, 64> toBeActivated;
    event.m_contactMgr->confirmToi(event, extraSeparatingVelocity, toBeActivated);
    if (toBeActivated.getSize() == 0)
    {
        if (!event.m_entities[0]->isFixed())
        {
            hkpRigidBody * rb = event.m_entities[0];
            hkMotionState & ms = rb->getRigidMotion()->m_motionState;
            hkSweptTransformUtil::calcTransAtT1(ms.getSweptTransform(), ms.getTransform());
        }
        if (!event.m_entities[1]->isFixed())
        {
            hkpRigidBody * rigidBody = event.m_entities[1];
            hkMotionState & ms = rigidBody->getRigidMotion()->m_motionState;
            hkSweptTransformUtil::calcTransAtT1(ms.getSweptTransform(), ms.getTransform());
        }
        return HK_FAILURE;
    }

    hkpEntity * entities[2];
    entities[0] = toBeActivated[0];
    entities[1] = (toBeActivated.getSize() > 1) ? toBeActivated[1] : HK_NULL;
    ENTITY_STATE(entities[0]) = HK_TOI_ENTITY_STATE_PENDING_FLAG | HK_TOI_ENTITY_STATE_TOUCHED;
    if (entities[1])
    {
        ENTITY_STATE(entities[1]) = HK_TOI_ENTITY_STATE_PENDING_FLAG | HK_TOI_ENTITY_STATE_TOUCHED;
    }

    if (0)
    {
        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.scr", "#    SCR\t%2.7f: %-6s %-6s \n\n", event.m_time, event.m_entities[0]->getName(), event.m_entities[1]->getName());
    }

    hkSolveUpload();
    hkpConstraintSolverSetup::internalAddAccumulators(solverRes, &touchedEntities[0], touchedEntities.getSize());
    hkBool toBeActivatedArrayIsAlreadyPreSet = true;
#line 2706
    HK_ASSERT(0xad000019, toBeActivated.getSize());
    hkInplaceArray<hkpEntity *, 64> newEntities;
    hkInplaceArray<hkpConstraintInstance *, 64> newTouchedConstraintList;

    for (int iter = resources.m_numToiSolverIterations; iter > 0; --iter)
    {
#line 2721
        HK_ASSERT(0xad000004, touchedEntities.getSize() || firstNonActiveConstraintStatus == constraintStatus.getSize());
        do
        {
            newTouchedConstraintList.clear();
            newEntities.clear();
            int oldFirstNonActive = firstNonActiveConstraintStatus;
            if (!toBeActivatedArrayIsAlreadyPreSet)
            {
                if (firstNonActiveConstraintStatus < constraintStatus.getSize())
                {
                    toBeActivated.clear();
                    hkLs_toiCheckValidityOfConstraints(
                        solverRes,
                        *world->m_collisionInput,
                        constraintStatus,
                        oldFirstNonActive,
                        static_cast<hkpConstraintInstance::ConstraintPriority>(resources.m_minPriorityToProcess),
                        entityFlags,
                        touchedEntities,
                        toBeActivated);
                    if (toBeActivated.getSize() == 0)
                    {
                        break;
                    }
                }
                else
                {
                    break;
                }
            }
#line 2753
            HK_ASSERT(0x01234442, !toBeActivatedArrayIsAlreadyPreSet || (toBeActivated.getSize() && touchedEntities.getSize() && !activeEntities.getSize()));
            hkLs_toiActivateEntitiesAndCheckConstraints(
                *world->getCollisionInputRw(),
                static_cast<hkpConstraintInstance::ConstraintPriority>(resources.m_minPriorityToProcess),
                event.m_time,
                toBeActivated,
                entityFlags,
                newEntities,
                newTouchedConstraintList);
            toBeActivatedArrayIsAlreadyPreSet = false;

            if (!hkpConstraintSolverSetup::internalIsMemoryOkForNewAccumulators(solverRes, newEntities.begin(), newEntities.getSize()) ||
                !hkpConstraintSolverSetup::internalIsMemoryOkForNewJacobianSchemas(solverRes, newTouchedConstraintList.begin(), newTouchedConstraintList.getSize()) ||
                resources.m_maxNumConstraints < constraintStatus.getSize() + newTouchedConstraintList.getSize() ||
                resources.m_maxNumEntities < activeEntities.getSize() + touchedEntities.getSize() + newEntities.getSize() ||
                resources.m_maxNumActiveEntities < activeEntities.getSize() + toBeActivated.getSize())
            {
                if (0)
                {
                    hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub-nomem", "#    NO MEMORY\r\n");
                }
                for (int i = 0; i < toBeActivated.getSize(); ++i)
                {
                    ENTITY_STATE(toBeActivated[i]) = HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED;
                }
                for (int i = 0; i < newEntities.getSize(); ++i)
                {
                    ENTITY_STATE(newEntities[i]) = HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED;
                }
                hkpToiResourceMgrResponse response = toiResourceMgr.resourcesDepleted();
                if (response == HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP)
                {
                    hkLs_backstepAndFreezeEntireIsland(event.m_time, island, entityFlags, activeEntities);
                    for (int i = 0; i < activeEntities.getSize(); ++i)
                    {
                        hkpWorldAgentUtil::invalidateTim(activeEntities[i], *world->m_collisionInput);
                    }
                    activeEntities.clear();
                    return HK_SUCCESS;
                }
                break;
            }
            else
            {
                if (0)
                {
                    for (int i = 0; i < toBeActivated.getSize(); ++i)
                    {
                        if (0)
                        {
                            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub-act", "#    act ent:%s\n", toBeActivated[i]->getName());
                        }
                    }
                }

                hkpConstraintSolverSetup::internalAddAccumulators(solverRes, newEntities.begin(), newEntities.getSize());
                hkpConstraintSolverSetup::internalAddJacobianSchemas(solverRes, newTouchedConstraintList.begin(), newTouchedConstraintList.getSize(), constraintStatus);
                firstNonActiveConstraintStatus = oldFirstNonActive;

                for (int i = 0; i < touchedEntities.getSize(); ++i)
                {
#line 2824
                    HK_ASSERT(0xf0ff0509, !(ENTITY_STATE(touchedEntities[i]) & HK_TOI_ENTITY_STATE_PENDING_FLAG));
                    if (ENTITY_STATE(touchedEntities[i]) == HK_TOI_ENTITY_STATE_ACTIVE)
                    {
                        touchedEntities.removeAt(i--);
                    }
                }
                activeEntities.insertAt(activeEntities.getSize(), toBeActivated.begin(), toBeActivated.getSize());
                touchedEntities.reserve(touchedEntities.getSize() + newEntities.getSize());
                for (int i = 0; i < newEntities.getSize(); ++i)
                {
                    if (static_cast<hkpRigidBody *>(newEntities[i])->getMotionType() != hkpMotion::MOTION_KEYFRAMED)
                    {
                        touchedEntities.pushBackUnchecked(newEntities[i]);
                    }
                }
                hkLs_toiActivateConstraintsLinkingToFixedAndKeyframedEntities(constraintStatus, firstNonActiveConstraintStatus, newTouchedConstraintList.getSize());
                hkLs_toiActivateConstraintsLinkingActivatedEntities(constraintStatus, firstNonActiveConstraintStatus, entityFlags);
                hkpConstraintSolverSetup::subSolve(solverRes, hkpConstraintSolverSetup::SOLVER_MODE_INCREMENTAL);
                if (0)
                {
                    hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.inc", "#      sub.toi.inc   %d\n", static_cast<int>(solverRes.m_elemTempEnd - solverRes.m_elemTempBase));
                }
            }
            if (!newTouchedConstraintList.getSize() && !newEntities.getSize())
            {
                break;
            }
        } while (true);

        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.fulsol", "#      sub.toi.fulsol--- c:%-2d ae:%-2d te:%-2d \n", constraintStatus.getSize(), activeEntities.getSize(), touchedEntities.getSize());
        }
        hkpConstraintSolverSetup::subSolve(solverRes, hkpConstraintSolverSetup::SOLVER_MODE_FULL);
    }

    if (solverRes.m_jacobiansBase != solverRes.m_jacobiansEnd)
    {
        hkLs_toiResetVelocityAccumulatorsForEntities(solverRes, touchedEntities);
        hkBool constraintsOk = hkLs_toiCheckFinalValidityOfCriticalConstraints(solverRes, constraintStatus, *world->m_collisionInput, HK_NULL);
        if (!constraintsOk)
        {
            int microSteps = resources.m_numToiSolverMicrosteps;
            while (!constraintsOk && --microSteps >= 0)
            {
                hkSolveStepJacobians(*solverRes.m_solverInfo, solverRes.m_jacobiansBase, solverRes.m_accumulatorsBase, solverRes.m_elemTempBase);
                hkLs_toiResetVelocityAccumulatorsForEntities(solverRes, touchedEntities);
                constraintsOk = hkLs_toiCheckFinalValidityOfCriticalConstraints(solverRes, constraintStatus, *world->m_collisionInput, HK_NULL);
            }
        }
        if (!constraintsOk)
        {
            hkInplaceArray<hkpToiResourceMgr::ConstraintViolationInfo, 32> violationInfo;
            hkLs_toiCheckFinalValidityOfCriticalConstraints(solverRes, constraintStatus, *world->m_collisionInput, &violationInfo);
            hkpToiResourceMgrResponse response = toiResourceMgr.cannotSolve(violationInfo);
            if (response == HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP)
            {
                hkLs_backstepAndFreezeEntireIsland(event.m_time, island, entityFlags, activeEntities);
                for (int i = 0; i < activeEntities.getSize(); ++i)
                {
                    hkpWorldAgentUtil::invalidateTim(activeEntities[i], *world->m_collisionInput);
                }
                activeEntities.clear();
                return HK_SUCCESS;
            }
#line 2928
            HK_ASSERT2(0xf0325478, response == HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE, "hkpToiResourceMgr::cannotSolve should only return HK_TOI_LISTENER_RESPONSE_CONTINUE or HK_TOI_LISTENER_RESPONSE_BACKSTEP ");
        }
    }

    if (0)
    {
        hkStringBuf activeBuf;
        for (int i = 0; i < activeEntities.getSize(); ++i)
        {
            activeBuf += static_cast<char const *>(HK_NULL);
            activeBuf += " ";
        }
        hkStringBuf teBuf;
        for (int i = 0; i < touchedEntities.getSize(); ++i)
        {
            teBuf += static_cast<char const *>(HK_NULL);
            teBuf += " ";
        }
        hkStringBuf acBuf;
        for (int i = 0; i < firstNonActiveConstraintStatus; ++i)
        {
            hkpConstraintInstance * c = constraintStatus[i].m_constraint;
            acBuf += static_cast<char const *>(HK_NULL);
            acBuf += "-";
            acBuf += static_cast<char const *>(HK_NULL);
            acBuf += (c->getPriority() == hkpConstraintInstance::PRIORITY_TOI_FORCED) ? "F" :
                     (hkpConstraintInstance::PRIORITY_TOI_HIGHER) ? "h" :
                     (c->getPriority() == hkpConstraintInstance::PRIORITY_TOI) ? "t" :
                     (c->getPriority() == hkpConstraintInstance::PRIORITY_PSI) ? "p" : "!";
            acBuf += " ";
        }
        hkStringBuf tcBuf;
        for (int i = firstNonActiveConstraintStatus; i < constraintStatus.getSize(); ++i)
        {
            hkpConstraintInstance * c = constraintStatus[i].m_constraint;
            tcBuf += static_cast<char const *>(HK_NULL);
            tcBuf += "-";
            tcBuf += static_cast<char const *>(HK_NULL);
            tcBuf += (c->getPriority() == hkpConstraintInstance::PRIORITY_TOI_FORCED) ? "F" :
                     (hkpConstraintInstance::PRIORITY_TOI_HIGHER) ? "h" :
                     (c->getPriority() == hkpConstraintInstance::PRIORITY_TOI) ? "t" :
                     (c->getPriority() == hkpConstraintInstance::PRIORITY_PSI) ? "p" : "!";
            tcBuf += " ";
        }
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.summary", "#      sub.toi.summary  active  : %s \n", activeBuf.cString());
        }
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.summary", "#      sub.toi.summary  touched : %s \n", teBuf.cString());
        }
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.summary", "#      sub.toi.summary  actConst: %s \n", acBuf.cString());
        }
        if (0)
        {
            hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.toi.summary", "#      sub.toi.summary  touConst: %s \n", tcBuf.cString());
        }
    }

    if (activeEntities.getSize() == 0)
    {
        activeEntities.insertAt(0, entities[0]);
        ENTITY_STATE(activeEntities[0]) = HK_TOI_ENTITY_STATE_ACTIVE;
        if (entities[1])
        {
            activeEntities.insertAt(1, entities[1]);
            ENTITY_STATE(activeEntities[1]) = HK_TOI_ENTITY_STATE_ACTIVE;
        }
    }

    for (int i = 0; i < activeEntities.getSize(); ++i)
    {
        hkpEntity * e = activeEntities[i];
        hkMotionState & ms = e->getMotion()->m_motionState;
        hkSweptTransformUtil::backStepMotionState(event.m_time, ms);
    }
    hkpConstraintSolverSetup::oneStepIntegrate(*solverRes.m_solverInfo, *solverRes.m_stepInfo, solverRes.m_accumulatorsBase, activeEntities.begin(), activeEntities.getSize());
    hkLs_restoreTransformOnBodiesWithUpdatedTransform(island, entityFlags, solverRes);
    for (int i = 0; i < activeEntities.getSize(); ++i)
    {
        hkpWorldAgentUtil::invalidateTim(activeEntities[i], *world->m_collisionInput);
    }
    if (0)
    {
        hkSingleton<hkTraceStream>::getInstance().dontPrintf("sub.end", "#    ---- \n");
    }
    return HK_SUCCESS;
}

void hkpContinuousSimulation::handleSimpleToi(hkpWorld * world, hkpToiEvent & event, float maxDeltaTime, float extraSeparatingVelocity)
{
    HK_MONITOR_TIMER("TtSimpleTOI");
    m_world->lockCriticalOperations();
    {
        hkInplaceArray<hkpEntity *, 2> toBeActivated;
        event.m_contactMgr->confirmToi(event, extraSeparatingVelocity, toBeActivated);

        hkInplaceArray<hkpEntity *, 2> entitiesToRecollide;
        for (int i = 0; i < 2; ++i)
        {
            hkpEntity * entity = event.m_entities[i];
            if (entity->getCollidable()->getQualityType() == 3)
            {
                hkMotionState & ms = entity->getMotion()->m_motionState;
                hkSweptTransformUtil::freezeMotionState(event.m_time, ms);
                hkpWorldAgentUtil::invalidateTim(entity, *world->getCollisionInput());
                for (int j = m_toiEvents.getSize() - 1; j >= 0; --j)
                {
                    hkpToiEvent & ev = m_toiEvents[j];
                    if (ev.m_entities[0] == entity || ev.m_entities[1] == entity)
                    {
                        fireToiEventRemoved(ev);
                        m_toiEvents.removeAt(j);
                    }
                }
                entitiesToRecollide.pushBackUnchecked(entity);
            }
        }
#line 1623
        HK_ASSERT2(0xad810212, entitiesToRecollide.getSize(), "A simple Toi reported, but no entity of quality type HK_COLLIDABLE_QUALITY_DEBRIS_SIMPLE_TOI found.");
        fireToiEventRemoved(event);
        if (entitiesToRecollide.getSize() != 0)
        {
            collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(entitiesToRecollide.begin(), entitiesToRecollide.getSize(), *world->getCollisionInput(), m_toiEntities);
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("Et");
}

void hkpContinuousSimulation::simulateToi(hkpWorld * world, hkpToiEvent & event, float maxDeltaTime, float extraSeparatingVelocity)
{
    createSolverDebugOstream();
#line 1654
    HK_ASSERT2(0xadf257fe, (event.m_entities[0]->getSimulationIsland()->m_isInActiveIslandsArray || event.m_entities[0]->isFixed()) && (event.m_entities[1]->getSimulationIsland()->m_isInActiveIslandsArray || event.m_entities[1]->isFixed()), "This function may cause unpredicted behavior when executed for inactive entities.");
    hkpToiResources resources;
    if (m_toiResourceMgr->beginToiAndSetupResources(event, m_toiEvents, resources) == TOI_RESPONSE_STOP)
    {
        return;
    }

    m_world->lockCriticalOperations();
    hkInplaceArray<hkpEntity *, 64> activeEntities;
    {
        hkStepInfo stepInfo;
        hkpSolverInfo solverInfo;
        hkpConstraintQueryIn constraintQueryIn;
        hkLs_buildStepInfos(world, event, maxDeltaTime, stepInfo, solverInfo, constraintQueryIn);
        hkpConstraintSolverResources solverResources;
        hkpConstraintSolverSetup::initializeSolverState(stepInfo, solverInfo, constraintQueryIn, resources.m_scratchpad, resources.m_scratchpadSize, solverResources);

        {
            HK_MONITOR_TIMER_LIST("LtTOI", "StSolveToi");
            if (0)
            {
                hkSingleton<hkTraceStream>::getInstance().dontPrintf("Toi.sim", "#  TOI %2.7f: %-6s %-6s \n", event.m_time, HK_NULL, HK_NULL);
            }
            hkpSimulationIsland * island = !event.m_entities[0]->isFixed() ? event.m_entities[0]->getSimulationIsland() : event.m_entities[1]->getSimulationIsland();
            int numActive = island->m_entities.getSize();
            hkLocalBuffer<unsigned char> entityState(numActive, HK_NULL);
            hkString::memSet(entityState.begin(), 0, numActive);

            hkResult result = hkLs_localizedSolveToi(resources, solverResources, event, *m_toiResourceMgr, world, activeEntities, entityState, extraSeparatingVelocity);
            hkpConstraintSolverSetup::shutdownSolver(solverResources);
            fireToiEventRemoved(event);
            if (result == HK_SUCCESS)
            {
                deleteToiEventsForActiveEntitiesInIsland(island, entityState, m_toiEvents);
                hkReferencedObject::addReferences(activeEntities.begin(), activeEntities.getSize(), sizeof(hkpEntity *));
            }
            else
            {
                activeEntities.clear();
            }
        }
    }

    m_toiResourceMgr->endToiAndFreeResources(event, m_toiEvents, resources);
    HK_MONITOR_TIMER("StPendingOperations");
    HK_MONITOR_TIMER("StCollide");
    if (activeEntities.getSize() != 0)
    {
#line 1728
        HK_ASSERT(0xf0342332, event.m_time == world->m_collisionInput->m_stepInfo.m_startTime);
        for (int i = activeEntities.getSize() - 1; i >= 0; --i)
        {
            hkpEntity * entity = activeEntities[i];
            if (!entity->getWorld())
            {
                activeEntities.removeAt(i);
                entity->removeReference();
            }
        }
        collideEntitiesOfOneIslandContinuous_toiOnly(activeEntities.begin(), activeEntities.getSize(), world, *world->getCollisionInput(), m_toiEntities);
        hkReferencedObject::removeReferences(activeEntities.begin(), activeEntities.getSize(), sizeof(hkpEntity *));
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("lt");
    flushSolverDebugOstream();
}
