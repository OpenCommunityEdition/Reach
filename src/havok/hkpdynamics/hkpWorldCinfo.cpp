#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpdynamics/hkpWorldCinfo.h"
#include "havok/hkpdynamics/hkpDefaultWorldMemoryWatchDog.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpConvexListFilterClass.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\World\\hkpWorldCinfo.cpp"

hkpWorldCinfo::hkpWorldCinfo()
{
    m_gravity.set(0.0f, -9.8f, 0.0f, 0.0f);
    m_enableSimulationIslands = true;
    m_broadPhaseQuerySize = 1024;
    m_broadPhaseWorldAabb.m_min.set(-500.0f, -500.0f, -500.0f, 0.0f);
    m_broadPhaseWorldAabb.m_max.set(500.0f, 500.0f, 500.0f, 0.0f);
    m_collisionFilter = HK_NULL;
    m_convexListFilter = HK_NULL;
    m_broadPhaseNumMarkers = 0;
    m_sizeOfToiEventQueue = 250;

    m_solverTau = 0.6f;
    m_solverDamp = 1.0f;
    m_contactRestingVelocity = 1.0f;
    m_solverIterations = 4;
    m_solverMicrosteps = 1;
    m_forceCoherentConstraintOrderingInSolver = false;
    m_snapCollisionToConvexEdgeThreshold = 0.524f;
    m_snapCollisionToConcaveEdgeThreshold = 0.698f;
    m_enableToiWeldRejection = false;
    m_collisionTolerance = 0.1f;
    m_broadPhaseBorderBehaviour = BROADPHASE_BORDER_ASSERT;
    m_treeUpdateType = REBUILD_ACTIVE;
    m_useKdTree = false;
    m_useMultipleTree = false;
    m_autoUpdateKdTree = true;

    m_toiCollisionResponseRotateNormal = 0.2f;
    m_processToisMultithreaded = true;
    m_maxSectorsPerCollideTask = 4;
    m_maxEntriesPerToiCollideTask = 8;
    m_maxNumToiCollisionPairsSinglethreaded = 1;
    m_numToisTillAllowedPenetrationSimplifiedToi = 3.0f;
    m_numToisTillAllowedPenetrationToi = 3.0f;
    m_numToisTillAllowedPenetrationToiHigher = 4.0f;
    m_numToisTillAllowedPenetrationToiForced = 20.0f;
    m_deactivationReferenceDistance = 0.02f;
    m_expectedMaxLinearVelocity = 200.0f;
    m_expectedMinPsiDeltaTime = 1.0f / 30.0f;
    m_iterativeLinearCastEarlyOutDistance = 0.01f;
    m_enableDeprecatedWelding = false;
    m_iterativeLinearCastMaxIterations = 20;
    m_enableDeactivation = true;
    m_shouldActivateOnRigidBodyTransformChange = true;
    m_minDesiredIslandSize = 64;
    m_deactivationNumInactiveFramesSelectFlag0 = 0;
    m_deactivationNumInactiveFramesSelectFlag1 = 0;
    m_deactivationIntegrateCounter = 0;
    m_contactPointGeneration = CONTACT_POINT_REJECT_MANY;
    m_allowToSkipConfirmedCallbacks = false;
    m_simulationType = SIMULATION_TYPE_CONTINUOUS;
    m_frameMarkerPsiSnap = 0.0001f;
    m_memoryWatchDog = HK_NULL;
    m_processActionsInSingleThread = true;
    m_fireCollisionCallbacks = false;
}

void hkpWorldCinfo::setBroadPhaseWorldSize(float size)
{
    m_broadPhaseWorldAabb.m_min.setAll(-0.5f * size);
    m_broadPhaseWorldAabb.m_max.setAll(0.5f * size);
}

void hkpWorldCinfo::setupSolverInfo(SolverType type)
{
    switch (type)
    {
    case SOLVER_TYPE_2ITERS_SOFT:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 2;
        break;
    case SOLVER_TYPE_2ITERS_MEDIUM:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 2;
        break;
    case SOLVER_TYPE_2ITERS_HARD:
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        m_solverIterations = 2;
        break;
    case SOLVER_TYPE_4ITERS_SOFT:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 4;
        break;
    case SOLVER_TYPE_4ITERS_MEDIUM:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 4;
        break;
    case SOLVER_TYPE_4ITERS_HARD:
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        m_solverIterations = 4;
        break;
    case SOLVER_TYPE_8ITERS_SOFT:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 8;
        break;
    case SOLVER_TYPE_8ITERS_MEDIUM:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 8;
        break;
    case SOLVER_TYPE_8ITERS_HARD:
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        m_solverIterations = 8;
        break;
    default:
#line 128
        HK_ASSERT2(0x32ba3a5b, 0, "Unknown solver type");
        break;
    }
}

hkpWorldCinfo::hkpWorldCinfo(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_collisionFilter(flag), m_convexListFilter(flag), m_memoryWatchDog(flag)
{
    if (flag.m_finishing && m_contactRestingVelocity == 0.0f)
    {
#line 139
        HK_WARN(0xf03243ed, "m_contactRestingVelocity not set, setting it to 1.0f, so that the new collision restitution code will be disabled");
        m_contactRestingVelocity = 1.0f;
    }
}
