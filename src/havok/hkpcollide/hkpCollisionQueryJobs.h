#pragma once
#ifndef __HKPCOLLISIONQUERYJOBS_H__
#define __HKPCOLLISIONQUERYJOBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include <float.h>

class hkSemaphore;
class hkpShapeCollectionFilter;
class hkpBroadPhase;
struct hkpProcessCollisionInput;
struct hkpPairLinearCastCommand;
struct hkpWorldLinearCastCommand;
struct hkpMoppAabbCommand;
struct hkpPairGetClosestPointsCommand;
struct hkpWorldGetClosestPointsCommand;

__declspec(align(16)) struct hkpCollisionQueryJobHeader
{
    int m_openJobs;
};

struct hkpCollisionQueryJob : public hkJob
{
    enum JobSubType
    {
        MOPP_AABB,
        PAIR_GET_CLOSEST_POINTS,
        WORLD_GET_CLOSEST_POINTS,
        PAIR_LINEAR_CAST,
        WORLD_LINEAR_CAST,
        KD_TREE_AABB,
        AABB_TREE_AABB,
        NUM_JOB_TYPES
    };

    __declspec(align(16)) hkSemaphore * m_semaphore;
    hkpCollisionQueryJobHeader * m_jobHeader;
    hkpProcessCollisionInput const * m_collisionInput;
    unsigned int * m_jobDoneFlag;

    void atomicIncrementAndReleaseSemaphore() const;

protected:
    hkpCollisionQueryJob(JobSubType subType, unsigned short size);
};

class hkpMoppPrimitiveInfo;

struct hkpMoppAabbCommand
{
    hkAabb m_aabb;
    hkpMoppPrimitiveInfo * m_results;
};

struct hkpMoppAabbJob : public hkpCollisionQueryJob
{
    hkVector4 m_codeInfo;
    unsigned char * m_code;
    int m_numCommandsPerTask;
    hkpMoppAabbCommand const * m_commandArray;
    int m_numCommands;

protected:
    friend class hkpCollisionQueryJobQueueUtils;
    hkJobQueue::JobPopFuncResult popJobTask(hkpMoppAabbJob & task);
};

class hkpCollidable;
struct hkpRootCdPoint;

struct hkpPairLinearCastCommand
{
    enum
    {
        MAXIMUM_RESULTS_CAPACITY = 16
    };

    hkpCollidable const * m_collidableA;
    hkpCollidable const * m_collidableB;
    hkVector4 m_from;
    hkVector4 m_to;
    hkpRootCdPoint * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkpRootCdPoint * m_startPointResults;
    int m_startPointResultsCapacity;
    int m_numStartPointResultsOut;
};

struct hkpPairLinearCastJob
    : public hkpCollisionQueryJob
{
public:
    enum
    {
        MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK = 128
    };

    inline hkpPairLinearCastJob(
        hkpProcessCollisionInput const * input,
        hkpCollisionQueryJobHeader * jobHeader,
        hkpPairLinearCastCommand const * commandArray,
        int numCommands,
        hkpShapeCollectionFilter const * filter,
        float tolerance,
        hkSemaphore * semaphore,
        int numCommandsPerTask = MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK);

    void setRunsOnSpuOrPpu();

    float m_tolerance;
    float m_maxExtraPenetration;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    int m_numCommandsPerTask;
    hkpPairLinearCastCommand const * m_commandArray;
    int m_numCommands;

protected:
    friend class hkpCollisionQueryJobQueueUtils;
    hkJobQueue::JobPopFuncResult popJobTask(hkpPairLinearCastJob & task);
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Query/Multithreaded/CollisionQuery/hkpCollisionQueryJobs.inl"
#else
#define __FILE_HAVOK__ "Physics/Collide/Query/Multithreaded/CollisionQuery/hkpCollisionQueryJobs.inl"
#endif

inline hkpPairLinearCastJob::hkpPairLinearCastJob(
    hkpProcessCollisionInput const * input,
    hkpCollisionQueryJobHeader * jobHeader,
    hkpPairLinearCastCommand const * commandArray,
    int numCommands,
    hkpShapeCollectionFilter const * filter,
    float tolerance,
    hkSemaphore * semaphore,
    int numCommandsPerTask)
    : hkpCollisionQueryJob(PAIR_LINEAR_CAST, sizeof(hkpPairLinearCastJob))
{
#line 70
    HK_ASSERT2(0xaf136151, jobHeader && ((hkUlong)jobHeader & 0xf) == 0, "jobHeader has to be set and be 16 byte aligned.");
    HK_ASSERT2(0xaf1647f5, numCommands > 0, "numCommands has to be > 0.");
    HK_ASSERT2(0xaf1647e0, commandArray && ((hkUlong)commandArray & 0xf) == 0, "commandArray has to be set and 16 byte aligned.");
    HK_ASSERT2(0xaf1647b4, numCommandsPerTask > 0 && numCommandsPerTask <= MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK, "numCommandsPerTask has to be > 0 and <= " << MAXIMUM_NUMBER_OF_COMMANDS_PER_TASK << ".");

    for (int i = 0; i < numCommands; ++i)
    {
        hkpPairLinearCastCommand const * command = &commandArray[i];
#line 82
        HK_ASSERT2(0xaf2647fe, command->m_results && ((hkUlong)command->m_results & 0xf) == 0, "hkpPairLinearCastCommand::m_results has to be set and 16 byte aligned.");
        HK_ASSERT2(0xaf2638e2, command->m_resultsCapacity > 0 && command->m_resultsCapacity <= hkpPairLinearCastCommand::MAXIMUM_RESULTS_CAPACITY, "hkpPairLinearCastCommand::m_resultsCapacity has to be > 0 and <= " << hkpPairLinearCastCommand::MAXIMUM_RESULTS_CAPACITY << ".");
#line 86
        HK_ASSERT2(0xaf2647fe, ( command->m_startPointResultsCapacity == 0 ) || ( ((hkUlong)command->m_startPointResults & 0xf) == 0 ), "hkpPairLinearCastCommand::m_startPointResults has to be 16 byte aligned.");
        HK_ASSERT2(0xaf2638e2, command->m_startPointResultsCapacity >= 0 && command->m_startPointResultsCapacity <= hkpPairLinearCastCommand::MAXIMUM_RESULTS_CAPACITY, "hkpPairLinearCastCommand::m_startPointResultsCapacity has to be >= 0 and <= " << hkpPairLinearCastCommand::MAXIMUM_RESULTS_CAPACITY << ".");
    }

    if (numCommands > 1)
    {
#line 96
        HK_ASSERT2(0xaf253413, commandArray[0].m_results != commandArray[1].m_results, "You are not allowed to re-use the same results buffer for two different query commands.");
    }

    m_collisionInput = input;
    m_jobHeader = jobHeader;
    m_tolerance = tolerance;
    m_numCommandsPerTask = numCommandsPerTask;
    m_semaphore = semaphore;
    m_commandArray = commandArray;
    m_numCommands = numCommands;
    m_maxExtraPenetration = FLT_EPSILON;
    m_iterativeLinearCastEarlyOutDistance = 0.01f;
    m_iterativeLinearCastMaxIterations = 10;

    m_jobHeader->m_openJobs = ((numCommands - 1) / numCommandsPerTask) + 1;
}

#pragma pop_macro("__FILE_HAVOK__")

#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"

template<class Aabb, class hkIdxType> class hkAabbTree;
namespace hkAabbTreeData
{
    struct hkAabbTreeAabb;
    struct hkAabbTreeAabb16;
}

struct hkpWorldLinearCastCommand
{
    enum
    {
        MAXIMUM_RESULTS_CAPACITY = 16
    };

    hkpLinearCastInput m_input;
    hkpCollidable const * m_collidable;
    hkpRootCdPoint * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
};

struct hkpWorldLinearCastJob
    : public hkpCollisionQueryJob
{
public:
    void setRunsOnSpuOrPpu();

    int m_numCommandsPerTask;
    hkpWorldLinearCastCommand const * m_commandArray;
    int m_numCommands;
    hkpBroadPhase const * m_broadPhase;
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> const * m_aabbTree;
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const * m_aabbTree16;
    hkKdTree const * m_kdTree;

protected:
    friend class hkpCollisionQueryJobQueueUtils;
    hkJobQueue::JobPopFuncResult popJobTask(hkpWorldLinearCastJob & task);
};

__declspec(align(16)) struct hkpPairGetClosestPointsCommand
{
    hkpCollidable const * m_collidableA;
    hkpCollidable const * m_collidableB;
    hkpRootCdPoint * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    unsigned int * m_indexIntoSharedResults;
};

struct hkpWorldGetClosestPointsCommand
{
    hkpCollidable const * m_collidable;
    hkpRootCdPoint * m_resultsOut;
    int m_resultsCapacity;
    unsigned int m_numResultsOut;
};

struct hkpPairGetClosestPointsJob
    : public hkpCollisionQueryJob
{
public:
    hkpPairGetClosestPointsJob()
        : hkpCollisionQueryJob(PAIR_GET_CLOSEST_POINTS, sizeof(hkpPairGetClosestPointsJob))
    {
    }

    void setRunsOnSpuOrPpu();

    float m_tolerance;
    int m_numCommandsPerTask;
    hkpPairGetClosestPointsCommand const * m_commandArray;
    int m_numCommands;

protected:
    friend class hkpCollisionQueryJobQueueUtils;
    hkJobQueue::JobPopFuncResult popJobTask(hkpPairGetClosestPointsJob & task);
};

class hkpWorldGetClosestPointsJob
    : public hkpCollisionQueryJob
{
public:
    void setRunsOnSpuOrPpu();

    enum { MAX_NUM_TASKS = 1000000 };
    hkpBroadPhase const * m_broadPhase;
    float m_tolerance;
    hkpPairGetClosestPointsCommand * m_pairCommands;
    int m_pairCommandsCapacity;
    hkpWorldGetClosestPointsCommand const * m_commandArray;
    int m_numCommands;
    int m_numTasks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONQUERYJOBS_H__


