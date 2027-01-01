#pragma once
#ifndef __HKPCPUWORLDGETCLOSESTPOINTSJOB_H__
#define __HKPCPUWORLDGETCLOSESTPOINTSJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

hkJobQueue::JobStatus hkCpuWorldGetClosestPointsJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUWORLDGETCLOSESTPOINTSJOB_H__

