#pragma once
#ifndef __HKPDYNAMICSJOBS_H__
#define __HKPDYNAMICSJOBS_H__

/* ---------- headers */

#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkpdynamics/hkpConstraintSolverSetup.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMultiThreadedSimulation;
class hkpSimulationIsland;
struct hkpMtThreadStructure;

class hkpDynamicsJob : public hkJob
{
public:
    enum JobSubType
    {
        DYNAMICS_JOB_INTEGRATE = 0,
        DYNAMICS_JOB_BUILD_ACCUMULATORS = 1,
        DYNAMICS_JOB_CREATE_JACOBIAN_TASKS = 2,
        DYNAMICS_JOB_BUILD_JACOBIANS = 4,
        DYNAMICS_JOB_SPLIT_ISLAND = 5,
        DYNAMICS_JOB_SOLVE_CONSTRAINTS = 6,
        DYNAMICS_JOB_SOLVE_APPLY_GRAVITY = 7,
        DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH = 8,
        DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES = 9,
        DYNAMICS_JOB_SOLVE_EXPORT_RESULTS = 10,
        DYNAMICS_JOB_INTEGRATE_MOTION = 11,
        DYNAMICS_JOB_BROAD_PHASE = 12,
        DYNAMICS_JOB_AGENT_SECTOR = 13,
        DYNAMICS_JOB_POST_COLLIDE = 14
    };

    __declspec(align(16)) hkUint16 m_islandIndex;
    hkpSimulationIsland * m_island;
    hkpBuildJacobianTaskHeader * m_taskHeader;
    hkpMultiThreadedSimulation * m_simulation;
};

class hkpSplitSimulationIslandJob : public hkpDynamicsJob
{
public:
    hkpSplitSimulationIslandJob(hkpDynamicsJob const & job, hkUint16 jobSize, JobSubType subType);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSplitSimulationIslandJob & out);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDYNAMICSJOBS_H__

