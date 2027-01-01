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

class hkKdTree;
class hkSemaphore;
class hkVector4;
class hkpBroadPhase;
class hkpCollidable;
struct hkpCollisionQueryJobHeader;
struct hkpProcessCollisionInput;
struct hkpWorldRayCastBundleCommand;
struct hkpWorldRayCastOutput;

enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED
};

struct hkpShapeRayCastCommand
{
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
    hkpWorldRayCastInput m_rayInput;
    hkpWorldRayCastOutput * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
};

struct hkpRayCastQueryJob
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

    unsigned char m_jobSubType;
    unsigned char m_jobType;
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;
    unsigned short m_size;
    short m_threadAffinity;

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

struct hkpKdTreeBuildSetupJob : public hkpKdTreeBuildDistributedJob
{
    hkpCollidable const * * m_collidables;
    void * m_projectedEntries;
    int m_numNodes;
    int m_numCollidables;
    int m_buildDistributed;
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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAYCASTQUERYJOBS_H__

