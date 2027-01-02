#pragma once
#ifndef __HKJOBQUEUE_H__
#define __HKJOBQUEUE_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkQueue.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkWin32Semaphore.h"

/* ---------- constants */

#define HK_INVALID_JOB 0xff
#define HK_BROAD_PHASE_THREAD_AFFINITY 1
#define HK_THREAD_LOCAL_GET(x) x

#define CUSTOM_JOB_TYPE_MAX 2
#define MAX_NUM_THREAD_TYPES 4
#define MAX_NUM_CPU_THREADS 6
#define MAX_NUM_QUEUES (MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX)

/* ---------- definitions */

extern __declspec(thread) int hkThreadNumber;

typedef hkUint8 hkJobSubType;
typedef hkSemaphore hkSemaphoreBusyWait;

#include "havok/hkbase/hkBaseTypes.h"

enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS = 0,
    HK_JOB_TYPE_COLLIDE = 1,
    HK_JOB_TYPE_COLLISION_QUERY = 2,
    HK_JOB_TYPE_RAYCAST_QUERY = 3,
    HK_JOB_TYPE_ANIMATION = 4,
    HK_JOB_TYPE_BEHAVIOR = 5,
    HK_JOB_TYPE_CLOTH = 6,
    HK_JOB_TYPE_PATHFINDING = 7,
    HK_JOB_TYPE_UNIT_TEST = 8,
    HK_JOB_TYPE_CHARACTER_PROXY = 9,
    HK_JOB_TYPE_HAVOK_MAX = 10,
    HK_JOB_TYPE_USER_0 = HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_MAX = 11,
    HK_JOB_TYPE_ALL = 11
};

enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED
};

struct hkJob
{
    inline hkJob() {}
    hkJob(hkJobType type, unsigned int subType, unsigned short size, hkJobSpuType spuType = HK_JOB_SPU_TYPE_DISABLED)
        : m_jobSubType(static_cast<unsigned char>(subType))
        , m_jobType(type)
        , m_jobSpuType(spuType)
        , m_size(size)
        , m_threadAffinity(-1)
    {
        if (!(size <= 128))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x1c5baaa7, "size <= hkJobQueue::JOB_QUEUE_ENTRY_SIZE", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Thread/JobQueue/hkJobQueue.inl", 16))
            {
                __debugbreak();
            }
        }
    }

    unsigned char m_jobSubType;
    hkEnum<hkJobType, unsigned char> m_jobType;
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;
    unsigned short m_size;
    short m_threadAffinity;
};

struct hkJobQueueHwSetup
{
    hkJobQueueHwSetup();

    enum CellRules
    {
        PPU_CAN_TAKE_SPU_TASKS,
        PPU_CANNOT_TAKE_SPU_TASKS
    };

    CellRules m_cellRules;
    int m_numCpuThreads;
    hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

struct hkJobQueueCinfo
{
    hkJobQueueCinfo() { m_maxNumJobTypes = HK_JOB_TYPE_HAVOK_MAX; }
    hkJobQueueHwSetup m_jobQueueHwSetup;
    int m_maxNumJobTypes;
};

class hkJobQueue
{
public:
    typedef int QueueIndex;
    enum { JOB_QUEUE_ENTRY_SIZE = 128 };
    struct DynamicData;
    struct JobQueueEntryInput;
    __declspec(align(16)) struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[128 - sizeof(hkJob)];
    };

    struct Queue : public hkQueue<JobQueueEntry>
    {
    };

    enum WaitPolicy
    {
        WAIT_UNTIL_ALL_WORK_COMPLETE,
        WAIT_INDEFINITELY
    };

    struct DynamicData
    {
        static void * operator new(unsigned int nbytes)
        {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Thread/JobQueue/hkJobQueue.h"
#line 158
            HK_ASSERT(0x6c787b7f, nbytes == sizeof(DynamicData));
#pragma pop_macro("__FILE_HAVOK__")
            void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
            return memory;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(DynamicData));
            }
        }

        __declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
        int m_masterThreadFinishingFlags;
        WaitPolicy m_waitPolicy;
        hkBool m_outOfMemory;
        hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
        Queue m_jobQueue[MAX_NUM_QUEUES];
    };

    struct JobQueueEntryInput
    {
        hkPadSpu<unsigned int> m_overridePriority;
        __declspec(align(16)) JobQueueEntry m_job;
    };

    enum JobStatus;
    enum JobPriority
    {
        PRIORITY_HIGH = 0,
        PRIORITY_LOW = 1,
        JOB_PRIORITY_HIGH = 0,
        JOB_PRIORITY_LOW = 1
    };
    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    enum FinishJobFlag
    {
        FINISH_FLAG_NORMAL,
        FINISH_FLAG_JUST_CALL_FINISH_CALLBACK
    };

    hkJobQueue(hkJobQueueCinfo const & cinfo);
    ~hkJobQueue();

    void registerJobWithCpuThread(hkJobType jobType, hkJobSubType subType, int threadId);
    void addJobBatch(hkArrayBase<hkJob *> const & jobs, JobPriority priority);
    void updateJobQueryRules();
    void setWaitPolicy(WaitPolicy waitPolicy);
    WaitPolicy getWaitPolicy();
    int getMasterThreadFinishingFlags();
    void setMasterThreadFinishingFlags(int flags);
    void setQueueCapacityForJobType(hkJobType type, int queueCapacity);
    void setQueueCapacityForCpuCache(int queueCapacity);

    JobStatus processAllJobs();
    void addJob(JobQueueEntry & job, JobPriority priority);
    void addJob(hkJob & job, JobPriority priority);
    JobStatus getNextJob(JobQueueEntry & job, WaitStatus waitStatus = WAIT_FOR_NEXT_JOB);
    void finishJob(JobQueueEntry const * oldJob, FinishJobFlag flag = FINISH_FLAG_NORMAL);
    DynamicData * lockQueue(char * dynamicDataStorage);
    void unlockQueue(DynamicData * data);
    void addJobQueueLocked(DynamicData * data, JobQueueEntry const & job, JobPriority priority);
    JobStatus finishJobAndGetNextJob(const JobQueueEntry * oldJob, JobQueueEntry & nextJob, WaitStatus wait);
    JobStatus finishAddAndGetNextJob(hkJobType jobType, JobPriority priority, JobQueueEntry & job, WaitStatus wait);
    enum JobPopFuncResult { POP_QUEUE_ENTRY, DO_NOT_POP_QUEUE_ENTRY };
    enum JobCreationStatus { JOB_CREATED, NO_JOB_CREATED };

    typedef JobStatus (*JobFunc)(hkJobQueue &, JobQueueEntry &);
    typedef JobPopFuncResult (*PopJobFunc)(hkJobQueue &, DynamicData *, JobQueueEntry &, JobQueueEntry &);
    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue &, DynamicData *, JobQueueEntry const &, JobQueueEntryInput &);

    struct hkJobHandlerFuncs
    {
        JobFunc * m_processJobFuncs;
        int m_numProcessJobFuncs;
        PopJobFunc m_popJobFunc;
        FinishJobFunc m_finishJobFunc;

        void initProcessJobFuncs(JobFunc * processJobFuncs, int numProcessJobFuncs)
        {
            m_processJobFuncs = processJobFuncs;
            m_numProcessJobFuncs = numProcessJobFuncs;
        }
        void registerProcessJobFunc(unsigned char jobId, JobFunc func)
        {
            if (!((jobId & 0xff) < m_numProcessJobFuncs))
            {
                char buf[512];
                hkErrStream stream(buf, 512);
                stream << "(jobId & 0xff) < m_numProcessJobFuncs" << "\n";
                stream << " Job ID out of range for registerd function table";
                if (hkSingleton<hkError>::getInstance().message(
                        hkError::MESSAGE_ASSERT, 0x543e432e, buf,
                        "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Thread/JobQueue/hkJobQueue.h", 252))
                {
                    __debugbreak();
                }
            }
            m_processJobFuncs[(jobId & 0xff)] = func;
        }
    };

    void registerJobHandler(hkJobType type, hkJobHandlerFuncs funcs);

    void releaseOneWaitingThread(DynamicData * data);
    void checkQueueAndReleaseOneWaitingThread(QueueIndex queueIndex, DynamicData * data);
    void releaseWaitingThreads(DynamicData * data);
    QueueIndex findNextJob(JobQueueEntry & jobOut, DynamicData * data);
    QueueIndex getQueueIndexForJob(hkJob const & job);
    int getSemaphoreIndex(int threadNumber);
    inline JobStatus findJobInternal(QueueIndex queueIndexOfNewJob, DynamicData * data, WaitStatus waitStatus, JobQueueEntry & jobOut);

    hkCriticalSection m_criticalSection;
    DynamicData * m_data;
    PopJobFunc m_popJobFunc;
    FinishJobFunc m_finishJobFunc;

    int m_numJobTypes;
    int m_cpuCacheQueuesBegin;
    int m_cpuCustomQueuesBegin;
    int m_cpuTypesQueuesBegin;
    int m_numJobQueues;

    struct CustomJobType
    {
        hkJobType m_jobType;
        hkUint8 m_jobSubType;
        hkUint8 m_queueId;
    };
    CustomJobType m_customJobs[CUSTOM_JOB_TYPE_MAX];
    int m_numCustomJobs;

    int m_cpuSemaphoreBegin;
    int m_directMapSemaphoreEnd;
    int m_masterThreadQueue;

    hkJobQueueHwSetup m_hwSetup;
    int m_numSpuElfs;
    hkBool m_queryRulesAreUpdated;
    hkSemaphoreBusyWait * m_queueSemaphores[MAX_NUM_THREAD_TYPES];
    int m_numQueueSemaphores;
    hkInt8 m_nextQueueToGet[MAX_NUM_THREAD_TYPES][MAX_NUM_QUEUES + 2];
    hkInt8 m_cpuThreadIndexToSemaphoreIndex[MAX_NUM_CPU_THREADS];
    hkJobHandlerFuncs m_jobFuncs[HK_JOB_TYPE_MAX];

    struct CustomJobTypeSetup
    {
        hkJobType m_jobType;
        hkUint8 m_jobSubType;
        int m_threadId;
    };
    hkArray<CustomJobTypeSetup> m_customJobSetup;
};

enum hkJobQueue::JobStatus
{
    JOB_INVALID = -1,
    GOT_NEXT_JOB = 0,
    NO_JOBS_AVAILABLE = 1,
    ALL_JOBS_FINISHED = 2,
    JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF = 3
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKJOBQUEUE_H__
