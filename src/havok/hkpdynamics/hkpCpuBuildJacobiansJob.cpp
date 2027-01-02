/* ---------- headers */

#include "havok/hkpdynamics/hkpCpuBuildJacobiansJob.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpconstraintsolver/hkpBuildJacobianFromAtoms.h"
#include "havok/hkpconstraintsolver/hkpSolverGetToiVelocities.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuBuildJacobiansJob.cpp"

/* ---------- definitions */

namespace
{
    struct hkBuildJacobiansFromTaskInput
    {
        hkpBuildJacobianTask::AtomInfo const * m_atoms;
        int m_numAtoms;
        hkpVelocityAccumulator const * m_accumulatorsBase;
        hkpJacobianSchema * m_schemasBase;
        hkpJacobianSchema * m_schemasOfNextTask;
        hkpBuildJacobianTask * m_nextTask;
        hkBool m_addGotoSchema;
    };
}

/* ---------- prototypes */

static void hkCpuBuildJacobiansFromTask(hkBuildJacobiansFromTaskInput const & input, hkpConstraintQueryIn & queryIn);

/* ---------- globals */

/* ---------- public code */

void hkpJacobianGotoSchema::initOffset(int offset)
{
    m_offset = offset;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_GOTO);
}

hkJobQueue::JobStatus hkCpuBuildJacobiansJob(
    hkpMtThreadStructure & tl,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & jobQueueEntry)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StBuildJacobians");

    hkpBuildJacobiansJob * job = reinterpret_cast<hkpBuildJacobiansJob *>(&jobQueueEntry);
    hkpConstraintQueryIn queryIn = tl.m_constraintQueryIn;

    hkBuildJacobiansFromTaskInput input;
    {
        hkpBuildJacobianTask * task = job->m_buildJacobianTask;
        input.m_atoms = task->m_atomInfos;
        input.m_numAtoms = task->m_numAtomInfos;
        input.m_accumulatorsBase = task->m_accumulatorsBase;
        input.m_schemasBase = task->m_schemasBase;
        input.m_schemasOfNextTask = task->m_schemasEnd;
        input.m_nextTask = task->m_next;
        input.m_addGotoSchema = job->m_solveInSingleThread && (task->m_next != HK_NULL);
    }

    hkpSimulationIsland * island = job->m_island;
    island->markAllEntitiesReadOnly();
    hkCpuBuildJacobiansFromTask(input, queryIn);
    island->unmarkAllEntitiesReadOnly();

    HK_MONITOR_TIMER("lt");
    return jobQueue.finishJobAndGetNextJob(&jobQueueEntry, jobQueueEntry, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

/* ---------- private code */

static void hkCpuBuildJacobiansFromTask(hkBuildJacobiansFromTaskInput const & input, hkpConstraintQueryIn & queryIn)
{
    hkpConstraintQueryOut queryOut;
    queryOut.m_jacobianSchemas = input.m_schemasBase;

    hkpBuildJacobianTask::AtomInfo const * atomInfos = input.m_atoms;
    int numAtomInfos = input.m_numAtoms;
    for (int i = 0; i < numAtomInfos; )
    {
        hkpBuildJacobianTask::AtomInfo const * atom = &atomInfos[i];
        i++;
        if (i < numAtomInfos)
        {
            hkpBuildJacobianTask::AtomInfo const * nextAtom = &atomInfos[i];
            hkpConstraintAtom const * nextConstraintAtoms = nextAtom->m_atoms;
            hkMath::forcePrefetch<256>(nextConstraintAtoms);
            hkMath::prefetch128(nextAtom->m_runtime);
            hkMath::prefetch128(hkAddByteOffset(queryOut.m_jacobianSchemas.val(), 512));
        }

        queryIn.m_transformA = atom->m_transformA;
        queryIn.m_transformB = atom->m_transformB;
        queryIn.m_bodyA = &input.m_accumulatorsBase[atom->m_entityAIndex];
        queryIn.m_bodyB = &input.m_accumulatorsBase[atom->m_entityBIndex];
        queryIn.m_accumulatorAIndex = atom->m_entityAIndex;
        queryIn.m_accumulatorBIndex = atom->m_entityBIndex;
        queryIn.m_constraintInstance = atom->m_constraint;
        queryIn.m_constraintRuntime = atom->m_runtime;
        queryIn.m_constraintRuntimeInMainMemory = atom->m_runtime;

        hkSolverBuildJacobianFromAtoms(atom->m_atoms, atom->m_atomsSize, queryIn, queryOut);
    }

    if (!input.m_addGotoSchema)
    {
        hkpJacobianSchema * schema = queryOut.m_jacobianSchemas;
        *reinterpret_cast<int *>(schema) = 0;
        queryOut.m_jacobianSchemas = hkAddByteOffset(schema, 16);
    }
    else
    {
        int offset = hkGetByteOffsetInt(queryOut.m_jacobianSchemas, input.m_schemasOfNextTask);
        if (offset > 0)
        {
            hkpJacobianGotoSchema * gotoSchema = reinterpret_cast<hkpJacobianGotoSchema *>(queryOut.m_jacobianSchemas.val());
            gotoSchema->initOffset(offset);
            queryOut.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(gotoSchema + 1);
        }
    }

#line 122
    HK_ASSERT(0xaf6451ed, queryOut.m_jacobianSchemas.val() <= input.m_schemasOfNextTask);
}
