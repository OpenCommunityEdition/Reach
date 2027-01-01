#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok/hkpdynamics/hkpCpuAgentSectorJob.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpPhysicsCommandMachine.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuAgentSectorJob.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename T>
void hkCheckDeterminismUtil::checkMt(int id, T const & value)
{
}

hkpDeferredConstraintOwner::hkpDeferredConstraintOwner()
{
    m_constraintInfo.clear();
    m_numConstraintsChanged = 0;
    m_callbackRequestForAddConstraint = 0;
}

void hkpDeferredConstraintOwner::addConstraintToCriticalLockedIsland(hkpConstraintInstance * constraint)
{
    m_lastConstraint = constraint;
    m_numConstraintsChanged = m_numConstraintsChanged + 1;
}

void hkpDeferredConstraintOwner::removeConstraintFromCriticalLockedIsland(hkpConstraintInstance * constraint)
{
    m_lastConstraint = constraint;
    m_numConstraintsChanged = m_numConstraintsChanged - 1;
}

void hkpDeferredConstraintOwner::addCallbackRequest(hkpConstraintInstance * constraint, int request)
{
    if (constraint->m_internal)
    {
        constraint->m_internal->m_callbackRequest |= request;
    }
    else
    {
        m_callbackRequestForAddConstraint = m_callbackRequestForAddConstraint | request;
    }
}

hkJobQueue::JobStatus hkCpuAgentSectorJob(
    hkpMtThreadStructure & tl,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & jobQueueEntry)
{
    hkpAgentBaseJob & job = reinterpret_cast<hkpAgentBaseJob &>(jobQueueEntry);
    hkpProcessCollisionInput inputCopy(tl.m_collisionInput);
    inputCopy.m_stepInfo = job.m_stepInfo;

    hkpDeferredConstraintOwner constraintOwner;
    hkpProcessCollisionOutput processOutput(&constraintOwner);

    hkCheckDeterminismUtil::checkMt(0xf0000060, job.m_numEntries);

    if (job.m_jobSubType == hkpDynamicsJob::DYNAMICS_JOB_AGENT_SECTOR)
    {
        hkpAgentSectorJob & sectorJob = static_cast<hkpAgentSectorJob &>(job);
        hkpSimulationIsland * island = job.m_island;

        HK_MONITOR_TIMER("TtNarrowPhase");

        island->markAllEntitiesReadOnly();
        island->getMultiThreadCheck().markForRead(hkMultiThreadCheck::RECURSIVE);

        {
            hkpAgentNnTrack * track = &island->m_agentNnTrack;
            int sectorIndex = sectorJob.m_numEntriesProcessed;

            hkCheckDeterminismUtil::checkMt(0xf0000071, track->m_sectors.getSize());
            hkCheckDeterminismUtil::checkMt(0xf0000072, sectorJob.m_numEntriesProcessed);

            int numSectorsLeft = job.m_numEntries - 1;
            hkpAgentNnEntry * entry = track->m_sectors[sectorIndex]->getBegin();
            int sectorSize = track->getSectorSize(sectorIndex);
            hkpAgentNnEntry * endEntry = hkAddByteOffset(entry, sectorSize);
            hkpAgentNnEntry * nextEntry = hkAddByteOffset(entry, 128);
            hkpAgentNnEntry * prefetchEntry = hkAddByteOffset(nextEntry, 128);

            if (nextEntry >= endEntry)
            {
                nextEntry = HK_NULL;
                prefetchEntry = HK_NULL;
            }
            else if (prefetchEntry >= endEntry)
            {
                prefetchEntry = HK_NULL;
            }

            do
            {
                hkCheckDeterminismUtil::checkMt(0xad000405, hkGetRigidBody(entry->getCollidableA())->getUid());
                hkCheckDeterminismUtil::checkMt(0xad000406, hkGetRigidBody(entry->getCollidableB())->getUid());
                hkCheckDeterminismUtil::checkMt(0xad000407, hkGetRigidBody(entry->getCollidableA())->m_storageIndex);
                hkCheckDeterminismUtil::checkMt(0xad000408, hkGetRigidBody(entry->getCollidableB())->m_storageIndex);

                hkCpuProcessAgentHelperFunc(entry, inputCopy, processOutput, tl.m_simulation);

                if (constraintOwner.m_numConstraintsChanged == 0)
                {
                    constraintOwner.m_callbackRequestForAddConstraint = 0;
                }
                else if (constraintOwner.m_numConstraintsChanged > 0)
                {
                    constraintOwner.m_commandQueue.addCommand(
                        hkpDualObjectPhysicsCommand<hkpPhysicsCommand::TYPE_ADD_CONSTRAINT, hkpConstraintInstance *, int>(
                            constraintOwner.m_lastConstraint,
                            constraintOwner.m_callbackRequestForAddConstraint));
                    constraintOwner.m_callbackRequestForAddConstraint = 0;
                }
                else
                {
#line 97
                    HK_ASSERT(0xf0235456, constraintOwner.m_callbackRequestForAddConstraint == 0);
                    constraintOwner.m_commandQueue.addCommand(
                        hkpSingleObjectPhysicsCommand<hkpPhysicsCommand::TYPE_REMOVE_CONSTRAINT, hkpConstraintInstance *>(
                            constraintOwner.m_lastConstraint));
                }
                constraintOwner.m_numConstraintsChanged = 0;

                entry = nextEntry;
                nextEntry = prefetchEntry;

                if (hkMemoryStateIsOutOfMemory(4))
                {
                    break;
                }

                if (prefetchEntry != HK_NULL)
                {
                    prefetchEntry = hkAddByteOffset(prefetchEntry, 128);
                    if (prefetchEntry >= endEntry)
                    {
                        sectorIndex++;
                        numSectorsLeft--;
                        if (numSectorsLeft >= 0)
                        {
                            hkpAgentNnSector * nextSector = track->m_sectors[sectorIndex];
                            prefetchEntry = nextSector->getBegin();
                            if (numSectorsLeft > 0)
                            {
                                hkMath::forcePrefetch<512>(track->m_sectors[sectorIndex + 1]);
                            }
                            sectorSize = track->getSectorSize(sectorIndex);
                            endEntry = hkAddByteOffset(prefetchEntry, sectorSize);
                        }
                        else
                        {
                            prefetchEntry = HK_NULL;
                            continue;
                        }
                    }

                    const int a = 16;
                    const int c = 224;
                    const int b = 208;
                    hkMath::prefetch128(prefetchEntry->m_contactMgr);
                    hkMath::prefetch128(prefetchEntry->getCollidableA());
                    hkMath::prefetch128(hkAddByteOffsetConst(prefetchEntry->getCollidableA(), b));
                    hkMath::prefetch128(prefetchEntry->getCollidableB());
                    hkMath::prefetch128(hkAddByteOffsetConst(prefetchEntry->getCollidableB(), b));
                }
            }
            while (entry != HK_NULL);
        }

        if (job.m_sectorHeader == HK_NULL)
        {
            hkpConstraintInfo * ci = &constraintOwner.m_constraintInfo;
            int isNonEmpty = ci->m_maxSizeOfSchema | ci->m_numSolverElemTemps | ci->m_numSolverResults | ci->m_sizeOfSchemas;
            if (isNonEmpty != 0 || constraintOwner.m_commandQueue.m_size != 0)
            {
                island->m_allowIslandLocking = 1;
                island->getMultiThreadCheck().unmarkForRead();
                tl.m_world->lockIslandForConstraintUpdate(island);
                island->m_constraintInfo.merge(*ci);
                if (constraintOwner.m_commandQueue.m_size != 0)
                {
                    hkPhysicsCommandMachineProcess(tl.m_world, constraintOwner.m_commandQueue.m_commands, constraintOwner.m_commandQueue.m_size);
                }
                tl.m_world->unlockIslandForConstraintUpdate(island);
                island->getMultiThreadCheck().markForRead(hkMultiThreadCheck::RECURSIVE);
                island->m_allowIslandLocking = 0;
            }
        }
        else
        {
            hkpAgentSectorHeader::JobInfo * info = job.m_sectorHeader->getJobInfo(job.m_sectorIndex);
            info->m_constraintInfo = constraintOwner.m_constraintInfo;
            int commandSize = constraintOwner.m_commandQueue.m_size;
            if (commandSize != 0)
            {
                hkString::memCpy16(info->m_commandQueue.m_commands, constraintOwner.m_commandQueue.m_commands, commandSize >> 4);
                info->m_commandQueue.m_size = commandSize;
            }
        }

        island->getMultiThreadCheck().unmarkForRead();
        island->unmarkAllEntitiesReadOnly();

        HK_MONITOR_TIMER("EtNarrowPhase");
    }
    else
    {
        HK_MONITOR_TIMER("TtNarrowPhaseTOI");

        hkpAgentNnEntryJob & nnJob = static_cast<hkpAgentNnEntryJob &>(job);
        int firstEntryIndex = job.m_sectorIndex * job.m_maxEntriesPerJob;

        for (int i = 0; i < job.m_numEntries; ++i)
        {
            hkpAgentNnEntry * entry = const_cast<hkpAgentNnEntry *>(reinterpret_cast<hkpAgentNnEntry const *>(job.m_entries[firstEntryIndex + i]));

            hkCheckDeterminismUtil::checkMt(0xad000401, hkGetRigidBody(entry->getCollidableA())->getUid());
            hkCheckDeterminismUtil::checkMt(0xad000402, hkGetRigidBody(entry->getCollidableB())->getUid());
            hkCheckDeterminismUtil::checkMt(0xad000403, hkGetRigidBody(entry->getCollidableA())->m_storageIndex);
            hkCheckDeterminismUtil::checkMt(0xad000404, hkGetRigidBody(entry->getCollidableB())->m_storageIndex);

            if (nnJob.m_isToi)
            {
                inputCopy.m_collisionQualityInfo = inputCopy.m_dispatcher->getCollisionQualityInfo(7);
                inputCopy.m_createPredictiveAgents = inputCopy.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useContinuousPhysics;
            }
            else
            {
                inputCopy.m_collisionQualityInfo = inputCopy.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
                inputCopy.m_createPredictiveAgents = inputCopy.m_collisionQualityInfo->m_useContinuousPhysics;
            }

            processOutput.reset();
            hkAgentNnMachine_ProcessAgent(entry, inputCopy, processOutput, entry->m_contactMgr);

            if (!processOutput.isEmpty())
            {
                hkpCollidable * collA = entry->getCollidableA();
                hkpCollidable * collB = entry->getCollidableB();
                entry->m_contactMgr->processContact(*collA, *collB, inputCopy, processOutput);
            }

            if (processOutput.hasToi())
            {
#line 236
                HK_ASSERT(0xf0324f54, inputCopy.m_stepInfo.m_startTime <= processOutput.m_toi.m_time);
#line 237
                HK_ASSERT2(0xad876fdd, processOutput.m_toi.m_time >= tl.m_simulation->getCurrentTime(), "Generating a TOI event before hkpWorld->m_currentTime.");
                hkCriticalSectionLock lock(&tl.m_simulation->m_toiEventsCriticalSection);
                tl.m_simulation->addToiEvent(processOutput, *entry);
            }

            if (constraintOwner.m_numConstraintsChanged == 0)
            {
                constraintOwner.m_callbackRequestForAddConstraint = 0;
            }
            else if (constraintOwner.m_numConstraintsChanged > 0)
            {
                constraintOwner.m_commandQueue.addCommand(
                    hkpDualObjectPhysicsCommand<hkpPhysicsCommand::TYPE_ADD_CONSTRAINT, hkpConstraintInstance *, int>(
                        constraintOwner.m_lastConstraint,
                        constraintOwner.m_callbackRequestForAddConstraint));
                constraintOwner.m_callbackRequestForAddConstraint = 0;
            }
            else
            {
#line 255
                HK_ASSERT(0xf0235456, constraintOwner.m_callbackRequestForAddConstraint == 0);
                constraintOwner.m_commandQueue.addCommand(
                    hkpSingleObjectPhysicsCommand<hkpPhysicsCommand::TYPE_REMOVE_CONSTRAINT, hkpConstraintInstance *>(
                        constraintOwner.m_lastConstraint));
            }
            constraintOwner.m_numConstraintsChanged = 0;

            if (hkMemoryStateIsOutOfMemory(5))
            {
                break;
            }
        }

        {
            hkpAgentSectorHeader::JobInfo * info = job.m_sectorHeader->getJobInfo(job.m_sectorIndex);
            info->m_constraintInfo = constraintOwner.m_constraintInfo;
            int commandSize = constraintOwner.m_commandQueue.m_size;
            if (commandSize != 0)
            {
                hkString::memCpy16(info->m_commandQueue.m_commands, constraintOwner.m_commandQueue.m_commands, commandSize >> 4);
                info->m_commandQueue.m_size = commandSize;
            }
        }

        HK_MONITOR_TIMER("EtNarrowPhaseTOI");
    }

    hkCheckDeterminismUtil::checkMt(0xf0000076, 0xbdbdbdbdUL);

    return jobQueue.finishJobAndGetNextJob(reinterpret_cast<hkJobQueue::JobQueueEntry *>(&job), jobQueueEntry, hkJobQueue::WAIT_FOR_NEXT_JOB);
}
