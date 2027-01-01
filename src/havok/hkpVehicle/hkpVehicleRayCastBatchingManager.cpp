/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleRayCastBatchingManager.h"
#include "havok/hkpVehicle/hkpVehicleRayCastWheelCollide.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMath.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Manager\\RayCastBatchingManager\\hkpVehicleRayCastBatchingManager.cpp"

#define HK_NEXT_MULTIPLE_OF(ALIGN, VALUE) (((VALUE) + ((ALIGN) - 1)) & (~((ALIGN) - 1)))

/* ---------- public code */

int hkpVehicleRayCastBatchingManager::getBufferSize(int numJobs)
{
    int commandsSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpShapeRayCastCommand));
    int outputBufferSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpWorldRayCastOutput));
    int numCommandsPerVehicleSize = HK_NEXT_MULTIPLE_OF(16, m_registeredVehicles.getSize() * sizeof(hkUint8));
    int headersSize = HK_NEXT_MULTIPLE_OF(16, numJobs * sizeof(hkpCollisionQueryJobHeader));
    int totalBufferSize = commandsSize + outputBufferSize + numCommandsPerVehicleSize + headersSize;
    return totalBufferSize;
}

void hkpVehicleRayCastBatchingManager::getRaycastBatchFromBuffer(void * buffer, int numJobs, RaycastBatch & batch)
{
    int commandsSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpShapeRayCastCommand));
    int outputBufferSize = HK_NEXT_MULTIPLE_OF(16, m_totalNumWheels * sizeof(hkpWorldRayCastOutput));
    int numCommandsPerVehicleSize = HK_NEXT_MULTIPLE_OF(16, m_registeredVehicles.getSize() * sizeof(hkUint8));

    void * ptr = buffer;
    batch.m_commands = static_cast<hkpShapeRayCastCommand *>(ptr);
    ptr = hkAddByteOffset(ptr, commandsSize);
    batch.m_results = static_cast<hkpWorldRayCastOutput *>(ptr);
    ptr = hkAddByteOffset(ptr, outputBufferSize);
    batch.m_numCommandsPerVehicle = static_cast<hkUint8 *>(ptr);
    ptr = hkAddByteOffset(ptr, numCommandsPerVehicleSize);
    batch.m_headers = static_cast<hkpCollisionQueryJobHeader *>(ptr);
}

int hkpVehicleRayCastBatchingManager::buildAndAddCastJobs(hkpWorld const * world, int filterSize, int numJobs,
    hkJobQueue * jobQueue, hkSemaphore * semaphore, void * buffer)
{
#line 54
    HK_ASSERT2(0x158fdfb3, numJobs > 0, "numJobs must be greater than zero.");

    HK_MONITOR_TIMER("TtBuildAndAddRaycastJobs");

    world->markForRead();
    hkpCollisionFilter const * filter = world->getCollisionFilter();
    world->unmarkForRead();

    int totalVehicles = m_registeredVehicles.getSize();
    RaycastBatch raycastBatch;
    getRaycastBatchFromBuffer(buffer, numJobs, raycastBatch);

    int totalCommands = 0;

    {
        HK_MONITOR_TIMER("TtBuildCommands");
        hkpShapeRayCastCommand * currentCommand = raycastBatch.m_commands;
        hkpWorldRayCastOutput * currentResult = raycastBatch.m_results;
        for (int i = 0; i < totalVehicles; i++)
        {
            hkpVehicleInstance * vehicle = m_registeredVehicles[i];
#line 79
            HK_ASSERT2(0x459abbe2, vehicle->m_wheelCollide->getType() == hkpVehicleWheelCollide::RAY_CAST_WHEEL_COLLIDE, "Vehicle has an incompatible WheelCollide object for this manager.");
            hkpVehicleRayCastWheelCollide * rayCastWheelCollide = static_cast<hkpVehicleRayCastWheelCollide *>(vehicle->m_wheelCollide);
            int numCommandsCreated = rayCastWheelCollide->buildRayCastCommands(vehicle, filter, filterSize, currentCommand, currentResult);
#line 83
            HK_ASSERT2(0x9abb42c0, numCommandsCreated < 256, "Too many commands created.");
            if (numCommandsCreated > 0)
            {
                raycastBatch.m_numCommandsPerVehicle[i] = static_cast<hkUint8>(numCommandsCreated);
                totalCommands += numCommandsCreated;
                currentCommand += numCommandsCreated;
                currentResult += numCommandsCreated;
            }
            else
            {
                raycastBatch.m_numCommandsPerVehicle[i] = 0;
            }
        }
        HK_MONITOR_TIMER("Et");
    }

    numJobs = hkMath::min2(numJobs, totalCommands);
    int commandsPerJob = totalCommands / numJobs;
#line 106
    HK_ASSERT2(0x4feabbef, commandsPerJob, "Commands assigned per job must be greater than zero.");

    {
        hkpShapeRayCastCommand * jobCommands = raycastBatch.m_commands;
        hkpCollisionQueryJobHeader * headers = raycastBatch.m_headers;
        int remainder = totalCommands % numJobs;
        for (int i = 0; i < numJobs; i++)
        {
            int numCommandsForThisJob = commandsPerJob + (i < remainder ? 1 : 0);
            world->markForRead();
            hkpShapeRayCastJob castJob(world->getCollisionInput(), headers, jobCommands, numCommandsForThisJob, semaphore,
                hkpShapeRayCastJob::MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK);
            world->unmarkForRead();
            castJob.setRunsOnSpuOrPpu();
            jobQueue->addJob(castJob, hkJobQueue::PRIORITY_LOW);
            jobCommands += numCommandsForThisJob;
            headers++;
        }
    }

    HK_MONITOR_TIMER("Et");
    return numJobs;
}

void hkpVehicleRayCastBatchingManager::stepVehiclesUsingCastResults(hkStepInfo const & stepInfo, int numJobs, void * buffer)
{
    HK_MONITOR_TIMER("TtDoVehicles");

    int totalVehicles = m_registeredVehicles.getSize();
    RaycastBatch raycastBatch;
    getRaycastBatchFromBuffer(buffer, numJobs, raycastBatch);

    hkpShapeRayCastCommand * command = raycastBatch.m_commands;
    hkLocalArray<hkpVehicleWheelCollide::CollisionDetectionWheelOutput> wheelOutput(16);

    for (int i = 0; i < totalVehicles; i++)
    {
        hkpVehicleInstance * vehicle = m_registeredVehicles[i];
        wheelOutput.setSize(vehicle->getNumWheels());
#line 161
        HK_ASSERT2(0x244fea6b, vehicle->m_wheelCollide->getType() == hkpVehicleWheelCollide::RAY_CAST_WHEEL_COLLIDE, "This manager can only handle vehicles with ray cast wheel collide components.");
        hkpVehicleRayCastWheelCollide * rayCastWheelCollide = static_cast<hkpVehicleRayCastWheelCollide *>(vehicle->m_wheelCollide);
        int numWheels = vehicle->getNumWheels();
        for (hkInt8 w = 0; w < numWheels; w++)
        {
            int vehicleHasResults = raycastBatch.m_numCommandsPerVehicle[i];
            if (vehicleHasResults && command->m_numResultsOut)
            {
                rayCastWheelCollide->getCollisionOutputFromCastResult(vehicle, w, *command->m_results, wheelOutput[w]);
            }
            else
            {
                rayCastWheelCollide->getCollisionOutputWithoutHit(vehicle, w, wheelOutput[w]);
            }
            rayCastWheelCollide->wheelCollideCallback(vehicle, w, wheelOutput[w]);
            if (vehicleHasResults)
            {
                command++;
            }
        }
        m_registeredVehicles[i]->stepVehicleUsingWheelCollideOutput(stepInfo, wheelOutput.begin());
    }

    HK_MONITOR_TIMER("Et");
}
