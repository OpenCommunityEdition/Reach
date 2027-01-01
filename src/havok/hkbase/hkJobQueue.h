#pragma once
#ifndef __HKJOBQUEUE_H__
#define __HKJOBQUEUE_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS = 0,
    HK_JOB_TYPE_COLLIDE = 1,
    HK_JOB_TYPE_COLLISION_QUERY = 2,
    HK_JOB_TYPE_RAYCAST_QUERY = 3,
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
    hkJob(hkJobType type, unsigned char subType, unsigned short size, hkJobSpuType spuType = HK_JOB_SPU_TYPE_DISABLED);

    unsigned char m_jobSubType;
    hkEnum<hkJobType, unsigned char> m_jobType;
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;
    unsigned short m_size;
    short m_threadAffinity;
};

class hkJobQueue
{
public:
    struct DynamicData;
    struct JobQueueEntryInput;
    __declspec(align(16)) struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[128 - sizeof(hkJob)];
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

    JobStatus processAllJobs();
    void addJob(JobQueueEntry & job, JobPriority priority);
    void addJob(hkJob & job, JobPriority priority);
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

        void initProcessJobFuncs(JobFunc * funcs, int count);
        void registerProcessJobFunc(unsigned char subtype, JobFunc func);
    };

    void registerJobHandler(hkJobType type, hkJobHandlerFuncs funcs);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKJOBQUEUE_H__
