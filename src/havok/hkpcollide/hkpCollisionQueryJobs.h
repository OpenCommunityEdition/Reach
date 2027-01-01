#pragma once
#ifndef __HKPCOLLISIONQUERYJOBS_H__
#define __HKPCOLLISIONQUERYJOBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"

class hkSemaphore;
class hkpShapeCollectionFilter;
class hkpBroadPhase;
struct hkpProcessCollisionInput;
struct hkpPairLinearCastCommand;
struct hkpWorldLinearCastCommand;
struct hkpMoppAabbCommand;
struct hkpPairGetClosestPointsCommand;
struct hkpWorldGetClosestPointsCommand;

struct hkpCollisionQueryJobHeader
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

struct hkpWorldLinearCastJob
    : public hkpCollisionQueryJob
{
public:
    void setRunsOnSpuOrPpu();

    int m_numCommandsPerTask;
    hkpWorldLinearCastCommand const * m_commandArray;
    int m_numCommands;
    hkpBroadPhase const * m_broadPhase;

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

struct hkpPairGetClosestPointsJob
    : public hkpCollisionQueryJob
{
public:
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


