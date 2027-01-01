/* ---------- headers */

#include "havok/hkpdynamics/hkpCpuSolveConstraintsJobs.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpconstraintsolver/hkpSolver.h"
#include "havok/hkpconstraintsolver/hkpSolverExport.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpWorld.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuSolveConstraintsJobs.cpp"

/* ---------- public code */

hkJobQueue::JobStatus hkCpuSolveConstraintsJob(
    hkpMtThreadStructure & threadData,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StSolve");

    hkpSolveConstraintsJob & job = reinterpret_cast<hkpSolveConstraintsJob &>(nextJobOut);
    hkpVelocityAccumulator * accumulators = static_cast<hkpVelocityAccumulator *>(hkAddByteOffset<void>(job.m_buffer, job.m_accumulatorsOffset));
    hkpJacobianSchema * schemas = static_cast<hkpJacobianSchema *>(hkAddByteOffset<void>(job.m_buffer, job.m_schemaOffset));
    hkpSolverElemTemp * solverTemp = static_cast<hkpSolverElemTemp *>(hkAddByteOffset<void>(job.m_buffer, job.m_elemTempOffset));
    {
        int elemTempSize = (job.m_numMicroSteps * static_cast<int>(sizeof(hkpSolverElemTemp)) + 15) & ~15;

#line 34
        HK_ASSERT2(0xad7855dd, hkAddByteOffset(solverTemp, elemTempSize) <= hkAddByteOffset(job.m_buffer, job.m_bufferSize), "Internal Error: elemTemp doesn't fit into buffer.");
#line 35
        HK_ASSERT2(0xad8766dd, (hkUlong(solverTemp) & 0xf) == 0, "SolverElemTemp buffer not aligned !");

        __declspec(align(16)) hkUint32 zero[4] = { 0, 0, 0, 0 };
        hkString::memSet16(solverTemp, zero, static_cast<unsigned int>(elemTempSize) >> 4);
    }

    {
        hkpWorldDynamicsStepInfo & stepInfo = threadData.m_world->m_dynamicsStepInfo;
        hkSolveConstraints(stepInfo.m_solverInfo, schemas, accumulators, solverTemp);
    }

    hkpBuildJacobianTaskHeader * taskHeader = job.m_taskHeader;
    {
        hkJobQueue::JobQueueEntry newEntry;
        new (&newEntry) hkpIntegrateMotionJob(job, *taskHeader);

#line 53
        HK_ASSERT2(0xad876555, taskHeader->m_solveTasks.m_firstSolveJacobiansTask == HK_NULL, "This must be zero to prevent this job from morphing into a SolverResultsExport job.");

        jobQueue.addJob(newEntry, hkJobQueue::PRIORITY_HIGH);
    }

    HK_MONITOR_TIMER("StSolverExport");
    hkExportImpulsesAndRhs(threadData.m_world->m_dynamicsStepInfo.m_solverInfo, taskHeader->m_solverElemTempBase, taskHeader->m_jacobiansBase, taskHeader->m_accumulatorsBase);
    HK_MONITOR_TIMER("lt");

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuSolveApplyGravityJob(
    hkpMtThreadStructure & threadData,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StAppGrav");

    hkpSolveApplyGravityJob & job = reinterpret_cast<hkpSolveApplyGravityJob &>(nextJobOut);
    hkpWorldDynamicsStepInfo & stepInfo = threadData.m_world->m_dynamicsStepInfo;
    hkSolveApplyGravityByTheSteps(stepInfo.m_solverInfo, job.m_accumulators, job.m_accumulatorsEnd);

    HK_MONITOR_TIMER("lt");
    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuSolveConstraintBatchJob(
    hkpMtThreadStructure & threadData,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StSolve");

    hkpSolveConstraintBatchJob & job = reinterpret_cast<hkpSolveConstraintBatchJob &>(nextJobOut);
    hkpVelocityAccumulator * accumulators = job.m_solveConstraintBatchTask->m_accumulators;
    hkpJacobianSchema const * schemas = job.m_solveConstraintBatchTask->m_schemas;
    hkpSolverElemTemp * solverTemp = job.m_solveConstraintBatchTask->m_elemTemp;
    job.m_numSolverSteps = threadData.m_world->m_dynamicsStepInfo.m_solverInfo.m_numMicroSteps;

    if (job.m_currentSolverStep == 0)
    {
        int elemTempSize = (job.m_solveConstraintBatchTask->m_elemTempSize + 15) & ~15;
#line 156
        HK_ASSERT2(0xad8766de, (hkUlong(solverTemp) & 0xf) == 0, "SolverElemTemp buffer not aligned");
        __declspec(align(16)) hkUint32 zero[4] = { 0, 0, 0, 0 };
        hkString::memSet16(solverTemp, zero, static_cast<unsigned int>(elemTempSize) >> 4);
    }

    {
        hkpWorldDynamicsStepInfo & stepInfo = threadData.m_world->m_dynamicsStepInfo;
        hkSolveConstraintsByTheSteps(stepInfo.m_solverInfo, job.m_currentSolverStep, job.m_currentBatch, schemas, accumulators, solverTemp);
    }

    HK_MONITOR_TIMER("lt");
    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuSolveIntegrateVelocitiesJob(
    hkpMtThreadStructure & threadData,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StIntVel");

    hkpSolveIntegrateVelocitiesJob & job = reinterpret_cast<hkpSolveIntegrateVelocitiesJob &>(nextJobOut);
    hkBool result(false);
    hkpWorldDynamicsStepInfo & stepInfo = threadData.m_world->m_dynamicsStepInfo;
    hkSolveIntegrateVelocitiesByTheSteps(stepInfo.m_solverInfo, job.m_currentSolverStep, job.m_accumulators, job.m_accumulatorsEnd, result);
    job.m_isLastSolverStep = result;

    HK_MONITOR_TIMER("lt");
    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

hkJobQueue::JobStatus hkCpuSolveExportResultsJob(
    hkpMtThreadStructure & threadData,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER_LIST("LtIntegrate", "StSolverExport");

    hkpSolveExportResultsJob & job = reinterpret_cast<hkpSolveExportResultsJob &>(nextJobOut);
    hkExportImpulsesAndRhs(
        threadData.m_world->m_dynamicsStepInfo.m_solverInfo,
        job.m_solveConstraintBatchTask->m_elemTemp,
        job.m_solveConstraintBatchTask->m_schemas,
        job.m_solveConstraintBatchTask->m_accumulators);

    HK_MONITOR_TIMER("lt");
    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

#pragma pop_macro("__FILE_HAVOK__")
