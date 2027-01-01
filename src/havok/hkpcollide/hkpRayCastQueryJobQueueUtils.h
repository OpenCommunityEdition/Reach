#pragma once
#ifndef __HKPRAYCASTQUERYJOBQUEUEUTILS_H__
#define __HKPRAYCASTQUERYJOBQUEUEUTILS_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkPadSpuInline.h"

/* ---------- constants */

/* ---------- definitions */

struct hkJobQueue::JobQueueEntryInput
{
    hkPadSpu<unsigned int> m_overridePriority;
    __declspec(align(16)) hkJobQueue::JobQueueEntry m_job;
};

class hkpRayCastQueryJobQueueUtils
{
public:
    static void addKdTreeJob(hkJobQueue & queue, hkJobQueue::DynamicData * data,
        hkJobQueue::JobQueueEntry const & jobIn);
    static hkJobQueue::JobPopFuncResult popRayCastQueryJob(hkJobQueue & queue, hkJobQueue::DynamicData * data,
        hkJobQueue::JobQueueEntry & jobIn, hkJobQueue::JobQueueEntry & jobOut);
    static hkJobQueue::JobCreationStatus finishRayCastQueryJob(hkJobQueue & queue, hkJobQueue::DynamicData * data,
        hkJobQueue::JobQueueEntry const & jobIn, hkJobQueue::JobQueueEntryInput & newJobCreated);
    static void registerWithJobQueue(hkJobQueue * queue);
};

hkJobQueue::JobStatus hkCpuShapeRayCastJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuWorldRayCastJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuKdTreeBuildJobFast(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuKdTreeBuildFastDistributedJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuKdTreeBuildFastDistributedSubJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuKdTreeBuildSetupJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuKdTreeBuildCoordinatorJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuAutoRayBundleJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut);

/* ---------- prototypes */

struct hkpKdTreeBuildDistributedJob;
void hkInitKdTreeBuildJob(hkpKdTreeBuildDistributedJob const & from, hkpKdTreeBuildDistributedJob & to);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAYCASTQUERYJOBQUEUEUTILS_H__

