/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpCpuIntegrateJob.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpCpuSplitSimulationIslandJob.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"

/* ---------- constants */

#define HK_MONITOR_ADD_VALUE(name, value) \
    do { \
        hkMonitorStream & stream = hkMonitorStream::getInstance(); \
        if (stream.memoryAvailable()) \
        { \
            hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd()); \
            command->m_commandAndMonitor = (name); \
            command->m_value = static_cast<float>(value); \
            stream.setEnd(reinterpret_cast<char *>(command + 1)); \
        } \
    } while (0)

#define HK_MONITOR_TIMER_FUNC(name) \
    HK_MONITOR_TIMER(name); \
    hkTimeFunctionHelper timeHelper

/* ---------- definitions */

extern "C" int hkRigidMotionUtilApplyForcesAndStep(
    hkpSolverInfo const & solverInfo,
    hkStepInfo const & stepInfo,
    hkVector4 const & globalAccelerationPerStep,
    hkpEntity *const * entities,
    int numEntities,
    int motionOffset);

template<typename T>
inline T * hkMemTempBlockAlloc(int count)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().temp().blockAlloc(count * sizeof(T)));
}

template<typename T>
inline void hkMemTempBlockFree(T * ptr, int count)
{
    hkMemoryRouter::getInstance().temp().blockFree(ptr, count * sizeof(T));
}

template<>
void hkCheckDeterminismUtil::checkMt<hkBool>(int id, hkBool const & value)
{
    (void)id;
    (void)value;
}

namespace
{
    struct hkConstraintInternalInfo
    {
        hkConstraintInternal * m_internal;
        hkUint16 m_entityAIndex;
        hkUint16 m_entityBIndex;
    };

    struct __declspec(align(8)) hkConstraintInternalCallbackInfo
    {
        hkConstraintInternalInfo m_info;
        hkpConstraintAtom const ** m_taskAtom;
    };
}

/* ---------- prototypes */

void createBuildJacobianAndSolveJacobianTaskCollection(
    hkpSimulationIsland * island,
    hkBool forceCoherentConstraintOrdering,
    hkpBuildJacobianTaskHeader * taskHeader,
    hkpBuildJacobianTaskCollection * buildTasks,
    hkpSolveJacobiansTaskCollection * solveTasks);

hkBool canSolveOnSingleProcessor(hkpBuildJacobianTaskHeader const & taskHeader);

void createAndAppendNewTask(
    hkpBuildJacobianTaskHeader const * taskHeader,
    hkpBuildJacobianTaskCollection * buildTasks,
    hkpSolveJacobiansTaskCollection * solveTasks,
    hkpBuildJacobianTask *& prevBuildTask,
    hkpSolveConstraintBatchTask *& prevSolveTask,
    hkpSolveConstraintBatchTask *& firstTaskOfNextBatch,
    hkpSolveConstraintBatchTask *& firstTaskOfCurrentBatch,
    hkpJacobianSchema *& schemas,
    hkpSolverElemTemp *& elemTemp,
    hkLocalArray<hkConstraintInternalInfo> & constraintsForNextTask,
    int & batchIndexOfLastTask,
    int currentBatchIndex,
    hkUint16 *& ptrToBatchSize,
    hkBool isSingleThreaded,
    hkBool generateSolveTasks,
    hkArray<hkConstraintInternalCallbackInfo> & callbackConstraints);

/* ---------- public code */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuIntegrateJob.cpp"

hkBool canSolveOnSingleProcessor(hkpBuildJacobianTaskHeader const & taskHeader)
{
    (void)taskHeader;
    return false;
}

void createAndAppendNewTask(
    hkpBuildJacobianTaskHeader const * taskHeader,
    hkpBuildJacobianTaskCollection * buildTasks,
    hkpSolveJacobiansTaskCollection * solveTasks,
    hkpBuildJacobianTask *& prevBuildTask,
    hkpSolveConstraintBatchTask *& prevSolveTask,
    hkpSolveConstraintBatchTask *& firstTaskOfNextBatch,
    hkpSolveConstraintBatchTask *& firstTaskOfCurrentBatch,
    hkpJacobianSchema *& schemas,
    hkpSolverElemTemp *& elemTemp,
    hkLocalArray<hkConstraintInternalInfo> & constraintsForNextTask,
    int & batchIndexOfLastTask,
    int currentBatchIndex,
    hkUint16 *& ptrToBatchSize,
    hkBool isSingleThreaded,
    hkBool generateSolveTasks,
    hkArray<hkConstraintInternalCallbackInfo> & callbackConstraints)
{
    hkpJacobianSchema * schemasStart = schemas;
    hkpSolverElemTemp * elemTempStart = elemTemp;
    hkpBuildJacobianTask * task = new hkpBuildJacobianTask();

    if (prevBuildTask == HK_NULL)
    {
        if (isSingleThreaded)
        {
#line 124
            HK_ASSERT2(0xad5432ad, false, "Illegal path for platforms without Spu's");
        }
        else
        {
            buildTasks->m_firstBuildJacobianTask = task;
            buildTasks->m_numBuildJacobianTasks = 0;
        }
    }
    else
    {
        prevBuildTask->m_next = task;
        prevBuildTask->m_schemasEnd = schemas;
    }

    buildTasks->m_numBuildJacobianTasks++;
    task->m_taskHeader = taskHeader;
    task->m_numAtomInfos = constraintsForNextTask.getSize();
    task->m_accumulatorsBase = taskHeader->m_accumulatorsBase;
    task->m_schemasBase = schemasStart;

    int numConstraints = constraintsForNextTask.getSize();
    for (int i = 0; i < numConstraints; i++)
    {
        hkConstraintInternalInfo & info = constraintsForNextTask[i];
        hkConstraintInternal * internal = info.m_internal;
        hkpBuildJacobianTask::AtomInfo & atomInfo = task->m_atomInfos[i];

        if (internal->m_callbackRequest & (0xf & ~hkConstraintInternal::CALLBACK_REQUEST_SETUP_CALLBACK))
        {
            hkConstraintInternalCallbackInfo * cbInfo = callbackConstraints.expandByUnchecked(1);
            cbInfo->m_info = info;
            cbInfo->m_taskAtom = &atomInfo.m_atoms;
        }

        atomInfo.m_atoms = internal->getAtoms();
        atomInfo.m_atomsSize = internal->getAtomsSize();
        atomInfo.m_constraint = internal->m_constraint;
        atomInfo.m_runtime = internal->m_runtime;
        atomInfo.m_runtimeSize = internal->m_runtimeSize;

        int indexA = info.m_entityAIndex;
        int indexB = info.m_entityBIndex;
        atomInfo.m_entityAIndex = static_cast<hkUint16>(indexA + 1);
        atomInfo.m_entityBIndex = static_cast<hkUint16>(indexB + 1);
        atomInfo.m_transformA = &internal->m_entities[0]->getMotion()->getTransform();
        atomInfo.m_transformB = &internal->m_entities[1]->getMotion()->getTransform();

        schemas = hkAddByteOffset(schemas, static_cast<long>(internal->m_sizeOfSchemas));
        elemTemp = reinterpret_cast<hkpSolverElemTemp *>(
            reinterpret_cast<unsigned int *>(elemTemp) + internal->m_numSolverElemTemps);

#line 213
        HK_ASSERT2(0xadbc87da, 0 == (hkUlong(schemas) & 0xf), "Schemas not 16-byte aligned ?? !!");
    }

    constraintsForNextTask.clear();
    schemas = hkAddByteOffset(schemas, 16L);
    task->m_schemasEnd = schemas;
    elemTemp = reinterpret_cast<hkpSolverElemTemp *>(
        (reinterpret_cast<hkUlong>(elemTemp) + 15) & ~15);
    prevBuildTask = task;

    if (generateSolveTasks)
    {
        hkpSolveConstraintBatchTask * newSolveTask = new hkpSolveConstraintBatchTask();
        if (prevSolveTask != HK_NULL)
        {
            prevSolveTask->m_nextTask = newSolveTask;
        }

        if (currentBatchIndex != batchIndexOfLastTask)
        {
#line 241
            HK_ASSERT2(0xad876543, currentBatchIndex == batchIndexOfLastTask + 1, "This cannot happen.");
            if (currentBatchIndex == 0)
            {
                solveTasks->m_firstSolveJacobiansTask = newSolveTask;
            }
            batchIndexOfLastTask = currentBatchIndex;

            if (prevSolveTask != HK_NULL)
            {
#line 251
                HK_ASSERT2(0xad8757dd, firstTaskOfCurrentBatch, "Internal error: firstTaskOfCurrentBatch and prevSolveTask inconsistent.");
                hkpSolveConstraintBatchTask * t = firstTaskOfNextBatch;
                hkUint16 batchSize = *ptrToBatchSize;
                while (t != HK_NULL && t != firstTaskOfCurrentBatch)
                {
                    t->m_numNextBatchTasks = batchSize;
                    t->m_firstTaskOfNextBatch = firstTaskOfCurrentBatch;
                    t = t->m_nextTask;
                }
                prevSolveTask->m_isLastTaskInBatch = true;
                ptrToBatchSize = &prevSolveTask->m_numNextBatchTasks;
            }

            firstTaskOfNextBatch = firstTaskOfCurrentBatch;
            firstTaskOfCurrentBatch = newSolveTask;
        }

        (*ptrToBatchSize)++;
        newSolveTask->m_taskHeader = taskHeader;
        newSolveTask->m_accumulators = taskHeader->m_accumulatorsBase;
        newSolveTask->m_schemas = schemasStart;
#line 288
        HK_ASSERT2(0xad7854bd, 0 == (hkUlong(elemTempStart) & 0xf), "SolverElemTemp buffer must be 16-byte aligned.");
        newSolveTask->m_elemTemp = elemTempStart;
        newSolveTask->m_schemasSize = hkGetByteOffsetInt(schemasStart, schemas);
        newSolveTask->m_elemTempSize = hkGetByteOffsetInt(elemTempStart, elemTemp);
        prevSolveTask = newSolveTask;
    }
}

void createBuildJacobianAndSolveJacobianTaskCollection(
    hkpSimulationIsland * island,
    hkBool forceCoherentConstraintOrdering,
    hkpBuildJacobianTaskHeader * taskHeader,
    hkpBuildJacobianTaskCollection * buildTasks,
    hkpSolveJacobiansTaskCollection * solveTasks)
{
    HK_MONITOR_TIMER_FUNC("TtBuildJacTask");

    hkpEntity *const * bodies = island->getEntities().begin();
    int numBodies = island->getEntities().getSize();
    hkpEntity *const * bodiesEnd = bodies + numBodies;

    hkArray<hkConstraintInternalInfo, hkContainerTempAllocator> normalConstraints;
    normalConstraints.reserve(island->m_numConstraints);
    hkpSolveConstraintBatchTask * curSolveBatch;
    hkArray<hkConstraintInternalInfo, hkContainerTempAllocator> toiConstraintsArr;
    toiConstraintsArr.reserve(island->m_numConstraints);
    hkLocalArray<hkConstraintInternalCallbackInfo> callbackConstraints(island->m_numConstraints);

    int allNormalConstraints = 1;
    {
        int mapSize = 64;
        while (mapSize < numBodies)
        {
            mapSize *= 2;
        }
        mapSize *= 4;
        unsigned long * hashMem = hkMemTempBlockAlloc<unsigned long>(mapSize);
        {
            hkMap<unsigned long, unsigned long> bodyMap(hashMem, mapSize * static_cast<int>(sizeof(unsigned long)));

        for (int bi = 0; bi < numBodies; bi++)
        {
#line 352
            HK_ASSERT2(0xad875def, bodies[bi]->m_storageIndex == bi, "Body storage index corrupted?");
            bodyMap.insert(reinterpret_cast<unsigned long>(bodies[bi]), static_cast<unsigned long>(bi));
        }

        hkpEntity *const * curBody = bodies;
        unsigned int accumOffset = 128;
        curBody = bodies;
        int bi = 0;
        for (; curBody < bodiesEnd; curBody++, bi++)
        {
            hkpEntity * body = *curBody;
            if (curBody + 4 < bodiesEnd)
            {
                hkConstraintInternal const * ci = curBody[2]->getConstraintMasters().begin();
                int bytes = curBody[2]->getConstraintMasters().getSize() * static_cast<int>(sizeof(hkConstraintInternal));
                do
                {
                    hkMath::forcePrefetch<256>(ci);
                    ci = reinterpret_cast<hkConstraintInternal const *>(hkAddByteOffsetConst<void>(ci, 256));
                    bytes -= 256;
                } while (bytes > 0);
                hkMath::prefetch128(&curBody[4]->m_solverData);
            }

            if (accumOffset != body->m_solverData)
            {
                body->m_solverData = accumOffset;
            }
#line 389
            HK_ASSERT2(0xad6754dd, accumOffset / sizeof(hkpVelocityAccumulator) <= 0xffff, "Accumulator index to large.");
            accumOffset += sizeof(hkpVelocityAccumulator);

            hkConstraintInternal const * c = body->getConstraintMasters().begin();
            hkConstraintInternal const * cEnd = body->getConstraintMasters().end();
            for (; c < cEnd; c++)
            {
                hkConstraintInternalInfo info;
                info.m_internal = const_cast<hkConstraintInternal *>(c);
                {
                    hkUint16 * entityIndices = &info.m_entityAIndex;
#line 403
                    HK_ASSERT2(0xad7655dd, &info.m_entityBIndex == &entityIndices[1], "Internal error.");
#line 404
                    HK_ASSERT2(0xad875ddd, c->getMasterEntity()->m_storageIndex == bi, "Body storage index corrupted?");
                    int slaveIdx = 1 - c->m_whoIsMaster;
                    entityIndices[c->m_whoIsMaster] = static_cast<hkUint16>(bi);
                    entityIndices[slaveIdx] = static_cast<hkUint16>(
                        bodyMap.getWithDefault(reinterpret_cast<unsigned long>(c->m_entities[slaveIdx]), 0xffff));

                    allNormalConstraints &= static_cast<int>(static_cast<bool>(c->m_isNormalType));
                    if (c->m_priority < hkpConstraintInstance::PRIORITY_TOI_HIGHER)
                    {
                        normalConstraints.pushBackUnchecked(info);
                    }
                    else
                    {
                        toiConstraintsArr.pushBackUnchecked(info);
                    }
                }
            }
        }

        }
        hkMemTempBlockFree<unsigned long>(hashMem, mapSize);
    }

    HK_MONITOR_ADD_VALUE("MiNumEntities", numBodies);
    HK_MONITOR_ADD_VALUE("MiNumConstraints", island->m_numConstraints);
    HK_MONITOR_ADD_VALUE("MiNumJacobians", island->m_constraintInfo.m_numSolverResults);

    taskHeader->m_solveInSingleThreadOnPpuOnly = (0 == allNormalConstraints);
    taskHeader->m_solveInSingleThread = taskHeader->m_solveInSingleThreadOnPpuOnly || canSolveOnSingleProcessor(*taskHeader);

    hkBool generateSolveTasks(!taskHeader->m_solveInSingleThread);
    hkpJacobianSchema * schemas = taskHeader->m_jacobiansBase;
    hkpSolverElemTemp * elemTemp = taskHeader->m_solverElemTempBase;
    int curBatch = -1;
    int lastBatchNum = -1;
    hkUint16 * ptrToBatchSize = &solveTasks->m_numTasks;
    *ptrToBatchSize = 0;

    hkpBuildJacobianTask * prevBuildTask = HK_NULL;
    hkpSolveConstraintBatchTask * prevSolveTask = HK_NULL;
    hkpSolveConstraintBatchTask * firstNextBatch = HK_NULL;
    hkpSolveConstraintBatchTask * firstTaskOfCurrentBatch = HK_NULL;

    hkLocalArray<hkConstraintInternalInfo> constraintsForNextTask(hkpBuildJacobianTask::MAX_NUM_ATOM_INFOS);
    int * batchIdPerBody = hkMemTempBlockAlloc<int>(numBodies);

    for (int pass = 0; pass < 2; pass++)
    {
        hkBool isSingleThreaded(false);
        hkArray<hkConstraintInternalInfo, hkContainerTempAllocator> * constraintList;
        switch (pass)
        {
        case 0:
            constraintList = &normalConstraints;
            prevBuildTask = HK_NULL;
            break;
        default:
            constraintList = &toiConstraintsArr;
            break;
        }

        while (constraintList->getSize() != 0)
        {
            for (int bi = 0; bi < numBodies; batchIdPerBody[bi] = 0, bi++) {}

        int batchIndex = 1;
        curBatch++;
#line 519
        HK_ASSERT2(0xad78bcd1, constraintsForNextTask.isEmpty(), "Previous task must be saved before starting a new batch.");

        hkConstraintInternalInfo * src = constraintList->begin();
        hkConstraintInternalInfo * constraintsEnd = constraintList->end();
        hkConstraintInternalInfo * writePtr = constraintList->begin();
        for (; src < constraintsEnd; src++)
        {
            hkConstraintInternalInfo & constraintInfo = *src;
            int dummy = 0;
            int & batchIndexA = (constraintInfo.m_entityAIndex == 0xffff) ? dummy : batchIdPerBody[constraintInfo.m_entityAIndex];
            int & bodyBatchB = (constraintInfo.m_entityBIndex == 0xffff) ? dummy : batchIdPerBody[constraintInfo.m_entityBIndex];

#line 550
            HK_ASSERT2(0xad765bcd, constraintsForNextTask.getSize() <= hkpBuildJacobianTask::MAX_NUM_ATOM_INFOS, "This couldn't happen.");
            if (constraintsForNextTask.getSize() == hkpBuildJacobianTask::MAX_NUM_ATOM_INFOS)
            {
                createAndAppendNewTask(
                    taskHeader, buildTasks, solveTasks,
                    prevBuildTask, prevSolveTask, firstNextBatch, firstTaskOfCurrentBatch,
                    schemas, elemTemp, constraintsForNextTask,
                    lastBatchNum, curBatch, ptrToBatchSize,
                    isSingleThreaded, generateSolveTasks, callbackConstraints);
                batchIndex += static_cast<int>(static_cast<bool>(generateSolveTasks));
            }

            if (forceCoherentConstraintOrdering && batchIndex > 1)
            {
                for (; src < constraintsEnd; src++)
                {
                    *writePtr = *src;
                    writePtr++;
                }
                break;
            }

            else if ((batchIndexA != 0 && batchIndexA != batchIndex) ||
                (bodyBatchB != 0 && bodyBatchB != batchIndex))
            {
                *writePtr = *src;
                writePtr++;
            }
            else
            {
                constraintsForNextTask.pushBackUnchecked(*src);
                batchIndexA = batchIndex;
                bodyBatchB = batchIndex;
            }
        }

        if (constraintsForNextTask.getSize() != 0)
        {
            createAndAppendNewTask(
                taskHeader, buildTasks, solveTasks,
                prevBuildTask, prevSolveTask, firstNextBatch, firstTaskOfCurrentBatch,
                schemas, elemTemp, constraintsForNextTask,
                lastBatchNum, curBatch, ptrToBatchSize,
                isSingleThreaded, generateSolveTasks, callbackConstraints);
            batchIndex++;
        }

        int newSize = static_cast<int>(writePtr - constraintList->begin());
        constraintList->setSizeUnchecked(newSize);

#line 640
        HK_ASSERT2(0xad53a212, !generateSolveTasks || *ptrToBatchSize != 0, "Internal error: No tasks saved in a batch!");
#line 641
        HK_ASSERT2(0xad654433, !generateSolveTasks || prevSolveTask != HK_NULL, "Internal error: A solve task must be created on the first pass of the loop.");
        }
    }

    hkMemTempBlockFree<int>(batchIdPerBody, numBodies);

#line 652
    HK_ASSERT2(0xad67544d, !generateSolveTasks || (*ptrToBatchSize != 0 && prevSolveTask && prevSolveTask->m_sizeOfNextBatch == 0), "Batch sizes incorrect.");

    if (generateSolveTasks)
    {
#line 658
        HK_ASSERT2(0xad8759dd, firstTaskOfCurrentBatch, "Internal error: firstTaskOfCurrentBatch and prevSolveTask inconsistent.");
        hkpSolveConstraintBatchTask * t = firstNextBatch;
        hkUint16 batchSize = *ptrToBatchSize;
        while (t != HK_NULL && t != firstTaskOfCurrentBatch)
        {
            t->m_numNextBatchTasks = batchSize;
            t->m_firstTaskOfNextBatch = firstTaskOfCurrentBatch;
            t = t->m_nextTask;
        }
        prevSolveTask->m_isLastTaskInBatch = true;

        unsigned int numAccums = taskHeader->m_numAllEntities + 1;
        taskHeader->m_accumulatorsEnd = hkAddByteOffset(taskHeader->m_accumulatorsBase, static_cast<long>(numAccums * sizeof(hkpVelocityAccumulator)));
        taskHeader->m_numApplyGravityJobs = static_cast<hkUint16>((numAccums - 1) / 128 + 1);
        taskHeader->m_numIntegrateVelocitiesJobs = static_cast<hkUint16>((numAccums - 1) / 128 + 1);
    }

    void * bufferEnd = hkAddByteOffset<void>(taskHeader->m_buffer, taskHeader->m_bufferSize);
#line 689
    HK_ASSERT(0xf032eddf, (void*)schemas <= bufferEnd);
#line 690
    HK_ASSERT(0xf032eddf, (void*)schemas <= taskHeader->m_solverTempBase);

    buildTasks->m_numCallbackPairs = 0;
    buildTasks->m_callbackPairs = HK_NULL;
    {
        int numCallbacks = callbackConstraints.getSize();
        if (numCallbacks != 0)
        {
            hkpBuildJacobianTaskCollection::CallbackPair * pairs =
                hkAllocateChunk<hkpBuildJacobianTaskCollection::CallbackPair>(numCallbacks, 3);
            callbackConstraints[0].m_info.m_internal->getMasterEntity()->getSimulationIsland()->getMultiThreadCheck().markForRead(hkMultiThreadCheck::RECURSIVE);
            buildTasks->m_numCallbackPairs = numCallbacks;
            buildTasks->m_callbackPairs = pairs;
            for (int i = 0; i < numCallbacks; i++)
            {
                pairs[i].m_internal = callbackConstraints[i].m_info.m_internal;
                pairs[i].m_taskAtom = callbackConstraints[i].m_taskAtom;
            }
        }
    }

    int numBuild = 0;
    int numSolve = 0;
    hkpBuildJacobianTask * currentBuildTask = buildTasks->m_firstBuildJacobianTask;
    curSolveBatch = solveTasks->m_firstSolveJacobiansTask;
    while (currentBuildTask != HK_NULL)
    {
        numBuild++;
        currentBuildTask = currentBuildTask->m_next;
    }
    while (curSolveBatch != HK_NULL)
    {
        numSolve++;
        curSolveBatch = curSolveBatch->m_nextTask;
    }
#line 731
    HK_ASSERT2(0xad7655dd, (numBuild == numSolve) || !numSolve, "Number of tasks don't match");
}

hkJobQueue::JobStatus integrateJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    hkpIntegrateJob & job = reinterpret_cast<hkpIntegrateJob &>(nextJobOut);
    hkpSimulationIsland * island = job.m_island;
    int bufferSize = hkpConstraintSolverSetup::calcBufferSize(*island);
    int allocatedSize = bufferSize;
    char * solverBuffer = hkMemSolverBufAlloc<char>(allocatedSize);

#line 747
    HK_ASSERT(0x5598a7b2, (((hkUlong)solverBuffer) & 0xf) == 0);

    while (solverBuffer == HK_NULL)
    {
        hkJobQueue::JobQueueEntry nextJob;
        int oldThreadNum = hkThreadNumber;
        hkThreadNumber = 1;
        hkJobQueue::JobStatus status = jobQueue.getNextJob(nextJob, hkJobQueue::DO_NOT_WAIT_FOR_NEXT_JOB);
        hkThreadNumber = oldThreadNum;
        if (status == hkJobQueue::GOT_NEXT_JOB)
        {
            jobQueue.addJob(nextJobOut, hkJobQueue::PRIORITY_LOW);
            hkJobQueue::JobQueueEntry dummyJob;
            dummyJob.m_jobType = HK_JOB_TYPE_DYNAMICS;
            dummyJob.m_jobSubType = 16;
            jobQueue.finishJob(&dummyJob, hkJobQueue::FINISH_FLAG_NORMAL);
            nextJobOut = nextJob;
            return status;
        }
        {
            volatile int dummy;
            for (int i = 0; i < 4000; i++)
            {
                dummy = i;
            }
        }
        solverBuffer = hkMemSolverBufAlloc<char>(allocatedSize);
    }

    HK_MONITOR_TIMER_LIST("LtIntegrate", "StInit");
    island->m_inIntegrateJob = true;
    hkpWorldDynamicsStepInfo & stepInfo = tlStruct.m_world->m_dynamicsStepInfo;

    if (!tlStruct.m_world->m_processActionsInSingleThread)
    {
        HK_MONITOR_TIMER("StActions");
        hkArray<hkpAction *> & actions = island->m_actions;
        for (int i = 0; i < actions.getSize(); i++)
        {
            hkpAction * action = actions[i];
            if (action != HK_NULL)
            {
                hkInplaceArray<hkpEntity *, 16> entities;
                action->getEntities(entities);
                for (int e = 0; e < entities.getSize(); e++)
                {
                    entities[e]->markForWrite();
                }
                action->applyAction(stepInfo.m_stepInfo);
                for (int e = 0; e < entities.getSize(); e++)
                {
                    entities[e]->unmarkForWrite();
                }
            }
        }
    }

    hkpBuildJacobianTaskHeader * taskHeader = new hkpBuildJacobianTaskHeader();
    HK_MONITOR_TIMER("StIsland Splitting");

    hkpEntity *const * entities = island->getEntities().begin();
    unsigned int numEntities = island->getEntities().getSize();
    taskHeader->m_numAllEntities = static_cast<hkUint16>(numEntities);
    taskHeader->m_entities = const_cast<hkpEntity **>(entities);
    taskHeader->m_entitiesCapacity = static_cast<hkUint16>(island->getEntities().getCapacity());
    taskHeader->m_numUnfinishedJobsForBroadphase = 0;
    taskHeader->m_numBroadphaseJobs = 1;
    taskHeader->m_buffer = HK_NULL;
    taskHeader->m_bufferSize = 0;
    taskHeader->m_breachedHeader = HK_NULL;
    taskHeader->m_tasks.m_firstBuildJacobianTask = HK_NULL;
    taskHeader->m_accumulatorsBase = HK_NULL;

    int needSplit = 0;
    HK_MONITOR_TIMER("StSplitIslands");
    island->m_splitCheckFrameCounter++;
    hkCheckDeterminismUtil::checkMt(0xf0000098, island->m_isSparse);
    hkCheckDeterminismUtil::checkMt(0xf0000099, island->m_splitCheckRequested);
    hkCheckDeterminismUtil::checkMt(0xf000009a, island->m_splitCheckFrameCounter);
    hkCheckDeterminismUtil::checkMt(0xf000009b, tlStruct.m_world->m_wantSimulationIslands);

    if (!island->m_isSparse)
    {
        if (island->m_splitCheckRequested &&
            (island->m_splitCheckFrameCounter & 7) == 0 &&
            tlStruct.m_world->m_wantSimulationIslands)
        {
            needSplit = 1;
        }
    }
    else
    {
        int islandSize = hkpWorldOperationUtil::estimateIslandSize(island->m_entities.getSize(), island->m_numConstraints);
        hkBool allowSparse(hkpWorldOperationUtil::canIslandBeSparse(tlStruct.m_world, islandSize));
        hkCheckDeterminismUtil::checkMt(0xf000009c, islandSize);
        hkCheckDeterminismUtil::checkMt(0xf000009d, allowSparse);
        if (!allowSparse)
        {
            island->m_isSparse = false;
            if ((island->m_splitCheckFrameCounter & 3) == 0)
            {
                needSplit = 1;
            }
        }
        else
        {
            if ((island->m_splitCheckFrameCounter & 7) == 0)
            {
                needSplit = 1;
            }
        }
    }

    if (island->m_constraintInfo.m_sizeOfSchemas == 0)
    {
        HK_MONITOR_TIMER("StSingleObj");
        for (unsigned int i = 0; i < numEntities; i++)
        {
            entities[i]->markForWrite();
        }
        int result = hkRigidMotionUtilApplyForcesAndStep(
            stepInfo.m_solverInfo,
            stepInfo.m_stepInfo,
            stepInfo.m_solverInfo.m_globalAccelerationPerStep,
            island->m_entities.begin(),
            island->m_entities.getSize(),
            224);
        hkpEntityAabbUtil::entityBatchRecalcAabb(
            island->getWorld()->getCollisionInput(),
            island->m_entities.begin(),
            island->m_entities.getSize());
        for (unsigned int i = 0; i < numEntities; i++)
        {
            entities[i]->unmarkForWrite();
        }
        if (result <= 5)
        {
            taskHeader->m_numBroadphaseJobs = 0;
        }
        goto finishSingleThread;
    }

    int maxDim = hkMath::max2(island->m_numConstraints, island->getEntities().getSize());
    if (static_cast<unsigned int>(maxDim) < static_cast<unsigned int>(tlStruct.m_simulation->m_config.m_maxNumConstraintsSolvedSingleThreaded))
    {
        HK_MONITOR_TIMER("StSolver 1Cpu");
        {
            for (unsigned int i = 0; i < numEntities; i++)
            {
                entities[i]->markForWrite();
            }
            island->getMultiThreadCheck().markForRead(hkMultiThreadCheck::RECURSIVE);
            hkpConstraintQueryIn query = tlStruct.m_constraintQueryIn;
            int solveResult = hkpConstraintSolverSetup::solve(
                stepInfo.m_stepInfo,
                stepInfo.m_solverInfo,
                query,
                *island,
                solverBuffer,
                bufferSize,
                entities,
                numEntities);
            island->getMultiThreadCheck().unmarkForRead();
            for (unsigned int i = 0; i < numEntities; i++)
            {
                entities[i]->unmarkForWrite();
            }
            if (solveResult <= 5)
            {
                taskHeader->m_numBroadphaseJobs = 0;
            }
        }

    finishSingleThread:
        hkMemSolverBufFree(solverBuffer, allocatedSize);
        hkCheckDeterminismUtil::checkMt(0xf000009e, needSplit);
        if (needSplit)
        {
            hkCpuSplitSimulationIslandJobImpl(island, taskHeader->m_newSplitIslands);
        }
        HK_MONITOR_TIMER("lt");

        taskHeader->m_needsBroadphase = 1;
        new (&nextJobOut) hkpBroadPhaseJob(job, taskHeader);
        {
            hkJobQueue::JobStatus status = jobQueue.finishAddAndGetNextJob(
                HK_JOB_TYPE_DYNAMICS,
                hkJobQueue::PRIORITY_HIGH,
                nextJobOut,
                hkJobQueue::WAIT_FOR_NEXT_JOB);
#line 988
            HK_ASSERT(0xf0213445, status == hkJobQueue::GOT_NEXT_JOB);
        }
        return hkJobQueue::GOT_NEXT_JOB;
    }

    {
        HK_MONITOR_TIMER("StSetupJobs");
        hkpConstraintSolverSetup::calcBufferOffsetsForSolve(*island, solverBuffer, bufferSize, *taskHeader);
        taskHeader->m_numSolverResults = island->m_constraintInfo.m_numSolverResults;
        taskHeader->m_numSolverElemTemps = island->m_constraintInfo.m_numSolverElemTemps;
        taskHeader->m_solverResultsBase = reinterpret_cast<hkpSolverResults *>(&tlStruct.m_constraintQueryIn);
        taskHeader->m_solverTempBufferOffset = allocatedSize;
        taskHeader->m_needsBroadphase = 0;
        {
            int numBuildAccumJobs = static_cast<int>((numEntities - 1) / 128 + 1);
            taskHeader->m_numUnfinishedJobsForBroadphase = needSplit + numBuildAccumJobs;
        }
        *reinterpret_cast<hkInt8 *>(&taskHeader->m_splitIsland) = static_cast<hkInt8>(needSplit);

        {
            hkpBuildAccumulatorsJob * buildAccumJob = reinterpret_cast<hkpBuildAccumulatorsJob *>(&nextJobOut);
            buildAccumJob->m_jobSubType = hkpDynamicsJob::DYNAMICS_JOB_BUILD_ACCUMULATORS;
            buildAccumJob->m_taskHeader = taskHeader;
            buildAccumJob->m_accumulatorsOffset = static_cast<int>(reinterpret_cast<hkUlong>(entities));
            buildAccumJob->m_firstEntityIndex = 0;
            buildAccumJob->m_numEntities = static_cast<hkUint16>(numEntities);
            buildAccumJob->m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
            taskHeader->m_openJobs = (numEntities - 1) / 128 + 2;
            jobQueue.addJob(nextJobOut, hkJobQueue::PRIORITY_HIGH);
        }

        hkpBuildJacobianTaskCollection buildTasks;
        hkpSolveJacobiansTaskCollection sTasks;
        island->markAllEntitiesReadOnly();
        island->getMultiThreadCheck().markForRead(hkMultiThreadCheck::RECURSIVE);
        createBuildJacobianAndSolveJacobianTaskCollection(
            island,
            stepInfo.m_solverInfo.m_forceCoherentConstraintOrderingInSolver,
            taskHeader,
            &buildTasks,
            &sTasks);
        island->getMultiThreadCheck().unmarkForRead();
        island->unmarkAllEntitiesReadOnly();
        HK_MONITOR_TIMER("lt");

        taskHeader->m_tasks = buildTasks;
        taskHeader->m_solveTasks = sTasks;

        hkpCreateJacobianTasksJob createJacobianJob(job, taskHeader);
        hkJobQueue::JobStatus retStatus = jobQueue.finishJobAndGetNextJob(
            reinterpret_cast<hkJobQueue::JobQueueEntry *>(&createJacobianJob),
            nextJobOut,
            hkJobQueue::WAIT_FOR_NEXT_JOB);
        return retStatus;
    }
}

#pragma pop_macro("__FILE_HAVOK__")
