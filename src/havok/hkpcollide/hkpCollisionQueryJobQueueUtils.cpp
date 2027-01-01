/* ---------- headers */

#include "havok\hkpcollide\hkpCollisionQueryJobQueueUtils.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"

#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\CollisionQuery\\hkpCollisionQueryJobQueueUtils.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkJobQueue::JobPopFuncResult hkpCollisionQueryJobQueueUtils::popCollisionJob(
    hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry & entry, hkJobQueue::JobQueueEntry & task)
{
    hkString::memCpy16NonEmpty(&task, &entry, sizeof(entry) / 16);
    hkpCollisionQueryJob & job = reinterpret_cast<hkpCollisionQueryJob &>(entry);
    switch (job.m_jobSubType)
    {
    case hkpCollisionQueryJob::PAIR_LINEAR_CAST:
    {
        hkpPairLinearCastJob & jobIn = static_cast<hkpPairLinearCastJob &>(job);
        hkpPairLinearCastJob & jobOut = reinterpret_cast<hkpPairLinearCastJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    case hkpCollisionQueryJob::WORLD_LINEAR_CAST:
    {
        hkpWorldLinearCastJob & jobIn = static_cast<hkpWorldLinearCastJob &>(job);
        hkpWorldLinearCastJob & jobOut = reinterpret_cast<hkpWorldLinearCastJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    case hkpCollisionQueryJob::MOPP_AABB:
    {
        hkpMoppAabbJob & jobIn = static_cast<hkpMoppAabbJob &>(job);
        hkpMoppAabbJob & jobOut = reinterpret_cast<hkpMoppAabbJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    case hkpCollisionQueryJob::PAIR_GET_CLOSEST_POINTS:
    {
        hkpPairGetClosestPointsJob & jobIn = static_cast<hkpPairGetClosestPointsJob &>(job);
        hkpPairGetClosestPointsJob & jobOut = reinterpret_cast<hkpPairGetClosestPointsJob &>(task);
        return jobIn.popJobTask(jobOut);
    }
    default:
        return hkJobQueue::POP_QUEUE_ENTRY;
    }
}

hkJobQueue::JobCreationStatus hkpCollisionQueryJobQueueUtils::finishCollisionJob(
    hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry const & entry, hkJobQueue::JobQueueEntryInput &)
{
    hkpCollisionQueryJob const & job = reinterpret_cast<hkpCollisionQueryJob const &>(entry);
    hkpCollisionQueryJobHeader * header = job.m_jobHeader;
    switch (job.m_jobSubType)
    {
    case hkpCollisionQueryJob::PAIR_LINEAR_CAST:
    {
        hkpPairLinearCastJob const & finished = static_cast<hkpPairLinearCastJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::WORLD_LINEAR_CAST:
    {
        hkpWorldLinearCastJob const & finished = static_cast<hkpWorldLinearCastJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::MOPP_AABB:
    {
        hkpMoppAabbJob const & finished = static_cast<hkpMoppAabbJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::PAIR_GET_CLOSEST_POINTS:
    {
        hkpPairGetClosestPointsJob const & finished = static_cast<hkpPairGetClosestPointsJob const &>(job);
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::WORLD_GET_CLOSEST_POINTS:
    {
        hkpWorldGetClosestPointsJob const & finished = static_cast<hkpWorldGetClosestPointsJob const &>(job);
        header->m_openJobs -= hkpWorldGetClosestPointsJob::MAX_NUM_TASKS - finished.m_numTasks;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::KD_TREE_AABB:
    {
        hkpCollisionQueryJob const & finished = job;
        --header->m_openJobs;
        if (header->m_openJobs == 0)
        {
            finished.atomicIncrementAndReleaseSemaphore();
        }
        break;
    }
    case hkpCollisionQueryJob::AABB_TREE_AABB:
        break;
    default:
#line 211
        HK_ASSERT2(0x1f5199b6, false, "Unknown job type in hkpCollisionQueryJobQueueUtils::finishCollisionJob");
    }
    return hkJobQueue::NO_JOB_CREATED;
}

void hkpCollisionQueryJobQueueUtils::registerWithJobQueue(hkJobQueue * queue)
{
    static hkJobQueue::JobFunc processFuncs[hkpCollisionQueryJob::NUM_JOB_TYPES];
    hkJobQueue::hkJobHandlerFuncs handler;
    handler.m_popJobFunc = popCollisionJob;
    handler.m_finishJobFunc = finishCollisionJob;
    handler.initProcessJobFuncs(processFuncs, hkpCollisionQueryJob::NUM_JOB_TYPES);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::PAIR_LINEAR_CAST, hkCpuPairLinearCastJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::WORLD_LINEAR_CAST, hkCpuWorldLinearCastJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::MOPP_AABB, hkCpuMoppAabbQueryJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::PAIR_GET_CLOSEST_POINTS, hkCpuPairGetClosestPointsJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::WORLD_GET_CLOSEST_POINTS, hkCpuWorldGetClosestPointsJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::KD_TREE_AABB, hkCpuKdTreeAabbJob);
    handler.registerProcessJobFunc(hkpCollisionQueryJob::AABB_TREE_AABB, hkCpuAabbTreeAabbJob);
    queue->registerJobHandler(HK_JOB_TYPE_COLLISION_QUERY, handler);
}

hkJobQueue::JobPopFuncResult hkpPairLinearCastJob::popJobTask(hkpPairLinearCastJob & task)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 80 };
        task.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpWorldLinearCastJob::popJobTask(hkpWorldLinearCastJob & task)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 48 };
        task.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpMoppAabbJob::popJobTask(hkpMoppAabbJob & task)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 48 };
        task.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobPopFuncResult hkpPairGetClosestPointsJob::popJobTask(hkpPairGetClosestPointsJob & task)
{
    if (m_numCommands > m_numCommandsPerTask)
    {
        enum { COMMAND_SIZE = 32 };
        task.m_numCommands = m_numCommandsPerTask;
        m_numCommands -= m_numCommandsPerTask;
        m_commandArray = hkAddByteOffsetConst(m_commandArray, m_numCommandsPerTask * COMMAND_SIZE);
        return hkJobQueue::DO_NOT_POP_QUEUE_ENTRY;
    }
    return hkJobQueue::POP_QUEUE_ENTRY;
}

void hkpCollisionQueryJob::atomicIncrementAndReleaseSemaphore() const
{
    if (m_jobDoneFlag)
    {
        hkCriticalSection::atomicExchangeAdd(m_jobDoneFlag, 1);
    }
    if (m_semaphore)
    {
        hkSemaphore::release(m_semaphore, 1);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static enum hkJobQueue::JobPopFuncResult hkpCollisionQueryJobQueueUtils::popCollisionJob(class hkJobQueue &, struct hkJobQueue::DynamicData *, struct hkJobQueue::JobQueueEntry &, struct hkJobQueue::JobQueueEntry &);
// public: static enum hkJobQueue::JobCreationStatus hkpCollisionQueryJobQueueUtils::finishCollisionJob(class hkJobQueue &, struct hkJobQueue::DynamicData *, struct hkJobQueue::JobQueueEntry const &, struct hkJobQueue::JobQueueEntryInput &);
// public: static void hkpCollisionQueryJobQueueUtils::registerWithJobQueue(class hkJobQueue *);
// protected: enum hkJobQueue::JobPopFuncResult hkpPairLinearCastJob::popJobTask(hkpPairLinearCastJob &);
// protected: enum hkJobQueue::JobPopFuncResult hkpWorldLinearCastJob::popJobTask(hkpWorldLinearCastJob &);
// protected: enum hkJobQueue::JobPopFuncResult hkpMoppAabbJob::popJobTask(hkpMoppAabbJob &);
// protected: enum hkJobQueue::JobPopFuncResult hkpPairGetClosestPointsJob::popJobTask(hkpPairGetClosestPointsJob &);
// public: void hkpCollisionQueryJob::atomicIncrementAndReleaseSemaphore(void) const;
// struct hkpPairLinearCastCommand const * hkAddByteOffsetConst<struct hkpPairLinearCastCommand>(struct hkpPairLinearCastCommand const *, long);
// struct hkpWorldLinearCastCommand const * hkAddByteOffsetConst<struct hkpWorldLinearCastCommand>(struct hkpWorldLinearCastCommand const *, long);
// struct hkpMoppAabbCommand const * hkAddByteOffsetConst<struct hkpMoppAabbCommand>(struct hkpMoppAabbCommand const *, long);
// struct hkpPairGetClosestPointsCommand const * hkAddByteOffsetConst<struct hkpPairGetClosestPointsCommand>(struct hkpPairGetClosestPointsCommand const *, long);

//public: static enum hkJobQueue::JobPopFuncResult hkpCollisionQueryJobQueueUtils::popCollisionJob(class hkJobQueue &, struct hkJobQueue::DynamicData *, struct hkJobQueue::JobQueueEntry &, struct hkJobQueue::JobQueueEntry &)
//{
//    mangled_ppc("?popCollisionJob@hkpCollisionQueryJobQueueUtils@@SA?AW4JobPopFuncResult@hkJobQueue@@AAV3@PAUDynamicData@3@AAUJobQueueEntry@3@2@Z");
//};

//public: static enum hkJobQueue::JobCreationStatus hkpCollisionQueryJobQueueUtils::finishCollisionJob(class hkJobQueue &, struct hkJobQueue::DynamicData *, struct hkJobQueue::JobQueueEntry const &, struct hkJobQueue::JobQueueEntryInput &)
//{
//    mangled_ppc("?finishCollisionJob@hkpCollisionQueryJobQueueUtils@@SA?AW4JobCreationStatus@hkJobQueue@@AAV3@PAUDynamicData@3@ABUJobQueueEntry@3@AAUJobQueueEntryInput@3@@Z");
//};

//public: static void hkpCollisionQueryJobQueueUtils::registerWithJobQueue(class hkJobQueue *)
//{
//    mangled_ppc("?registerWithJobQueue@hkpCollisionQueryJobQueueUtils@@SAXPAVhkJobQueue@@@Z");
//};

//protected: enum hkJobQueue::JobPopFuncResult hkpPairLinearCastJob::popJobTask(hkpPairLinearCastJob &)
//{
//    mangled_ppc("?popJobTask@hkpPairLinearCastJob@@IAA?AW4JobPopFuncResult@hkJobQueue@@AAU1@@Z");
//};

//protected: enum hkJobQueue::JobPopFuncResult hkpWorldLinearCastJob::popJobTask(hkpWorldLinearCastJob &)
//{
//    mangled_ppc("?popJobTask@hkpWorldLinearCastJob@@IAA?AW4JobPopFuncResult@hkJobQueue@@AAU1@@Z");
//};

//protected: enum hkJobQueue::JobPopFuncResult hkpMoppAabbJob::popJobTask(hkpMoppAabbJob &)
//{
//    mangled_ppc("?popJobTask@hkpMoppAabbJob@@IAA?AW4JobPopFuncResult@hkJobQueue@@AAU1@@Z");
//};

//protected: enum hkJobQueue::JobPopFuncResult hkpPairGetClosestPointsJob::popJobTask(hkpPairGetClosestPointsJob &)
//{
//    mangled_ppc("?popJobTask@hkpPairGetClosestPointsJob@@IAA?AW4JobPopFuncResult@hkJobQueue@@AAU1@@Z");
//};

//public: void hkpCollisionQueryJob::atomicIncrementAndReleaseSemaphore(void) const
//{
//    mangled_ppc("?atomicIncrementAndReleaseSemaphore@hkpCollisionQueryJob@@QBAXXZ");
//};

//struct hkpPairLinearCastCommand const * hkAddByteOffsetConst<struct hkpPairLinearCastCommand>(struct hkpPairLinearCastCommand const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@UhkpPairLinearCastCommand@@@@YAPBUhkpPairLinearCastCommand@@PBU0@J@Z");
//};

//struct hkpWorldLinearCastCommand const * hkAddByteOffsetConst<struct hkpWorldLinearCastCommand>(struct hkpWorldLinearCastCommand const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@UhkpWorldLinearCastCommand@@@@YAPBUhkpWorldLinearCastCommand@@PBU0@J@Z");
//};

//struct hkpMoppAabbCommand const * hkAddByteOffsetConst<struct hkpMoppAabbCommand>(struct hkpMoppAabbCommand const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@UhkpMoppAabbCommand@@@@YAPBUhkpMoppAabbCommand@@PBU0@J@Z");
//};

//struct hkpPairGetClosestPointsCommand const * hkAddByteOffsetConst<struct hkpPairGetClosestPointsCommand>(struct hkpPairGetClosestPointsCommand const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@UhkpPairGetClosestPointsCommand@@@@YAPBUhkpPairGetClosestPointsCommand@@PBU0@J@Z");
//};

