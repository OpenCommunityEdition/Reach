#pragma once
#ifndef __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__
#define __HKPCPUFIREJACOBIANSETUPCALLBACKJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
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
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpMtThreadStructure) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpMtThreadStructure)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Simulation/Multithreaded/hkpDynamicsJobQueueUtils.h", 32))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpMtThreadStructure));
        }
    }
    hkpMtThreadStructure() {}

    hkpWorld * m_world;
    int m_reserved1;
    int m_reserved2;
    int m_reserved3;
    hkpConstraintQueryIn m_constraintQueryIn;
    hkpProcessCollisionInput m_collisionInput;
    hkPadSpu<class hkpMultiThreadedSimulation *> m_simulation;
    hkPadSpu<struct hkpWorldDynamicsStepInfo *> m_dynamicsStepInfo;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<void *> m_scratchBuffer;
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
