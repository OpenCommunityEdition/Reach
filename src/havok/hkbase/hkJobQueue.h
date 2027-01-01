#pragma once
#ifndef __HKJOBQUEUE_H__
#define __HKJOBQUEUE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum hkJobType
{
    HK_JOB_TYPE_COLLISION_QUERY = 2,
    HK_JOB_TYPE_ALL = 11
};

struct hkJob
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
    unsigned short m_size;
    unsigned int m_spuType;
};

class hkJobQueue
{
public:
    struct DynamicData;
    struct JobQueueEntryInput;
    __declspec(align(16)) struct JobQueueEntry
    {
        unsigned char m_data[128];
    };

    enum JobStatus;
    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    JobStatus finishJobAndGetNextJob(const JobQueueEntry * oldJob, JobQueueEntry & nextJob, WaitStatus wait);
    JobStatus processAllJobs();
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

