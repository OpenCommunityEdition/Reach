#pragma once
#ifndef __HKPWORLDCINFO_H__
#define __HKPWORLDCINFO_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkVector4.h"

class hkpCollisionFilter;
class hkpConvexListFilter;
class hkWorldMemoryAvailableWatchDog;

class hkpWorldCinfo : public hkReferencedObject
{
public:
    static hkClass const & staticClass();
    hkpWorldCinfo();
    explicit hkpWorldCinfo(hkFinishLoadedObjectFlag flag);
    virtual ~hkpWorldCinfo();

    enum SolverType
    {
        SOLVER_TYPE_INVALID = 0,
        SOLVER_TYPE_2ITERS_SOFT = 1,
        SOLVER_TYPE_2ITERS_MEDIUM = 2,
        SOLVER_TYPE_2ITERS_HARD = 3,
        SOLVER_TYPE_4ITERS_SOFT = 4,
        SOLVER_TYPE_4ITERS_MEDIUM = 5,
        SOLVER_TYPE_4ITERS_HARD = 6,
        SOLVER_TYPE_8ITERS_SOFT = 7,
        SOLVER_TYPE_8ITERS_MEDIUM = 8,
        SOLVER_TYPE_8ITERS_HARD = 9,
        SOLVER_TYPE_MAX_ID = 10,
    };

    enum SimulationType
    {
        SIMULATION_TYPE_INVALID = 0,
        SIMULATION_TYPE_DISCRETE = 1,
        SIMULATION_TYPE_CONTINUOUS = 2,
        SIMULATION_TYPE_MULTITHREADED = 3,
    };

    enum ContactPointGeneration
    {
        CONTACT_POINT_ACCEPT_ALWAYS = 0,
        CONTACT_POINT_REJECT_DUBIOUS = 1,
        CONTACT_POINT_REJECT_MANY = 2,
    };

    enum BroadPhaseBorderBehaviour
    {
        BROADPHASE_BORDER_ASSERT = 0,
        BROADPHASE_BORDER_FIX_ENTITY = 1,
        BROADPHASE_BORDER_REMOVE_ENTITY = 2,
        BROADPHASE_BORDER_DO_NOTHING = 3,
    };

    enum TreeUpdateType
    {
        REBUILD_ACTIVE = 0,
        REBUILD_ALL = 1,
    };

    hkVector4 m_gravity;
    int m_broadPhaseQuerySize;
    float m_contactRestingVelocity;
    unsigned char m_broadPhaseBorderBehaviour;
    bool m_mtPostponeAndSortBroadPhaseBorderCallbacks;
    hkVector4 m_broadPhaseWorldAabb[2];
    bool m_useKdTree;
    bool m_useMultipleTree;
    unsigned char m_treeUpdateType;
    bool m_autoUpdateKdTree;
    float m_collisionTolerance;
    hkpCollisionFilter * m_collisionFilter;
    hkpConvexListFilter * m_convexListFilter;
    float m_expectedMaxLinearVelocity;
    int m_sizeOfToiEventQueue;
    float m_expectedMinPsiDeltaTime;
    hkWorldMemoryAvailableWatchDog * m_memoryWatchDog;
    int m_broadPhaseNumMarkers;
    unsigned char m_contactPointGeneration;
    bool m_allowToSkipConfirmedCallbacks;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    bool m_forceCoherentConstraintOrderingInSolver;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    bool m_enableToiWeldRejection;
    bool m_enableDeprecatedWelding;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    unsigned char m_deactivationNumInactiveFramesSelectFlag0;
    unsigned char m_deactivationNumInactiveFramesSelectFlag1;
    unsigned char m_deactivationIntegrateCounter;
    bool m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerCollideTask;
    bool m_processToisMultithreaded;
    int m_maxEntriesPerToiCollideTask;
    int m_maxNumToiCollisionPairsSinglethreaded;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    bool m_enableDeactivation;
    unsigned char m_simulationType;
    bool m_enableSimulationIslands;
    unsigned int m_minDesiredIslandSize;
    bool m_processActionsInSingleThread;
    float m_frameMarkerPsiSnap;
    bool m_fireCollisionCallbacks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCINFO_H__

