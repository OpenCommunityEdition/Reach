#pragma once
#ifndef __HKPCONSTRAINTSOLVERSETUP_H__
#define __HKPCONSTRAINTSOLVERSETUP_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkpEntity;
class hkpJacobianSchema;
class hkpSimulationIsland;
class hkpVelocityAccumulator;
struct hkpBuildJacobianTask;
struct hkpSolveConstraintBatchTask;
struct hkpSolverElemTemp;
struct hkpSolverResults;
struct hkpImpulseLimitBreachedHeader;

struct hkpImpulseLimitBreachedElem
{
    unsigned int m_data[4];
};

struct hkpBuildJacobianTaskCollection
{
    struct CallbackPair;

    hkpBuildJacobianTaskCollection();

    hkpBuildJacobianTask * m_firstBuildJacobianTask;
    int m_numBuildJacobianTasks;
    CallbackPair * m_callbackPairs;
    int m_numCallbackPairs;
};

struct __declspec(align(16)) hkpSolveConstraintBatchTask
{
    hkpSolveConstraintBatchTask();

    static void operator delete(void * p)
    {
        if (p != HK_NULL)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSolveConstraintBatchTask));
        }
    }

    hkpSolveConstraintBatchTask * m_nextTask;
    int m_numSchemas;
    hkpVelocityAccumulator * m_accumulators;
    hkpJacobianSchema * m_schemas;
    hkpSolverElemTemp * m_elemTemp;
    int m_numElemTemp;
    int m_elemTempSize;
    hkBool m_isLastTaskInBatch;
    hkUint16 m_numNextBatchTasks;
    hkpSolveConstraintBatchTask * m_firstTaskOfNextBatch;
};

struct hkpSolveJacobiansTaskCollection
{
    hkpSolveJacobiansTaskCollection();

    hkpSolveConstraintBatchTask * m_firstSolveJacobiansTask;
    hkUint16 m_numTasks;
};

struct __declspec(align(16)) hkpBuildJacobianTaskHeader
{
    hkpBuildJacobianTaskHeader();
    ~hkpBuildJacobianTaskHeader();

    static void operator delete(void * p)
    {
        if (p != HK_NULL)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpBuildJacobianTaskHeader));
        }
    }

    int m_openJobs;
    int m_numUnfinishedJobsForBroadphase;
    int m_numBroadphaseJobs;
    int m_numUnfinishedPostCollideJobs;
    int m_numUnfinishedBuildAccumulatorJobs;
    char * m_buffer;
    int m_bufferSize;
    int m_solverTempBufferOffset;
    unsigned char m_needsBroadphase;
    unsigned char m_splitIsland;
    hkpImpulseLimitBreachedHeader * m_breachedHeader;

    __declspec(align(16)) hkpVelocityAccumulator * m_accumulatorsBase;
    hkpVelocityAccumulator * m_accumulatorsEnd;
    hkUint16 m_numApplyGravityJobs;
    hkUint16 m_numIntegrateVelocitiesJobs;
    hkpJacobianSchema * m_jacobiansBase;
    hkpSolverElemTemp * m_solverElemTempBase;
    int m_numSolverResults;
    int m_numSolverElemTemps;
    hkpSolverResults * m_solverResultsBase;
    hkpEntity ** m_entities;
    hkUint16 m_numAllEntities;
    hkUint16 m_entitiesCapacity;
    hkBool m_solveInSingleThread;
    hkBool m_solveInSingleThreadOnPpuOnly;
    hkArray<hkpSimulationIsland *> m_newSplitIslands;
    hkpBuildJacobianTaskCollection m_tasks;
    hkpSolveJacobiansTaskCollection m_solveTasks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTSOLVERSETUP_H__
