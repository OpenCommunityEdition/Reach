#pragma once
#ifndef __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__
#define __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"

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

    int m_reserved0;
    int m_reserved1;
    int m_reserved2;
    int m_reserved3;
    hkpConstraintQueryIn m_constraintQueryIn;
};

class hkpFireJacobianSetupCallback : public hkpDynamicsJob
{
};

class hkpSingleThreadedJobsOnIsland
{
public:
    static hkJobQueue::JobStatus cpuFireJacobianSetupCallbackJob(
        hkpMtThreadStructure & tlStruct,
        hkJobQueue & jobQueue,
        hkJobQueue::JobQueueEntry & nextJobOut);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__

