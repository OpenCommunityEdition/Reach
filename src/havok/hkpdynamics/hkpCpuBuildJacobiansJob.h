#pragma once
#ifndef __HKPCPUBUILDJACOBIANSJOB_H__
#define __HKPCPUBUILDJACOBIANSJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMtThreadStructure;

/* ---------- prototypes */

hkJobQueue::JobStatus hkCpuBuildJacobiansJob(hkpMtThreadStructure & tl, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & jobQueueEntry);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUBUILDJACOBIANSJOB_H__

