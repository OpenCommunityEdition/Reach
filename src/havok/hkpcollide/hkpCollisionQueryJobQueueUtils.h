#pragma once
#ifndef __HKPCOLLISIONQUERYJOBQUEUEUTILS_H__
#define __HKPCOLLISIONQUERYJOBQUEUEUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkJobQueue.h"

class hkpCollisionQueryJobQueueUtils
{
public:
    static hkJobQueue::JobPopFuncResult popCollisionJob(hkJobQueue & queue, hkJobQueue::DynamicData * data,
        hkJobQueue::JobQueueEntry & entry, hkJobQueue::JobQueueEntry & task);
    static hkJobQueue::JobCreationStatus finishCollisionJob(hkJobQueue & queue, hkJobQueue::DynamicData * data,
        hkJobQueue::JobQueueEntry const & entry, hkJobQueue::JobQueueEntryInput & next);
    static void registerWithJobQueue(hkJobQueue * queue);
};

hkJobQueue::JobStatus hkCpuPairLinearCastJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuWorldLinearCastJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuMoppAabbQueryJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuPairGetClosestPointsJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuWorldGetClosestPointsJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuKdTreeAabbJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
hkJobQueue::JobStatus hkCpuAabbTreeAabbJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONQUERYJOBQUEUEUTILS_H__

