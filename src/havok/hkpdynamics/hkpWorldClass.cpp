/* ---------- headers */

#include "havok/hkpdynamics/hkpWorldClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static hkInternalClassEnumItem const hkpUpdateCollisionFilterOnWorldModeItems[] =
{
    { 0, "HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK" },
    { 1, "HK_UPDATE_FILTER_ON_WORLD_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY" },
};

static hkInternalClassEnumItem const hkpUpdateCollisionFilterOnEntityModeItems[] =
{
    { 0, "HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK" },
    { 1, "HK_UPDATE_FILTER_ON_ENTITY_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY" },
};

static hkInternalClassEnumItem const hkpEntityActivationItems[] =
{
    { 0, "HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE" },
    { 1, "HK_ENTITY_ACTIVATION_DO_ACTIVATE" },
};

static hkInternalClassEnumItem const hkpUpdateCollectionFilterModeItems[] =
{
    { 0, "HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS" },
    { 1, "HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS" },
};

static hkInternalClassEnumItem const hkpStepResultItems[] =
{
    { 0, "HK_STEP_RESULT_SUCCESS" },
    { 1, "HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION" },
    { 2, "HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE" },
    { 3, "HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE" },
};

static hkInternalClassEnum const hkpWorldGlobalEnums[] =
{
    { "hkpUpdateCollisionFilterOnWorldMode", hkpUpdateCollisionFilterOnWorldModeItems, 2, 0, 0 },
    { "hkpUpdateCollisionFilterOnEntityMode", hkpUpdateCollisionFilterOnEntityModeItems, 2, 0, 0 },
    { "hkpEntityActivation", hkpEntityActivationItems, 2, 0, 0 },
    { "hkpUpdateCollectionFilterMode", hkpUpdateCollectionFilterModeItems, 2, 0, 0 },
    { "hkpStepResult", hkpStepResultItems, 4, 0, 0 },
};

static hkInternalClassEnumItem const ReintegrationRecollideModeItems[] =
{
    { 1, "RR_MODE_REINTEGRATE" },
    { 2, "RR_MODE_RECOLLIDE_BROADPHASE" },
    { 4, "RR_MODE_RECOLLIDE_NARROWPHASE" },
    { 7, "RR_MODE_ALL" },
};

static hkInternalClassEnumItem const MtAccessCheckingItems[] =
{
    { 0, "MT_ACCESS_CHECKING_ENABLED" },
    { 1, "MT_ACCESS_CHECKING_DISABLED" },
};

static hkInternalClassEnumItem const CachedAabbUpdateItems[] =
{
    { 0, "SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS" },
    { 1, "SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS" },
};

static hkInternalClassEnum const hkpWorldEnums[] =
{
    { "ReintegrationRecollideMode", ReintegrationRecollideModeItems, 4, 0, 0 },
    { "MtAccessChecking", MtAccessCheckingItems, 2, 0, 0 },
    { "CachedAabbUpdate", CachedAabbUpdateItems, 2, 0, 0 },
};

hkClassEnum const * hkpUpdateCollisionFilterOnWorldModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldGlobalEnums[0]);
hkClassEnum const * hkpUpdateCollisionFilterOnEntityModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldGlobalEnums[1]);
hkClassEnum const * hkpEntityActivationEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldGlobalEnums[2]);
hkClassEnum const * hkpUpdateCollectionFilterModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldGlobalEnums[3]);
hkClassEnum const * hkpStepResultEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldGlobalEnums[4]);
hkClassEnum const * hkpWorldReintegrationRecollideModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldEnums[0]);
hkClassEnum const * hkpWorldMtAccessCheckingEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldEnums[1]);
hkClassEnum const * hkpWorldCachedAabbUpdateEnum = reinterpret_cast<hkClassEnum const *>(&hkpWorldEnums[2]);

static hkInternalClassMember const hkpWorldClass_Members[] =
{
    { "simulation", &hkpSimulationClass, 0, 20, 25, 0, 0, offsetof(hkpWorld, m_simulation), 0 },
    { "gravity", 0, 0, 12, 0, 0, 0, offsetof(hkpWorld, m_gravity), 0 },
    { "fixedIsland", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_fixedIsland), 0 },
    { "fixedRigidBody", &hkpRigidBodyClass, 0, 20, 25, 0, 0, offsetof(hkpWorld, m_fixedRigidBody), 0 },
    { "activeSimulationIslands", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_activeSimulationIslands), 0 },
    { "inactiveSimulationIslands", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_inactiveSimulationIslands), 0 },
    { "dirtySimulationIslands", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_dirtySimulationIslands), 0 },
    { "maintenanceMgr", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_maintenanceMgr), 0 },
    { "memoryWatchDog", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_memoryWatchDog), 0 },
    { "assertOnRunningOutOfSolverMemory", 0, 0, 1, 0, 0, 1024, offsetof(hkpWorld, m_assertOnRunningOutOfSolverMemory), 0 },
    { "broadPhase", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_broadPhase), 0 },
    { "kdTreeManager", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_kdTreeManager), 0 },
    { "autoUpdateTree", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_autoUpdateTree), 0 },
    { "broadPhaseDispatcher", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_broadPhaseDispatcher), 0 },
    { "phantomBroadPhaseListener", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_phantomBroadPhaseListener), 0 },
    { "entityEntityBroadPhaseListener", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_entityEntityBroadPhaseListener), 0 },
    { "broadPhaseBorderListener", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_broadPhaseBorderListener), 0 },
    { "multithreadedSimulationJobData", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_multithreadedSimulationJobData), 0 },
    { "collisionInput", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_collisionInput), 0 },
    { "collisionFilter", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_collisionFilter), 0 },
    { "collisionDispatcher", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_collisionDispatcher), 0 },
    { "convexListFilter", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_convexListFilter), 0 },
    { "pendingOperations", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_pendingOperations), 0 },
    { "pendingOperationsCount", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_pendingOperationsCount), 0 },
    { "pendingBodyOperationsCount", 0, 0, 7, 0, 0, 1024, offsetof(hkpWorld, m_pendingBodyOperationsCount), 0 },
    { "criticalOperationsLockCount", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_criticalOperationsLockCount), 0 },
    { "criticalOperationsLockCountForPhantoms", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_criticalOperationsLockCountForPhantoms), 0 },
    { "blockExecutingPendingOperations", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_blockExecutingPendingOperations), 0 },
    { "criticalOperationsAllowed", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_criticalOperationsAllowed), 0 },
    { "pendingOperationQueues", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_pendingOperationQueues), 0 },
    { "pendingOperationQueueCount", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_pendingOperationQueueCount), 0 },
    { "multiThreadCheck", &hkMultiThreadCheckClass, 0, 25, 0, 0, 1024, offsetof(hkpWorld, m_multiThreadCheck), 0 },
    { "processActionsInSingleThread", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_processActionsInSingleThread), 0 },
    { "minDesiredIslandSize", 0, 0, 8, 0, 0, 0, offsetof(hkpWorld, m_minDesiredIslandSize), 0 },
    { "modifyConstraintCriticalSection", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_modifyConstraintCriticalSection), 0 },
    { "isLocked", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_isLocked), 0 },
    { "islandDirtyListCriticalSection", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_islandDirtyListCriticalSection), 0 },
    { "propertyMasterLock", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_propertyMasterLock), 0 },
    { "wantSimulationIslands", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_wantSimulationIslands), 0 },
    { "snapCollisionToConvexEdgeThreshold", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_snapCollisionToConvexEdgeThreshold), 0 },
    { "snapCollisionToConcaveEdgeThreshold", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_snapCollisionToConcaveEdgeThreshold), 0 },
    { "enableToiWeldRejection", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_enableToiWeldRejection), 0 },
    { "wantDeactivation", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_wantDeactivation), 0 },
    { "shouldActivateOnRigidBodyTransformChange", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_shouldActivateOnRigidBodyTransformChange), 0 },
    { "deactivationReferenceDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_deactivationReferenceDistance), 0 },
    { "toiCollisionResponseRotateNormal", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_toiCollisionResponseRotateNormal), 0 },
    { "maxSectorsPerCollideTask", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_maxSectorsPerCollideTask), 0 },
    { "processToisMultithreaded", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_processToisMultithreaded), 0 },
    { "maxEntriesPerToiCollideTask", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_maxEntriesPerToiCollideTask), 0 },
    { "maxNumToiCollisionPairsSinglethreaded", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_maxNumToiCollisionPairsSinglethreaded), 0 },
    { "simulationType", 0, 0, 24, 7, 0, 1024, offsetof(hkpWorld, m_simulationType), 0 },
    { "numToisTillAllowedPenetrationSimplifiedToi", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_numToisTillAllowedPenetrationSimplifiedToi), 0 },
    { "numToisTillAllowedPenetrationToi", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_numToisTillAllowedPenetrationToi), 0 },
    { "numToisTillAllowedPenetrationToiHigher", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_numToisTillAllowedPenetrationToiHigher), 0 },
    { "numToisTillAllowedPenetrationToiForced", 0, 0, 11, 0, 0, 0, offsetof(hkpWorld, m_numToisTillAllowedPenetrationToiForced), 0 },
    { "compressedMeshShapeOnSpu", 0, 0, 1, 0, 0, 0, offsetof(hkpWorld, m_compressedMeshShapeOnSpu), 0 },
    { "lastEntityUid", 0, 0, 8, 0, 0, 0, offsetof(hkpWorld, m_lastEntityUid), 0 },
    { "lastIslandUid", 0, 0, 8, 0, 0, 0, offsetof(hkpWorld, m_lastIslandUid), 0 },
    { "lastConstraintUid", 0, 0, 8, 0, 0, 0, offsetof(hkpWorld, m_lastConstraintUid), 0 },
    { "phantoms", &hkpPhantomClass, 0, 22, 20, 0, 0, offsetof(hkpWorld, m_phantoms), 0 },
    { "actionListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_actionListeners), 0 },
    { "entityListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_entityListeners), 0 },
    { "phantomListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_phantomListeners), 0 },
    { "constraintListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_constraintListeners), 0 },
    { "worldDeletionListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_worldDeletionListeners), 0 },
    { "islandActivationListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_islandActivationListeners), 0 },
    { "worldPostSimulationListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_worldPostSimulationListeners), 0 },
    { "worldPostIntegrateListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_worldPostIntegrateListeners), 0 },
    { "worldPostCollideListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_worldPostCollideListeners), 0 },
    { "islandPostIntegrateListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_islandPostIntegrateListeners), 0 },
    { "islandPostCollideListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_islandPostCollideListeners), 0 },
    { "contactListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_contactListeners), 0 },
    { "contactImpulseLimitBreachedListeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpWorld, m_contactImpulseLimitBreachedListeners), 0 },
    { "broadPhaseBorder", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_broadPhaseBorder), 0 },
    { "collisionCallbackUtil", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_collisionCallbackUtil), 0 },
    { "destructionWorld", 0, 0, 20, 0, 0, 1024, offsetof(hkpWorld, m_destructionWorld), 0 },
    { "broadPhaseExtents", 0, 0, 12, 0, 2, 0, offsetof(hkpWorld, m_broadPhaseExtents), 0 },
    { "broadPhaseNumMarkers", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_broadPhaseNumMarkers), 0 },
    { "sizeOfToiEventQueue", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_sizeOfToiEventQueue), 0 },
    { "broadPhaseQuerySize", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_broadPhaseQuerySize), 0 },
    { "broadPhaseUpdateSize", 0, 0, 7, 0, 0, 0, offsetof(hkpWorld, m_broadPhaseUpdateSize), 0 },
    { "contactPointGeneration", 0, 0, 24, 3, 0, 1024, offsetof(hkpWorld, m_contactPointGeneration), 0 },
};

hkClass const hkpWorldClass(
    "hkpWorld",
    &hkReferencedObjectClass,
    sizeof(hkpWorld),
    0,
    0,
    reinterpret_cast<hkClassEnum const *>(hkpWorldEnums),
    3,
    reinterpret_cast<hkClassMember const *>(hkpWorldClass_Members),
    82,
    0,
    0,
    1,
    0);

/* ---------- public code */

hkClass const & hkpWorld::staticClass()
{
    return hkpWorldClass;
}

void finishLoadedObjecthkpWorld(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpWorld(flag);
}

void cleanupLoadedObjecthkpWorld(void * object)
{
    static_cast<hkpWorld *>(object)->~hkpWorld();
}

void const * getVtablehkpWorld()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpWorld)];
    } storage;
    new (storage.bytes) hkpWorld(flag);
    return storage.vtable;
}

void * hkpWorld::operator new(unsigned int, void * storage)
{
    return storage;
}

hkTypeInfo const hkpWorldTypeInfo(
    "hkpWorld",
    finishLoadedObjecthkpWorld,
    cleanupLoadedObjecthkpWorld,
    getVtablehkpWorld());

/* ---------- private code */
