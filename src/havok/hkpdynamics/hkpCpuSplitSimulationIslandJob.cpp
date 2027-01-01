/* ---------- headers */

#include "havok\hkpdynamics\hkpCpuSplitSimulationIslandJob.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

typedef int check_header_size[sizeof(hkpBuildJacobianTaskHeader) == 128 ? 1 : -1];
typedef int check_header_split[offsetof(hkpBuildJacobianTaskHeader, m_newSplitIslands) == 92 ? 1 : -1];
typedef int check_header_accum[offsetof(hkpBuildJacobianTaskHeader, m_accumulatorsBase) == 48 ? 1 : -1];
typedef int check_header_tasks[offsetof(hkpBuildJacobianTaskHeader, m_tasks) == 104 ? 1 : -1];
typedef int check_header_solve_tasks[offsetof(hkpBuildJacobianTaskHeader, m_solveTasks) == 120 ? 1 : -1];
typedef int check_job_size[sizeof(hkpDynamicsJob) == 32 ? 1 : -1];
typedef int check_split_job_size[sizeof(hkpSplitSimulationIslandJob) == 32 ? 1 : -1];
typedef int check_job_island[offsetof(hkpDynamicsJob, m_island) == 20 ? 1 : -1];
typedef int check_job_header[offsetof(hkpDynamicsJob, m_taskHeader) == 24 ? 1 : -1];

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuSplitSimulationIslandJob.cpp"

void hkCpuSplitSimulationIslandJobImpl(hkpSimulationIsland * island, hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & newSplitIslands)
{
    island->m_splitCheckRequested = 0;

    char entitiesMem[sizeof(hkArray<hkpEntity *, hkContainerHeapAllocator>)];
    hkArray<hkpEntity *, hkContainerHeapAllocator> * entities = new (entitiesMem) hkArray<hkpEntity *, hkContainerHeapAllocator>();

    island->markForWrite();

#line 38
    HK_ASSERT2(0xad342938, newSplitIslands.isEmpty(), "newSplitIslands is expected to be empty.");

    hkpWorldOperationUtil::splitSimulationIsland(island, island->getWorld(), newSplitIslands, entities);

    for (int i = 0; i < newSplitIslands.getSize(); ++i)
    {
        newSplitIslands[i]->unmarkForWrite();
    }

    island->unmarkForWrite();
}

hkJobQueue::JobStatus hkCpuSplitSimulationIslandJob(hkpMtThreadStructure & tl, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtSplitIsle");

    hkpSplitSimulationIslandJob const * job = reinterpret_cast<hkpSplitSimulationIslandJob const *>(&nextJobOut);
    hkCpuSplitSimulationIslandJobImpl(job->m_island, job->m_taskHeader->m_newSplitIslands);

    HK_MONITOR_TIMER("Et");

    return jobQueue.finishJobAndGetNextJob(reinterpret_cast<hkJobQueue::JobQueueEntry const *>(job), nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

#pragma pop_macro("__FILE_HAVOK__")

/* ---------- private code */
