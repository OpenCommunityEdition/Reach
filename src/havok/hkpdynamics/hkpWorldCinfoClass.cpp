#include "havok/hkpdynamics/hkpWorldCinfoClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const SolverTypeItems[] =
{
    { hkpWorldCinfo::SOLVER_TYPE_INVALID, "SOLVER_TYPE_INVALID" },
    { hkpWorldCinfo::SOLVER_TYPE_2ITERS_SOFT, "SOLVER_TYPE_2ITERS_SOFT" },
    { hkpWorldCinfo::SOLVER_TYPE_2ITERS_MEDIUM, "SOLVER_TYPE_2ITERS_MEDIUM" },
    { hkpWorldCinfo::SOLVER_TYPE_2ITERS_HARD, "SOLVER_TYPE_2ITERS_HARD" },
    { hkpWorldCinfo::SOLVER_TYPE_4ITERS_SOFT, "SOLVER_TYPE_4ITERS_SOFT" },
    { hkpWorldCinfo::SOLVER_TYPE_4ITERS_MEDIUM, "SOLVER_TYPE_4ITERS_MEDIUM" },
    { hkpWorldCinfo::SOLVER_TYPE_4ITERS_HARD, "SOLVER_TYPE_4ITERS_HARD" },
    { hkpWorldCinfo::SOLVER_TYPE_8ITERS_SOFT, "SOLVER_TYPE_8ITERS_SOFT" },
    { hkpWorldCinfo::SOLVER_TYPE_8ITERS_MEDIUM, "SOLVER_TYPE_8ITERS_MEDIUM" },
    { hkpWorldCinfo::SOLVER_TYPE_8ITERS_HARD, "SOLVER_TYPE_8ITERS_HARD" },
    { hkpWorldCinfo::SOLVER_TYPE_MAX_ID, "SOLVER_TYPE_MAX_ID" },
};

static hkInternalClassEnumItem const SimulationTypeItems[] =
{
    { hkpWorldCinfo::SIMULATION_TYPE_INVALID, "SIMULATION_TYPE_INVALID" },
    { hkpWorldCinfo::SIMULATION_TYPE_DISCRETE, "SIMULATION_TYPE_DISCRETE" },
    { hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS, "SIMULATION_TYPE_CONTINUOUS" },
    { hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, "SIMULATION_TYPE_MULTITHREADED" },
};

static hkInternalClassEnumItem const ContactPointGenerationItems[] =
{
    { hkpWorldCinfo::CONTACT_POINT_ACCEPT_ALWAYS, "CONTACT_POINT_ACCEPT_ALWAYS" },
    { hkpWorldCinfo::CONTACT_POINT_REJECT_DUBIOUS, "CONTACT_POINT_REJECT_DUBIOUS" },
    { hkpWorldCinfo::CONTACT_POINT_REJECT_MANY, "CONTACT_POINT_REJECT_MANY" },
};

static hkInternalClassEnumItem const BroadPhaseBorderBehaviourItems[] =
{
    { hkpWorldCinfo::BROADPHASE_BORDER_ASSERT, "BROADPHASE_BORDER_ASSERT" },
    { hkpWorldCinfo::BROADPHASE_BORDER_FIX_ENTITY, "BROADPHASE_BORDER_FIX_ENTITY" },
    { hkpWorldCinfo::BROADPHASE_BORDER_REMOVE_ENTITY, "BROADPHASE_BORDER_REMOVE_ENTITY" },
    { hkpWorldCinfo::BROADPHASE_BORDER_DO_NOTHING, "BROADPHASE_BORDER_DO_NOTHING" },
};

static hkInternalClassEnumItem const TreeUpdateTypeItems[] =
{
    { hkpWorldCinfo::REBUILD_ACTIVE, "REBUILD_ACTIVE" },
    { hkpWorldCinfo::REBUILD_ALL, "REBUILD_ALL" },
};

static hkInternalClassEnum const hkpWorldCinfoEnums[] =
{
    { "SolverType", SolverTypeItems, 11, 0, 0 },
    { "SimulationType", SimulationTypeItems, 4, 0, 0 },
    { "ContactPointGeneration", ContactPointGenerationItems, 3, 0, 0 },
    { "BroadPhaseBorderBehaviour", BroadPhaseBorderBehaviourItems, 4, 0, 0 },
    { "TreeUpdateType", TreeUpdateTypeItems, 2, 0, 0 },
};

hkClassEnum const * hkpWorldCinfoSolverTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldCinfoEnums[0]);
hkClassEnum const * hkpWorldCinfoSimulationTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldCinfoEnums[1]);
hkClassEnum const * hkpWorldCinfoContactPointGenerationEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldCinfoEnums[2]);
hkClassEnum const * hkpWorldCinfoBroadPhaseBorderBehaviourEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldCinfoEnums[3]);
hkClassEnum const * hkpWorldCinfoTreeUpdateTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldCinfoEnums[4]);

static hkInternalClassMember hkpWorldCinfoClass_Members[] =
{
    { "gravity", 0, 0, 12, 0, 0, 0, offsetof(hkpWorldCinfo, m_gravity), 0 },
    { "broadPhaseQuerySize", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_broadPhaseQuerySize), 0 },
    { "contactRestingVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_contactRestingVelocity), 0 },
    { "broadPhaseBorderBehaviour", 0, hkpWorldCinfoBroadPhaseBorderBehaviourEnum, 24, 3, 0, 0, offsetof(hkpWorldCinfo, m_broadPhaseBorderBehaviour), 0 },
    { "mtPostponeAndSortBroadPhaseBorderCallbacks", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_mtPostponeAndSortBroadPhaseBorderCallbacks), 0 },
    { "broadPhaseWorldAabb", &hkAabbClass, 0, 25, 0, 0, 0, offsetof(hkpWorldCinfo, m_broadPhaseWorldAabb), 0 },
    { "useKdTree", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_useKdTree), 0 },
    { "useMultipleTree", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_useMultipleTree), 0 },
    { "treeUpdateType", 0, hkpWorldCinfoTreeUpdateTypeEnum, 24, 3, 0, 0, offsetof(hkpWorldCinfo, m_treeUpdateType), 0 },
    { "autoUpdateKdTree", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_autoUpdateKdTree), 0 },
    { "collisionTolerance", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_collisionTolerance), 0 },
    { "collisionFilter", &hkpCollisionFilterClass, 0, 20, 25, 0, 0, offsetof(hkpWorldCinfo, m_collisionFilter), 0 },
    { "convexListFilter", &hkpConvexListFilterClass, 0, 20, 25, 0, 0, offsetof(hkpWorldCinfo, m_convexListFilter), 0 },
    { "expectedMaxLinearVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_expectedMaxLinearVelocity), 0 },
    { "sizeOfToiEventQueue", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_sizeOfToiEventQueue), 0 },
    { "expectedMinPsiDeltaTime", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_expectedMinPsiDeltaTime), 0 },
    { "memoryWatchDog", &hkWorldMemoryAvailableWatchDogClass, 0, 20, 25, 0, 0, offsetof(hkpWorldCinfo, m_memoryWatchDog), 0 },
    { "broadPhaseNumMarkers", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_broadPhaseNumMarkers), 0 },
    { "contactPointGeneration", 0, hkpWorldCinfoContactPointGenerationEnum, 24, 3, 0, 0, offsetof(hkpWorldCinfo, m_contactPointGeneration), 0 },
    { "allowToSkipConfirmedCallbacks", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_allowToSkipConfirmedCallbacks), 0 },
    { "solverTau", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_solverTau), 0 },
    { "solverDamp", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_solverDamp), 0 },
    { "solverIterations", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_solverIterations), 0 },
    { "solverMicrosteps", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_solverMicrosteps), 0 },
    { "forceCoherentConstraintOrderingInSolver", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_forceCoherentConstraintOrderingInSolver), 0 },
    { "snapCollisionToConvexEdgeThreshold", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_snapCollisionToConvexEdgeThreshold), 0 },
    { "snapCollisionToConcaveEdgeThreshold", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_snapCollisionToConcaveEdgeThreshold), 0 },
    { "enableToiWeldRejection", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_enableToiWeldRejection), 0 },
    { "enableDeprecatedWelding", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_enableDeprecatedWelding), 0 },
    { "iterativeLinearCastEarlyOutDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_iterativeLinearCastEarlyOutDistance), 0 },
    { "iterativeLinearCastMaxIterations", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_iterativeLinearCastMaxIterations), 0 },
    { "deactivationNumInactiveFramesSelectFlag0", 0, 0, 4, 0, 0, 0, offsetof(hkpWorldCinfo, m_deactivationNumInactiveFramesSelectFlag0), 0 },
    { "deactivationNumInactiveFramesSelectFlag1", 0, 0, 4, 0, 0, 0, offsetof(hkpWorldCinfo, m_deactivationNumInactiveFramesSelectFlag1), 0 },
    { "deactivationIntegrateCounter", 0, 0, 4, 0, 0, 0, offsetof(hkpWorldCinfo, m_deactivationIntegrateCounter), 0 },
    { "shouldActivateOnRigidBodyTransformChange", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_shouldActivateOnRigidBodyTransformChange), 0 },
    { "deactivationReferenceDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_deactivationReferenceDistance), 0 },
    { "toiCollisionResponseRotateNormal", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_toiCollisionResponseRotateNormal), 0 },
    { "maxSectorsPerCollideTask", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_maxSectorsPerCollideTask), 0 },
    { "processToisMultithreaded", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_processToisMultithreaded), 0 },
    { "maxEntriesPerToiCollideTask", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_maxEntriesPerToiCollideTask), 0 },
    { "maxNumToiCollisionPairsSinglethreaded", 0, 0, 7, 0, 0, 0, offsetof(hkpWorldCinfo, m_maxNumToiCollisionPairsSinglethreaded), 0 },
    { "numToisTillAllowedPenetrationSimplifiedToi", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_numToisTillAllowedPenetrationSimplifiedToi), 0 },
    { "numToisTillAllowedPenetrationToi", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_numToisTillAllowedPenetrationToi), 0 },
    { "numToisTillAllowedPenetrationToiHigher", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_numToisTillAllowedPenetrationToiHigher), 0 },
    { "numToisTillAllowedPenetrationToiForced", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_numToisTillAllowedPenetrationToiForced), 0 },
    { "enableDeactivation", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_enableDeactivation), 0 },
    { "simulationType", 0, hkpWorldCinfoSimulationTypeEnum, 24, 3, 0, 0, offsetof(hkpWorldCinfo, m_simulationType), 0 },
    { "enableSimulationIslands", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_enableSimulationIslands), 0 },
    { "minDesiredIslandSize", 0, 0, 8, 0, 0, 0, offsetof(hkpWorldCinfo, m_minDesiredIslandSize), 0 },
    { "processActionsInSingleThread", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_processActionsInSingleThread), 0 },
    { "frameMarkerPsiSnap", 0, 0, 11, 0, 0, 0, offsetof(hkpWorldCinfo, m_frameMarkerPsiSnap), 0 },
    { "fireCollisionCallbacks", 0, 0, 1, 0, 0, 0, offsetof(hkpWorldCinfo, m_fireCollisionCallbacks), 0 },
};

static hkpWorldCinfoDefaultStruct const hkpWorldCinfoDefaults =
{
    {
        offsetof(hkpWorldCinfoDefaultStruct, gravity),
        offsetof(hkpWorldCinfoDefaultStruct, broadPhaseQuerySize),
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, autoUpdateKdTree),
        offsetof(hkpWorldCinfoDefaultStruct, collisionTolerance),
        -1,
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, expectedMaxLinearVelocity),
        offsetof(hkpWorldCinfoDefaultStruct, sizeOfToiEventQueue),
        offsetof(hkpWorldCinfoDefaultStruct, expectedMinPsiDeltaTime),
        -1,
        -1,
        -1,
        -1,
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, solverDamp),
        offsetof(hkpWorldCinfoDefaultStruct, solverIterations),
        offsetof(hkpWorldCinfoDefaultStruct, solverMicrosteps),
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, snapCollisionToConvexEdgeThreshold),
        offsetof(hkpWorldCinfoDefaultStruct, snapCollisionToConcaveEdgeThreshold),
        -1,
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, iterativeLinearCastEarlyOutDistance),
        offsetof(hkpWorldCinfoDefaultStruct, iterativeLinearCastMaxIterations),
        -1,
        -1,
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, shouldActivateOnRigidBodyTransformChange),
        offsetof(hkpWorldCinfoDefaultStruct, deactivationReferenceDistance),
        offsetof(hkpWorldCinfoDefaultStruct, toiCollisionResponseRotateNormal),
        offsetof(hkpWorldCinfoDefaultStruct, maxSectorsPerCollideTask),
        offsetof(hkpWorldCinfoDefaultStruct, processToisMultithreaded),
        offsetof(hkpWorldCinfoDefaultStruct, maxEntriesPerToiCollideTask),
        offsetof(hkpWorldCinfoDefaultStruct, maxNumToiCollisionPairsSinglethreaded),
        offsetof(hkpWorldCinfoDefaultStruct, numToisTillAllowedPenetrationSimplifiedToi),
        offsetof(hkpWorldCinfoDefaultStruct, numToisTillAllowedPenetrationToi),
        offsetof(hkpWorldCinfoDefaultStruct, numToisTillAllowedPenetrationToiHigher),
        offsetof(hkpWorldCinfoDefaultStruct, numToisTillAllowedPenetrationToiForced),
        offsetof(hkpWorldCinfoDefaultStruct, enableDeactivation),
        -1,
        offsetof(hkpWorldCinfoDefaultStruct, enableSimulationIslands),
        offsetof(hkpWorldCinfoDefaultStruct, minDesiredIslandSize),
        offsetof(hkpWorldCinfoDefaultStruct, processActionsInSingleThread),
        offsetof(hkpWorldCinfoDefaultStruct, frameMarkerPsiSnap),
        -1,
    },
    { 0.0f, -9.8f, 0.0f, 0.0f }, // gravity
    1024, // broadPhaseQuerySize
    true, // autoUpdateKdTree
    0.1f, // collisionTolerance
    200.0f, // expectedMaxLinearVelocity
    250, // sizeOfToiEventQueue
    0.033333335f, // expectedMinPsiDeltaTime
    0.6f, // solverDamp
    4, // solverIterations
    1, // solverMicrosteps
    0.524f, // snapCollisionToConvexEdgeThreshold
    0.698f, // snapCollisionToConcaveEdgeThreshold
    0.01f, // iterativeLinearCastEarlyOutDistance
    20, // iterativeLinearCastMaxIterations
    true, // shouldActivateOnRigidBodyTransformChange
    0.02f, // deactivationReferenceDistance
    0.2f, // toiCollisionResponseRotateNormal
    4, // maxSectorsPerCollideTask
    true, // processToisMultithreaded
    1, // maxEntriesPerToiCollideTask
    1, // maxNumToiCollisionPairsSinglethreaded
    3.0f, // numToisTillAllowedPenetrationSimplifiedToi
    3.0f, // numToisTillAllowedPenetrationToi
    4.0f, // numToisTillAllowedPenetrationToiHigher
    20.0f, // numToisTillAllowedPenetrationToiForced
    true, // enableDeactivation
    true, // enableSimulationIslands
    64, // minDesiredIslandSize
    true, // processActionsInSingleThread
    0.0001f, // frameMarkerPsiSnap
};

hkClass const hkpWorldCinfoClass(
    "hkpWorldCinfo", &hkReferencedObjectClass, sizeof(hkpWorldCinfo), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpWorldCinfoEnums), 5,
    reinterpret_cast<hkClassMember const *>(hkpWorldCinfoClass_Members), 52,
    &hkpWorldCinfoDefaults, 0, 0, 6);

hkClass const & hkpWorldCinfo::staticClass()
{
    return hkpWorldCinfoClass;
}

void finishLoadedObjecthkpWorldCinfo(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpWorldCinfo(flag);
}

void cleanupLoadedObjecthkpWorldCinfo(void * object)
{
    static_cast<hkpWorldCinfo *>(object)->~hkpWorldCinfo();
}

void const * getVtablehkpWorldCinfo()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpWorldCinfo)];
    } storage;
    new (storage.bytes) hkpWorldCinfo(flag);
    return storage.vtable;
}

hkTypeInfo const hkpWorldCinfoTypeInfo("hkpWorldCinfo", finishLoadedObjecthkpWorldCinfo, cleanupLoadedObjecthkpWorldCinfo, getVtablehkpWorldCinfo());
