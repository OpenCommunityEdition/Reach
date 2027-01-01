#define HK_LIBRARY_BUILD
/* ---------- headers */

#include <xtl.h>

#include "havok/hkpdynamics/hkpCpuBroadPhaseJob.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpDynamicsJobQueueUtils.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpMultithreadedSimulation.h"
#include "havok/hkpdynamics/hkpContinuousSimulation.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void deleteTaskHeaderResources(hkpBuildJacobianTaskHeader * header);

/* ---------- globals */

/* ---------- public code */

unsigned int hkCriticalSection::atomicExchangeAdd(unsigned int * value, int increment)
{
    return static_cast<unsigned int>(InterlockedExchangeAdd(reinterpret_cast<volatile LONG *>(value), increment));
}

hkJobQueue::JobStatus hkpSingleThreadedJobsOnIsland::cpuBroadPhaseJob(
    hkpMtThreadStructure & tl,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & jobQueueEntry)
{
    hkpBroadPhaseJob & job = reinterpret_cast<hkpBroadPhaseJob &>(jobQueueEntry);
    hkpSimulationIsland * island = job.m_island;

    hkCheckDeterminismUtil::checkMt(0xf0000080, island->m_entities.getSize() ? island->m_entities[0]->getUid() : 0U);
    hkCheckDeterminismUtil::checkMt(0xf0000081, island->m_entities.getSize());
    hkCheckDeterminismUtil::checkMt(0xf0000082, island->m_entities.getSize());

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuBroadPhaseJob.cpp"
#line 76
    HK_ASSERT(0xf0323454, island->m_inIntegrateJob);
    island->m_inIntegrateJob = 0;

#line 79
    HK_ASSERT(0xf04321e3, job.m_taskHeader->m_numUnfinishedJobsForBroadphase == 0);
#pragma pop_macro("__FILE_HAVOK__")

    HK_MONITOR_TIMER("TtBroadphase");

    if (job.m_taskHeader->m_numBroadphaseJobs &&
        tl.m_world->m_wantDeactivation &&
        island->m_activeMark &&
        !island->m_isSparse)
    {
        hkpWorldOperationUtil::markIslandInactiveMt(tl.m_world, island);
    }

    signed char * solverExportDone = reinterpret_cast<signed char *>(&job.m_taskHeader->m_needsBroadphase);
    hkLocalArray<hkpBroadPhaseHandlePair> newPairs(tl.m_world->m_broadPhaseUpdateSize);
    hkLocalArray<hkpBroadPhaseHandlePair> delPairs(tl.m_world->m_broadPhaseUpdateSize);
    hkpBuildJacobianTaskHeader * taskHdr = job.m_taskHeader;

    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        island->m_entities[i]->markForRead();
    }

    tl.m_simulation->collideEntitiesBroadPhaseContinuousFindPairs(
        island->m_entities.begin(),
        island->m_entities.getSize(),
        tl.m_world,
        newPairs,
        delPairs);

    int expectedJobs = 1 - taskHdr->m_numUnfinishedBuildAccumulatorJobs;
    int countAfter = 0;
    int oldCount;
    if (taskHdr->m_numUnfinishedBuildAccumulatorJobs == 1)
    {
        oldCount = taskHdr->m_numUnfinishedPostCollideJobs;
        taskHdr->m_numUnfinishedPostCollideJobs = taskHdr->m_numUnfinishedPostCollideJobs - 1;
    }
    else
    {
        oldCount = static_cast<int>(hkCriticalSection::atomicExchangeAdd(reinterpret_cast<unsigned int *>(&taskHdr->m_numUnfinishedPostCollideJobs), -1));
    }

    if (oldCount == taskHdr->m_numUnfinishedBuildAccumulatorJobs)
    {
        tl.m_simulation->waitForSolverExport(solverExportDone);

        if (reinterpret_cast<hkpImpulseLimitBreachedHeader *>(taskHdr->m_breachedHeader) != HK_NULL)
        {
            int numBreachedPoints = 0;
            for (hkpImpulseLimitBreachedHeader * header = reinterpret_cast<hkpImpulseLimitBreachedHeader *>(taskHdr->m_breachedHeader); header != HK_NULL; header = header->m_next)
            {
                numBreachedPoints += header->m_numBreached;
            }

            hkLocalBuffer<hkpContactImpulseLimitBreachedListenerInfo> breachedPoints(numBreachedPoints, HK_NULL);
            int nextIndex = 0;
            for (hkpImpulseLimitBreachedHeader * header = reinterpret_cast<hkpImpulseLimitBreachedHeader *>(taskHdr->m_breachedHeader); header != HK_NULL; header = header->m_next)
            {
                hkpImpulseLimitBreachedElem * src = &header->getElem(0);
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuBroadPhaseJob.cpp"
#line 159
                HK_ASSERT2(0xad64433a, (sizeof(hkpContactImpulseLimitBreachedListenerInfo) & 0x03) == 0, "Size of hkpContactImpulseLimitBreachedListenerInfo is expected to be a multiple of 4.");
#pragma pop_macro("__FILE_HAVOK__")
                hkString::memCpy4(breachedPoints.begin() + nextIndex, src, header->m_numBreached * (sizeof(hkpContactImpulseLimitBreachedListenerInfo) / 4));
                nextIndex += header->m_numBreached;
            }

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuBroadPhaseJob.cpp"
#line 163
            HK_ASSERT(0xad864a33, numBreachedPoints == nextIndex);
#pragma pop_macro("__FILE_HAVOK__")
            hkpWorldCallbackUtil::fireContactImpulseLimitBreached(tl.m_world, breachedPoints.begin(), numBreachedPoints);
        }

        *solverExportDone = 2;
    }
    else
    {
        if (static_cast<unsigned char>(*solverExportDone) != 2u)
        {
            HK_MONITOR_TIMER("TtWaitForSolverCallbacks");
            volatile unsigned char * state = reinterpret_cast<volatile unsigned char *>(solverExportDone);
            while (*state != 2u)
            {
            }
            hkTimeFunctionHelper timer;
        }

        if (taskHdr->m_numUnfinishedBuildAccumulatorJobs <= 2)
        {
            countAfter = countAfter - 1;
        }
        else
        {
            countAfter = static_cast<int>(hkCriticalSection::atomicExchangeAdd(reinterpret_cast<unsigned int *>(&taskHdr->m_numUnfinishedPostCollideJobs), -1)) - 1;
        }
    }

    if (newPairs.getSize() + delPairs.getSize() > 0)
    {
        HK_MONITOR_TIMER_LIST("LtAddRemoveAgnts", "StInit");
        island->m_allowIslandLocking = 1;
        tl.m_simulation->removeAndAddPairs(tl.m_world, island->m_entities.begin(), delPairs, newPairs);
        island->m_allowIslandLocking = 0;
        HK_MONITOR_TIMER("lt");
    }

    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        island->m_entities[i]->unmarkForRead();
    }

    if (countAfter == expectedJobs)
    {
        deleteTaskHeaderResources(taskHdr);
    }

    hkpAgentNnTrack * track = &island->m_agentNnTrack;
    int numAgentNnSectors = track->m_sectors.getSize();
    if (numAgentNnSectors > 0)
    {
        int maxSectorsPerAgentSectorTask = tl.m_world->m_maxSectorsPerCollideTask;
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuBroadPhaseJob.cpp"
#line 221
        HK_ASSERT2(0xafe14230, maxSectorsPerAgentSectorTask <= (hkpAgentBaseJob::MAX_AGENT_NN_ENTRIES_PER_TASK / HK_AGENT3_AGENTS_PER_SECTOR), "hkpWorld::m_maxElementsPerAgentNnEntryTask may not exceed " << 16 << ".");
#pragma pop_macro("__FILE_HAVOK__")

        hkpAgentNnSector ** sectors = track->m_sectors.begin();
        hkpAgentSectorJob * newJob = new (&jobQueueEntry) hkpAgentSectorJob(
            job,
            tl.m_world->m_dynamicsStepInfo.m_stepInfo,
            sectors,
            numAgentNnSectors,
            maxSectorsPerAgentSectorTask,
            track->m_bytesUsedInLastSector);

        if (numAgentNnSectors > maxSectorsPerAgentSectorTask)
        {
            int numHeaders = (numAgentNnSectors - 1) / maxSectorsPerAgentSectorTask + 1;
            newJob->m_sectorHeader = hkpAgentSectorHeader::allocate(numHeaders, 16);
            newJob->m_numAgentSectorHeaders = static_cast<hkUint16>(numHeaders);
        }

        HK_MONITOR_TIMER("Et");
        hkCheckDeterminismUtil::checkMt(0xf0000088, 0xdedededeUL);
        hkJobQueue::JobStatus status = jobQueue.finishAddAndGetNextJob(HK_JOB_TYPE_DYNAMICS, hkJobQueue::JOB_PRIORITY_LOW, jobQueueEntry, hkJobQueue::WAIT_FOR_NEXT_JOB);
        return status;
    }
    else
    {
        HK_MONITOR_TIMER("Et");
        hkCheckDeterminismUtil::checkMt(0xf0000089, 0xdedededeUL);
        return jobQueue.finishJobAndGetNextJob(reinterpret_cast<hkJobQueue::JobQueueEntry *>(&job), jobQueueEntry, hkJobQueue::WAIT_FOR_NEXT_JOB);
    }
}

/* ---------- private code */

void deleteTaskHeaderResources(hkpBuildJacobianTaskHeader * header)
{
    while (header->m_tasks.m_firstBuildJacobianTask != HK_NULL)
    {
        hkpBuildJacobianTask * task = header->m_tasks.m_firstBuildJacobianTask;
        header->m_tasks.m_firstBuildJacobianTask = task->m_next;
        delete task;
    }

    while (header->m_solveTasks.m_firstSolveJacobiansTask != HK_NULL)
    {
        hkpSolveConstraintBatchTask * task = header->m_solveTasks.m_firstSolveJacobiansTask;
        header->m_solveTasks.m_firstSolveJacobiansTask = task->m_nextTask;
        delete task;
    }

    if (header->m_buffer != HK_NULL)
    {
        hkMemSolverBufFree(header->m_buffer, header->m_solverTempBufferOffset);
        header->m_buffer = HK_NULL;
    }

    if (header->m_numUnfinishedBuildAccumulatorJobs > 1)
    {
        hkMemHeapBufFree(reinterpret_cast<void **>(header->m_entities), header->m_entitiesCapacity);
        header->m_entities = HK_NULL;
    }

    delete header;
}
