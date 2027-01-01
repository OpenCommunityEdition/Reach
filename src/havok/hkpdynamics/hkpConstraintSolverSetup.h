#pragma once
#ifndef __HKPCONSTRAINTSOLVERSETUP_H__
#define __HKPCONSTRAINTSOLVERSETUP_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkpEntity;
class hkpJacobianSchema;
class hkpSimulationIsland;
class hkpVelocityAccumulator;
struct hkpBuildJacobianTask;
struct hkpSolveConstraintBatchTask;
struct hkpSolverElemTemp;

struct hkpBuildJacobianTaskCollection
{
    struct CallbackPair;

    hkpBuildJacobianTaskCollection();

    hkpBuildJacobianTask * m_firstBuildJacobianTask;
    int m_numBuildJacobianTasks;
    CallbackPair * m_callbackPairs;
    int m_numCallbackPairs;
};

struct hkpSolveJacobiansTaskCollection
{
    hkpSolveJacobiansTaskCollection();

    hkpSolveConstraintBatchTask * m_firstTask;
    hkUint16 m_numTasks;
};

struct __declspec(align(16)) hkpBuildJacobianTaskHeader
{
    hkpBuildJacobianTaskHeader();
    ~hkpBuildJacobianTaskHeader();

    int m_openJobs;
    int m_numUnfinishedJobsForBroadphase;
    int m_numBroadphaseJobs;
    int m_numUnfinishedPostCollideJobs;
    int m_numUnfinishedBuildAccumulatorJobs;
    char * m_buffer;
    int m_bufferSize;
    int m_solverTempBufferOffset;
    hkBool m_needsBroadphase;
    hkBool m_splitIsland;
    int m_numTasks;

    __declspec(align(16)) hkpVelocityAccumulator * m_accumulatorsBase;
    hkpVelocityAccumulator * m_accumulatorsEnd;
    hkUint16 m_numApplyGravityJobs;
    hkUint16 m_numIntegrateVelocitiesJobs;
    hkpJacobianSchema * m_jacobiansBase;
    hkpSolverElemTemp * m_solverElemTempBase;
    int m_numSolverResults;
    int m_numSolverElemTemps;
    void * m_constraintQueryIn;
    hkpEntity ** m_entities;
    hkUint16 m_numEntities;
    hkUint16 m_entitiesCapacity;
    hkBool m_solveInSingleThread;
    hkBool m_hasExportResults;
    hkArray<hkpSimulationIsland *> m_newSplitIslands;
    hkpBuildJacobianTaskCollection m_tasks;
    hkpSolveJacobiansTaskCollection m_solveTasks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTSOLVERSETUP_H__

