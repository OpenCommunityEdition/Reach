#pragma once
#ifndef __HKPRAYCASTQUERYJOBS_H__
#define __HKPRAYCASTQUERYJOBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

class hkKdTree;
class hkSemaphore;
class hkVector4;
class hkpBroadPhase;
class hkpWorld;
class hkpCollidable;
struct hkpCollisionQueryJobHeader;
struct hkpProcessCollisionInput;
struct hkpWorldRayCastBundleCommand;
struct hkpWorldRayCastOutput;

struct hkpShapeRayCastCommand
{
    enum
    {
        MAXIMUM_NUM_COLLIDABLES = 64,
        MAXIMUM_RESULTS_CAPACITY = 96
    };

    hkpShapeRayCastInput m_rayInput;
    hkpCollisionFilter::hkpFilterType m_filterType;
    int m_filterSize;
    hkpCollidable const * const * m_collidables;
    int m_numCollidables;
    hkpWorldRayCastOutput * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
};

struct hkpWorldRayCastCommand
{
    enum { MAXIMUM_RESULTS_CAPACITY = 32 };

    hkpWorldRayCastCommand();
    hkpWorldRayCastInput m_rayInput;
    hkpWorldRayCastOutput * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
    hkBool m_stopAfterFirstHit;
};

struct hkpWorldRayCastBundleCommand
{
    hkpWorldRayCastInput m_rayInput[4];
    union
    {
        int m_numRays;
        int m_numActiveRays;
    };
    hkBool m_stopAfterFirstHit;
    hkpWorldRayCastOutput * m_results[4];
    __declspec(align(16)) int m_numResultsOut[4];
    hkBool m_useCollector;
};

struct hkpRayCastQueryJob : public hkJob
{
    enum JobSubType
    {
        RAYCAST_QUERY_SHAPE_RAYCAST,
        RAYCAST_QUERY_WORLD_RAYCAST,
        RAYCAST_QUERY_KD_TREE_BUILD_FAST,
        RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_JOB,
        RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_SUB_JOB,
        RAYCAST_QUERY_KD_TREE_BUILD_SETUP_JOB,
        RAYCAST_QUERY_KD_TREE_BUILD_COORDINATOR_JOB,
        RAYCAST_QUERY_AUTO_RAY_BUNDLE,
        RAYCAST_QUERY_JOB_END
    };

protected:
    hkpRayCastQueryJob(JobSubType subType, hkUint16 size)
        : hkJob(HK_JOB_TYPE_RAYCAST_QUERY, subType, size, HK_JOB_SPU_TYPE_DISABLED)
        , m_semaphore(HK_NULL)
        , m_jobDoneFlag(HK_NULL)
    {
        m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
        m_jobHeader = HK_NULL;
    }

public:
    __declspec(align(16)) hkSemaphore * m_semaphore;
    hkpCollisionQueryJobHeader * m_jobHeader;
    unsigned int * m_jobDoneFlag;
    hkpProcessCollisionInput const * m_collisionInput;

    void atomicIncrementAndReleaseSemaphore() const;
};

struct hkpShapeRayCastJob
    : public hkpRayCastQueryJob
{
public:
    enum
    {
        MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK = 90
    };

    hkpShapeRayCastJob(hkpProcessCollisionInput const * input, hkpCollisionQueryJobHeader * jobHeader,
        hkpShapeRayCastCommand const * commandArray, int numCommands, hkSemaphore * semaphore,
        int numCommandsPerTask = MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK);

    void setRunsOnSpuOrPpu();
    hkJobQueue::JobPopFuncResult popJobTask(hkpShapeRayCastJob & out);

    int m_numCommandsPerTask;
    hkpShapeRayCastCommand const * m_commandArray;
    int m_numCommands;
};

struct hkpWorldRayCastJob
    : public hkpRayCastQueryJob
{
public:
    enum { MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK = 64 };

    hkpWorldRayCastJob(hkpProcessCollisionInput const * input, hkpCollisionQueryJobHeader * jobHeader,
        hkpWorldRayCastCommand const * commandArray, int numCommands, hkpBroadPhase const * broadPhase,
        hkSemaphore * semaphore, int numCommandsPerTask = 64);

    void setRunsOnSpuOrPpu();

    inline static void * operator new(unsigned int n, void * p)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.h"
#line 311
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpWorldRayCastJob));
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
        return p;
    }

    int m_numCommandsPerTask;
    hkpWorldRayCastCommand const * m_commandArray;
    int m_numCommands;
    void const * m_rayBundleThreshold;
    int m_useRayBundles;
    hkpBroadPhase const * m_broadPhase;
    hkKdTree const * m_kdTree;
    void const * m_aabbTree;
    void const * m_extraTree;

protected:
    friend class hkpRayCastQueryJobQueueUtils;
    hkJobQueue::JobPopFuncResult popJobTask(hkpWorldRayCastJob & out);
};

struct hkpKdTreeBuildDistributedJob : public hkpRayCastQueryJob
{
    hkpKdTreeBuildDistributedJob(hkpCollisionQueryJobHeader * jobHeader);

    inline static void * operator new(unsigned int n, void * p)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.h"
#line 430
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpKdTreeBuildDistributedJob));
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
        return p;
    }

    void * m_tree;
    void * m_nodes;
    void * m_primitives;
    void * m_nodeIndices;
    void * m_primIndices;
    void * m_buildContext;
    int m_numPrimitives;
    void * m_treeData;
    void * m_extraData;
};

struct hkpKdTreeBuildJobFast : public hkpRayCastQueryJob
{
    int m_numAvailableEmptyNodes;
    hkKdTreeNode * m_nodesOut;
    hkKdTreeProjectedEntry * m_projEntOut;
    int * m_numNodesOut;
    int m_numPrimitives;
    int m_maxNodeIdx;
    hkKdTreeBuildInput::WorkingSet m_buffers;
};

struct hkpKdTreeBuildDistributedSubJob : public hkpRayCastQueryJob
{
    hkpKdTreeBuildDistributedSubJob();

    hkKdTreeNode * m_nodesOut;
    hkKdTreeProjectedEntry * m_projEntOut;
    int m_currentBuffer;
    hkKdTreeBuildInput::WorkingSet m_buffers;
    int m_startPrimIdx;
    int m_endPrimIdx;
    int m_maxDepth;
    hkKdTreeProjectedEntry m_bounds;
    int * m_numNodesOut;
    int m_currentNodeIdx;
    int m_numAvailableEmptyNodes;
};

struct hkpKdTreeBuildSetupJob : public hkpKdTreeBuildDistributedJob
{
    hkpKdTreeBuildSetupJob();
    ~hkpKdTreeBuildSetupJob();

    hkpCollidable const * * m_collidables;
    void * m_projectedEntries;
    int m_numNodes;
    int m_numCollidables;
    int m_buildDistributed;
};

struct hkpKdTreeBuildCoordinatorJob : public hkpKdTreeBuildDistributedJob
{
    hkpKdTreeBuildCoordinatorJob(hkpCollisionQueryJobHeader * jobHeader, hkpWorld const * world);

    hkpCollidable const * * m_collidables;
};

struct hkpAutoRayBundleJob : public hkpRayCastQueryJob
{
    int * m_list;
    int m_listSize;
    int m_numRays;
    hkVector4 const * m_from;
    hkVector4 const * m_to;
    int m_stride;
    float m_maxDistance;
    float m_maxAngleCos;
    hkpWorldRayCastOutput * m_results;
    hkpWorldRayCastCommand const * m_commandArray;
    int m_numCommands;
    hkpWorldRayCastBundleCommand const * m_bundleCommands;
    int m_numBundleCommands;
    hkpProcessCollisionInput const * m_collisionInput;
    hkpCollisionQueryJobHeader * m_jobHeader;
    hkSemaphore * m_semaphore;
    hkpBroadPhase const * m_broadPhase;
    hkKdTree const * m_kdTree;
    void const * m_aabbTree;
    void const * m_extraTree;
};


struct hkpWorldRayCastWithAutoBundleJob : public hkpRayCastQueryJob
{
public:
    inline hkpWorldRayCastWithAutoBundleJob()
        : hkpRayCastQueryJob(RAYCAST_QUERY_AUTO_RAY_BUNDLE, sizeof(hkpWorldRayCastWithAutoBundleJob))
    {
        m_aabbTreeFp = HK_NULL;
        m_aabbTreeInt16 = HK_NULL;
    }

    int * m_rayIndices;
    int m_octantIdx;
    int m_numIndices;
    hkVector4 const * m_rayFrom;
    hkVector4 const * m_rayTo;
    int m_numRays;
    float m_angleVariance;
    float m_distanceVariance2;
    hkpWorldRayCastOutput * m_resultBuffer;

    hkpWorldRayCastCommand * m_singleCommands;
    int m_numSingleCommands;
    hkpWorldRayCastBundleCommand * m_bundledCommands;
    int m_numBundledCommands;

    hkpProcessCollisionInput const * m_collisionInput;
    hkpCollisionQueryJobHeader * m_jobHeader;
    hkSemaphore * m_semaphore;
    hkpBroadPhase const * m_broadPhase;
    void const * m_aabbTreeFp;
    void const * m_aabbTreeInt16;
    hkKdTree const * m_kdTree;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpcollide/hkpCollisionQueryJobs.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl"
#else
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl"
#endif

inline hkpShapeRayCastJob::hkpShapeRayCastJob(hkpProcessCollisionInput const * input, hkpCollisionQueryJobHeader * jobHeader,
    hkpShapeRayCastCommand const * commandArray, int numCommands, hkSemaphore * semaphore, int numCommandsPerTask)
    : hkpRayCastQueryJob(RAYCAST_QUERY_SHAPE_RAYCAST, sizeof(hkpShapeRayCastJob))
{
#line 45
    HK_ASSERT2(0xaf236153, jobHeader, "jobHeader has to be set.");
    HK_ASSERT2(0xaf3647f2, numCommands > 0, "numCommands has to be > 0.");
    HK_ASSERT2(0xaf3647e3, commandArray, "commandArray has to be set.");
#line 49
    HK_ASSERT2(0xaf236158, ((hkUlong)jobHeader & 0xf) == 0, "jobHeader has to be 16 byte aligned.");
    HK_ASSERT2(0xaf3647e9, ((hkUlong)commandArray & 0xf) == 0, "commandArray has to be 16 byte aligned.");
#line 52
    HK_ASSERT2(0xaf3647ff, numCommandsPerTask > 0 && numCommandsPerTask <= MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK, "numCommandsPerTask has to be > 0 and <= " << MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK << ".");

    for (int i = 0; i < numCommands; i++)
    {
        hkpShapeRayCastCommand const * command = &commandArray[i];
#line 60
        HK_ASSERT2(0xaf3647e4, command->m_collidables, "command[ " << i << " ]->m_collidables has to be set.");
        HK_ASSERT2(0xaf3647e5, command->m_results, "command[ " << i << " ]->m_results has to be set.");
#line 63
        HK_ASSERT2(0xaf3647e6, ((hkUlong)command->m_collidables & 0xf) == 0, "command[ " << i << " ]->m_collidables (address 0x" << command->m_collidables << " has to be 16 byte aligned.");
        HK_ASSERT2(0xaf3647e7, ((hkUlong)command->m_results & 0xf) == 0, "command[ " << i << " ]->m_results (address 0x" << command->m_results << " has to be 16 byte aligned.");
#line 66
        HK_ASSERT2(0xaf3648e0, command->m_numCollidables > 0 && command->m_numCollidables <= hkpShapeRayCastCommand::MAXIMUM_NUM_COLLIDABLES, "hkpShapeRayCastCommand::m_numCollidables has to be > 0 and <= " << hkpShapeRayCastCommand::MAXIMUM_NUM_COLLIDABLES << ".");
        HK_ASSERT2(0xaf3648e2, command->m_resultsCapacity > 0 && command->m_resultsCapacity <= hkpShapeRayCastCommand::MAXIMUM_RESULTS_CAPACITY, "hkpShapeRayCastCommand::m_resultsCapacity has to be > 0 and <= " << hkpShapeRayCastCommand::MAXIMUM_RESULTS_CAPACITY << ".");
    }

    if (numCommands > 1)
    {
#line 76
        HK_ASSERT2(0xaf253411, commandArray[0].m_results != commandArray[1].m_results, "You are not allowed to re-use the same results buffer for two different query commands.");
    }

    m_collisionInput = input;
    m_jobHeader = jobHeader;
    m_numCommandsPerTask = numCommandsPerTask;
    m_semaphore = semaphore;
    m_commandArray = commandArray;
    m_numCommands = numCommands;

    m_jobHeader->m_openJobs = ((numCommands - 1) / numCommandsPerTask) + 1;
}

#pragma pop_macro("__FILE_HAVOK__")

inline hkpKdTreeBuildDistributedJob::hkpKdTreeBuildDistributedJob(hkpCollisionQueryJobHeader * jobHeader)
    : hkpRayCastQueryJob(RAYCAST_QUERY_KD_TREE_BUILD_FAST_DISTRIBUTED_JOB, sizeof(hkpKdTreeBuildDistributedJob))
{
    m_primIndices = HK_NULL;
    m_jobHeader = jobHeader;
}

#endif // __HKPRAYCASTQUERYJOBS_H__


inline hkpWorldRayCastJob::hkpWorldRayCastJob(hkpProcessCollisionInput const * input, hkpCollisionQueryJobHeader * jobHeader,
    hkpWorldRayCastCommand const * commandArray, int numCommands, hkpBroadPhase const * broadPhase,
    hkSemaphore * semaphore, int numCommandsPerTask)
    : hkpRayCastQueryJob(RAYCAST_QUERY_WORLD_RAYCAST, sizeof(hkpWorldRayCastJob))
{
    do { if (!(jobHeader && ((hkUlong)jobHeader & 0xf) == 0)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "jobHeader && ((hkUlong)jobHeader & 0xf) == 0" << "\n"; ostr << "jobHeader has to be set and be 16 byte aligned."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf236152), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 117)) { __debugbreak(); } } } while (0);
    do { if (!((numCommands == 0) || (commandArray && ((hkUlong)commandArray & 0xf)) == 0)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "(numCommands == 0) || (commandArray && ((hkUlong)commandArray & 0xf)) == 0" << "\n"; ostr << "commandArray has to be set and 16 byte aligned."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf3647f7), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 120)) { __debugbreak(); } } } while (0);
    do { if (!(numCommandsPerTask > 0 && numCommandsPerTask <= MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "numCommandsPerTask > 0 && numCommandsPerTask <= MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK" << "\n"; ostr << "numCommandsPerTask has to be > 0 and <= " << MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK << "."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf3647fd), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 121)) { __debugbreak(); } } } while (0);

    for (int i = 0; i < numCommands; i++)
    {
        hkpWorldRayCastCommand const * command = &commandArray[i];
        do { if (!(command->m_results && ((hkUlong)command->m_results & 0xf) == 0)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "command->m_results && ((hkUlong)command->m_results & 0xf) == 0" << "\n"; ostr << "hkpWorldRayCastCommand::m_results has to be set and 16 byte aligned."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf3647fe), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 129)) { __debugbreak(); } } } while (0);
        do { if (!(command->m_resultsCapacity > 0 && command->m_resultsCapacity <= hkpWorldRayCastCommand::MAXIMUM_RESULTS_CAPACITY)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "command->m_resultsCapacity > 0 && command->m_resultsCapacity <= hkpWorldRayCastCommand::MAXIMUM_RESULTS_CAPACITY" << "\n"; ostr << "hkpWorldRayCastCommand::m_resultsCapacity has to be > 0 and <= " << hkpWorldRayCastCommand::MAXIMUM_RESULTS_CAPACITY << "."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf3638e2), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 131)) { __debugbreak(); } } } while (0);
    }

    if (numCommands > 1)
    {
        do { if (!(commandArray[0].m_results != commandArray[1].m_results)) { char buf[512]; hkErrStream ostr(buf, sizeof(buf)); ostr << "commandArray[0].m_results != commandArray[1].m_results" << "\n"; ostr << "You are not allowed to re-use the same results buffer for two different query commands."; if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xaf253412), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Multithreaded/RayCastQuery/hkpRayCastQueryJobs.inl", 140)) { __debugbreak(); } } } while (0);
    }

    m_collisionInput = input;
    m_jobHeader = jobHeader;
    m_numCommandsPerTask = numCommandsPerTask;
    m_semaphore = semaphore;
    m_commandArray = commandArray;
    m_numCommands = numCommands;
    m_broadPhase = broadPhase;
    m_jobHeader->m_openJobs = numCommands == 0 ? 1 : ((numCommands - 1) / numCommandsPerTask) + 1;
    m_kdTree = HK_NULL;
    m_aabbTree = HK_NULL;
    m_extraTree = HK_NULL;
    m_rayBundleThreshold = HK_NULL;
    m_useRayBundles = 0;
}
