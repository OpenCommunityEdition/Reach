/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpcollide/hkpCpuKdTreeBuildJob.h"

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkinternal/hkKdTree.h"
#include "havok/hkinternal/hkKdTreeBuilder.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"
#include "havok/hkpcollide/hkpCollidableMediator.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpRayCastQueryJobQueueUtils.h"
#include "havok/hkpcollide/hkpRayCastQueryJobUtils.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void hkSetupKdTreeBuildSubJob(
    hkpKdTreeBuildDistributedJob const & buildJob,
    hkKdTreeBuildInput::BuildRecursiveInput const & input,
    hkpKdTreeBuildDistributedSubJob & subJob);

/* ---------- globals */

/* ---------- public code */

hkpKdTreeBuildDistributedSubJob::hkpKdTreeBuildDistributedSubJob()
    : hkpRayCastQueryJob(RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_SUB_JOB, sizeof(hkpKdTreeBuildDistributedSubJob))
{
    m_numNodesOut = HK_NULL;
}

hkpKdTreeBuildSetupJob::hkpKdTreeBuildSetupJob()
    : hkpKdTreeBuildDistributedJob(HK_NULL)
{
    m_buildDistributed = 0;
    m_jobSubType = RAYCAST_QUERY_KD_TREE_BUILD_SETUP_JOB;
    m_size = sizeof(hkpKdTreeBuildSetupJob);
}

hkpKdTreeBuildSetupJob::~hkpKdTreeBuildSetupJob()
{
}

void hkSetupKdTreeBuildSubJob(
    hkpKdTreeBuildDistributedJob const & buildJob,
    hkKdTreeBuildInput::BuildRecursiveInput const & input,
    hkpKdTreeBuildDistributedSubJob & subJob)
{
    subJob.m_jobHeader = buildJob.m_jobHeader;
    subJob.m_buffers.m_left = input.m_buffers->m_left;
    subJob.m_buffers.m_right = input.m_buffers->m_right;
    subJob.m_currentBuffer = input.m_currentBuffer;
    subJob.m_currentNodeIdx = input.m_currentNodeIdx;
    subJob.m_startPrimIdx = input.m_startPrimIdx;
    subJob.m_endPrimIdx = input.m_endPrimIdx;
    subJob.m_bounds = input.m_bounds;
    subJob.m_semaphore = buildJob.m_semaphore;
    subJob.m_projEntOut = static_cast<hkKdTreeProjectedEntry *>(buildJob.m_nodeIndices);
}

hkJobQueue::JobStatus hkCpuKdTreeBuildJobFast(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCpuKdTreeFastBuild");

    hkpKdTreeBuildJobFast & jobIn = reinterpret_cast<hkpKdTreeBuildJobFast &>(nextJobOut);
    int nodeCount = 0;
    hkKdTreeBuildInput::WorkingSet workSet;
    workSet.m_left = jobIn.m_buffers.m_left;
    workSet.m_right = jobIn.m_buffers.m_right;
    int maxNumNodes = jobIn.m_maxNodeIdx;

    hkKdTreeBuildingUtils::buildTree(
        workSet,
        jobIn.m_nodesOut,
        jobIn.m_projEntOut,
        jobIn.m_numPrimitives,
        jobIn.m_numAvailableEmptyNodes,
        maxNumNodes,
        nodeCount);

    *jobIn.m_numNodesOut = nodeCount;

    HK_MONITOR_TIMER("Et");

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuKdTreeBuildFastDistributedJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCpuKdTreeBuildFastDistributed");
    hkTimeFunctionHelper timing;

    hkpKdTreeBuildDistributedJob & jobIn = reinterpret_cast<hkpKdTreeBuildDistributedJob &>(nextJobOut);
    hkKdTreeBuildInput::WorkingSet workSet;
    workSet.m_left = static_cast<hkKdTreeProjectedEntry *>(jobIn.m_tree);
    workSet.m_right = static_cast<hkKdTreeProjectedEntry *>(jobIn.m_nodes);

    if (jobIn.m_numPrimitives < 8)
    {
        int emptyCount = static_cast<int>(reinterpret_cast<hkUlong>(jobIn.m_extraData));
        int numNodes;
        hkKdTreeBuildingUtils::buildTree(
            workSet,
            static_cast<hkKdTreeNode *>(jobIn.m_primitives),
            static_cast<hkKdTreeProjectedEntry *>(jobIn.m_nodeIndices),
            static_cast<int>(reinterpret_cast<hkUlong>(jobIn.m_treeData)),
            jobIn.m_numPrimitives,
            emptyCount,
            numNodes);

        int * numNodesPtr = static_cast<int *>(jobIn.m_primIndices);
        if (numNodesPtr)
        {
            numNodesPtr[0] = numNodes;
            numNodesPtr[1] = numNodes;
            numNodesPtr[2] = numNodes;
            numNodesPtr[3] = numNodes;
        }
    }
    else
    {
        hkKdTreeProjectedEntry aabbBounds;
        aabbBounds.reset();

        hkKdTreeBuildInput::BuildRecursiveInput splitInputs[4];
        hkKdTreeBuildInput::WorkingSet branchBuffers[4];
        splitInputs[0].m_buffers = &branchBuffers[0];
        splitInputs[1].m_buffers = &branchBuffers[1];
        splitInputs[2].m_buffers = &branchBuffers[2];
        splitInputs[3].m_buffers = &branchBuffers[3];
        int * & jobSizes = reinterpret_cast<int * &>(jobIn.m_buildContext);
        hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::splitTreeBuilding(
            workSet,
            static_cast<hkKdTreeNode *>(jobIn.m_primitives),
            static_cast<int>(reinterpret_cast<hkUlong>(jobIn.m_treeData)),
            jobIn.m_numPrimitives,
            splitInputs,
            jobSizes,
            aabbBounds);

        hkpKdTreeBuildDistributedSubJob treeSubJobs[4];
        int emptySplit = static_cast<int>(reinterpret_cast<hkUlong>(jobIn.m_extraData)) / 4;
        int subOffset = 8;

        int taskIdx;
        for (taskIdx = 0; taskIdx < 4; ++taskIdx)
        {
            hkSetupKdTreeBuildSubJob(jobIn, splitInputs[taskIdx], treeSubJobs[taskIdx]);
            treeSubJobs[taskIdx].m_numNodesOut = jobIn.m_primIndices
                ? (static_cast<int *>(jobIn.m_primIndices) + taskIdx)
                : HK_NULL;
            treeSubJobs[taskIdx].m_nodesOut = static_cast<hkKdTreeNode *>(jobIn.m_primitives) + subOffset;
            jobSizes[taskIdx] += emptySplit + (emptySplit & 1);
            subOffset += jobSizes[taskIdx];
            treeSubJobs[taskIdx].m_numAvailableEmptyNodes = emptySplit;
        }

        treeSubJobs[3].m_numAvailableEmptyNodes =
            static_cast<int>(reinterpret_cast<hkUlong>(jobIn.m_extraData)) - 3 * emptySplit;

        if (!(treeSubJobs[0].m_startPrimIdx == 0) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x49cc2ae4, "buildSubJob[0].m_startPrimIdx == 0",
            ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp", 123))
        {
            __debugbreak();
        }
        if (!(treeSubJobs[0].m_endPrimIdx == treeSubJobs[1].m_startPrimIdx) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x49cc2ae5, "buildSubJob[0].m_endPrimIdx == buildSubJob[1].m_startPrimIdx",
            ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp", 124))
        {
            __debugbreak();
        }
        if (!(treeSubJobs[1].m_endPrimIdx == treeSubJobs[2].m_startPrimIdx) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x49cc2ae6, "buildSubJob[1].m_endPrimIdx == buildSubJob[2].m_startPrimIdx",
            ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp", 125))
        {
            __debugbreak();
        }
        if (!(treeSubJobs[2].m_endPrimIdx == treeSubJobs[3].m_startPrimIdx) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x49cc2ae7, "buildSubJob[2].m_endPrimIdx == buildSubJob[3].m_startPrimIdx",
            ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp", 126))
        {
            __debugbreak();
        }
        if (!(treeSubJobs[3].m_endPrimIdx == jobIn.m_numPrimitives) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x49cc2ae8, "buildSubJob[3].m_endPrimIdx == buildJob.m_numPrimitives",
            ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuKdTreeBuildJob.cpp", 127))
        {
            __debugbreak();
        }

        jobIn.m_jobHeader->m_openJobs = 4;

        __declspec(align(16)) char queueDataBuf[352];
        hkJobQueue::DynamicData * data = jobQueue.lockQueue(queueDataBuf);
        jobQueue.addJobQueueLocked(data, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(treeSubJobs[0]), hkJobQueue::PRIORITY_HIGH);
        jobQueue.addJobQueueLocked(data, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(treeSubJobs[1]), hkJobQueue::PRIORITY_HIGH);
        jobQueue.addJobQueueLocked(data, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(treeSubJobs[2]), hkJobQueue::PRIORITY_HIGH);
        jobQueue.addJobQueueLocked(data, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(treeSubJobs[3]), hkJobQueue::PRIORITY_HIGH);
        jobQueue.unlockQueue(data);
    }

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuKdTreeBuildFastDistributedSubJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCpuKdTreeBuildFastDistributedSub");
    hkTimeFunctionHelper timing;

    hkpKdTreeBuildDistributedSubJob & treeJob = reinterpret_cast<hkpKdTreeBuildDistributedSubJob &>(nextJobOut);
    hkKdTreeBuildInput::WorkingSet workBuffers;
    workBuffers.m_left = treeJob.m_buffers.m_left;
    workBuffers.m_right = treeJob.m_buffers.m_right;

    hkKdTreeBuildInput::BuildRecursiveInput recIn;
    recIn.m_buffers = &workBuffers;
    recIn.m_currentBuffer = treeJob.m_currentBuffer;
    recIn.m_startPrimIdx = treeJob.m_startPrimIdx;
    recIn.m_endPrimIdx = treeJob.m_endPrimIdx;
    recIn.m_bounds = treeJob.m_bounds;
    recIn.m_currentNodeIdx = treeJob.m_currentNodeIdx;

    hkKdTreeBuilderSparseWriter kdWriter;
    recIn.m_writer = &kdWriter;

    hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::checkBuildRecursiveInput(recIn);

    int startNodeIdx = 1;
    int reservedEmpty = treeJob.m_numAvailableEmptyNodes;
    hkKdTreeNode * subNodesPtr = treeJob.m_nodesOut;

    int numBuiltNodes = hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::buildTreeRecursive(
        recIn,
        reinterpret_cast<hkKdTreeBuildInput::TreeStream *>(&subNodesPtr),
        treeJob.m_projEntOut,
        startNodeIdx,
        reservedEmpty);

    numBuiltNodes += 2;
    *treeJob.m_numNodesOut = numBuiltNodes;

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuKdTreeBuildCoordinatorJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCpuKdTreeBuildCoord");
    hkTimeFunctionHelper profiler;

    hkpKdTreeBuildCoordinatorJob & treeJob = reinterpret_cast<hkpKdTreeBuildCoordinatorJob &>(nextJobOut);
    const int MAX_JOBS = 4;
    hkpKdTreeBuildSetupJob subJobs[MAX_JOBS];

    int numSetup = hkMath::min2(MAX_JOBS, treeJob.m_numPrimitives);
    treeJob.m_jobHeader->m_openJobs = numSetup;

    if (numSetup > 0)
    {
        hkInitKdTreeBuildJob(treeJob, subJobs[0]);
        subJobs[0].m_buildDistributed = 1;

        hkKdTreeRayCastJobUtil::initializeBuildSetupJobs(
            treeJob.m_collidables,
            treeJob.m_numPrimitives,
            static_cast<hkKdTreeProjectedEntry *>(treeJob.m_tree),
            treeJob.m_semaphore,
            numSetup,
            subJobs);

        __declspec(align(16)) char dynamicDataStorage[352];
        hkJobQueue::DynamicData * data = jobQueue.lockQueue(dynamicDataStorage);
        for (int i = 0; i < numSetup; ++i)
        {
            jobQueue.addJobQueueLocked(data, reinterpret_cast<hkJobQueue::JobQueueEntry const &>(subJobs[i]), hkJobQueue::PRIORITY_HIGH);
        }
        jobQueue.unlockQueue(data);
    }

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuKdTreeBuildSetupJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCpuKdTreeBuildSetup");
    hkTimeFunctionHelper timeHelper;

    hkpKdTreeBuildSetupJob & subJob = reinterpret_cast<hkpKdTreeBuildSetupJob &>(nextJobOut);
    hkArray<hkpCollidable const *> primitives(subJob.m_collidables, subJob.m_numCollidables, subJob.m_numCollidables);
    hkpCollidableMediator mediator(primitives, HK_NULL);

    hkKdTreeBuildingUtils::projectPrimitives(
        &mediator,
        subJob.m_numNodes,
        subJob.m_numCollidables,
        static_cast<hkKdTreeProjectedEntry *>(subJob.m_projectedEntries));

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

/* ---------- private code */

/* ---------- reverse engineering */
