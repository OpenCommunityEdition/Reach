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
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkAabb.h"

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

    void setBroadPhaseWorldSize(float size);
    void setupSolverInfo(SolverType type);

    hkVector4 m_gravity;
    int m_broadPhaseQuerySize;
    float m_contactRestingVelocity;
    hkEnum<BroadPhaseBorderBehaviour, signed char> m_broadPhaseBorderBehaviour;
    hkBool m_mtPostponeAndSortBroadPhaseBorderCallbacks;
    hkAabb m_broadPhaseWorldAabb;
    hkBool m_useKdTree;
    hkBool m_useMultipleTree;
    hkEnum<TreeUpdateType, signed char> m_treeUpdateType;
    hkBool m_autoUpdateKdTree;
    float m_collisionTolerance;
    hkRefPtr<hkpCollisionFilter> m_collisionFilter;
    hkRefPtr<hkpConvexListFilter> m_convexListFilter;
    float m_expectedMaxLinearVelocity;
    int m_sizeOfToiEventQueue;
    float m_expectedMinPsiDeltaTime;
    hkRefPtr<hkWorldMemoryAvailableWatchDog> m_memoryWatchDog;
    int m_broadPhaseNumMarkers;
    hkEnum<ContactPointGeneration, signed char> m_contactPointGeneration;
    hkBool m_allowToSkipConfirmedCallbacks;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    hkBool m_forceCoherentConstraintOrderingInSolver;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    hkBool m_enableToiWeldRejection;
    hkBool m_enableDeprecatedWelding;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    unsigned char m_deactivationNumInactiveFramesSelectFlag0;
    unsigned char m_deactivationNumInactiveFramesSelectFlag1;
    unsigned char m_deactivationIntegrateCounter;
    hkBool m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerCollideTask;
    hkBool m_processToisMultithreaded;
    int m_maxEntriesPerToiCollideTask;
    int m_maxNumToiCollisionPairsSinglethreaded;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    hkBool m_enableDeactivation;
    hkEnum<SimulationType, signed char> m_simulationType;
    hkBool m_enableSimulationIslands;
    unsigned int m_minDesiredIslandSize;
    hkBool m_processActionsInSingleThread;
    float m_frameMarkerPsiSnap;
    hkBool m_fireCollisionCallbacks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCINFO_H__

