#pragma once
#ifndef __HKJOBTHREADPOOL_H__
#define __HKJOBTHREADPOOL_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkJobQueue.h"

/* ---------- constants */

/* ---------- definitions */

class hkJobThreadPool : public hkReferencedObject
{
public:
    virtual void processAllJobs(hkJobQueue * jobQueue, hkJobType jobType = HK_JOB_TYPE_ALL) = 0;
    virtual void waitForCompletion() = 0;
    virtual bool isProcessing() = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKJOBTHREADPOOL_H__
