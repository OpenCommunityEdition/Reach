#pragma once
#ifndef __HKPCPUSOLVECONSTRAINTSJOBS_H__
#define __HKPCPUSOLVECONSTRAINTSJOBS_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMtThreadStructure;

/* ---------- prototypes */

hkJobQueue::JobStatus hkCpuSolveConstraintsJob(hkpMtThreadStructure & threadData, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuSolveApplyGravityJob(hkpMtThreadStructure & threadData, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuSolveConstraintBatchJob(hkpMtThreadStructure & threadData, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuSolveIntegrateVelocitiesJob(hkpMtThreadStructure & threadData, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);
hkJobQueue::JobStatus hkCpuSolveExportResultsJob(hkpMtThreadStructure & threadData, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUSOLVECONSTRAINTSJOBS_H__

