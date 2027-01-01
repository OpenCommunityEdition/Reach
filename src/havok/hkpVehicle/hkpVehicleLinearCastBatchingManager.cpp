#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok/hkpVehicle/hkpVehicleLinearCastBatchingManager.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleLinearCastWheelCollide.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkMath.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Manager\\LinearCastBatchingManager\\hkpVehicleLinearCastBatchingManager.cpp"

#define HK_NEXT_MULTIPLE_OF(ALIGN, SIZE) (((SIZE) + ((ALIGN) - 1)) & (~((ALIGN) - 1)))

int hkpVehicleLinearCastBatchingManager::getTotalNumCommands() const
{
    int totalNumCommands = 0;
    for (int i = 0; i < m_registeredVehicles.getSize(); ++i)
    {
#line 24
        HK_ASSERT2(0x244fea6b, m_registeredVehicles[i]->m_wheelCollide->getType() == hkpVehicleWheelCollide::LINEAR_CAST_WHEEL_COLLIDE, "This manager can only handle vehicles with linear cast wheel collide components.");
        hkpVehicleLinearCastWheelCollide * wheelCollide = static_cast<hkpVehicleLinearCastWheelCollide *>(m_registeredVehicles[i]->m_wheelCollide);
        totalNumCommands += wheelCollide->getTotalNumCommands();
    }
    return totalNumCommands;
}

int hkpVehicleLinearCastBatchingManager::getBufferSize(int numJobs)
{
    int totalNumCommands = getTotalNumCommands();
    int collidablesBufferSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpCollidable));
    int commandBufferSize = HK_NEXT_MULTIPLE_OF(16, totalNumCommands * sizeof(hkpPairLinearCastCommand));
    int sizeOfResults = HK_NEXT_MULTIPLE_OF(16, totalNumCommands * sizeof(hkpRootCdPoint));
    int headersSize = HK_NEXT_MULTIPLE_OF(16, numJobs * sizeof(hkpCollisionQueryJobHeader));
    int bufferSize = collidablesBufferSize + commandBufferSize + sizeOfResults + headersSize;
    return bufferSize;
}

void hkpVehicleLinearCastBatchingManager::getLinearCastBatchFromBuffer(void * buffer, int numJobs, LinearCastBatch & batchOut)
{
    int totalNumCommands = getTotalNumCommands();
    int collidableSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpCollidable));
    int commandSize = HK_NEXT_MULTIPLE_OF(16, totalNumCommands * sizeof(hkpPairLinearCastCommand));
    int sizeOfResults = HK_NEXT_MULTIPLE_OF(16, totalNumCommands * sizeof(hkpRootCdPoint));
    batchOut.m_collidables = static_cast<hkpCollidable *>(buffer);
    buffer = hkAddByteOffset(buffer, collidableSize);
    batchOut.m_commands = static_cast<hkpPairLinearCastCommand *>(buffer);
    buffer = hkAddByteOffset(buffer, commandSize);
    batchOut.m_results = static_cast<hkpRootCdPoint *>(buffer);
    buffer = hkAddByteOffset(buffer, sizeOfResults);
    batchOut.m_jobHeaders = static_cast<hkpCollisionQueryJobHeader *>(buffer);
}

int hkpVehicleLinearCastBatchingManager::buildAndAddCastJobs(hkpWorld const * world, int filterSize, int numJobs,
    hkJobQueue * jobQueue, hkSemaphore * semaphore, void * buffer)
{
#line 69
    HK_ASSERT2(0x158fdfb3, numJobs > 0, "numJobs must be greater than zero.");
    HK_MONITOR_TIMER("TtBuildAndAddLinearCastJobs");

    world->markForRead();
    hkpCollisionFilter const * filter = world->getCollisionFilter();
    world->unmarkForRead();

    int numVehicles = m_registeredVehicles.getSize();
    LinearCastBatch batch;
    getLinearCastBatchFromBuffer(buffer, numJobs, batch);

    int totalCommands = 0;
    {
        hkpCollidable * collidablePtr;
        hkpPairLinearCastCommand * commandPtr;
        hkpRootCdPoint * pResults;
        HK_MONITOR_TIMER("TtBuildCommands");
        collidablePtr = batch.m_collidables;
        commandPtr = batch.m_commands;
        pResults = batch.m_results;
        for (int i = 0; i < numVehicles; ++i)
        {
            hkpVehicleInstance * vehicle = m_registeredVehicles[i];
#line 95
            HK_ASSERT2(0x459abbe2, vehicle->m_wheelCollide->getType() == hkpVehicleWheelCollide::LINEAR_CAST_WHEEL_COLLIDE, "Vehicle has an incompatible WheelCollide object for this manager.");
            hkpVehicleLinearCastWheelCollide * wheelCollide = static_cast<hkpVehicleLinearCastWheelCollide *>(vehicle->m_wheelCollide);
            int numCommands = wheelCollide->buildLinearCastCommands(vehicle, filter, collidablePtr, commandPtr, pResults);
            totalCommands += numCommands;
            collidablePtr += vehicle->getNumWheels();
            commandPtr += numCommands;
            pResults += numCommands;
        }
    }
    HK_MONITOR_TIMER("Et");

    numJobs = hkMath::min2(numJobs, totalCommands);
    int commandsPerJob = totalCommands / numJobs;
#line 115
    HK_ASSERT2(0x4feabbef, commandsPerJob, "Commands assigned per job must be greater than zero.");
    {
        int modulo = totalCommands % numJobs;
        hkpPairLinearCastCommand * commandPtr = batch.m_commands;
        hkpCollisionQueryJobHeader * jobHeader = batch.m_jobHeaders;
        for (int i = 0; i < numJobs; ++i)
        {
            int jobNumCommands = commandsPerJob + (i < modulo ? 1 : 0);
            world->markForRead();
            {
                hkpPairLinearCastJob job(world->getCollisionInput(), jobHeader, commandPtr, jobNumCommands,
                    world->getCollisionFilter(), 0.0f, semaphore);
                world->unmarkForRead();
                job.setRunsOnSpuOrPpu();
                jobQueue->addJob(job, hkJobQueue::JOB_PRIORITY_LOW);
            }
            commandPtr += jobNumCommands;
            ++jobHeader;
        }
    }

    HK_MONITOR_TIMER("Et");
    return numJobs;
}

void hkpVehicleLinearCastBatchingManager::stepVehiclesUsingCastResults(hkStepInfo const & stepInfo, int numJobs, void * buffer)
{
    HK_MONITOR_TIMER("TtDoVehicles");

    int numVehicles = m_registeredVehicles.getSize();
    LinearCastBatch batch;
    getLinearCastBatchFromBuffer(buffer, numJobs, batch);
    hkpPairLinearCastCommand * commands = batch.m_commands;
    hkLocalArray<hkpVehicleWheelCollide::CollisionDetectionWheelOutput> wheelOutput(16);

    for (int i = 0; i < numVehicles; ++i)
    {
        hkpVehicleInstance * vehicle = m_registeredVehicles[i];
        int numWheels = vehicle->getNumWheels();
        wheelOutput.setSize(numWheels);
        hkpVehicleLinearCastWheelCollide * wheelCollide = static_cast<hkpVehicleLinearCastWheelCollide *>(vehicle->m_wheelCollide);
        for (hkUint8 j = 0; j < numWheels; ++j)
        {
            hkpRootCdPoint const * hit = wheelCollide->determineNearestHit(j, commands);
            if (hit)
            {
                wheelCollide->getCollisionOutputFromCastResult(vehicle, j, *hit, wheelOutput[j]);
            }
            else
            {
                wheelCollide->getCollisionOutputWithoutHit(vehicle, j, wheelOutput[j]);
            }
            wheelCollide->wheelCollideCallback(vehicle, j, wheelOutput[j]);
            int numCommands = wheelCollide->getNumCommands(j);
            commands += numCommands;
        }
        m_registeredVehicles[i]->stepVehicleUsingWheelCollideOutput(stepInfo, wheelOutput.begin());
    }

    HK_MONITOR_TIMER("Et");
}
