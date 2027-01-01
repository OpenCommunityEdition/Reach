/* ---------- headers */

#include "havok/hkpdynamics/hkpDefaultWorldMaintenanceMgr.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#define __FILE_HAVOK__ ".\\World\\Maintenance\\Default\\hkpDefaultWorldMaintenanceMgr.cpp"

/* ---------- public code */

hkpDefaultWorldMaintenanceMgr::hkpDefaultWorldMaintenanceMgr()
{
    m_minAllowedTime = 33.0f;
    m_maxAllowedTime = 63.0f;
}

void hkpDefaultWorldMaintenanceMgr::init(hkpWorld * world)
{
    world->m_simulation->setCurrentTime(m_minAllowedTime);
    world->m_simulation->setCurrentPsiTime(m_minAllowedTime);
}

void hkpDefaultWorldMaintenanceMgr::performMaintenance(hkpWorld * world, hkStepInfo & stepInfo)
{
    if (world) world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    HK_MONITOR_TIMER_LIST("LtMaintenance", "StSplit");
    hkpWorldOperationUtil::splitSimulationIslands(world);
    if (stepInfo.m_startTime >= m_maxAllowedTime)
    {
        HK_MONITOR_TIMER("StResetTime");
        resetWorldTime(world, stepInfo);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpDefaultWorldMaintenanceMgr::performMaintenanceNoSplit(hkpWorld * world, hkStepInfo & stepInfo)
{
    if (world) world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    HK_MONITOR_TIMER_LIST("LtMaintenance", "StResetTime");
    if (stepInfo.m_startTime >= m_maxAllowedTime)
    {
        resetWorldTime(world, stepInfo);
    }
    HK_MONITOR_TIMER("lt");
}

/* ---------- private code */

void hkpDefaultWorldMaintenanceMgr::resetWorldTime(hkpWorld * world, hkStepInfo & stepInfo)
{
    if (world) world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);

    float stepDuration = stepInfo.m_endTime - stepInfo.m_startTime;
    hkStepInfo & newStepInfo = world->m_dynamicsStepInfo.m_stepInfo;
#line 57
    HK_ASSERT(0x0caa5e0d, newStepInfo.m_startTime == world->m_simulation->getCurrentPsiTime());
    newStepInfo.m_startTime = m_minAllowedTime;
    newStepInfo.m_endTime = m_minAllowedTime + stepDuration;
    newStepInfo.m_deltaTime = stepDuration;
    newStepInfo.m_invDeltaTime = 1.0f / stepDuration;

    float timeOffset = newStepInfo.m_startTime - stepInfo.m_startTime;
    world->m_simulation->setCurrentTime(world->m_simulation->getCurrentTime() + timeOffset);
    world->m_simulation->setCurrentPsiTime(newStepInfo.m_startTime);
    if (world->m_simulation->getSimulateUntilTime() != -1.0f)
    {
        world->m_simulation->setSimulateUntilTime(world->m_simulation->getSimulateUntilTime() + timeOffset);
    }

    hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
    for (int i = 0; i < islands.getSize(); ++i)
    {
        hkpSimulationIsland * island = islands[i];
        for (int j = 0; j < island->m_entities.getSize(); ++j)
        {
            hkpRigidBody * body = static_cast<hkpRigidBody *>(island->m_entities[j]);
            hkMotionState * motionState = body->getRigidMotion()->getMotionState();
            motionState->getSweptTransform().m_centerOfMass0(3) += timeOffset;
        }
        hkpWorldAgentUtil::warpTime(island, stepInfo.m_endTime, newStepInfo.m_endTime, *world->m_collisionInput);
    }
    world->m_simulation->warpTime(timeOffset);
    stepInfo = newStepInfo;
    world->m_collisionInput->m_stepInfo = newStepInfo;
}
