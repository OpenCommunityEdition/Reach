/* ---------- headers */

#include "havok\hkpdynamics\hkpDynamicsJobQueueUtils.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpcollide/hkpRayCastQueryJobQueueUtils.h"
#include "havok/hkpdynamics/hkpWorld.h"

#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\hkpDynamicsJobQueueUtils.cpp"

/* ---------- constants */

enum
{
    HK_MEMORY_CLASS_DYNAMICS = 4,
    HK_DMA_GROUP_JOB_HEADER = 14
};

/* ---------- definitions */

template<>
inline void hkDeallocateChunk<void>(void * data, int count, int memoryClass)
{
    hkMemoryRouter::getInstance().heap().blockFree(data, count);
}

/* ---------- prototypes */

void flushSolverDebugOstream();

/* ---------- globals */

/* ---------- public code */

int hkpAgentSectorHeader::getAllocatedSize(int numSectors)
{
    return sizeof(hkpAgentSectorHeader) + static_cast<short>(numSectors) * sizeof(JobInfo *);
}

hkpAgentSectorHeader * hkpAgentSectorHeader::allocate(int numSectors, int numCommands)
{
    int allocatedSize = getAllocatedSize(numSectors);
    hkpAgentSectorHeader * sectorHeader = static_cast<hkpAgentSectorHeader *>(hkAllocateChunk<void>(allocatedSize, HK_MEMORY_CLASS_DYNAMICS));
    int cmdQueueSize = numCommands * 16;
    int sizeOfJobInfoInBytes = sizeof(JobInfo) + cmdQueueSize;
#line 126
    HK_ASSERT(0xaf241e23, (sizeOfJobInfoInBytes & 0xf) == 0);
    sectorHeader->m_numUnfinishedJobs = numSectors;
    sectorHeader->m_numSectors = numSectors;
    sectorHeader->m_sizeOfJobInfoInBytes = sizeOfJobInfoInBytes;
    JobInfo ** jobInfos = reinterpret_cast<JobInfo **>(sectorHeader + 1);
    for (int i = 0; i < numSectors; ++i)
    {
        jobInfos[i] = reinterpret_cast<JobInfo *>(hkAllocateChunk<unsigned char>(sizeOfJobInfoInBytes, HK_MEMORY_CLASS_DYNAMICS));
        new (jobInfos[i]) JobInfo(cmdQueueSize);
    }
    return sectorHeader;
}

void hkpAgentSectorHeader::deallocate()
{
    JobInfo ** jobInfos = reinterpret_cast<JobInfo **>(this + 1);
    for (int i = 0; i < m_numSectors; ++i)
    {
        hkDeallocateChunk<unsigned char>(reinterpret_cast<unsigned char *>(jobInfos[i]), m_sizeOfJobInfoInBytes, HK_MEMORY_CLASS_DYNAMICS);
    }
    int size = getAllocatedSize(m_numSectors);
    hkDeallocateChunk<void>(this, size, HK_MEMORY_CLASS_DYNAMICS);
}

void uploadOpenJobsVariable(hkpBuildJacobianTaskHeader const * localTaskHeader, hkpBuildJacobianTaskHeader const * mainMemTaskHeader)
{
    (void)localTaskHeader;
    (void)mainMemTaskHeader;
}

void spawnSplitSimulationIslandJob(hkpDynamicsJob const * job, hkpBuildJacobianTaskHeader const & localTaskHeader,
    hkJobQueue & jobQueue, hkJobQueue::DynamicData * jobQueueData)
{
    if (localTaskHeader.m_splitIsland != 0u)
    {
        hkpSplitSimulationIslandJob splitJob(*job, sizeof(hkpSplitSimulationIslandJob), hkpDynamicsJob::DYNAMICS_JOB_SPLIT_ISLAND);
        jobQueue.addJobQueueLocked(jobQueueData, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(splitJob), hkJobQueue::PRIORITY_HIGH);
    }
}

void spawnBuildJacobiansJobs(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & taskHeader,
    hkJobQueue & jobQueue, hkJobQueue::DynamicData * jobQueueData, hkJobQueue::JobQueueEntryInput & newJobCreated)
{
    (void)jobQueue;
    (void)jobQueueData;
#line 400
    HK_ASSERT2(0xad5643da, taskHeader.m_tasks.m_numBuildJacobianTasks, "Internal error");
    new (&newJobCreated.m_job) hkpBuildJacobiansJob(job, taskHeader.m_tasks.m_firstBuildJacobianTask, taskHeader);
    const_cast<hkpBuildJacobianTaskHeader &>(taskHeader).m_openJobs = taskHeader.m_tasks.m_numBuildJacobianTasks;
    newJobCreated.m_overridePriority = 0;
    reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
}

hkJobQueue::JobPopFuncResult hkpDynamicsJob::popDynamicsJobTask(hkpDynamicsJob & out)
{
    *reinterpret_cast<hkJobQueue::JobQueueEntry *>(&out) = *reinterpret_cast<hkJobQueue::JobQueueEntry const *>(this);
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpIntegrateJob::popJobTask(hkpIntegrateJob & out)
{
    if (m_numIslands > 1)
    {
        ++m_islandIndex;
        --m_numIslands;
        out.m_numIslands = 1;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpBuildAccumulatorsJob::popJobTask(hkpBuildAccumulatorsJob & out)
{
    if (m_numEntities > 128)
    {
        m_numEntities -= 128;
        m_firstEntityIndex += 128;
        out.m_numEntities = 128;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpSplitSimulationIslandJob::popJobTask(hkpSplitSimulationIslandJob &)
{
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpIntegrateMotionJob::popJobTask(hkpIntegrateMotionJob & out)
{
    if (m_numEntities > 128)
    {
        m_numEntities -= 128;
        m_firstEntityIndex += 128;
        out.m_numEntities = 128;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    if (m_solveConstraintBatchTask != HK_NULL)
    {
        m_jobSubType = DYNAMICS_JOB_SOLVE_EXPORT_RESULTS;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpAgentSectorJob::popJobTask(hkpAgentSectorJob & out)
{
    if (m_numEntries > m_maxEntriesPerJob)
    {
        m_numEntries = m_numEntries - m_maxEntriesPerJob;
        m_sectorIndex += 1;
        m_numEntriesProcessed += m_maxEntriesPerJob;
        out.m_numEntries = m_maxEntriesPerJob;
        out.m_maxNumEntries = 512;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpAgentNnEntryJob::popJobTask(hkpAgentNnEntryJob & out)
{
    if (m_numEntries > m_maxEntriesPerJob)
    {
        m_numEntries = m_numEntries - m_maxEntriesPerJob;
        m_sectorIndex += 1;
        out.m_numEntries = m_maxEntriesPerJob;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpSolveApplyGravityJob::popJobTask(hkpSolveApplyGravityJob & out)
{
    if (m_accumulators + 128 < m_accumulatorsEnd)
    {
        m_accumulators += 128;
        out.m_accumulatorsEnd = m_accumulators;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpBuildJacobiansJob::popJobTask(hkpBuildJacobiansJob &)
{
    if (m_buildJacobianTask->m_next != HK_NULL)
    {
        m_buildJacobianTask = m_buildJacobianTask->m_next;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpSolveConstraintBatchJob::popJobTask(hkpSolveConstraintBatchJob &)
{
    if (!m_solveConstraintBatchTask->m_isLastTaskInBatch)
    {
        m_solveConstraintBatchTask = m_solveConstraintBatchTask->m_nextTask;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpSolveIntegrateVelocitiesJob::popJobTask(hkpSolveIntegrateVelocitiesJob & out)
{
    if (m_accumulators + 128 < m_accumulatorsEnd)
    {
        m_accumulators += 128;
        out.m_accumulatorsEnd = m_accumulators;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpSolveExportResultsJob::popJobTask(hkpSolveExportResultsJob &)
{
    if (m_solveConstraintBatchTask->m_nextTask != HK_NULL)
    {
        m_solveConstraintBatchTask = m_solveConstraintBatchTask->m_nextTask;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpJobQueueUtils::popDynamicsJob(hkJobQueue &, hkJobQueue::DynamicData *,
    hkJobQueue::JobQueueEntry & jobIn, hkJobQueue::JobQueueEntry & jobOut)
{
    hkpDynamicsJob & inJob = reinterpret_cast<hkpDynamicsJob &>(jobIn);
    hkString::memCpy16NonEmpty(&jobOut, &jobIn, sizeof(hkJobQueue::JobQueueEntry) / 16);
    hkpWorld * world = inJob.m_simulation->m_world;
    hkpDynamicsJob & dynamicsJobOut = reinterpret_cast<hkpDynamicsJob &>(jobOut);
#line 199
    HK_ASSERT2(0xad903191, dynamicsJobOut.m_islandIndex != HK_INVALID_OBJECT_INDEX, "This function cannot process the fixed island!");
    hkArray<hkpSimulationIsland *> & islands = world->m_activeSimulationIslands;
    dynamicsJobOut.m_island = islands[dynamicsJobOut.m_islandIndex];
    switch (inJob.m_jobSubType)
    {
    case hkpDynamicsJob::DYNAMICS_JOB_INTEGRATE:
    {
        hkpIntegrateJob & job = static_cast<hkpIntegrateJob &>(inJob);
        hkpIntegrateJob & out = reinterpret_cast<hkpIntegrateJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_ACCUMULATORS:
    {
        hkpBuildAccumulatorsJob & job = static_cast<hkpBuildAccumulatorsJob &>(inJob);
        hkpBuildAccumulatorsJob & out = reinterpret_cast<hkpBuildAccumulatorsJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_JACOBIANS:
    {
        hkpBuildJacobiansJob & job = static_cast<hkpBuildJacobiansJob &>(inJob);
        hkpBuildJacobiansJob & out = reinterpret_cast<hkpBuildJacobiansJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_BROAD_PHASE:
    {
        hkpBroadPhaseJob & job = static_cast<hkpBroadPhaseJob &>(inJob);
        hkpBroadPhaseJob & out = reinterpret_cast<hkpBroadPhaseJob &>(jobOut);
        hkJobQueue::JobPopFuncResult result = job.popJobTask(world->m_activeSimulationIslands, out);
        return result;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SPLIT_ISLAND:
    {
        hkpSplitSimulationIslandJob & job = static_cast<hkpSplitSimulationIslandJob &>(inJob);
        hkpSplitSimulationIslandJob & out = reinterpret_cast<hkpSplitSimulationIslandJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_INTEGRATE_MOTION:
    {
        hkpIntegrateMotionJob & job = static_cast<hkpIntegrateMotionJob &>(inJob);
        hkpIntegrateMotionJob & out = reinterpret_cast<hkpIntegrateMotionJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_APPLY_GRAVITY:
    {
        hkpSolveApplyGravityJob & job = static_cast<hkpSolveApplyGravityJob &>(inJob);
        hkpSolveApplyGravityJob & out = reinterpret_cast<hkpSolveApplyGravityJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH:
    {
        hkpSolveConstraintBatchJob & job = static_cast<hkpSolveConstraintBatchJob &>(inJob);
        hkpSolveConstraintBatchJob & out = reinterpret_cast<hkpSolveConstraintBatchJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES:
    {
        hkpSolveIntegrateVelocitiesJob & job = static_cast<hkpSolveIntegrateVelocitiesJob &>(inJob);
        hkpSolveIntegrateVelocitiesJob & out = reinterpret_cast<hkpSolveIntegrateVelocitiesJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_EXPORT_RESULTS:
    {
        hkpSolveExportResultsJob & job = static_cast<hkpSolveExportResultsJob &>(inJob);
        hkpSolveExportResultsJob & out = reinterpret_cast<hkpSolveExportResultsJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK:
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINTS:
    case hkpDynamicsJob::DYNAMICS_JOB_POST_COLLIDE:
    {
        hkpDynamicsJob & job = inJob;
        hkpDynamicsJob & out = reinterpret_cast<hkpDynamicsJob &>(jobOut);
        return job.popDynamicsJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_SECTOR:
    {
        hkpAgentSectorJob & job = static_cast<hkpAgentSectorJob &>(inJob);
        hkpAgentSectorJob & out = reinterpret_cast<hkpAgentSectorJob &>(jobOut);
        return job.popJobTask(out);
    }
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_NN_ENTRY:
    {
        hkpAgentNnEntryJob & job = static_cast<hkpAgentNnEntryJob &>(inJob);
        hkpAgentNnEntryJob & out = reinterpret_cast<hkpAgentNnEntryJob &>(jobOut);
        return job.popJobTask(out);
    }
    default:
#line 330
        HK_ASSERT2(0xad789ddd, false, "Can't pop this job!!!");
        return hkJobQueue::POP_QUEUE_ENTRY;
    }
}

hkJobQueue::JobCreationStatus hkpJobQueueUtils::finishDynamicsJob(hkJobQueue & jobQueue, hkJobQueue::DynamicData * jobQueueData,
    hkJobQueue::JobQueueEntry const & jobIn, hkJobQueue::JobQueueEntryInput & newJobCreated)
{
    int numJobs = 1;
    flushSolverDebugOstream();
    hkpDynamicsJob const & dynamicsJob = reinterpret_cast<hkpDynamicsJob const &>(jobIn);
    hkpBuildJacobianTaskHeader * localTaskHeader = dynamicsJob.m_taskHeader;
    switch (dynamicsJob.m_jobSubType)
    {
    case hkpDynamicsJob::DYNAMICS_JOB_CREATE_JACOBIAN_TASKS:
        createSolverDebugOstream();
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_ACCUMULATORS:
    {
        hkpBuildAccumulatorsJob const & job = static_cast<hkpBuildAccumulatorsJob const &>(dynamicsJob);
        --localTaskHeader->m_openJobs;
        if (localTaskHeader->m_openJobs == 0)
        {
            int numCallbacks = localTaskHeader->m_tasks.m_numCallbackPairs;
            if (numCallbacks > 0)
            {
                new (&newJobCreated.m_job) hkpFireJacobianSetupCallback(job);
                newJobCreated.m_overridePriority = 0;
            }
            else
            {
                spawnBuildJacobiansJobs(job, *localTaskHeader, jobQueue, jobQueueData, newJobCreated);
            }
            goto jobCreated;
        }
        break;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK:
    {
        hkpFireJacobianSetupCallback const & job = static_cast<hkpFireJacobianSetupCallback const &>(dynamicsJob);
        spawnBuildJacobiansJobs(job, *job.m_taskHeader, jobQueue, jobQueueData, newJobCreated);
        return hkJobQueue::JOB_CREATED;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_JACOBIANS:
    {
        --localTaskHeader->m_openJobs;
        hkpBuildJacobiansJob const & job = static_cast<hkpBuildJacobiansJob const &>(dynamicsJob);
        if (localTaskHeader->m_openJobs == 0)
        {
#line 492
            HK_ASSERT2(0xad6775da, localTaskHeader->m_solveInSingleThread || !localTaskHeader->m_solveInSingleThreadOnPpuOnly, "Check: solveOnPpu => solveInSingleThread.");
            hkpDynamicsJob const * nextJob;
            if (localTaskHeader->m_solveInSingleThread)
            {
                nextJob = new (&newJobCreated.m_job) hkpSolveConstraintsJob(job, *localTaskHeader);
                newJobCreated.m_overridePriority = 0;
                reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = localTaskHeader->m_solveInSingleThreadOnPpuOnly ? HK_JOB_SPU_TYPE_DISABLED : HK_JOB_SPU_TYPE_ENABLED;
            }
            else
            {
                nextJob = new (&newJobCreated.m_job) hkpSolveApplyGravityJob(dynamicsJob, *localTaskHeader);
                newJobCreated.m_overridePriority = 0;
                reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
                localTaskHeader->m_openJobs = localTaskHeader->m_numApplyGravityJobs;
            }
            spawnSplitSimulationIslandJob(nextJob, *localTaskHeader, jobQueue, jobQueueData);
            goto jobCreated;
        }
        break;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINTS:
        hkSpuDmaUtils::setChar8InMainMemory(reinterpret_cast<signed char *>(&dynamicsJob.m_taskHeader->m_needsBroadphase), 1, HK_DMA_GROUP_JOB_HEADER);
        return hkJobQueue::NO_JOB_CREATED;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_APPLY_GRAVITY:
    {
        --localTaskHeader->m_openJobs;
        if (localTaskHeader->m_openJobs == 0)
        {
            hkpSolveApplyGravityJob const & sagj = static_cast<hkpSolveApplyGravityJob const &>(dynamicsJob);
            new (&newJobCreated.m_job) hkpSolveConstraintBatchJob(sagj, *localTaskHeader);
            newJobCreated.m_overridePriority = 0;
            reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
            localTaskHeader->m_openJobs = localTaskHeader->m_solveTasks.m_numTasks;
            goto jobCreated;
        }
        break;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH:
    {
        hkpSolveConstraintBatchJob const & scbj = static_cast<hkpSolveConstraintBatchJob const &>(dynamicsJob);
        hkJobQueue::JobCreationStatus ret = hkJobQueue::NO_JOB_CREATED;
        --localTaskHeader->m_openJobs;
        if (localTaskHeader->m_openJobs == 0)
        {
            unsigned int numNextBatchTasks = scbj.m_solveConstraintBatchTask->m_numNextBatchTasks;
            int numOpenJobs;
            if (numNextBatchTasks)
            {
                new (&newJobCreated.m_job) hkpSolveConstraintBatchJob(scbj);
                numOpenJobs = numNextBatchTasks;
            }
            else if (scbj.m_currentBatch + 1 < scbj.m_numSolverSteps)
            {
                hkpSolveConstraintBatchJob * newJob = new (&newJobCreated.m_job) hkpSolveConstraintBatchJob(scbj);
                newJob->m_currentBatch = newJob->m_currentBatch + 1;
                newJob->m_solveConstraintBatchTask = localTaskHeader->m_solveTasks.m_firstSolveJacobiansTask;
                numOpenJobs = localTaskHeader->m_solveTasks.m_numTasks;
            }
            else
            {
                new (&newJobCreated.m_job) hkpSolveIntegrateVelocitiesJob(scbj, *localTaskHeader);
                numOpenJobs = localTaskHeader->m_numIntegrateVelocitiesJobs;
            }
            newJobCreated.m_overridePriority = 0;
            reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
            localTaskHeader->m_openJobs = numOpenJobs;
            ret = hkJobQueue::JOB_CREATED;
        }
        uploadOpenJobsVariable(localTaskHeader, dynamicsJob.m_taskHeader);
        return ret;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES:
    {
        hkpSolveIntegrateVelocitiesJob const & sivj = static_cast<hkpSolveIntegrateVelocitiesJob const &>(dynamicsJob);
        --localTaskHeader->m_openJobs;
        if (localTaskHeader->m_openJobs == 0)
        {
            int openJobs;
            if (!sivj.m_isLastSolverStep)
            {
                unsigned int currentSolverStep = sivj.m_currentSolverStep;
                hkpSolveConstraintBatchJob * newJob = new (&newJobCreated.m_job) hkpSolveConstraintBatchJob(sivj, *localTaskHeader);
#line 645
                HK_ASSERT2(0xad79d8d7, newJob->m_currentSolverStep == currentSolverStep+1, "internal error");
                openJobs = localTaskHeader->m_solveTasks.m_numTasks;
            }
            else
            {
#line 653
                HK_ASSERT2(0xad8754aa, localTaskHeader->m_solveTasks.m_firstSolveJacobiansTask, "You must have solve tasks to do export");
                new (&newJobCreated.m_job) hkpIntegrateMotionJob(sivj, *localTaskHeader);
                openJobs = localTaskHeader->m_tasks.m_numBuildJacobianTasks;
            }
            newJobCreated.m_overridePriority = 0;
            reinterpret_cast<hkpDynamicsJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
            localTaskHeader->m_openJobs = openJobs;
            goto jobCreated;
        }
        break;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_EXPORT_RESULTS:
    {
        hkpSolveExportResultsJob const & serj = static_cast<hkpSolveExportResultsJob const &>(dynamicsJob);
        hkpBuildJacobianTaskHeader * mainMemTaskHeader = serj.m_taskHeader;
        --localTaskHeader->m_openJobs;
        hkpImpulseLimitBreachedHeader * breached = reinterpret_cast<hkpImpulseLimitBreachedHeader *>(serj.m_solveConstraintBatchTask->m_schemas);
        if (breached->m_numBreached != 0)
        {
            breached->m_next = mainMemTaskHeader->m_breachedHeader;
            mainMemTaskHeader->m_breachedHeader = breached;
        }
        if (localTaskHeader->m_openJobs == 0)
        {
            hkSpuDmaUtils::setChar8InMainMemory(reinterpret_cast<signed char *>(&mainMemTaskHeader->m_needsBroadphase), 1, HK_DMA_GROUP_JOB_HEADER);
            localTaskHeader = HK_NULL;
            return hkJobQueue::NO_JOB_CREATED;
        }
#line 723
        HK_ASSERT2(0xad8765da, localTaskHeader->m_openJobs != 0, "Cannot upload localTaskHeader->m_openJobs, after export is finished -- the task header gets immediately destroyed.");
        break;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_INTEGRATE_MOTION:
    {
        hkpIntegrateMotionJob const & imj = static_cast<hkpIntegrateMotionJob const &>(dynamicsJob);
        if (imj.m_numSolverSteps <= 5)
        {
            hkSpuDmaUtils::setInt32InMainMemory(&imj.m_taskHeader->m_numBroadphaseJobs, 0, HK_DMA_GROUP_JOB_HEADER);
        }
#line 738
        HK_ASSERT(0xf0002123, imj.m_numEntities>0);
        numJobs = (static_cast<unsigned int>(imj.m_numEntities - 1) / 128) + 1;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_SPLIT_ISLAND:
    {
        hkpDynamicsJob const & broadphaseJob = dynamicsJob;
        int openJobs = hkSpuDmaUtils::incrementInt32InMainMemory(&broadphaseJob.m_taskHeader->m_numUnfinishedJobsForBroadphase, -numJobs, HK_DMA_GROUP_JOB_HEADER);
#line 750
        HK_ASSERT(0xf0343212, openJobs >= 0);
        if (openJobs == 0)
        {
            new (&newJobCreated.m_job) hkpBroadPhaseJob(broadphaseJob, broadphaseJob.m_taskHeader);
            newJobCreated.m_overridePriority = 0;
            return hkJobQueue::JOB_CREATED;
        }
        return hkJobQueue::NO_JOB_CREATED;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_SECTOR:
    {
        hkpAgentBaseJob const & postCollideJob = static_cast<hkpAgentBaseJob const &>(dynamicsJob);
        if (postCollideJob.m_sectorHeader == HK_NULL)
        {
            return hkJobQueue::NO_JOB_CREATED;
        }
        int openJobs = hkSpuDmaUtils::incrementInt32InMainMemory(&postCollideJob.m_sectorHeader->m_numUnfinishedJobs, -1, HK_DMA_GROUP_JOB_HEADER);
        if (openJobs == 0)
        {
            new (&newJobCreated.m_job) hkpPostCollideJob(postCollideJob);
            newJobCreated.m_overridePriority = 0;
            return hkJobQueue::JOB_CREATED;
        }
        return hkJobQueue::NO_JOB_CREATED;
    }
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_NN_ENTRY:
        return hkJobQueue::NO_JOB_CREATED;
    case hkpDynamicsJob::DYNAMICS_JOB_END:
        return hkJobQueue::NO_JOB_CREATED;
    case hkpDynamicsJob::DYNAMICS_JOB_BROAD_PHASE:
    case hkpDynamicsJob::DYNAMICS_JOB_POST_COLLIDE:
        break;
    }
    uploadOpenJobsVariable(localTaskHeader, dynamicsJob.m_taskHeader);
    return hkJobQueue::NO_JOB_CREATED;
jobCreated:
    uploadOpenJobsVariable(localTaskHeader, dynamicsJob.m_taskHeader);
    return hkJobQueue::JOB_CREATED;
}

/* ---------- private code */

/* ---------- reverse engineering */
