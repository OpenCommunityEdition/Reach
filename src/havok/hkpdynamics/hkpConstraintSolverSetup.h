#pragma once
#ifndef __HKPCONSTRAINTSOLVERSETUP_H__
#define __HKPCONSTRAINTSOLVERSETUP_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpEntity;
class hkpJacobianSchema;
class hkpSimulationIsland;
class hkpVelocityAccumulator;
struct hkpBuildJacobianTask;
struct hkpBuildJacobianTaskHeader;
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
    hkpSolveConstraintBatchTask()
    {
        m_nextTask = HK_NULL;
        m_isLastTaskInBatch = false;
        m_numNextBatchTasks = 0;
        m_firstTaskOfNextBatch = HK_NULL;
    }

    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Setup/hkpConstraintSolverSetup.h"
#line 257
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpSolveConstraintBatchTask));
#pragma pop_macro("__FILE_HAVOK__")
        void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return memory;
    }

    static void operator delete(void * p)
    {
        if (p != HK_NULL)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSolveConstraintBatchTask));
        }
    }

    hkpSolveConstraintBatchTask * m_nextTask;
    hkpBuildJacobianTaskHeader const * m_taskHeader;
    hkpVelocityAccumulator * m_accumulators;
    hkpJacobianSchema * m_schemas;
    hkpSolverElemTemp * m_elemTemp;
    int m_schemasSize;
    int m_elemTempSize;
    hkBool m_isLastTaskInBatch;
    union
    {
        hkUint16 m_numNextBatchTasks;
        hkUint16 m_sizeOfNextBatch;
    };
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

    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Setup/hkpConstraintSolverSetup.h"
#line 153
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpBuildJacobianTaskHeader));
#pragma pop_macro("__FILE_HAVOK__")
        void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return memory;
    }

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
    union
    {
        hkpSolverElemTemp * m_solverElemTempBase;
        hkpSolverElemTemp * m_solverTempBase;
    };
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

class hkStepInfo;
struct hkpSolverInfo;
class hkpConstraintQueryIn;

class hkpConstraintInstance;
class hkpConstraintQueryIn;

struct hkpVelocityAccumulatorBackup
{
    hkVector4 m_linearVel;
    hkVector4 m_angularVel;
};

struct hkpConstraintSchemaInfo
{
    hkpConstraintInstance * m_constraint;
    hkpJacobianSchema * m_schema;
    float m_maxAllowedVelocity;
};

struct hkpConstraintSolverResources
{
    hkStepInfo * m_stepInfo;
    hkpSolverInfo * m_solverInfo;
    hkpConstraintQueryIn * m_constraintQueryIn;
    hkpVelocityAccumulator * m_accumulatorsBase;
    hkpVelocityAccumulator * m_accumulatorsEnd;
    hkpVelocityAccumulator * m_accumulatorsCapacityEnd;
    hkpVelocityAccumulatorBackup * m_accumulatorsBackupBase;
    void * m_backupEnd;
    void * m_backupCapacityEnd;
    void * m_solverTempBase;
    void * m_solverTempEnd;
    void * m_solverTempCapacityEnd;
    hkpJacobianSchema * m_jacobiansBase;
    hkpJacobianSchema * m_jacobiansCurrent;
    hkpJacobianSchema * m_jacobiansEnd;
    void * m_jacobiansCapacityEnd;
    hkpSolverElemTemp * m_elemTempBase;
    hkpSolverElemTemp * m_elemTempCurrent;
    hkpSolverElemTemp * m_elemTempEnd;
    void * m_elemTempCapacityEnd;
};

class hkpConstraintSolverSetup
{
public:
    enum SolverMode
    {
        SOLVER_MODE_FULL = 0,
        SOLVER_MODE_INCREMENTAL = 1
    };

    static int calcBufferSize(hkpSimulationIsland & island);
    static int calcBufferOffsetsForSolve(hkpSimulationIsland const & island, char * buffer, int bufferSize, hkpBuildJacobianTaskHeader & taskHeader);
    static int solve(hkStepInfo const & stepInfo, hkpSolverInfo const & solverInfo, hkpConstraintQueryIn & constraintQueryIn, hkpSimulationIsland & island, void * buffer, int bufferSize, hkpEntity *const * entities, int numEntities);
    static void oneStepIntegrate(hkpSolverInfo const & solverInfo, hkStepInfo const & stepInfo, hkpVelocityAccumulator const * accumulators, hkpEntity *const * entities, int numEntities);
    static void initializeSolverState(hkStepInfo & stepInfo, hkpSolverInfo & solverInfo, hkpConstraintQueryIn & queryIn, char * buffer, int bufferSize, hkpConstraintSolverResources & resources);
    static void shutdownSolver(hkpConstraintSolverResources & resources);
    static void internalAddAccumulators(hkpConstraintSolverResources & resources, hkpEntity *const * entities, int numEntities);
    static void internalAddJacobianSchemas(hkpConstraintSolverResources & resources, hkpConstraintInstance ** constraints, int numConstraints, hkArray<hkpConstraintSchemaInfo> & schemaInfos);
    static hkBool internalIsMemoryOkForNewAccumulators(hkpConstraintSolverResources & resources, hkpEntity ** entities, int numEntities);
    static hkBool internalIsMemoryOkForNewJacobianSchemas(hkpConstraintSolverResources & resources, hkpConstraintInstance ** constraints, int numConstraints);
    static void subSolve(hkpConstraintSolverResources & resources, SolverMode mode);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTSOLVERSETUP_H__
