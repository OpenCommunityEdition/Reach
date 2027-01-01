#pragma once
#ifndef __HKPCPUSPLITSIMULATIONISLANDJOB_H__
#define __HKPCPUSPLITSIMULATIONISLANDJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void hkCpuSplitSimulationIslandJobImpl(hkpSimulationIsland * island, hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & newSplitIslands);
hkJobQueue::JobStatus hkCpuSplitSimulationIslandJob(hkpMtThreadStructure & tl, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & nextJobOut);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUSPLITSIMULATIONISLANDJOB_H__

