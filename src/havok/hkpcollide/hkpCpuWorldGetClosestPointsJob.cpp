#define HK_LIBRARY_BUILD

/* ---------- headers */

#include "havok\hkpcollide\hkpCpuWorldGetClosestPointsJob.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpCpuPairGetClosestPointsJob.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\CollisionQuery\\Cpu\\hkpCpuWorldGetClosestPointsJob.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkJobQueue::JobStatus hkCpuWorldGetClosestPointsJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCollQueryWorldGetClosestPoints");

    hkpWorldGetClosestPointsJob * jobIn = reinterpret_cast<hkpWorldGetClosestPointsJob *>(&nextJobOut);
    hkInplaceArrayAligned16<hkpBroadPhaseHandlePair, 256> broadPhasePairs(0);
    hkpPairGetClosestPointsCommand * pairCommandsOut = jobIn->m_pairCommands;
    int pairCmdCapacity = jobIn->m_pairCommandsCapacity;
    jobIn->m_numTasks = 0;

    hkpWorldGetClosestPointsCommand const * cmd = jobIn->m_commandArray;
    for (int i = 0; i < jobIn->m_numCommands; i++)
    {
        broadPhasePairs.clear();

        hkAabb aabb;
        hkpShape const * shapePtr = cmd->m_collidable->getShape();
        hkTransform const * collidableTransform = &cmd->m_collidable->getTransform();
        hkpBroadPhase const * bpRef = jobIn->m_broadPhase;
        float expandTol = jobIn->m_tolerance - jobIn->m_collisionInput->getTolerance() * 0.5f;
        shapePtr->getAabb(*collidableTransform, expandTol, aabb);
        bpRef->querySingleAabb(aabb, broadPhasePairs);

        int bpPairCount = broadPhasePairs.getSize();
        hkpPairGetClosestPointsCommand * cmds = hkAllocateChunk<hkpPairGetClosestPointsCommand>(bpPairCount, 2);
        int numCommands = 0;

        hkpBroadPhaseHandlePair * pairItem = broadPhasePairs.begin();
        hkpPairGetClosestPointsCommand * outCmdPtr = cmds;
        for (int j = 0; j < broadPhasePairs.getSize(); j++)
        {
            hkpTypedBroadPhaseHandle const * bpHandle = static_cast<hkpTypedBroadPhaseHandle const *>(pairItem->m_b);
            hkpCollidable const * colB = static_cast<hkpCollidable const *>(bpHandle->getOwner());
            if (colB != cmd->m_collidable)
            {
                outCmdPtr->m_collidableA = cmd->m_collidable;
                outCmdPtr->m_collidableB = colB;
                outCmdPtr->m_results = cmd->m_resultsOut;
                outCmdPtr->m_resultsCapacity = cmd->m_resultsCapacity;
                outCmdPtr->m_indexIntoSharedResults = const_cast<unsigned int *>(&cmd->m_numResultsOut);
                outCmdPtr++;
                numCommands++;
            }
            pairItem++;
        }

        if (numCommands > 0)
        {
            hkpPairGetClosestPointsJob pairJob;
            pairJob.m_tolerance = jobIn->m_tolerance;
            if (jobIn->m_pairCommands && pairCmdCapacity >= numCommands)
            {
                hkString::memCpy16NonEmpty(pairCommandsOut, cmds, numCommands * (sizeof(hkpPairGetClosestPointsCommand) / 16));
                pairJob.m_jobHeader = jobIn->m_jobHeader;
                pairJob.m_commandArray = pairCommandsOut;
                pairJob.m_numCommands = numCommands;
                pairJob.m_numCommandsPerTask = 256;
                pairJob.m_semaphore = jobIn->m_semaphore;
                pairJob.m_collisionInput = jobIn->m_collisionInput;
                pairJob.m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
                jobQueue.addJob(pairJob, hkJobQueue::PRIORITY_LOW);
                pairCommandsOut += numCommands;
                pairCmdCapacity -= numCommands;
                jobIn->m_numTasks++;
            }
            else
            {
                if (jobIn->m_pairCommands)
                {
#line 152
                    HK_WARN_ONCE(0xaf3541e1, "hkpWorldGetClosestPointsJob.m_pairGetClosestPointsCommandBuffer overflow. Reverting back to (slower) local variant.");
                }
                hkCpuPairGetClosestPointsImplementation(pairJob, *pairJob.m_collisionInput, cmds, numCommands);
            }
        }

        hkDeallocateChunk<hkpPairGetClosestPointsCommand>(cmds, bpPairCount, 2);
        cmd++;
    }

    HK_MONITOR_TIMER("Et");

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}
