#pragma once
#ifndef __HKPCPUAGENTSECTORJOB_H__
#define __HKPCPUAGENTSECTORJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkpdynamics/hkpDynamicsJobs.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMtThreadStructure;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpAgentNnEntry;

class hkpDeferredConstraintOwner : public hkpConstraintOwner
{
public:
    hkpDeferredConstraintOwner();

    virtual void addConstraintToCriticalLockedIsland(hkpConstraintInstance * constraint);
    virtual void removeConstraintFromCriticalLockedIsland(hkpConstraintInstance * constraint);
    virtual void addCallbackRequest(hkpConstraintInstance * constraint, int request);

    hkPadSpu<int> m_numConstraintsChanged;
    hkPadSpu<hkpConstraintInstance *> m_lastConstraint;
    hkPadSpu<int> m_callbackRequestForAddConstraint;
    __declspec(align(16)) hkpFixedSizePhysicsCommandQueue<256> m_commandQueue;
};

/* ---------- prototypes */

void hkCpuProcessAgentHelperFunc(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output, hkpMultiThreadedSimulation * simulation);
hkJobQueue::JobStatus hkCpuAgentSectorJob(hkpMtThreadStructure & tl, hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & jobQueueEntry);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUAGENTSECTORJOB_H__

