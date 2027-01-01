#pragma once
#ifndef __HKPCPUMOPPAABBJOB_H__
#define __HKPCPUMOPPAABBJOB_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpinternal/hkpMoppObbVirtualMachine.h"

/* ---------- constants */

/* ---------- definitions */

hkJobQueue::JobStatus hkCpuMoppAabbQueryJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry);
void hkCpuMoppAabbJobProcessCommand(hkpMoppObbVirtualMachine & machine, hkpMoppCode * code, const hkpMoppAabbCommand & command);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUMOPPAABBJOB_H__

