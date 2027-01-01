#pragma once
#ifndef __HKPDYNAMICSJOBQUEUEUTILS_H__
#define __HKPDYNAMICSJOBQUEUEUTILS_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpImpulseLimitBreachedHeader
{
    int m_numBreached;
    hkpImpulseLimitBreachedHeader * m_next;
    int m_pad0;
    int m_pad1;

    struct hkpImpulseLimitBreachedElem & getElem(int index);
};

class hkpJobQueueUtils
{
public:
    static hkJobQueue::JobPopFuncResult popDynamicsJob(hkJobQueue & jobQueue, hkJobQueue::DynamicData * jobQueueData,
        hkJobQueue::JobQueueEntry & jobIn, hkJobQueue::JobQueueEntry & jobOut);
    static hkJobQueue::JobCreationStatus finishDynamicsJob(hkJobQueue & jobQueue, hkJobQueue::DynamicData * jobQueueData,
        hkJobQueue::JobQueueEntry const & jobIn, hkJobQueue::JobQueueEntryInput & newJobCreated);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDYNAMICSJOBQUEUEUTILS_H__

