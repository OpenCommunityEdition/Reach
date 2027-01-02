#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok/hkpdynamics/hkpMultithreadedSimulation.h"
#include "havok/hkpdynamics/hkpContinuousSimulation.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpCpuAgentSectorJob.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpCpuSolveConstraintsJobs.h"
#include "havok/hkpdynamics/hkpDefaultWorldMaintenanceMgr.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldMemoryUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldObject.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkpcollide/hkpWeldingUtility.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkJobThreadPool.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\hkpMultithreadedSimulation.cpp"

/* ---------- external declarations */

extern "C" void hkSolveUpload();

extern hkJobQueue::JobStatus integrateJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuBuildAccumulatorsJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuBuildJacobiansJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSolveConstraintsJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSolveApplyGravityJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSolveConstraintBatchJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSolveIntegrateVelocitiesJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSolveExportResultsJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuIntegrateMotionJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuSplitSimulationIslandJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

extern hkJobQueue::JobStatus hkCpuPostCollideJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue * jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut);

/* ---------- definitions */

template<>
struct hkIsPodType<hkBool> : public hkTraitBool<true>
{
};

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template<typename T>
T hkSelectOther(T a, T b, T c)
{
    return reinterpret_cast<T>((reinterpret_cast<hkUlong>(a) ^ reinterpret_cast<hkUlong>(b)) ^ reinterpret_cast<hkUlong>(c));
}

namespace
{
    struct EntryAndIsland
    {
        hkpAgentNnEntry * m_entry;
        hkpSimulationIsland * m_island;
    };
}

struct hkpIslandsAgentEntriesInfo
{
    static void * operator new(unsigned int n, void * ptr)
    {
#line 1075
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpIslandsAgentEntriesInfo));
        return ptr;
    }

    hkpIslandsAgentEntriesInfo()
        : m_island(HK_NULL)
        , m_numEntries(0)
        , m_firstEntryIdx(0)
        , m_nextEntryIdx(0)
        , m_job(HK_NULL)
        , m_unused(0)
    {
    }

    hkpSimulationIsland * m_island;
    int m_numEntries;
    int m_firstEntryIdx;
    int m_nextEntryIdx;
    hkpAgentNnEntryJob * m_job;
    int m_unused;
};

/* ---------- inline definitions emitted in this TU */

hkpTypedBroadPhaseHandle * hkpTypedBroadPhaseHandlePair::getElementA() const
{
    return m_a;
}

hkpTypedBroadPhaseHandle * hkpTypedBroadPhaseHandlePair::getElementB() const
{
    return m_b;
}

extern hkpWorldObject * hkGetWorldObject(hkpCollidable const * collidable);

hkpRigidBody * hkGetRigidBodyUnchecked(hkpCollidable const * collidable)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"
#line 25
    HK_ASSERT2(0xad904061, collidable->getType() == hkpWorldObject::BROAD_PHASE_ENTITY, "Collidable is not of the rigid body type.");
#pragma pop_macro("__FILE_HAVOK__")
    return static_cast<hkpRigidBody *>(hkGetWorldObject(collidable));
}

void hkpSimulationIsland::markAllEntitiesReadOnly() const
{
    for (int i = 0; i < m_entities.getSize(); ++i)
    {
        m_entities[i]->markForRead();
    }
}

void hkpSimulationIsland::unmarkAllEntitiesReadOnly() const
{
    for (int i = 0; i < m_entities.getSize(); ++i)
    {
        m_entities[i]->unmarkForRead();
    }
}

hkpDynamicsJob::hkpDynamicsJob(JobSubType subType, unsigned short size, hkpDynamicsJob const & other, hkJobSpuType spuType)
    : hkJob(HK_JOB_TYPE_DYNAMICS, subType, static_cast<unsigned char>(size), spuType)
{
    m_islandIndex = other.m_islandIndex;
    m_island = other.m_island;
    m_taskHeader = other.m_taskHeader;
    m_simulation = other.m_simulation;
}

hkpPostCollideJob::hkpPostCollideJob(hkpAgentBaseJob const & job)
    : hkpDynamicsJob(DYNAMICS_JOB_POST_COLLIDE, sizeof(hkpPostCollideJob), job, HK_JOB_SPU_TYPE_DISABLED)
{
    m_islandIndex = job.m_islandIndex;
    m_sectorHeader = job.m_sectorHeader;
}

hkBool hkpProcessCollisionData::hasToi() const
{
    return m_toi.m_time != 3.40282e38f;
}

void hkCpuProcessAgentHelperFunc(
    hkpAgentNnEntry * entry,
    hkpProcessCollisionInput const & input,
    hkpProcessCollisionOutput & processOutput,
    hkpMultiThreadedSimulation * simulation)
{
    hkpCollidable * collA = entry->getCollidableA();
    hkpCollidable * collB = entry->getCollidableB();

    const_cast<hkpProcessCollisionInput &>(input).m_collisionQualityInfo =
        input.m_dispatcher->getCollisionQualityInfo(entry->m_collisionQualityIndex);
    const_cast<hkpProcessCollisionInput &>(input).m_createPredictiveAgents =
        input.m_collisionQualityInfo->m_useContinuousPhysics;

    processOutput.reset();
    hkAgentNnMachine_ProcessAgent(entry, input, processOutput, entry->m_contactMgr);

    if (!processOutput.isEmpty())
    {
        entry->m_contactMgr->processContact(*collA, *collB, input, processOutput);
    }

    if (processOutput.hasToi())
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Simulation/Multithreaded/Cpu/hkpCpuAgentSectorJob.h"
#line 48
        HK_ASSERT(0xf0324354, input.m_stepInfo.m_startTime <= processOutput.m_toi.m_time);
#line 49
        HK_ASSERT2(0xad8765dd, processOutput.m_toi.m_time >= simulation->getCurrentTime(), "Generating a TOI event before hkpWorld->m_currentTime.");
#pragma pop_macro("__FILE_HAVOK__")
        hkCriticalSectionLock lock(&simulation->m_toiEventsCriticalSection);
        simulation->addToiEvent(processOutput, *entry);
    }
}

/* ---------- helpers */

hkpAgentNnEntry * addAgentHelperFunc(
    hkpLinkedCollidable * collA,
    hkpLinkedCollidable * collB,
    hkpProcessCollisionInput const * input)
{
    hkpCollidableQualityType qualityA = collA->getQualityType();
    hkpCollidableQualityType qualityB = collB->getQualityType();
    signed char qualityIndex = input->m_dispatcher->getCollisionQualityIndex(qualityA, qualityB);
    if (qualityIndex == 0)
    {
        return HK_NULL;
    }

    hkpCollisionQualityInfo * collisionQualityInfo = input->m_dispatcher->getCollisionQualityInfo(qualityIndex);
    const_cast<hkpProcessCollisionInput *>(input)->m_createPredictiveAgents = collisionQualityInfo->m_useContinuousPhysics;
    return hkpWorldAgentUtil::addAgent(collA, collB, *input);
}

bool pairLessThan(hkpTypedBroadPhaseHandlePair const & p0, hkpTypedBroadPhaseHandlePair const & p1)
{
    hkpCollidable * c0 = static_cast<hkpCollidable *>(p0.getElementA()->getOwner());
    hkpCollidable * collA1 = static_cast<hkpCollidable *>(p1.getElementA()->getOwner());
    int uidA0 = hkGetRigidBodyUnchecked(c0)->getUid();
    int uidA1 = hkGetRigidBodyUnchecked(collA1)->getUid();
    if (uidA0 < uidA1)
    {
        return true;
    }
    if (uidA0 == uidA1)
    {
        hkpCollidable * b0 = static_cast<hkpCollidable *>(p0.getElementB()->getOwner());
        hkpCollidable * c1 = static_cast<hkpCollidable *>(p1.getElementB()->getOwner());
        int uidB = hkGetRigidBodyUnchecked(b0)->getUid();
        int uid1B = hkGetRigidBodyUnchecked(c1)->getUid();
        return uidB < uid1B;
    }
    return false;
}

void sortPairList(hkArray<hkpTypedBroadPhaseHandlePair> & pairs)
{
    hkpTypedBroadPhaseHandlePair * p = pairs.begin();
    hkpTypedBroadPhaseHandlePair * end = pairs.end();
    while (p < end)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(p->getElementA()->getOwner());
        hkpCollidable * collidableB = static_cast<hkpCollidable *>(p->getElementB()->getOwner());
        int idB;
        int broadPhaseIdA = collA->getBroadPhaseHandle()->m_id;
        idB = collidableB->getBroadPhaseHandle()->m_id;
        if (broadPhaseIdA > idB)
        {
            hkAlgorithm::swap<hkpBroadPhaseHandle *>(
                reinterpret_cast<hkpBroadPhaseHandle *&>(p->m_a),
                reinterpret_cast<hkpBroadPhaseHandle *&>(p->m_b));
        }
        ++p;
    }
    hkAlgorithm::quickSort(pairs.begin(), pairs.getSize(), pairLessThan);
}

hkBool less_hkSimulationIslandPtr(hkpSimulationIsland const * a, hkpSimulationIsland const * b)
{
    return a->m_entities[0]->getUid() < b->m_entities[0]->getUid();
}

hkpIslandsAgentEntriesInfo & getIslandEntriesInfo(
    hkpSimulationIsland * island,
    hkArray<hkpIslandsAgentEntriesInfo> & islandEntriesInfos)
{
    for (int i = 0; i < islandEntriesInfos.getSize(); ++i)
    {
        if (island == islandEntriesInfos[i].m_island)
        {
            return islandEntriesInfos[i];
        }
    }

    new (&islandEntriesInfos.expandOne()) hkpIslandsAgentEntriesInfo();
    islandEntriesInfos.back().m_island = island;
    return islandEntriesInfos.back();
}

/* ---------- public code */

hkJobQueue::JobStatus hkpMultiThreadedSimulation::processNextJob(
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & jobQueueEntry)
{
    hkpDynamicsJob & dynamicsJob = reinterpret_cast<hkpDynamicsJob &>(jobQueueEntry);
    hkJobQueue::JobStatus jobStatus;
    switch (dynamicsJob.m_jobSubType)
    {
    case hkpDynamicsJob::DYNAMICS_JOB_INTEGRATE:
        jobStatus = integrateJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_ACCUMULATORS:
        jobStatus = hkCpuBuildAccumulatorsJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK:
        jobStatus = hkpSingleThreadedJobsOnIsland::cpuFireJacobianSetupCallbackJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_BUILD_JACOBIANS:
        jobStatus = hkCpuBuildJacobiansJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINTS:
        jobStatus = hkCpuSolveConstraintsJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_APPLY_GRAVITY:
        jobStatus = hkCpuSolveApplyGravityJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH:
        jobStatus = hkCpuSolveConstraintBatchJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES:
        jobStatus = hkCpuSolveIntegrateVelocitiesJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SOLVE_EXPORT_RESULTS:
        jobStatus = hkCpuSolveExportResultsJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_INTEGRATE_MOTION:
        jobStatus = hkCpuIntegrateMotionJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_SPLIT_ISLAND:
        jobStatus = hkCpuSplitSimulationIslandJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_BROAD_PHASE:
        jobStatus = hkpSingleThreadedJobsOnIsland::cpuBroadPhaseJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_SECTOR:
    case hkpDynamicsJob::DYNAMICS_JOB_AGENT_NN_ENTRY:
        jobStatus = hkCpuAgentSectorJob(*dynamicsJob.m_simulation, jobQueue, jobQueueEntry);
        break;
    case hkpDynamicsJob::DYNAMICS_JOB_POST_COLLIDE:
        jobStatus = hkCpuPostCollideJob(*dynamicsJob.m_simulation, &jobQueue, jobQueueEntry);
        break;
    default:
#line 213
        HK_ASSERT2(0xafe1a256, 0, "Internal error - unknown job type");
        jobStatus = hkJobQueue::NO_JOBS_AVAILABLE;
        break;
    }
    return jobStatus;
}

void hkpMultiThreadedSimulation::MtPhantomBroadPhaseListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->markForWrite();
        phantom->addOverlappingCollidable(collB);
        phantom->unmarkForWrite();
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->markForWrite();
        phantom->addOverlappingCollidable(collA);
        phantom->unmarkForWrite();
    }
}

void hkpMultiThreadedSimulation::MtPhantomBroadPhaseListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->markForWrite();
        phantom->removeOverlappingCollidable(collB);
        phantom->unmarkForWrite();
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->markForWrite();
        phantom->removeOverlappingCollidable(collA);
        phantom->unmarkForWrite();
    }
}

void hkpMultiThreadedSimulation::MtEntityEntityBroadPhaseListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    hkpLinkedCollidable * collA = static_cast<hkpLinkedCollidable *>(pair.m_a->getOwner());
    hkpLinkedCollidable * collB = static_cast<hkpLinkedCollidable *>(pair.m_b->getOwner());
    hkpEntity * entityA = static_cast<hkpEntity *>(collA->getOwner());
    hkpEntity * entityB = static_cast<hkpEntity *>(collB->getOwner());

    if (m_simulation->m_useBroadPhaseBorder &&
        !entityA->isFixed() &&
        !entityB->isFixed() &&
        entityA->getSimulationIsland() != entityB->getSimulationIsland())
    {
        m_simulation->m_newPairs.pushBack(pair);
        return;
    }

    hkCheckDeterminismUtil::checkMt(0xf00000a0, 0xad765433U);
    hkCheckDeterminismUtil::checkMt(0xf00000a1, entityA->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf00000a2, entityB->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf00000a3, entityA->getUid());
    hkCheckDeterminismUtil::checkMt(0xf00000a4, entityB->getUid());

    addAgentHelperFunc(collA, collB, m_simulation->getWorld()->getCollisionInput());
}

void hkpMultiThreadedSimulation::MtEntityEntityBroadPhaseListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    hkpLinkedCollidable * collA = static_cast<hkpLinkedCollidable *>(pair.m_a->getOwner());
    hkpLinkedCollidable * collB = static_cast<hkpLinkedCollidable *>(pair.m_b->getOwner());
    hkpEntity * entityA = static_cast<hkpEntity *>(collA->getOwner());
    hkpEntity * entityB = static_cast<hkpEntity *>(collB->getOwner());

    if (m_simulation->m_useBroadPhaseBorder &&
        !entityA->isFixed() &&
        !entityB->isFixed() &&
        entityA->getSimulationIsland() != entityB->getSimulationIsland())
    {
        m_simulation->m_deletedPairs.pushBack(pair);
        return;
    }

    hkCheckDeterminismUtil::checkMt(0xf00000a5, 0xad765434U);
    hkCheckDeterminismUtil::checkMt(0xf00000a6, entityA->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf00000a7, entityB->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf00000a8, entityA->getUid());
    hkCheckDeterminismUtil::checkMt(0xf00000a9, entityB->getUid());

    if (hkpAgentNnEntry * entry = hkAgentNnMachine_FindAgent(collA, collB))
    {
        hkpWorldAgentUtil::removeAgent(entry);
    }
}

void hkpMultiThreadedSimulation::MtBroadPhaseBorderListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER &&
        pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        return;
    }
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->markForWrite();
        phantom->addOverlappingCollidable(collB);
        phantom->unmarkForWrite();
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->markForWrite();
        phantom->addOverlappingCollidable(collA);
        phantom->unmarkForWrite();
    }
}

void hkpMultiThreadedSimulation::MtBroadPhaseBorderListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER &&
        pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        return;
    }
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->markForWrite();
        phantom->removeOverlappingCollidable(collB);
        phantom->unmarkForWrite();
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->markForWrite();
        phantom->removeOverlappingCollidable(collA);
        phantom->unmarkForWrite();
    }
}

hkpMultiThreadedSimulation::hkpMultiThreadedSimulation(hkpWorld * world)
    : hkpContinuousSimulation(world)
    , m_newPairsCriticalSection(4000)
    , m_deletedPairsCriticalSection(4000)
    , m_toiEventsCriticalSection(4000)
    , m_phantomBroadPhaseCriticalSection(4000)
{
    m_jobQueueHandleForToiSolve = HK_NULL;
    m_useBroadPhaseBorder = false;

#line 441
    HK_ASSERT(0x1aa46876, m_world->m_broadPhaseDispatcher != HK_NULL);

    m_world->getBroadPhase()->enableMultiThreading(10000);

    m_entityEntityListener.m_simulation = this;
    m_phantomListener.m_criticalSection = &m_phantomBroadPhaseCriticalSection;
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_entityEntityListener, hkpWorldObject::BROAD_PHASE_ENTITY, hkpWorldObject::BROAD_PHASE_ENTITY);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomListener, hkpWorldObject::BROAD_PHASE_PHANTOM, hkpWorldObject::BROAD_PHASE_ENTITY);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomListener, hkpWorldObject::BROAD_PHASE_ENTITY, hkpWorldObject::BROAD_PHASE_PHANTOM);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomListener, hkpWorldObject::BROAD_PHASE_PHANTOM, hkpWorldObject::BROAD_PHASE_PHANTOM);

    m_borderListener.m_criticalSection = &m_phantomBroadPhaseCriticalSection;
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_borderListener, hkpWorldObject::BROAD_PHASE_ENTITY, hkpWorldObject::BROAD_PHASE_BORDER);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_borderListener, hkpWorldObject::BROAD_PHASE_BORDER, hkpWorldObject::BROAD_PHASE_ENTITY);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_borderListener, hkpWorldObject::BROAD_PHASE_PHANTOM, hkpWorldObject::BROAD_PHASE_BORDER);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_borderListener, hkpWorldObject::BROAD_PHASE_BORDER, hkpWorldObject::BROAD_PHASE_PHANTOM);
    world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_borderListener, hkpWorldObject::BROAD_PHASE_BORDER, hkpWorldObject::BROAD_PHASE_BORDER);
}

hkpMultiThreadedSimulation::~hkpMultiThreadedSimulation()
{
}

hkpStepResult hkpMultiThreadedSimulation::stepBeginSt(hkJobQueue * jobQueue, float deltaTime)
{
    m_world->markForWrite();
    HK_MONITOR_TIMER_LIST("LtPhysics", "StInit");

#line 552
    HK_ASSERT2(0xad000070, !m_world->areCriticalOperationsLocked(), "The world cannot be locked when calling stepWorldInitST()");
#line 553
    HK_ASSERT2(0xadef876d, !m_world->m_pendingOperationsCount, "No operatio\xe6ns may be pending on the hkpWorld::m_pendingOperations queue when calling stepWorldInitST");
#line 554
    HK_ASSERT2(0xadfefed7, hkGetOutOfMemoryState() == hkMemoryRouter::Allocator::MEMORY_STATE_OK, "All memory exceptions must be handled and the memory state flag must be set back to hkMemoryRouter::MEMORY_STATE_OK");
#line 555
    HK_ASSERT2(0xa0750079, isSimulationAtPsi(), "You may only call stepBeginSt when the simulation is at a PSI. Use isSimulationAtPsi() to check for this.");

    m_useBroadPhaseBorder = true;
    m_world->lockCriticalOperations();
    checkDeltaTimeIsOk(deltaTime);
    m_physicsDeltaTime = deltaTime;

    hkStepInfo stepInfo(m_currentPsiTime, m_currentPsiTime + m_physicsDeltaTime);
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;

    m_world->m_maintenanceMgr->performMaintenanceNoSplit(m_world, stepInfo);
    hkpWorldOperationUtil::cleanupDirtyIslands(m_world);

    hkpWorld::MemUsageInfo memInfo;
    m_world->getMemUsageForIntegration(memInfo);
    if (!hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize))
    {
        if (m_world->getMemoryWatchDog() != HK_NULL)
        {
            m_world->unlockAndAttemptToExecutePendingOperations();
            m_world->unmarkForWrite();
            hkpWorldMemoryUtil::checkMemoryForIntegration(m_world);
            m_world->markForWrite();
            m_world->lockCriticalOperations();
            m_world->getMemUsageForIntegration(memInfo);
#line 592
            HK_ASSERT2(0xad907071, hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize), "Still not enough memory for integration.");
        }
        else
        {
            m_world->unmarkForWrite();
            if (m_world->m_assertOnRunningOutOfSolverMemory)
            {
#line 600
                HK_ASSERT2(0xf0324565, false, "Your solver memory is too small, increase it or use a hkWorldMemoryAvailableWatchDog().");
                __debugbreak();
            }
            m_previousStepResult = HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION;
            return HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION;
        }
    }

    hkSolveUpload();

    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    {
        hkpSolverInfo & solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
        solverInfo.m_deltaTime = stepInfo.m_deltaTime * solverInfo.m_invNumSteps;
        solverInfo.m_invDeltaTime = stepInfo.m_invDeltaTime * static_cast<float>(solverInfo.m_numSteps);
        solverInfo.m_globalAccelerationPerSubStep.setMul4(static_cast<float>(solverInfo.m_deltaTime), m_world->m_gravity);
        float fullStepDeltaTime = stepInfo.m_deltaTime;
        solverInfo.m_globalAccelerationPerStep.setMul4(fullStepDeltaTime, m_world->m_gravity);

        hkpMtThreadStructure * tl = reinterpret_cast<hkpMtThreadStructure *>(m_world->m_multithreadedSimulationJobData);
        tl->m_dynamicsStepInfo = &m_world->m_dynamicsStepInfo;
        tl->m_collisionInput = *m_world->m_collisionInput;
        tl->m_constraintQueryIn.set(m_world->m_dynamicsStepInfo.m_solverInfo, m_world->m_dynamicsStepInfo.m_stepInfo);
        tl->m_simulation = this;
        tl->m_deltaTime = m_world->m_collisionInput->getTolerance();
        tl->m_scratchBuffer = hkpWeldingUtility::m_sinCosTable;
        tl->m_world = m_world;
    }

    int numActiveIslands = m_world->getActiveSimulationIslands().getSize();
    if (numActiveIslands > 0)
    {
        if (m_world->m_processActionsInSingleThread)
        {
            HK_MONITOR_TIMER("StActions");
            m_world->unlockCriticalOperationsForPhantoms();
            applyActions();
            m_world->lockCriticalOperationsForPhantoms();
        }

        hkpIntegrateJob job(numActiveIslands);
        job.m_simulation = reinterpret_cast<hkpMtThreadStructure *>(m_world->m_multithreadedSimulationJobData);
        jobQueue->setQueueCapacityForJobType(HK_JOB_TYPE_DYNAMICS, numActiveIslands);
        jobQueue->setQueueCapacityForJobType(HK_JOB_TYPE_COLLIDE, numActiveIslands);
        jobQueue->addJob(job, hkJobQueue::JOB_PRIORITY_LOW);
    }

    m_world->m_dynamicsStepInfo.m_solverInfo.incrementDeactivationFlags();
    m_numActiveIslandsAtBeginningOfStep = m_world->getActiveSimulationIslands().getSize();
    m_numInactiveIslandsAtBeginningOfStep = m_world->getInactiveSimulationIslands().getSize();
    m_world->checkDeterminism();
    m_world->unmarkForWrite();
    m_world->m_multiThreadCheck.markForRead(static_cast<hkMultiThreadCheck::ReadMode>(0));
    m_world->getFixedIsland()->markAllEntitiesReadOnly();

    HK_MONITOR_TIMER("lt");
    return HK_STEP_RESULT_SUCCESS;
}

hkpStepResult hkpMultiThreadedSimulation::finishMtStep(hkJobQueue * jobQueue, hkJobThreadPool * threadPool)
{
    hkCheckDeterminismUtil::checkMt(0xf00000b0, 0xad983361U);
    HK_MONITOR_TIMER("TtPhysics");

    m_world->getFixedIsland()->unmarkAllEntitiesReadOnly();
    m_world->m_multiThreadCheck.unmarkForRead();
    m_world->lock();

    int masterThreadFinishingFlags = 0;
#line 699
    HK_ASSERT2(0x67f55435, threadPool == HK_NULL || jobQueue != HK_NULL, "If you specify HK_NULL for the jobQueue you must specify HK_NULL for the threadPool");
    if (jobQueue != HK_NULL)
    {
        if (threadPool != HK_NULL)
        {
            masterThreadFinishingFlags = jobQueue->getMasterThreadFinishingFlags();
#line 706
            HK_ASSERT2(0x09873e45, threadPool->isProcessing() == false, "If you specify a thread pool you must not be currently running any jobs with it");
            jobQueue->setWaitPolicy(hkJobQueue::WAIT_INDEFINITELY);
            jobQueue->setMasterThreadFinishingFlags(2);
            threadPool->processAllJobs(jobQueue, HK_JOB_TYPE_ALL);
        }
        else
        {
#line 713
            HK_ASSERT2(0x67f55434, jobQueue->m_data->m_waitPolicy == hkJobQueue::WAIT_INDEFINITELY, "If you are managing the processing of jobs yourself (i.e. no threadPool specified) you should set the queue to not release threads");
        }
    }

    {
        int numNewActiveIslands = m_world->getActiveSimulationIslands().getSize() - m_numActiveIslandsAtBeginningOfStep;
#line 722
        HK_ASSERT2(0xad78644d, m_world->getInactiveSimulationIslands().getSize() == m_numInactiveIslandsAtBeginningOfStep, "Num of inactive islands changed ?!?");
        hkAlgorithm::quickSort(m_world->m_activeSimulationIslands.begin() + m_numActiveIslandsAtBeginningOfStep, numNewActiveIslands, less_hkSimulationIslandPtr);
        for (int i = m_numActiveIslandsAtBeginningOfStep; i < m_world->m_activeSimulationIslands.getSize(); ++i)
        {
            m_world->m_activeSimulationIslands[i]->m_storageIndex = static_cast<hkUint16>(i);
        }
    }

    m_world->checkDeterminism();

    if (m_newPairs.getSize() + m_deletedPairs.getSize() != 0)
    {
        HK_MONITOR_TIMER_LIST("LtInterIsland", "Stduplicates");
        hkpTypedBroadPhaseDispatcher::removeDuplicates(
            reinterpret_cast<hkArray<hkpBroadPhaseHandlePair> &>(m_newPairs),
            reinterpret_cast<hkArray<hkpBroadPhaseHandlePair> &>(m_deletedPairs));

        hkCheckDeterminismUtil::checkMt(0xf00000cc, m_newPairs.getSize());
        for (int i = 0; i < m_newPairs.getSize(); ++i)
        {
            for (int j = i + 1; j < m_newPairs.getSize(); ++j)
            {
                hkpTypedBroadPhaseHandlePair & p0 = m_newPairs[i];
                hkpTypedBroadPhaseHandlePair & p1 = m_newPairs[j];
#line 773
                HK_ASSERT2(0xad8355dd, p0.m_a != p1.m_a || p0.m_b != p1.m_b, "Duplicated entries in m_addedCrossIslandPairs.");
            }
        }
        for (int i = 0; i < m_deletedPairs.getSize(); ++i)
        {
            for (int j = i + 1; j < m_deletedPairs.getSize(); ++j)
            {
                hkpTypedBroadPhaseHandlePair & p0 = m_deletedPairs[i];
                hkpTypedBroadPhaseHandlePair & p1 = m_deletedPairs[j];
#line 782
                HK_ASSERT2(0xad8255dd, p0.m_a != p1.m_a || p0.m_b != p1.m_b, "Duplicated entries in m_removedCrossIslandPairs.");
            }
        }

        HK_MONITOR_TIMER("StsortPairs");
        sortPairList(m_newPairs);
        sortPairList(m_deletedPairs);

        {
            HK_MONITOR_TIMER("StaddAgt");
            hkpProcessCollisionOutput processOutput(HK_NULL);
            hkCheckDeterminismUtil::checkMt(0xf00000d0, m_newPairs.getSize());
            for (int i = 0; i < m_newPairs.getSize(); ++i)
            {
                hkpLinkedCollidable * collidable0 = static_cast<hkpLinkedCollidable *>(m_newPairs[i].m_a->getOwner());
                hkpLinkedCollidable * collidableB = static_cast<hkpLinkedCollidable *>(m_newPairs[i].m_b->getOwner());
                hkpEntity * entityA = static_cast<hkpEntity *>(collidable0->getOwner());
                hkpEntity * entityB = static_cast<hkpEntity *>(collidableB->getOwner());

                hkCheckDeterminismUtil::checkMt(0xf00000d1, 0xad983361U);
                hkCheckDeterminismUtil::checkMt(0xf00000d2, entityA->m_storageIndex);
                hkCheckDeterminismUtil::checkMt(0xf00000d3, entityB->m_storageIndex);

                hkpSimulationIsland * islandA = entityA->getSimulationIsland();
                hkpSimulationIsland * islandB = entityB->getSimulationIsland();
                hkCheckDeterminismUtil::checkMt(0xf00000d4, islandA->m_storageIndex);
                hkCheckDeterminismUtil::checkMt(0xf00000d5, islandB->m_storageIndex);

                if (islandA != islandB)
                {
                    hkpWorldOperationUtil::internalMergeTwoIslands(m_world, islandA, islandB);
                    islandA = entityA->getSimulationIsland();
#line 819
                    HK_ASSERT2(0xad903251, entityB->getSimulationIsland() == islandA, "Internal error: Merged island lost !?");
                }

                processOutput.m_constraintOwner = islandA;
                hkpAgentNnEntry * newEntry = addAgentHelperFunc(collidable0, collidableB, m_world->getCollisionInput());
                if (newEntry != HK_NULL)
                {
                    hkCpuProcessAgentHelperFunc(newEntry, *m_world->getCollisionInput(), processOutput, this);
                }

                if (hkMemoryStateIsOutOfMemory(6))
                {
                    break;
                }
            }
        }
        m_newPairs.clear();

        HK_MONITOR_TIMER("StremoveAgt");
        if (m_world != HK_NULL)
        {
            m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
        }
        for (int i = 0; i < m_deletedPairs.getSize(); ++i)
        {
            hkpLinkedCollidable * collA = static_cast<hkpLinkedCollidable *>(m_deletedPairs[i].m_a->getOwner());
            hkpLinkedCollidable * collB = static_cast<hkpLinkedCollidable *>(m_deletedPairs[i].m_b->getOwner());
            hkpAgentNnEntry * entry = hkAgentNnMachine_FindAgent(collA, collB);
            if (entry != HK_NULL)
            {
                hkpEntity * entityA = static_cast<hkpEntity *>(collA->getOwner());
                hkpEntity * entityB = static_cast<hkpEntity *>(collB->getOwner());
                hkCheckDeterminismUtil::checkMt(0xf00000e0, entityA->m_storageIndex);
                hkCheckDeterminismUtil::checkMt(0xf00000e1, entityB->m_storageIndex);
                hkpSimulationIsland * islandA = entityA->getSimulationIsland();
                hkpSimulationIsland * islandB = entityB->getSimulationIsland();
                hkCheckDeterminismUtil::checkMt(0xf00000e2, islandA->m_storageIndex);
                hkCheckDeterminismUtil::checkMt(0xf00000e3, islandB->m_storageIndex);
                hkpWorldAgentUtil::removeAgentAndItsToiEvents(entry);
            }
        }
        m_deletedPairs.clear();

        HK_MONITOR_TIMER("lt");
    }

    m_useBroadPhaseBorder = false;

    if (m_world->m_pendingOperations->m_pending.getSize() != 0)
    {
#line 877
        HK_WARN_ONCE(0x20096aae, "Critical operations generated during simulation's step. They're not deterministically ordered, and therefore the world may behave nondeterministically from here on.");
    }

    hkCheckDeterminismUtil::checkMt(0xf00000e4, 0xad983361U);
    m_currentPsiTime = m_currentPsiTime + m_physicsDeltaTime;
    m_world->unlockAndAttemptToExecutePendingOperations();
    hkCheckDeterminismUtil::checkMt(0xf00000e5, 0xad983361U);

    hkpStepResult stepResult = HK_STEP_RESULT_SUCCESS;
    if (hkMemoryStateIsOutOfMemory(7))
    {
        stepResult = HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE;
        m_currentPsiTime = m_currentPsiTime - m_physicsDeltaTime;
        m_world->unlock();
        HK_MONITOR_TIMER("Et");
    }
    else
    {
        if (m_world->m_worldPostCollideListeners.getSize() != 0)
        {
            HK_MONITOR_TIMER("TtPostCollideCB");
            hkStepInfo stepInfo(m_currentPsiTime - m_physicsDeltaTime, m_currentPsiTime);
            hkpWorldCallbackUtil::firePostCollideCallback(m_world, stepInfo);
            HK_MONITOR_TIMER("Et");
        }

        hkCheckDeterminismUtil::checkMt(0xf00000e6, 0xad983361U);
        m_world->checkDeterminism();
        HK_MONITOR_TIMER("Et");

#line 919
        HK_ASSERT(0x098dd745, m_jobQueueHandleForToiSolve == HK_NULL);
        if (m_world->m_processToisMultithreaded)
        {
            m_jobQueueHandleForToiSolve = jobQueue;
        }
        m_world->unlock();
        m_world->markForWrite();
        advanceTime();
        m_jobQueueHandleForToiSolve = HK_NULL;
        m_world->unmarkForWrite();

        if (hkMemoryStateIsOutOfMemory(8))
        {
            stepResult = HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE;
        }
    }

    if (threadPool != HK_NULL)
    {
        HK_MONITOR_TIMER("TtWaitForWorkerThreads");
        jobQueue->setWaitPolicy(hkJobQueue::WAIT_UNTIL_ALL_WORK_COMPLETE);
        jobQueue->setMasterThreadFinishingFlags(masterThreadFinishingFlags);
        threadPool->waitForCompletion();
        HK_MONITOR_TIMER("Et");
    }

    m_previousStepResult = stepResult;
    m_world->markForWrite();
    if (m_previousStepResult != HK_STEP_RESULT_SUCCESS && m_world->getMemoryWatchDog() != HK_NULL)
    {
        hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(m_world);
    }
    m_world->unmarkForWrite();
    return static_cast<hkpStepResult>(m_previousStepResult);
}

void hkpMultiThreadedSimulation::getMultithreadConfig(hkpMultithreadConfig & config)
{
    config = m_config;
}

void hkpMultiThreadedSimulation::setMultithreadConfig(hkpMultithreadConfig const & config, hkJobQueue * jobQueue)
{
    m_config = config;
}

void hkpMultiThreadedSimulation::assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry * entry)
{
    hkCriticalSectionLock lock(&m_toiEventsCriticalSection);
    hkpContinuousSimulation::assertThereIsNoCollisionInformationForAgent(entry);
}

void hkpMultiThreadedSimulation::assertThereIsNoCollisionInformationForEntities(hkpEntity ** entities, int numEntities, hkpWorld * world)
{
#line 986
    HK_ASSERT(0xad44bb3e, numEntities && entities[0]->getWorld());
    hkCriticalSectionLock lock(&m_toiEventsCriticalSection);
    hkpContinuousSimulation::assertThereIsNoCollisionInformationForEntities(entities, numEntities, world);
}

void hkpMultiThreadedSimulation::collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(
    hkpEntity ** entities,
    int numEntities,
    hkpProcessCollisionInput const & input,
    hkPointerMap<unsigned int, hkpEntity *> & toiEntities)
{
    if (m_jobQueueHandleForToiSolve != HK_NULL)
    {
#line 999
        HK_ASSERT(0xf0ff0044, numEntities > 0);
#line 1000
        HK_ASSERT(0xad63ee33, entities[0]->getWorld()->areCriticalOperationsLocked());

        hkpSimulationIsland * commonIsland = entities[0]->getSimulationIsland();
        for (int i = 0; i < numEntities; ++i)
        {
#line 1005
            HK_ASSERT(0xf0ff0045, entities[i]->getSimulationIsland() == commonIsland);
        }

        int islandEntityCount = commonIsland->m_entities.getSize();
        hkLocalArray<hkBool> checked(islandEntityCount);
        checked.setSizeUnchecked(islandEntityCount);
        hkString::memSet(checked.begin(), 0, islandEntityCount);

        hkLocalArray<hkpAgentNnEntry *> entries(1000);
        hkArray<hkpLinkedCollidable::CollisionEntry> collisionEntries;

        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity & entity = *entities[i];
#line 1020
            HK_ASSERT(0xad0987fe, entity.getSimulationIsland() == commonIsland);
            hkpLinkedCollidable * linkedCollidable = entity.getLinkedCollidable();
            checked[entity.m_storageIndex] = true;
            linkedCollidable->getCollisionEntriesSorted(collisionEntries);

            hkArray<hkpLinkedCollidable::CollisionEntry> const & sortedEntries = collisionEntries;
            for (int j = 0; j < sortedEntries.getSize(); ++j)
            {
                hkpLinkedCollidable::CollisionEntry const & collisionEntry = sortedEntries[j];
                hkpEntity * other = static_cast<hkpEntity *>(collisionEntry.m_partner->getOwner());
#line 1038
                HK_ASSERT(0xf0321245, hkGetRigidBody(collisionEntry.m_partner));
                if (other->getSimulationIsland() == commonIsland && checked[other->m_storageIndex])
                {
                    continue;
                }

                int useContinuous = m_world->getCollisionDispatcher()->getCollisionQualityInfo(collisionEntry.m_agentEntry->m_collisionQualityIndex)->m_useContinuousPhysics;
                hkBool useSimple = m_world->getCollisionDispatcher()->getCollisionQualityInfo(collisionEntry.m_agentEntry->m_collisionQualityIndex)->m_useSimpleToiHandling;
                if (useContinuous && !useSimple)
                {
                    entries.pushBack(collisionEntry.m_agentEntry);
                }
                else
                {
                    if (toiEntities.getWithDefault(entity.getUid(), HK_NULL) == HK_NULL)
                    {
                        entity.addReference();
                        toiEntities.insert(entity.getUid(), &entity);
                    }
                }
            }
        }

        if (entries.getSize() != 0)
        {
            processAgentNnEntries(entries.begin(), entries.getSize(), input, commonIsland, false);
        }
    }
    else
    {
        hkpContinuousSimulation::collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(entities, numEntities, input, m_toiEntities);
    }
}

void hkpMultiThreadedSimulation::collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(
    hkpProcessCollisionInput const & input,
    hkPointerMap<unsigned int, hkpEntity *> & toiEntities)
{
    HK_MONITOR_TIMER("TtRecollide PSI");
    m_world->lockCriticalOperations();

    hkPointerMap<hkpAgentNnEntry *, int> marked;
    hkArray<EntryAndIsland> entryAndIsland;
    hkArray<hkpIslandsAgentEntriesInfo> islandEntriesInfos;
    int totalNumEntries = 0;

    {
        hkPointerMap<unsigned int, hkpEntity *>::Iterator it = toiEntities.getIterator();
        while (toiEntities.isValid(it))
        {
            hkpEntity * entity = toiEntities.getValue(it);
            hkCheckDeterminismUtil::checkMt(0xad000006, entity->getUid());
            hkCheckDeterminismUtil::checkMt(0xad000007, entity->m_storageIndex);

            hkArray<hkpLinkedCollidable::CollisionEntry> entriesList;
            static_cast<hkpEntity const *>(entity)->getLinkedCollidable()->getCollisionEntriesSorted(entriesList);
            hkArray<hkpLinkedCollidable::CollisionEntry> const & sortedEntries = entriesList;
            int numCollisionEntries = sortedEntries.getSize();
            for (int i = 0; i < numCollisionEntries; ++i)
            {
                hkpAgentNnEntry * entry = sortedEntries[i].m_agentEntry;
                if (marked.getWithDefault(entry, 0) == 0)
                {
                    int isContinuous = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useContinuousPhysics;
                    hkBool simple = m_world->getCollisionDispatcher()->getCollisionQualityInfo(entry->m_collisionQualityIndex)->m_useSimpleToiHandling;
                    bool isStopped = static_cast<hkpRigidBody *>(entity)->getRigidMotion()->getMotionState()->getSweptTransform().getInvDeltaTime() == 0.0f;
                    if (!isContinuous || (simple && isStopped))
                    {
                        hkpSimulationIsland * island = entity->getSimulationIsland();
                        if (entity->isFixed())
                        {
                            hkpRigidBody * bodyA = hkGetRigidBodyUnchecked(entry->m_collidable[0]);
                            hkpRigidBody * bodyB = hkGetRigidBodyUnchecked(entry->m_collidable[1]);
                            hkpEntity const * other = hkSelectOther<hkpEntity const *>(entity, bodyA, bodyB);
                            island = other->getSimulationIsland();
#define m_agentTrack m_agentNnTrack
#line 1168
                            HK_ASSERT2(0xad903062, hkAgentNnMachine_IsEntryOnTrack(island->m_agentTrack, entry), "Agent entry not found in the island, as expected.");
#undef m_agentTrack
                        }

                        marked.insert(entry, 1);
                        EntryAndIsland & entriesInfo = entryAndIsland.expandOne();
                        entriesInfo.m_entry = entry;
                        entriesInfo.m_island = island;
                        getIslandEntriesInfo(island, islandEntriesInfos).m_numEntries++;
                        totalNumEntries++;
                    }
                }
            }

            entity->removeReference();
            it = toiEntities.getNext(it);
        }
    }

    toiEntities.clear();

    {
        int offset = 0;
        for (int i = 0; i < islandEntriesInfos.getSize(); ++i)
        {
            islandEntriesInfos[i].m_firstEntryIdx = offset;
            islandEntriesInfos[i].m_nextEntryIdx = offset;
            offset += islandEntriesInfos[i].m_numEntries;
        }
    }

    hkLocalBuffer<hkpAgentNnEntry *> entries(totalNumEntries, HK_NULL);
    for (int i = 0; i < entryAndIsland.getSize(); ++i)
    {
        hkpAgentNnEntry * entry = entryAndIsland[i].m_entry;
        hkpSimulationIsland * island = entryAndIsland[i].m_island;
        int size = islandEntriesInfos.getSize();
        hkpIslandsAgentEntriesInfo & info = getIslandEntriesInfo(island, islandEntriesInfos);
#line 1206
        HK_ASSERT(0xad810211, islandEntriesInfos.getSize() == size);
        int entryIdx = info.m_nextEntryIdx++;
        entries[entryIdx] = entry;
    }

    for (int i = 0; i < islandEntriesInfos.getSize() - 1; ++i)
    {
#line 1214
        HK_ASSERT2(0xad810168, islandEntriesInfos[i].m_nextEntryIdx == islandEntriesInfos[i+1].m_firstEntryIdx, "Not all agent entries were filled in.");
    }
#line 1216
    HK_ASSERT2(0xad810168, islandEntriesInfos.isEmpty() || islandEntriesInfos.back().m_nextEntryIdx == entries.getSizeDebug(), "Not all agent entries were filled in.");

    processAgentNnEntriesFromMultipleIslands(
        entries.begin(),
        totalNumEntries,
        islandEntriesInfos.begin(),
        islandEntriesInfos.getSize(),
        *m_world->getCollisionInput(),
        false);

    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("Et");
}

void hkpMultiThreadedSimulation::processAgentNnEntries(
    hkpAgentNnEntry ** entries,
    int numEntries,
    hkpProcessCollisionInput const & input,
    hkpSimulationIsland * island,
    hkBool isToi)
{
    if (m_jobQueueHandleForToiSolve != HK_NULL && numEntries > m_world->m_maxNumToiCollisionPairsSinglethreaded)
    {
        int maxEntriesPerAgentNnEntryTask = m_world->m_maxEntriesPerToiCollideTask;
#line 1241
        HK_ASSERT2(0xafe14231, maxEntriesPerAgentNnEntryTask <= hkpAgentBaseJob::MAX_AGENT_NN_ENTRIES_PER_TASK, "hkpWorld::m_maxElementsPerAgentNnEntryTask may not exceed " << 16 << ".");

        if (m_world != HK_NULL)
        {
            m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
        }
        m_world->unmarkForWrite();
        m_world->markForRead();

        hkArray<hkpAgentNnEntry *> const entriesArr(entries, numEntries, numEntries);
        hkpAgentNnEntryJob job(input.m_stepInfo, entriesArr.begin(), entriesArr.getSize(), maxEntriesPerAgentNnEntryTask, isToi);
        job.m_simulation = reinterpret_cast<hkpMtThreadStructure *>(m_world->m_multithreadedSimulationJobData);
        if (entriesArr.getSize() > 0)
        {
            int numSectors = (entriesArr.getSize() - 1) / maxEntriesPerAgentNnEntryTask + 1;
            job.m_sectorHeader = hkpAgentSectorHeader::allocate(numSectors, maxEntriesPerAgentNnEntryTask);
            job.m_jobSpuType = HK_JOB_SPU_TYPE_DISABLED;
            job.m_islandIndex = island->m_storageIndex;
            m_jobQueueHandleForToiSolve->addJob(job, hkJobQueue::JOB_PRIORITY_LOW);
        }

        m_jobQueueHandleForToiSolve->processAllJobs();
        m_world->unmarkForRead();
        m_world->markForWrite();

        if (entriesArr.getSize() > 0)
        {
            hkpPostCollideJob postCollideJob(job);
            postCollideJob.m_island = island;

            hkpMtThreadStructure tl;
            tl.m_dynamicsStepInfo = &m_world->m_dynamicsStepInfo;
            tl.m_collisionInput = *m_world->m_collisionInput;
            tl.m_constraintQueryIn.set(m_world->m_dynamicsStepInfo.m_solverInfo, m_world->m_dynamicsStepInfo.m_stepInfo);
            tl.m_simulation = this;
            tl.m_deltaTime = m_world->m_collisionInput->getTolerance();
            tl.m_scratchBuffer = hkpWeldingUtility::m_sinCosTable;
            tl.m_world = m_world;

            hkCpuPostCollideJob(tl, HK_NULL, reinterpret_cast<hkJobQueue::JobQueueEntry &>(postCollideJob));
        }
    }
    else
    {
        hkpContinuousSimulation::processAgentNnEntries(entries, numEntries, input, island, isToi);
    }
}

void hkpMultiThreadedSimulation::processAgentNnEntriesFromMultipleIslands(
    hkpAgentNnEntry ** entries,
    int numEntries,
    hkpIslandsAgentEntriesInfo * islandEntriesInfos,
    int numIslands,
    hkpProcessCollisionInput const & input,
    hkBool isToi)
{
    if (m_jobQueueHandleForToiSolve == HK_NULL || numEntries <= m_world->m_maxNumToiCollisionPairsSinglethreaded)
    {
        for (int i = 0; i < numIslands; ++i)
        {
            hkpIslandsAgentEntriesInfo * info = &islandEntriesInfos[i];
            hkpContinuousSimulation::processAgentNnEntries(
                entries + info->m_firstEntryIdx,
                info->m_numEntries,
                input,
                info->m_island,
                isToi);
        }
        return;
    }

    int maxEntriesPerAgentNnEntryTask = m_world->m_maxEntriesPerToiCollideTask;
#line 1379
    HK_ASSERT2(0xafe14231, maxEntriesPerAgentNnEntryTask <= hkpAgentBaseJob::MAX_AGENT_NN_ENTRIES_PER_TASK, "hkpWorld::m_maxElementsPerAgentNnEntryTask may not exceed " << 16 << ".");

    hkpIslandsAgentEntriesInfo * fixedIslandInfo = HK_NULL;
    hkLocalBuffer<hkpAgentSectorJob> jobs(numIslands, HK_NULL);

    if (m_world != HK_NULL)
    {
        m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    m_world->unmarkForWrite();
    m_world->markForRead();

    for (int i = 0; i < numIslands; ++i)
    {
        hkpIslandsAgentEntriesInfo * info = &islandEntriesInfos[i];
        if (info->m_island == m_world->getFixedIsland())
        {
#line 1426
            HK_ASSERT2(0x00908131, fixedIslandInfo == HK_NULL, "Multiple infos pointing to a fixed island. There can be only one!");
            fixedIslandInfo = info;
            continue;
        }

        hkpAgentNnEntry ** islandEntries = entries + info->m_firstEntryIdx;
        int numIslandEntries = info->m_numEntries;
        hkpAgentNnEntryJob * job = new (&jobs[i]) hkpAgentNnEntryJob(input.m_stepInfo, islandEntries, numIslandEntries, maxEntriesPerAgentNnEntryTask, isToi);
        job->m_simulation = reinterpret_cast<hkpMtThreadStructure *>(m_world->m_multithreadedSimulationJobData);
        if (numIslandEntries > 0)
        {
            int numSectors = (numIslandEntries - 1) / maxEntriesPerAgentNnEntryTask + 1;
            job->m_sectorHeader = hkpAgentSectorHeader::allocate(numSectors, maxEntriesPerAgentNnEntryTask);
            job->m_jobSpuType = HK_JOB_SPU_TYPE_DISABLED;
            job->m_islandIndex = info->m_island->m_storageIndex;
            m_jobQueueHandleForToiSolve->addJob(*job, hkJobQueue::JOB_PRIORITY_LOW);
            info->m_job = job;
        }
    }

    m_jobQueueHandleForToiSolve->processAllJobs();
    m_world->unmarkForRead();
    m_world->markForWrite();

    for (int i = 0; i < numIslands; ++i)
    {
        hkpIslandsAgentEntriesInfo * info = &islandEntriesInfos[i];
        if (info->m_job != HK_NULL)
        {
            hkpPostCollideJob postCollideJob(*info->m_job);
            postCollideJob.m_island = info->m_island;

            hkpMtThreadStructure tl;
            tl.m_dynamicsStepInfo = &m_world->m_dynamicsStepInfo;
            tl.m_collisionInput = *m_world->m_collisionInput;
            tl.m_constraintQueryIn.set(m_world->m_dynamicsStepInfo.m_solverInfo, m_world->m_dynamicsStepInfo.m_stepInfo);
            tl.m_simulation = this;
            tl.m_deltaTime = m_world->m_collisionInput->getTolerance();
            tl.m_scratchBuffer = hkpWeldingUtility::m_sinCosTable;
            tl.m_world = m_world;

            hkCpuPostCollideJob(tl, HK_NULL, reinterpret_cast<hkJobQueue::JobQueueEntry &>(postCollideJob));
        }
    }

    if (fixedIslandInfo != HK_NULL)
    {
        hkpContinuousSimulation::processAgentNnEntries(
            entries + fixedIslandInfo->m_firstEntryIdx,
            fixedIslandInfo->m_numEntries,
            input,
            fixedIslandInfo->m_island,
            false);
    }
}
