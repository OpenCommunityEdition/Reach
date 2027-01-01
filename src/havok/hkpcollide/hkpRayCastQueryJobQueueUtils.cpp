/* ---------- headers */

#include "havok\hkpcollide\hkpRayCastQueryJobQueueUtils.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpRayCastQueryJobQueueUtils::addKdTreeJob(
    hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry const &)
{
}

hkJobQueue::JobPopFuncResult hkpRayCastQueryJobQueueUtils::popRayCastQueryJob(
    hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry & entry, hkJobQueue::JobQueueEntry & task)
{
    hkString::memCpy16NonEmpty(&task, &entry, sizeof(entry) / 16);
    hkpRayCastQueryJob & job = reinterpret_cast<hkpRayCastQueryJob &>(entry);
    switch (job.m_jobSubType)
    {
    case hkpRayCastQueryJob::RAYCAST_QUERY_SHAPE_RAYCAST:
    {
        hkpShapeRayCastJob & jobIn = static_cast<hkpShapeRayCastJob &>(job);
        hkpShapeRayCastJob & jobOut = reinterpret_cast<hkpShapeRayCastJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_WORLD_RAYCAST:
    {
        hkpWorldRayCastJob & jobIn = static_cast<hkpWorldRayCastJob &>(job);
        hkpWorldRayCastJob & jobOut = reinterpret_cast<hkpWorldRayCastJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    default:
        return hkJobQueue::POP_QUEUE_ENTRY;
    }
}

void hkInitKdTreeBuildJob(hkpKdTreeBuildDistributedJob const & from, hkpKdTreeBuildDistributedJob & to)
{
    to.m_jobHeader = from.m_jobHeader;
    to.m_collisionInput = from.m_collisionInput;
    to.m_semaphore = from.m_semaphore;
    to.m_tree = from.m_tree;
    to.m_nodes = from.m_nodes;
    to.m_numPrimitives = from.m_numPrimitives;
    to.m_primitives = from.m_primitives;
    to.m_nodeIndices = from.m_nodeIndices;
    to.m_primIndices = from.m_primIndices;
    to.m_treeData = from.m_treeData;
    to.m_buildContext = from.m_buildContext;
    to.m_extraData = from.m_extraData;
}

hkJobQueue::JobCreationStatus hkpRayCastQueryJobQueueUtils::finishRayCastQueryJob(
    hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry const & jobIn,
    hkJobQueue::JobQueueEntryInput & newJobCreated)
{
    hkpRayCastQueryJob const & job = reinterpret_cast<hkpRayCastQueryJob const &>(jobIn);
    hkpCollisionQueryJobHeader * header = job.m_jobHeader;
    switch (job.m_jobSubType)
    {
    case hkpRayCastQueryJob::RAYCAST_QUERY_SHAPE_RAYCAST:
    {
        hkpShapeRayCastJob const & finished = static_cast<hkpShapeRayCastJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_WORLD_RAYCAST:
    {
        hkpWorldRayCastJob const & finished = static_cast<hkpWorldRayCastJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST:
    {
        hkpRayCastQueryJob const & finished = job;
        finished.atomicIncrementAndReleaseSemaphore();
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_SETUP_JOB:
    {
        hkpKdTreeBuildSetupJob const & finished = static_cast<hkpKdTreeBuildSetupJob const &>(job);
        if (header)
        {
            --header->m_openJobs;
        }
        if (finished.m_buildDistributed)
        {
            if (header->m_openJobs == 0)
            {
                new (&newJobCreated.m_job) hkpKdTreeBuildDistributedJob(finished.m_jobHeader);
                hkpKdTreeBuildDistributedJob & nextJob =
                    reinterpret_cast<hkpKdTreeBuildDistributedJob &>(newJobCreated.m_job);
                newJobCreated.m_overridePriority = 0;
                hkInitKdTreeBuildJob(finished, nextJob);
                return hkJobQueue::JOB_CREATED;
            }
        }
        else
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_JOB:
    {
        hkpKdTreeBuildDistributedJob const & finished = static_cast<hkpKdTreeBuildDistributedJob const &>(job);
        if (finished.m_numPrimitives < 8)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_COORDINATOR_JOB:
    {
        hkpRayCastQueryJob const & finished = job;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_SUB_JOB:
    {
        hkpRayCastQueryJob const & finished = job;
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpRayCastQueryJob::RAYCAST_QUERY_AUTO_RAY_BUNDLE:
    {
        hkpAutoRayBundleJob const & finished = static_cast<hkpAutoRayBundleJob const &>(job);
        new (&newJobCreated.m_job) hkpWorldRayCastJob(
            finished.m_collisionInput,
            finished.m_jobHeader,
            finished.m_commandArray,
            finished.m_numCommands,
            finished.m_broadPhase,
            finished.m_semaphore);
        hkpWorldRayCastJob & nextJob = reinterpret_cast<hkpWorldRayCastJob &>(newJobCreated.m_job);
        nextJob.m_kdTree = finished.m_kdTree;
        nextJob.m_aabbTree = finished.m_aabbTree;
        nextJob.m_extraTree = finished.m_extraTree;
        nextJob.m_rayBundleThreshold = finished.m_bundleCommands;
        nextJob.m_useRayBundles = finished.m_numBundleCommands;
        newJobCreated.m_overridePriority = 1;
        reinterpret_cast<hkpRayCastQueryJob &>(newJobCreated.m_job).m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
        return hkJobQueue::JOB_CREATED;
    }
    }
    return hkJobQueue::NO_JOB_CREATED;
}

void hkpRayCastQueryJobQueueUtils::registerWithJobQueue(hkJobQueue * queue)
{
    static hkJobQueue::JobFunc processFuncs[hkpRayCastQueryJob::RAYCAST_QUERY_JOB_END];
    hkJobQueue::hkJobHandlerFuncs handler;
    handler.m_popJobFunc = popRayCastQueryJob;
    handler.m_finishJobFunc = finishRayCastQueryJob;
    handler.initProcessJobFuncs(processFuncs, hkpRayCastQueryJob::RAYCAST_QUERY_JOB_END);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_SHAPE_RAYCAST, hkCpuShapeRayCastJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_WORLD_RAYCAST, hkCpuWorldRayCastJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST, hkCpuKdTreeBuildJobFast);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_JOB, hkCpuKdTreeBuildFastDistributedJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_SUB_JOB, hkCpuKdTreeBuildFastDistributedSubJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_SETUP_JOB, hkCpuKdTreeBuildSetupJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_KD_TREE_BUILD_COORDINATOR_JOB, hkCpuKdTreeBuildCoordinatorJob);
    handler.registerProcessJobFunc(hkpRayCastQueryJob::RAYCAST_QUERY_AUTO_RAY_BUNDLE, hkCpuAutoRayBundleJob);
    queue->registerJobHandler(static_cast<hkJobType>(3), handler);
}

hkJobQueue::JobPopFuncResult hkpShapeRayCastJob::popJobTask(hkpShapeRayCastJob & out)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 80 };
        out.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpWorldRayCastJob::popJobTask(hkpWorldRayCastJob & out)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 64 };
        out.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        m_useRayBundles = 0;
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

void hkpRayCastQueryJob::atomicIncrementAndReleaseSemaphore() const
{
    if (m_jobDoneFlag)
    {
        hkCriticalSection::atomicExchangeAdd(m_jobDoneFlag, 1);
    }
    if (m_semaphore)
    {
        hkSemaphore::release(m_semaphore, 1);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */
