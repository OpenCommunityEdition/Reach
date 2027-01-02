#pragma once
#ifndef __HKPDYNAMICSJOBS_H__
#define __HKPDYNAMICSJOBS_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkpcollide/hkpBroadPhaseListener.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"
#include "havok/hkpdynamics/hkpConstraintConstructionKit.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpMultithreadConfig.h"
#include "havok/hkpdynamics/hkpSimulation.h"

/* ---------- constants */

#ifndef HK_INVALID_OBJECT_INDEX
#define HK_INVALID_OBJECT_INDEX 0xffff
#endif

/* ---------- definitions */

class hkpWorld;
class hkpEntity;
class hkpBroadPhaseHandlePair;
struct hkpToiEvent;
class hkpToiResourceMgr;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
class hkpTypedBroadPhaseHandlePair;
class hkJobThreadPool;
class hkStatisticsCollector;
class hkClass;
struct hkpIslandsAgentEntriesInfo;
template<typename T> class hkFixedArray;
class hkpContinuousSimulation : public hkpSimulation
{
public:
    explicit hkpContinuousSimulation(hkpWorld * world);
    virtual ~hkpContinuousSimulation();
protected:
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
public:
    virtual hkpStepResult advanceTime();
    virtual void resetCollisionInformationForEntities(hkpEntity ** entities, int count, hkpWorld * world, ResetCollisionInformation reset);
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity ** entities, int count, hkpWorld * world);
    virtual void removeCollisionInformationForAgent(hkpAgentNnEntry * entry);
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry * entry);
    virtual void reintegrateAndRecollideEntities(hkpEntity ** entities, int count, hkpWorld * world, int flags);
protected:
    virtual void collideInternal(hkStepInfo const & stepInfo);
public:
    virtual void warpTime(float deltaTime);
protected:
    virtual void collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & input, hkPointerMap<unsigned int, hkpEntity *> & toiEntities);
    virtual void collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(hkpProcessCollisionInput const & input, hkPointerMap<unsigned int, hkpEntity *> & toiEntities);
    virtual void simulateToi(hkpWorld * world, hkpToiEvent & event, float deltaTime, float startTime);
public:
    virtual void processAgentNnEntries(hkpAgentNnEntry * const * entries, int numEntries, hkpProcessCollisionInput const & input, hkpSimulationIsland * island, hkBool isToi);
    void collideEntitiesBroadPhaseContinuousFindPairs(hkpEntity ** entities, int numEntities, hkpWorld * world, hkArray<hkpBroadPhaseHandlePair> & newPairs, hkArray<hkpBroadPhaseHandlePair> & deletedPairs);
    void waitForSolverExport(signed char * state);
    void removeAndAddPairs(hkpWorld * world, hkpEntity ** entities, hkArray<hkpBroadPhaseHandlePair> & deletedPairs, hkArray<hkpBroadPhaseHandlePair> & newPairs);
    void addToiEvent(hkpProcessCollisionOutput const & output, hkpAgentNnEntry const & entry);

    class LockCriticalOperationsScope
    {
    public:
        LockCriticalOperationsScope(hkpWorld * world);
        ~LockCriticalOperationsScope();
        hkpWorld * m_world;
    };

    void collideEntitiesBroadPhaseContinuous(hkpEntity ** entities, int numEntities, hkpWorld * world, signed char * waitFlag);
    void collideIslandNarrowPhaseContinuous(hkpSimulationIsland * island, hkpProcessCollisionInput const & processInput);
    void collideEntitiesNarrowPhaseContinuous(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & processInput);

protected:
    hkBool fireEarliestToiCallbacksAndCheckEnabled(hkpToiEvent & event, float & rotateNormal);
    hkpStepResult handleAllToisTill(float endTime);
    hkpStepResult advanceTimeInternal();
    void processAgentCollideContinuous(hkpAgentNnEntry * agent, hkpProcessCollisionInput const & processInput, hkpProcessCollisionOutput & processOutput);
    void removeToiEventsOfEntities(hkpEntity ** entities, int numEntities);
    void removeToiEventsOfEntity(hkpEntity * entity);
    void handleSimpleToi(hkpWorld * world, hkpToiEvent & event, float maxAllowedPenetration, float minAllowedPenetration);
    void fireToiEventRemoved(hkpToiEvent & event);
    void collideEntitiesOfOneIslandContinuous_toiOnly(hkpEntity ** entities, int numEntities, hkpWorld * world, hkpProcessCollisionInput const & processInput, hkPointerMap<unsigned int, hkpEntity *> & entitiesMap);
    void deleteToiEventsForActiveEntitiesInIsland(hkpSimulationIsland const * island, hkFixedArray<unsigned char> const & entityFlags, hkArray<hkpToiEvent> & toiEvents);

public:

    __declspec(align(16)) hkArray<hkpToiEvent> m_toiEvents;
    hkPointerMap<unsigned int, hkpEntity *> m_toiEntities;
    hkpToiResourceMgr * m_toiResourceMgr;
    int m_numToisProcessed;
    int m_numTois;
};
class hkpMultiThreadedSimulation : public hkpContinuousSimulation
{
public:
    class MtEntityEntityBroadPhaseListener : public hkpBroadPhaseListener
    {
    public:
        MtEntityEntityBroadPhaseListener() : m_simulation(HK_NULL) {}
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        hkpMultiThreadedSimulation * m_simulation;
    };

    class MtPhantomBroadPhaseListener : public hkpBroadPhaseListener
    {
    public:
        MtPhantomBroadPhaseListener() : m_criticalSection(HK_NULL) {}
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        hkCriticalSection * m_criticalSection;
    };

    class MtBroadPhaseBorderListener : public hkpBroadPhaseListener
    {
    public:
        MtBroadPhaseBorderListener() : m_criticalSection(HK_NULL) {}
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
        hkCriticalSection * m_criticalSection;
    };

    explicit hkpMultiThreadedSimulation(hkpWorld * world);
    virtual ~hkpMultiThreadedSimulation();
    virtual void getMultithreadConfig(struct hkpMultithreadConfig & config);
    virtual void setMultithreadConfig(struct hkpMultithreadConfig const & config, hkJobQueue * jobQueue);
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry * entry);
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity ** entities, int numEntities, hkpWorld * world);
protected:
    virtual void collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(hkpEntity ** entities, int numEntities, hkpProcessCollisionInput const & input, hkPointerMap<unsigned int, hkpEntity *> & toiEntities);
    virtual void collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(hkpProcessCollisionInput const & input, hkPointerMap<unsigned int, hkpEntity *> & toiEntities);
public:
    void processAgentNnEntries(hkpAgentNnEntry ** entries, int numEntries, hkpProcessCollisionInput const & input, hkpSimulationIsland * island, hkBool isToi);
    void processAgentNnEntriesFromMultipleIslands(hkpAgentNnEntry ** entries, int numEntries, hkpIslandsAgentEntriesInfo * islandEntriesInfos, int numIslands, hkpProcessCollisionInput const & input, hkBool isToi);
    static hkJobQueue::JobStatus processNextJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);
    enum hkpStepResult stepMultithreaded(hkJobQueue * jobQueue, hkJobThreadPool * threadPool, float physicsDeltaTime);
    enum hkpStepResult stepBeginSt(hkJobQueue * jobQueue, float physicsDeltaTime);
    enum hkpStepResult finishMtStep(hkJobQueue * jobQueue, hkJobThreadPool * threadPool);

    __declspec(align(32)) MtEntityEntityBroadPhaseListener m_entityEntityListener;
    MtPhantomBroadPhaseListener m_phantomListener;
    MtBroadPhaseBorderListener m_borderListener;
    hkBool m_useBroadPhaseBorder;
    hkArray<hkpTypedBroadPhaseHandlePair> m_newPairs;
    hkCriticalSection m_newPairsCriticalSection;
    hkArray<hkpTypedBroadPhaseHandlePair> m_deletedPairs;
    hkCriticalSection m_deletedPairsCriticalSection;
    hkpMultithreadConfig m_config;
    int m_numActiveIslandsAtBeginningOfStep;
    int m_numInactiveIslandsAtBeginningOfStep;
    hkJobQueue * m_jobQueueHandleForToiSolve;
    __declspec(align(64)) hkCriticalSection m_toiEventsCriticalSection;
    __declspec(align(64)) hkCriticalSection m_phantomBroadPhaseCriticalSection;
};
class hkpSimulationIsland;
struct hkpMtThreadStructure;
struct hkpPhysicsCommand;
struct hkpAgentNnSector;
struct hkpAgentNnEntry;

class hkSpuDmaUtils
{
public:
    static inline int incrementInt32InMainMemory(int * variable, int increment, int dmaGroup)
    {
        (void)dmaGroup;
        int result = *variable + increment;
        *variable = result;
        return result;
    }

    static inline void setInt32InMainMemory(int * variable, int value, int dmaGroup)
    {
        (void)dmaGroup;
        *variable = value;
    }

    static inline void setChar8InMainMemory(signed char * variable, signed char value, int dmaGroup)
    {
        (void)dmaGroup;
        *variable = value;
    }
};

template<typename T>
class hkpRelativePointer32
{
public:
    hkpRelativePointer32() {}
    ~hkpRelativePointer32() {}

    void set(T * ptr)
    {
        m_offset = hkGetByteOffsetInt(this, ptr);
    }

    T * val() const
    {
        return reinterpret_cast<T *>(const_cast<hkpRelativePointer32<T> *>(hkAddByteOffsetConst(this, m_offset)));
    }

    operator T *() const
    {
        return reinterpret_cast<T *>(const_cast<hkpRelativePointer32<T> *>(hkAddByteOffsetConst(this, m_offset)));
    }

private:
    int m_offset;
};

struct hkpPhysicsCommandQueue
{
    hkpPhysicsCommandQueue() {}
    hkpPhysicsCommandQueue(hkpPhysicsCommand * buffer, int capacityInBytes)
    {
        init(buffer, capacityInBytes);
    }
    ~hkpPhysicsCommandQueue() {}

    void init(hkpPhysicsCommand * buffer, int capacityInBytes)
    {
        m_commands.set(buffer);
        m_size = 0;
        m_capacity = capacityInBytes;
    }

    template<typename T>
    void addCommand(T command)
    {
        void * p = hkAddByteOffset(m_commands.val(), m_size);
        T * cmd = static_cast<T *>(p);
        *cmd = command;
        int cmdSize = (sizeof(T) + 15) & ~15;
        m_size += cmdSize;
        if (!(m_size <= m_capacity))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_size <= m_capacity" << "\n";
            ostr << "Running out of command buffer";
            if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xf03234f5, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/CommandQueue/hkpPhysicsCommandQueue.inl", 29))
            {
                __debugbreak();
            }
        }
    }

    hkpRelativePointer32<hkpPhysicsCommand> m_commands;
    unsigned int m_size;
    unsigned int m_capacity;
};

template<int BUFFER_SIZE>
struct hkpFixedSizePhysicsCommandQueue : public hkpPhysicsCommandQueue
{
    hkpFixedSizePhysicsCommandQueue()
        : hkpPhysicsCommandQueue(reinterpret_cast<hkpPhysicsCommand *>(m_buffer), BUFFER_SIZE)
    {
    }
    ~hkpFixedSizePhysicsCommandQueue() {}

    __declspec(align(16)) unsigned char m_buffer[BUFFER_SIZE];
};

struct hkpConstraintAtom;
class hkpConstraintInstance;
class hkTransform;

struct hkpBuildJacobianTask
{
    struct AtomInfo
    {
        hkpConstraintAtom const * m_atoms;
        hkpConstraintInstance * m_constraint;
        void * m_runtime;
        hkTransform const * m_transformA;
        hkTransform const * m_transformB;
        hkUint16 m_atomsSize;
        hkUint16 m_runtimeSize;
        hkUint16 m_entityAIndex;
        hkUint16 m_entityBIndex;
    };

    enum { MAX_NUM_ATOM_INFOS = 144 };

    hkpBuildJacobianTask()
    {
        m_numAtomInfos = 0;
        m_schemasEnd = HK_NULL;
        m_next = HK_NULL;
    }

    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Setup/hkpConstraintSolverSetup.h"
#line 78
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpBuildJacobianTask));
#pragma pop_macro("__FILE_HAVOK__")
        void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return memory;
    }

    static void operator delete(void * p)
    {
        if (p != HK_NULL)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, 4096);
        }
    }

    hkpBuildJacobianTask * m_next;
    hkpBuildJacobianTaskHeader const * m_taskHeader;
    hkpVelocityAccumulator * m_accumulatorsBase;
    hkpJacobianSchema * m_schemasBase;
    hkpJacobianSchema * m_schemasEnd;
    int m_numAtomInfos;
    AtomInfo m_atomInfos[MAX_NUM_ATOM_INFOS];
    hkUint8 m_reserved[4096 - 24 - MAX_NUM_ATOM_INFOS * sizeof(AtomInfo)];
};

class hkpDynamicsJob : public hkJob
{
public:
    enum JobSubType
    {
        DYNAMICS_JOB_INTEGRATE = 0,
        DYNAMICS_JOB_BUILD_ACCUMULATORS = 1,
        DYNAMICS_JOB_CREATE_JACOBIAN_TASKS = 2,
        DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK = 3,
        DYNAMICS_JOB_BUILD_JACOBIANS = 4,
        DYNAMICS_JOB_SPLIT_ISLAND = 5,
        DYNAMICS_JOB_SOLVE_CONSTRAINTS = 6,
        DYNAMICS_JOB_SOLVE_APPLY_GRAVITY = 7,
        DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH = 8,
        DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES = 9,
        DYNAMICS_JOB_SOLVE_EXPORT_RESULTS = 10,
        DYNAMICS_JOB_INTEGRATE_MOTION = 11,
        DYNAMICS_JOB_BROAD_PHASE = 12,
        DYNAMICS_JOB_AGENT_SECTOR = 13,
        DYNAMICS_JOB_POST_COLLIDE = 14,
        DYNAMICS_JOB_AGENT_NN_ENTRY = 15,
        DYNAMICS_JOB_END = 16
    };

    enum NoJob
    {
        NO_JOB
    };

    hkpDynamicsJob(JobSubType subType, unsigned short size, NoJob, hkJobSpuType spuType)
        : hkJob(HK_JOB_TYPE_DYNAMICS, subType, static_cast<unsigned char>(size), spuType)
    {
        m_islandIndex = HK_INVALID_OBJECT_INDEX;
        m_island = HK_NULL;
        m_taskHeader = HK_NULL;
    }
    hkpDynamicsJob(JobSubType subType, unsigned short size, hkpDynamicsJob const & other, hkJobSpuType spuType);
    hkJobQueue::JobPopFuncResult popDynamicsJobTask(hkpDynamicsJob & out);

    __declspec(align(16)) hkUint16 m_islandIndex;
    hkpSimulationIsland * m_island;
    hkpBuildJacobianTaskHeader * m_taskHeader;
    hkpMtThreadStructure * m_simulation;
};

class hkpSplitSimulationIslandJob : public hkpDynamicsJob
{
public:
    hkpSplitSimulationIslandJob(hkpDynamicsJob const & job, hkUint16 jobSize, JobSubType subType)
        : hkpDynamicsJob(subType, jobSize, job, HK_JOB_SPU_TYPE_DISABLED)
    {
    }

    hkJobQueue::JobPopFuncResult popJobTask(hkpSplitSimulationIslandJob & out);
};

class hkpIntegrateJob : public hkpDynamicsJob
{
public:
    hkpIntegrateJob(int numIslands)
        : hkpDynamicsJob(DYNAMICS_JOB_INTEGRATE, sizeof(hkpIntegrateJob), NO_JOB, HK_JOB_SPU_TYPE_DISABLED)
    {
        m_islandIndex = 0;
        m_numIslands = numIslands;
    }
    hkJobQueue::JobPopFuncResult popJobTask(hkpIntegrateJob & out);

    int m_numIslands;
};

class hkpBuildAccumulatorsJob : public hkpDynamicsJob
{
public:
    hkJobQueue::JobPopFuncResult popJobTask(hkpBuildAccumulatorsJob & out);

    int m_accumulatorsOffset;
    unsigned short m_firstEntityIndex;
    unsigned short m_numEntities;

protected:
    hkpBuildAccumulatorsJob(hkpDynamicsJob const & job, JobSubType subType)
        : hkpDynamicsJob(subType, sizeof(hkpBuildAccumulatorsJob), job, HK_JOB_SPU_TYPE_ENABLED)
    {
    }
};

class __declspec(align(16)) hkpCreateJacobianTasksJob : public hkpBuildAccumulatorsJob
{
public:
    hkpCreateJacobianTasksJob(hkpIntegrateJob const & job, hkpBuildJacobianTaskHeader * taskHeader)
        : hkpBuildAccumulatorsJob(job, DYNAMICS_JOB_CREATE_JACOBIAN_TASKS)
    {
        m_taskHeader = taskHeader;
    }
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Simulation/Multithreaded/hkpDynamicsJobs.h"

class __declspec(align(16)) hkpFireJacobianSetupCallback : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 164
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpFireJacobianSetupCallback));
        return ptr;
    }

    hkpFireJacobianSetupCallback(hkpBuildAccumulatorsJob const & job)
        : hkpDynamicsJob(DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK, sizeof(hkpFireJacobianSetupCallback), job, HK_JOB_SPU_TYPE_DISABLED)
    {
    }
};

class __declspec(align(16)) hkpBuildJacobiansJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 173
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpBuildJacobiansJob));
        return ptr;
    }

    hkpBuildJacobiansJob(hkpDynamicsJob const & job, hkpBuildJacobianTask * task, hkpBuildJacobianTaskHeader const & taskHeader);
    hkJobQueue::JobPopFuncResult popJobTask(hkpBuildJacobiansJob & out);

    hkpBuildJacobianTask * m_buildJacobianTask;
    hkpSolverResults * m_solverResultsBase;
    hkBool m_solveInSingleThread;
};

class __declspec(align(16)) hkpSolveConstraintsJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 206
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSolveConstraintsJob));
        return ptr;
    }

    hkpSolveConstraintsJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & taskHeader);

    void * m_buffer;
    int m_bufferSize;
    int m_accumulatorsOffset;
    int m_schemaOffset;
    int m_elemTempOffset;
    int m_numSolverIterations;
    int m_numMicroSteps;
};

class __declspec(align(16)) hkpSolveApplyGravityJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 226
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSolveApplyGravityJob));
        return ptr;
    }

    hkpSolveApplyGravityJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & taskHeader);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveApplyGravityJob & out);

    hkpVelocityAccumulator * m_accumulators;
    hkpVelocityAccumulator * m_accumulatorsEnd;
};

class __declspec(align(16)) hkpSolveIntegrateVelocitiesJob;

class __declspec(align(16)) hkpSolveConstraintBatchJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 239
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSolveConstraintBatchJob));
        return ptr;
    }

    hkpSolveConstraintBatchJob(hkpSolveApplyGravityJob const & job, hkpBuildJacobianTaskHeader const & taskHeader);
    hkpSolveConstraintBatchJob(hkpSolveConstraintBatchJob const & other);
    hkpSolveConstraintBatchJob(hkpSolveIntegrateVelocitiesJob const & job, hkpBuildJacobianTaskHeader const & taskHeader);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveConstraintBatchJob & out);

    unsigned int m_currentSolverStep;
    unsigned int m_numSolverSteps;
    int m_currentBatch;
    hkpSolveConstraintBatchTask * m_solveConstraintBatchTask;
};

class __declspec(align(16)) hkpSolveIntegrateVelocitiesJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 286
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSolveIntegrateVelocitiesJob));
        return ptr;
    }

    hkpSolveIntegrateVelocitiesJob(hkpSolveConstraintBatchJob const & job, hkpBuildJacobianTaskHeader const & taskHeader);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveIntegrateVelocitiesJob & out);

    hkpVelocityAccumulator * m_accumulators;
    hkpVelocityAccumulator * m_accumulatorsEnd;
    unsigned int m_currentSolverStep;
    hkBool m_isLastSolverStep;
};

class __declspec(align(16)) hkpSolveExportResultsJob : public hkpSplitSimulationIslandJob
{
public:
    hkpSolveExportResultsJob(hkpDynamicsJob const & job, unsigned short size, hkpBuildJacobianTaskHeader const & taskHeader, JobSubType subType)
        : hkpSplitSimulationIslandJob(job, size, subType)
    {
        m_solveConstraintBatchTask = taskHeader.m_solveTasks.m_firstSolveJacobiansTask;
    }

    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveExportResultsJob & out);

    hkpSolveConstraintBatchTask * m_solveConstraintBatchTask;
};

class __declspec(align(16)) hkpIntegrateMotionJob : public hkpSolveExportResultsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 313
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpIntegrateMotionJob));
        return ptr;
    }

    hkpIntegrateMotionJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & taskHeader)
        : hkpSolveExportResultsJob(job, sizeof(hkpIntegrateMotionJob), taskHeader, DYNAMICS_JOB_INTEGRATE_MOTION)
    {
        m_firstEntityIndex = 0;
        m_numEntities = taskHeader.m_numAllEntities;
        m_buffer = taskHeader.m_buffer;
    }

    hkJobQueue::JobPopFuncResult popJobTask(hkpIntegrateMotionJob & out);

    char * m_buffer;
    unsigned short m_numEntities;
    unsigned short m_firstEntityIndex;
    int m_numSolverSteps;
};

class __declspec(align(16)) hkpBroadPhaseJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 345
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpBroadPhaseJob));
        return ptr;
    }

    hkpBroadPhaseJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader * taskHeader)
        : hkpDynamicsJob(DYNAMICS_JOB_BROAD_PHASE, sizeof(hkpBroadPhaseJob), job, HK_JOB_SPU_TYPE_DISABLED)
    {
        m_taskHeader = taskHeader;
        m_numIslands = 1;
    }

    hkJobQueue::JobPopFuncResult popJobTask(hkArray<hkpSimulationIsland *> & islands, hkpBroadPhaseJob & out);

    unsigned short m_numIslands;
};

struct hkpAgentSectorHeader
{
    __declspec(align(16)) struct JobInfo
    {
        static void * operator new(unsigned int n, void * ptr)
        {
#line 441
            HK_ASSERT(0x77bb90a1, n == sizeof(JobInfo));
            return ptr;
        }

        JobInfo(int commandQueueCapacityInBytes)
        {
#line 445
            HK_ASSERT(0xaf51e231, (commandQueueCapacityInBytes & 0xf) == 0);
            m_commandQueue.init(reinterpret_cast<hkpPhysicsCommand *>(this + 1), commandQueueCapacityInBytes);
        }

        hkpConstraintInfo m_constraintInfo;
        hkpPhysicsCommandQueue m_commandQueue;
    };

    static int getAllocatedSize(int numSectors);
    static hkpAgentSectorHeader * allocate(int numSectors, int numCommands);
    void deallocate();
    JobInfo * getJobInfo(int index);

    int m_numSectors;
    int m_numUnfinishedJobs;
    int m_sizeOfJobInfoInBytes;
};

enum { HK_AGENT3_AGENTS_PER_SECTOR = 3 };

class __declspec(align(16)) hkpAgentBaseJob : public hkpDynamicsJob
{
public:
    enum
    {
        MAX_AGENT_NN_ENTRIES_PER_TASK = 16
    };

    hkpAgentBaseJob(NoJob noJob, unsigned short size, hkStepInfo const & stepInfo, void *const * elements, int numElements, int maxElementsPerTask, hkpDynamicsJob::JobSubType subType)
        : hkpDynamicsJob(subType, size, noJob, HK_JOB_SPU_TYPE_ENABLED)
        , m_stepInfo(stepInfo)
    {
        m_islandIndex = 0;
        m_sectorIndex = 0;
        m_entries = elements;
        m_numEntries = static_cast<hkUint16>(numElements);
        m_maxEntriesPerJob = static_cast<hkUint16>(maxElementsPerTask);
        m_sectorHeader = HK_NULL;
    }
    hkpAgentBaseJob(hkpDynamicsJob const & other, unsigned short size, hkStepInfo const & stepInfo, void *const * elements, int numElements, int maxElementsPerTask, hkpDynamicsJob::JobSubType subType)
        : hkpDynamicsJob(subType, size, other, HK_JOB_SPU_TYPE_ENABLED)
        , m_stepInfo(stepInfo)
    {
        m_islandIndex = other.m_islandIndex;
        m_sectorIndex = 0;
        m_entries = elements;
        m_numEntries = static_cast<hkUint16>(numElements);
        m_maxEntriesPerJob = static_cast<hkUint16>(maxElementsPerTask);
        m_sectorHeader = HK_NULL;
    }

    hkpAgentSectorHeader * m_sectorHeader;
    unsigned short m_sectorIndex;
    unsigned short m_numAgentSectorHeaders;
    unsigned short m_numEntries;
    unsigned short m_maxEntriesPerJob;
    void const * const * m_entries;
    hkStepInfo m_stepInfo;
};

class __declspec(align(16)) hkpAgentSectorJob : public hkpAgentBaseJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
        if (n != sizeof(hkpAgentSectorJob) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpAgentSectorJob)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Simulation/Multithreaded/hkpDynamicsJobs.h", 395))
        {
            __debugbreak();
        }
        return ptr;
    }

    hkpAgentSectorJob(hkpBroadPhaseJob const & other, hkStepInfo const & stepInfo, hkpAgentNnSector *const * sectors, int numSectors, int maxSectorsPerTask, int bytesUsedInLastSector)
        : hkpAgentBaseJob(other, sizeof(hkpAgentSectorJob), stepInfo, reinterpret_cast<void *const *>(sectors), numSectors, maxSectorsPerTask, hkpDynamicsJob::DYNAMICS_JOB_AGENT_SECTOR)
    {
        m_jobType = HK_JOB_TYPE_COLLIDE;
        m_numEntriesProcessed = 0;
        m_maxNumEntries = static_cast<hkUint16>(bytesUsedInLastSector);
    }

    hkJobQueue::JobPopFuncResult popJobTask(hkpAgentSectorJob & out);

    int m_numEntriesProcessed;
    unsigned short m_maxNumEntries;
};

class __declspec(align(16)) hkpAgentNnEntryJob : public hkpAgentBaseJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 412
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpAgentNnEntryJob));
        return ptr;
    }
    hkpAgentNnEntryJob(hkStepInfo const & stepInfo, hkpAgentNnEntry *const * entries, int numEntries, int maxEntriesPerTask, hkBool isToi)
        : hkpAgentBaseJob(NO_JOB, sizeof(hkpAgentNnEntryJob), stepInfo, reinterpret_cast<void *const *>(entries), numEntries, maxEntriesPerTask, DYNAMICS_JOB_AGENT_NN_ENTRY)
    {
        m_jobType = HK_JOB_TYPE_COLLIDE;
        m_isToi = isToi;
    }
    hkJobQueue::JobPopFuncResult popJobTask(hkpAgentNnEntryJob & out);

    hkBool m_isToi;
};

class __declspec(align(16)) hkpPostCollideJob : public hkpDynamicsJob
{
public:
    static void * operator new(unsigned int n, void * ptr)
    {
#line 468
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpPostCollideJob));
        return ptr;
    }

    hkpPostCollideJob(hkpAgentBaseJob const & job);

    hkpAgentSectorHeader * m_sectorHeader;
};

#pragma pop_macro("__FILE_HAVOK__")

/* ---------- inline code */

inline int hkGetByteOffsetCpuPtr(void const * base, void const * ptr)
{
    return static_cast<int>(reinterpret_cast<char const *>(ptr) - reinterpret_cast<char const *>(base));
}

inline void createSolverDebugOstream()
{
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Simulation/Multithreaded/hkpDynamicsJobs.inl"

inline hkpBuildJacobiansJob::hkpBuildJacobiansJob(hkpDynamicsJob const & job, hkpBuildJacobianTask * task, hkpBuildJacobianTaskHeader const & taskHeader)
    : hkpDynamicsJob(DYNAMICS_JOB_BUILD_JACOBIANS, sizeof(hkpBuildJacobiansJob), job, HK_JOB_SPU_TYPE_ENABLED)
{
    m_solverResultsBase = taskHeader.m_solverResultsBase;
    m_solveInSingleThread = taskHeader.m_solveInSingleThread;
    m_buildJacobianTask = task;
}

inline hkpSolveConstraintsJob::hkpSolveConstraintsJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & taskHeader)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_CONSTRAINTS, sizeof(hkpSolveConstraintsJob), job, HK_JOB_SPU_TYPE_ENABLED)
{
    m_buffer = taskHeader.m_buffer;
    m_accumulatorsOffset = hkGetByteOffsetCpuPtr(m_buffer, taskHeader.m_accumulatorsBase);
    m_schemaOffset = hkGetByteOffsetCpuPtr(m_buffer, taskHeader.m_jacobiansBase);
    m_elemTempOffset = hkGetByteOffsetCpuPtr(m_buffer, taskHeader.m_solverElemTempBase);
    m_bufferSize = taskHeader.m_bufferSize;
    m_numSolverIterations = taskHeader.m_numSolverResults;
    m_numMicroSteps = taskHeader.m_numSolverElemTemps;
}

inline hkpSolveApplyGravityJob::hkpSolveApplyGravityJob(hkpDynamicsJob const & job, hkpBuildJacobianTaskHeader const & localTaskHeaderCopy)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_APPLY_GRAVITY, sizeof(hkpSolveApplyGravityJob), job, HK_JOB_SPU_TYPE_ENABLED)
{
    m_accumulators = localTaskHeaderCopy.m_accumulatorsBase;
    m_accumulatorsEnd = localTaskHeaderCopy.m_accumulatorsEnd;
#line 238
    HK_ASSERT2(0xad7866dd, m_accumulatorsEnd == hkAddByteOffset(m_accumulators, (1+localTaskHeaderCopy.m_numAllEntities) * sizeof(hkpVelocityAccumulator)), "Error in estimated accumulators end");
}

inline hkpSolveConstraintBatchJob::hkpSolveConstraintBatchJob(hkpSolveApplyGravityJob const & job, hkpBuildJacobianTaskHeader const & taskHeader)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH, sizeof(hkpSolveConstraintBatchJob), job, HK_JOB_SPU_TYPE_ENABLED)
{
    m_solveConstraintBatchTask = taskHeader.m_solveTasks.m_firstSolveJacobiansTask;
    m_currentSolverStep = 0;
    m_currentBatch = 0;
}

inline hkpSolveConstraintBatchJob::hkpSolveConstraintBatchJob(hkpSolveConstraintBatchJob const & other)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH, sizeof(hkpSolveConstraintBatchJob), other, HK_JOB_SPU_TYPE_ENABLED)
{
    struct CopyBuffer
    {
        unsigned long long m_data[sizeof(hkpSolveConstraintBatchJob) / sizeof(unsigned long long)];
    };
    *reinterpret_cast<CopyBuffer *>(this) = *reinterpret_cast<CopyBuffer const *>(&other);
    m_solveConstraintBatchTask = other.m_solveConstraintBatchTask->m_firstTaskOfNextBatch;
}

inline hkpSolveConstraintBatchJob::hkpSolveConstraintBatchJob(hkpSolveIntegrateVelocitiesJob const & job, hkpBuildJacobianTaskHeader const & taskHeader)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH, sizeof(hkpSolveConstraintBatchJob), job, HK_JOB_SPU_TYPE_ENABLED)
{
    m_solveConstraintBatchTask = taskHeader.m_solveTasks.m_firstSolveJacobiansTask;
    m_currentSolverStep = job.m_currentSolverStep + 1;
    m_currentBatch = 0;
}

inline hkpSolveIntegrateVelocitiesJob::hkpSolveIntegrateVelocitiesJob(hkpSolveConstraintBatchJob const & scbij, hkpBuildJacobianTaskHeader const & localTaskHeaderCopy)
    : hkpDynamicsJob(DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES, sizeof(hkpSolveIntegrateVelocitiesJob), scbij, HK_JOB_SPU_TYPE_ENABLED)
{
#line 290
    HK_ASSERT2(0xad785544, scbij.m_solveConstraintBatchTask->m_accumulators == localTaskHeaderCopy.m_accumulatorsBase, "Internal error.");
    m_accumulators = localTaskHeaderCopy.m_accumulatorsBase;
    m_accumulatorsEnd = localTaskHeaderCopy.m_accumulatorsEnd;
#line 301
    HK_ASSERT2(0xad7866de, m_accumulatorsEnd == hkAddByteOffset(m_accumulators, (1+localTaskHeaderCopy.m_numAllEntities) * sizeof(hkpVelocityAccumulator)), "Error in estimated accumulators end");
    m_currentSolverStep = scbij.m_currentSolverStep;
    m_isLastSolverStep = false;
}

#pragma pop_macro("__FILE_HAVOK__")


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDYNAMICSJOBS_H__
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
