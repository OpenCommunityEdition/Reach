#pragma once
#ifndef __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__
#define __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpBuildJacobianTaskCollection::CallbackPair
{
    hkConstraintInternal * m_internal;
    hkpConstraintAtom const ** m_taskAtom;
};

struct hkpMtThreadStructure
{
    hkpMtThreadStructure();

    hkpWorld * m_world;
    int m_reserved1;
    int m_reserved2;
    int m_reserved3;
    hkpConstraintQueryIn m_constraintQueryIn;
    hkpProcessCollisionInput m_collisionInput;
    hkPadSpu<class hkpMultiThreadedSimulation *> m_simulation;
};

class hkpSingleThreadedJobsOnIsland
{
public:
    static hkJobQueue::JobStatus cpuFireJacobianSetupCallbackJob(
        hkpMtThreadStructure & tlStruct,
        hkJobQueue & jobQueue,
        hkJobQueue::JobQueueEntry & nextJobOut);
    static hkJobQueue::JobStatus cpuBroadPhaseJob(
        hkpMtThreadStructure & tl,
        hkJobQueue & jobQueue,
        hkJobQueue::JobQueueEntry & jobQueueEntry);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__
