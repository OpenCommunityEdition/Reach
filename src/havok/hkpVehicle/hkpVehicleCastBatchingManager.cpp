/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleCastBatchingManager.h"
#include "havok\hkpVehicle\hkpVehicleInstance.h"
#include "havok\hkpcollide\hkpCollisionFilter.h"
#include "havok\hkpdynamics\hkpWorld.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkJobQueue.h"
#include "havok\hkbase\hkJobThreadPool.h"
#include "havok\hkbase\hkMonitorStream.h"
#include "havok\hkbase\hkWin32Semaphore.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Manager\\hkpVehicleCastBatchingManager.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpVehicleCastBatchingManager::addVehicle(hkpVehicleInstance * vehicle)
{
    hkpVehicleManager::addVehicle(vehicle);
    m_totalNumWheels = static_cast<hkUint16>(m_totalNumWheels + vehicle->getNumWheels());
}

void hkpVehicleCastBatchingManager::removeVehicle(hkpVehicleInstance * vehicle)
{
    hkpVehicleManager::removeVehicle(vehicle);
#line 30
    HK_ASSERT2(0xa299bca0, m_totalNumWheels >= vehicle->getNumWheels(), "Removing a vehicle would result in a negative wheel total.");
    m_totalNumWheels = static_cast<hkUint16>(m_totalNumWheels - vehicle->getNumWheels());
}

void hkpVehicleCastBatchingManager::updateBeforeCollisionDetection()
{
    int numVehicles = m_registeredVehicles.getSize();
    for (int i = 0; i < numVehicles; ++i)
    {
        m_registeredVehicles[i]->updateBeforeCollisionDetection();
    }
}

void hkpVehicleCastBatchingManager::stepVehiclesSynchronously(hkpWorld * world, hkJobThreadPool * threadPool,
    hkJobQueue * jobQueue, int numJobs)
{
    HK_MONITOR_TIMER("TtDoVehiclesSynchronously");
    {
        updateBeforeCollisionDetection();

        int memSize = getBufferSize(numJobs);
        char * castBuffer = hkAllocateStack<char>(memSize, "Wheel casts");

        hkSemaphore * jobSemaphore = hkAlignedAllocate<hkSemaphore>(128, 1, 11);
        new (jobSemaphore) hkSemaphore(0, 1000);

        buildAndAddCastJobs(world, getStandardFilterSize(world), numJobs, jobQueue, jobSemaphore, castBuffer);

        world->lockReadOnly();
        threadPool->processAllJobs(jobQueue, HK_JOB_TYPE_ALL);
        jobQueue->processAllJobs();
        threadPool->waitForCompletion();
        jobSemaphore->acquire();
        world->unlockReadOnly();

        jobSemaphore->~hkSemaphore();
        hkAlignedDeallocate<hkSemaphore>(jobSemaphore);

        stepVehiclesUsingCastResults(world->m_dynamicsStepInfo.m_stepInfo, numJobs, castBuffer);
        hkDeallocateStack<char>(castBuffer);
    }
    HK_MONITOR_TIMER("Et");
}

int hkpVehicleCastBatchingManager::getStandardFilterSize(hkpWorld const * world)
{
#line 84
    HK_ASSERT2(0x87ba3f1f, world->getCollisionFilter(), "World has no collision filter.");
    if (world->getCollisionFilter()->m_type == hkpCollisionFilter::HK_FILTER_GROUP)
    {
        return 256;
    }
    else
    {
        return 0;
    }
}

/* ---------- private code */
