#pragma once
#ifndef __HKPWORLD_H__
#define __HKPWORLD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMultiThreadCheck.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkVector4.h"

#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"

class hkdWorld;
class hkpBroadPhaseBorder;
class hkpCollisionCallbackUtil;
class hkpAction;
class hkpEntity;
class hkpConstraintInstance;
namespace hkWorldOperation { struct BaseOperation; }
class hkpSimulation;
class hkpSimulationIsland;
class hkpRigidBody;
class hkpWorldMaintenanceMgr;
class hkWorldMemoryAvailableWatchDog;
class hkpBroadPhase;
class hkpKdTreeWorldManager;
class hkpTypedBroadPhaseDispatcher;
class hkpPhantomBroadPhaseListener;
class hkpEntityEntityBroadPhaseListener;
class hkpBroadPhaseBorderListener;
struct hkpMultithreadedSimulationJobData;
struct hkpProcessCollisionInput;
class hkpCollisionFilter;
class hkpCollisionDispatcher;
class hkpConvexListFilter;
class hkpWorldOperationQueue;
struct hkpDebugInfoOnPendingOperationQueues;
class hkAabb;

#include "havok/hkpdynamics/hkpWorldCinfo.h"

class hkpPhantom;
class hkpActionListener;
class hkpEntityListener;
class hkpPhantomListener;
class hkpConstraintListener;
class hkpWorldDeletionListener;
class hkpIslandActivationListener;
class hkpWorldPostSimulationListener;
class hkpWorldPostIntegrateListener;
class hkpWorldPostCollideListener;
class hkpIslandPostIntegrateListener;
class hkpIslandPostCollideListener;
class hkpContactListener;
class hkpContactImpulseLimitBreachedListener;

struct hkpWorldDynamicsStepInfo
{
    hkStepInfo m_stepInfo;
    hkpSolverInfo m_solverInfo;
};

enum hkpEntityActivation
{
    HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE,
    HK_ENTITY_ACTIVATION_ACTIVATE
};

enum hkpUpdateCollisionFilterOnWorldMode
{
    HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK = 0,
    HK_UPDATE_FILTER_ON_WORLD_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

enum hkpUpdateCollisionFilterOnEntityMode
{
    HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK = 0,
    HK_UPDATE_FILTER_ON_ENTITY_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

enum hkpUpdateCollectionFilterMode
{
    HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS = 0,
    HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS = 1
};

class hkpPhysicsSystem;
class hkJobQueue;
class hkJobThreadPool;
class hkSemaphore;
class hkpBodyOperation;
class hkpConstraintData;
class hkpCdBodyPairCollector;
struct hkpMultithreadConfig;
struct hkpWorldRayCastOutput;
struct hkpWorldRayCastCommand;
struct hkpWorldLinearCastCommand;
struct hkpCollisionInput;
enum hkpStepResult;
namespace hkWorldOperation { class UserCallback; }

class hkpWorld : public hkReferencedObject
{
public:
    explicit hkpWorld(hkpWorldCinfo const & info, unsigned int sdkVersion = 70000);
    hkpWorld(hkFinishLoadedObjectFlag flag);
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int size, void * storage);
    static hkClass const & staticClass();
    void getWorldAsSystems(hkArray<hkpPhysicsSystem *> & systems) const;
    void addPhysicsSystem(hkpPhysicsSystem const * system);
    void updateCollisionFilterOnWorld(hkpUpdateCollisionFilterOnWorldMode mode, hkpUpdateCollectionFilterMode collectionMode);
    void updateCollisionFilterOnEntity(hkpEntity * entity, hkpUpdateCollisionFilterOnEntityMode updateMode, hkpUpdateCollectionFilterMode updateShapeCollectionFilter);
    void updateCollisionFilterOnPhantom(hkpPhantom * phantom, hkpUpdateCollectionFilterMode updateShapeCollectionFilter);
    hkpCollisionDispatcher * getCollisionDispatcher() const;
    hkpProcessCollisionInput const * getCollisionInput() const;
    inline hkpProcessCollisionInput * getCollisionInputRw();
    hkMultiThreadCheck & getMultiThreadCheck() const;

    hkpPhantom * addPhantom(hkpPhantom * phantom);
    void addPhantomBatch(hkpPhantom * const * phantomBatch, int numPhantoms);
    void removePhantom(hkpPhantom * phantom);
    void removePhantomBatch(hkpPhantom * const * phantomBatch, int numPhantoms);
    hkpEntity * addEntity(hkpEntity * entity, hkpEntityActivation activation = HK_ENTITY_ACTIVATION_ACTIVATE);
    void addEntityBatch(hkpEntity * const * entityBatch, int numEntities, hkpEntityActivation initialActivationState = HK_ENTITY_ACTIVATION_ACTIVATE);
    hkBool removeEntity(hkpEntity * entity);
    void removeEntityBatch(hkpEntity * const * entityBatch, int numEntities);
    hkpConstraintInstance * addConstraint(hkpConstraintInstance * constraint);
    hkBool removeConstraint(hkpConstraintInstance * constraint);
    void activateRegion(hkAabb const & aabb);
    void markForRead() const;
    void unmarkForRead() const;
    hkVector4 const & getGravity() const;
    void linearCast(class hkpCollidable const * collidable, struct hkpLinearCastInput const & input,
        class hkpCdPointCollector & collector, class hkpCdPointCollector * startCollector) const;
    void castRay(struct hkpWorldRayCastInput const & input, class hkpRayHitCollector & collector) const;
    float getCurrentTime() const;
    hkpBroadPhase * getBroadPhase();
    hkpBroadPhase const * getBroadPhase() const;
    hkpRigidBody const * getFixedRigidBody() const;
    class hkpAction * addAction(class hkpAction * action);
    void removeAction(class hkpAction * action);
    void addContactListener(hkpContactListener * listener);
    void removeContactListener(hkpContactListener * listener);
    void getCinfo(hkpWorldCinfo & info) const;
    void addWorldDeletionListener(hkpWorldDeletionListener * listener);
    void removeWorldDeletionListener(hkpWorldDeletionListener * listener);
    hkArray<hkpPhantom *> const & getPhantoms() const;
    int areCriticalOperationsLockedForPhantoms() const;
    hkpCollisionFilter const * getCollisionFilter() const;
    void addPhantomListener(hkpPhantomListener * listener);
    void removePhantomListener(hkpPhantomListener * listener);
    void addConstraintListener(hkpConstraintListener * listener);
    void removeConstraintListener(hkpConstraintListener * listener);
    void addActionListener(hkpActionListener * listener);
    void removeActionListener(hkpActionListener * listener);
    class hkpPhysicsSystem * getWorldAsOneSystem() const;
    void addEntityListener(class hkpEntityListener * listener);
    void removeEntityListener(class hkpEntityListener * listener);
    void addIslandActivationListener(class hkpIslandActivationListener * listener);
    void removeIslandActivationListener(class hkpIslandActivationListener * listener);
    void addWorldPostSimulationListener(class hkpWorldPostSimulationListener * listener);
    void removeWorldPostSimulationListener(class hkpWorldPostSimulationListener * listener);
    hkpRigidBody * getFixedRigidBody();
    hkpSimulationIsland const * getFixedIsland() const;
    void markForWrite();
    void unmarkForWrite();
    hkArray<hkpSimulationIsland *> const & getActiveSimulationIslands() const;
    hkArray<hkpSimulationIsland *> const & getInactiveSimulationIslands() const;
    void removeActionImmediately(class hkpAction * action);
    void lockCriticalOperations();
    void lockCriticalOperationsForPhantoms();
    void unlockCriticalOperationsForPhantoms();
    void unlockAndAttemptToExecutePendingOperations();
    int areCriticalOperationsLocked() const;
    int areCriticalOperationsLockedUnchecked() const;
    void checkDeterminism();
    void checkDeterminismOfIslandBroadPhase(hkpSimulationIsland const * island);
    void lockForIslandSplit(hkpSimulationIsland * island);
    void unlockForIslandSplit(hkpSimulationIsland * island);
    void blockExecutingPendingOperations(hkBool block);
    void allowCriticalOperations(hkBool allow);
    void unlockCriticalOperations();
    void attemptToExecutePendingOperations(bool execute = false);
    void queueOperation(hkWorldOperation::BaseOperation const & operation);
    void reenableCollisionBetweenEntityPair(hkpEntity * a, hkpEntity * b);

    void detachActionFromEntity(hkpAction * action, hkpEntity * entity);
    void attachActionToEntity(hkpAction * action, hkpEntity * entity);

    struct MemUsageInfo
    {
        int m_maxRuntimeBlockSize;
        int m_sumRuntimeBlockSizes;
        hkpSimulationIsland * m_largestIsland;
    };

    hkWorldMemoryAvailableWatchDog * getMemoryWatchDog() const;
    void getMemUsageForIntegration(MemUsageInfo & memInfo);
    void lock();
    void unlock();
    void lockReadOnly();
    void unlockReadOnly();
    virtual ~hkpWorld();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    static void operator delete(void * p);

    enum ReintegrationRecollideMode
    {
        RR_MODE_REINTEGRATE = 1,
        RR_MODE_RECOLLIDE_BROADPHASE = 2,
        RR_MODE_RECOLLIDE_NARROWPHASE = 4,
        RR_MODE_ALL = 7
    };

    enum CachedAabbUpdate
    {
        SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS,
        SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS
    };

    enum MtAccessChecking
    {
        MT_ACCESS_CHECKING_ENABLED = 0,
        MT_ACCESS_CHECKING_DISABLED = 1
    };

    static hkBool m_forceMultithreadedSimulation;

    void removeAll();
    void reintegrateAndRecollideEntities(hkpEntity ** entityBatch, int numEntities, ReintegrationRecollideMode mode);
    hkpConstraintInstance * createAndAddConstraintInstance(hkpRigidBody * bodyA, hkpRigidBody * bodyB, hkpConstraintData * constraintData);
    void removePhysicsSystem(hkpPhysicsSystem const * sys);
    void setGravity(hkVector4 const & gravity);
    void addWorldPostCollideListener(hkpWorldPostCollideListener * worldListener);
    void removeWorldPostCollideListener(hkpWorldPostCollideListener * worldListener);
    void addWorldPostIntegrateListener(hkpWorldPostIntegrateListener * worldListener);
    void removeWorldPostIntegrateListener(hkpWorldPostIntegrateListener * worldListener);
    void addIslandPostCollideListener(hkpIslandPostCollideListener * worldListener);
    void removeIslandPostCollideListener(hkpIslandPostCollideListener * worldListener);
    void addIslandPostIntegrateListener(hkpIslandPostIntegrateListener * worldListener);
    void removeIslandPostIntegrateListener(hkpIslandPostIntegrateListener * worldListener);
    void addContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener * worldListener);
    void removeContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener * worldListener);
    float getCurrentPsiTime() const;
    hkpStepResult stepDeltaTime(float physicsDeltaTime);
    hkpStepResult integrate(float physicsDeltaTime);
    hkpStepResult collide();
    hkpStepResult advanceTime();
    void setFrameTimeMarker(float frameDeltaTime);
    bool isSimulationAtMarker() const;
    bool isSimulationAtPsi() const;
    static void registerWithJobQueue(hkJobQueue * jobQueue);
    hkpStepResult stepMultithreaded(hkJobQueue * jobQueue, hkJobThreadPool * threadPool, float physicsDeltaTime);
    hkpStepResult initMtStep(hkJobQueue * jobQueue, float physicsDeltaTime);
    hkpStepResult finishMtStep(hkJobQueue * jobQueue, hkJobThreadPool * threadPool);
    void getMultithreadConfig(hkpMultithreadConfig & config);
    void setMultithreadConfig(hkpMultithreadConfig const & config, hkJobQueue * jobQueue);
    void setCompressedMeshShapeOnSpu(hkJobQueue * jobQueue, hkBool enable);
    void setMemoryWatchDog(hkWorldMemoryAvailableWatchDog * watchDog);
    void shiftBroadPhase(hkVector4 const & shiftDistance, hkVector4 & effectiveShiftDistanceOut, CachedAabbUpdate aabbUpdate);
    void setCollisionFilter(hkpCollisionFilter * filter, hkBool updateWorld, hkpUpdateCollisionFilterOnWorldMode mode, hkpUpdateCollectionFilterMode collectionMode);
    void checkAccessGetActiveSimulationIslands() const;
    void setBroadPhaseBorder(hkpBroadPhaseBorder * bpb);
    hkpBroadPhaseBorder * getBroadPhaseBorder() const;
    void castRay(hkpWorldRayCastInput const & input, hkpWorldRayCastOutput & output) const;
    void castRayMt(hkpWorldRayCastCommand * commandArray, int numCommands, hkJobQueue * jobQueue, hkJobThreadPool * threadPool, hkSemaphore * semaphore, int numCommandsPerTask) const;
    void getClosestPoints(hkpCollidable const * collA, hkpCollisionInput const & input, hkpCdPointCollector & output) const;
    void getPenetrations(hkpCollidable const * collA, hkpCollisionInput const & input, hkpCdBodyPairCollector & output) const;
    void linearCastMt(hkpWorldLinearCastCommand * commandArray, int numCommands, hkJobQueue * jobQueue, hkJobThreadPool * threadPool, hkSemaphore * semaphore, int numCommandsPerTask) const;
    void addBodyOperation(hkpRigidBody * body, hkpBodyOperation * operation, int priority, int executionState);
    hkWorldOperation::UserCallback * queueCallback(hkWorldOperation::UserCallback * callback, hkUlong userData);
    void findInitialContactPoints(hkpEntity ** entities, int numEntities);
    void findInitialContactPointsOfAllEntities();
    bool checkUnmarked();
    void markTreeDirty();
    void updateKdTree(hkJobQueue * jobQueue, hkJobThreadPool * threadPool);
    void setMultithreadedAccessChecking(MtAccessChecking accessChecking);
    MtAccessChecking getMultithreadedAccessChecking() const;
private:
    void internal_executePendingOperations();
    void internal_executePendingBodyOperations();
public:
    void lockIslandForConstraintUpdate(hkpSimulationIsland * island);
    void unlockIslandForConstraintUpdate(hkpSimulationIsland * island);

    hkpSimulation * m_simulation;
    hkVector4 m_gravity;
    hkpSimulationIsland * m_fixedIsland;
    hkpRigidBody * m_fixedRigidBody;
    hkArray<hkpSimulationIsland *> m_activeSimulationIslands;
    hkArray<hkpSimulationIsland *> m_inactiveSimulationIslands;
    hkArray<hkpSimulationIsland *> m_dirtySimulationIslands;
    hkpWorldMaintenanceMgr * m_maintenanceMgr;
    hkRefPtr<hkWorldMemoryAvailableWatchDog> m_memoryWatchDog;
    hkBool m_assertOnRunningOutOfSolverMemory;
    hkpBroadPhase * m_broadPhase;
    hkpKdTreeWorldManager * m_kdTreeManager;
    hkBool m_autoUpdateTree;
    hkpTypedBroadPhaseDispatcher * m_broadPhaseDispatcher;
    hkpPhantomBroadPhaseListener * m_phantomBroadPhaseListener;
    hkpEntityEntityBroadPhaseListener * m_entityEntityBroadPhaseListener;
    hkpBroadPhaseBorderListener * m_broadPhaseBorderListener;
    hkpMultithreadedSimulationJobData * m_multithreadedSimulationJobData;
    hkpProcessCollisionInput * m_collisionInput;
    hkpCollisionFilter * m_collisionFilter;
    hkpCollisionDispatcher * m_collisionDispatcher;
    hkpConvexListFilter * m_convexListFilter;
    hkpWorldOperationQueue * m_pendingOperations;
    int m_pendingOperationsCount;
    int m_pendingBodyOperationsCount;
    int m_criticalOperationsLockCount;
    int m_criticalOperationsLockCountForPhantoms;
    hkBool m_blockExecutingPendingOperations;
    hkBool m_criticalOperationsAllowed;
    hkpDebugInfoOnPendingOperationQueues * m_pendingOperationQueues;
    int m_pendingOperationQueueCount;
    hkMultiThreadCheck m_multiThreadCheck;
    hkBool m_processActionsInSingleThread;
    unsigned int m_minDesiredIslandSize;
    hkCriticalSection * m_modifyConstraintCriticalSection;
    int m_isLocked;
    hkCriticalSection * m_islandDirtyListCriticalSection;
    hkCriticalSection * m_propertyMasterLock;
    hkBool m_wantSimulationIslands;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    hkBool m_enableToiWeldRejection;
    hkBool m_wantDeactivation;
    hkBool m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerCollideTask;
    hkBool m_processToisMultithreaded;
    int m_maxEntriesPerToiCollideTask;
    int m_maxNumToiCollisionPairsSinglethreaded;
    hkEnum<hkpWorldCinfo::SimulationType, int> m_simulationType;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    hkBool m_compressedMeshShapeOnSpu;
    unsigned int m_lastEntityUid;
    unsigned int m_lastIslandUid;
    unsigned int m_lastConstraintUid;
    hkArray<hkpPhantom *> m_phantoms;
    hkArray<hkpActionListener *> m_actionListeners;
    hkArray<hkpEntityListener *> m_entityListeners;
    hkArray<hkpPhantomListener *> m_phantomListeners;
    hkArray<hkpConstraintListener *> m_constraintListeners;
    hkArray<hkpWorldDeletionListener *> m_worldDeletionListeners;
    hkArray<hkpIslandActivationListener *> m_islandActivationListeners;
    hkArray<hkpWorldPostSimulationListener *> m_worldPostSimulationListeners;
    hkArray<hkpWorldPostIntegrateListener *> m_worldPostIntegrateListeners;
    hkArray<hkpWorldPostCollideListener *> m_worldPostCollideListeners;
    hkArray<hkpIslandPostIntegrateListener *> m_islandPostIntegrateListeners;
    hkArray<hkpIslandPostCollideListener *> m_islandPostCollideListeners;
    hkArray<hkpContactListener *> m_contactListeners;
    hkArray<hkpContactImpulseLimitBreachedListener *> m_contactImpulseLimitBreachedListeners;
    hkpBroadPhaseBorder * m_broadPhaseBorder;
    hkpCollisionCallbackUtil * m_collisionCallbackUtil;
    hkdWorld * m_destructionWorld;
    hkpWorldDynamicsStepInfo m_dynamicsStepInfo;
    hkVector4 m_broadPhaseExtents[2];
    int m_broadPhaseNumMarkers;
    int m_sizeOfToiEventQueue;
    int m_broadPhaseQuerySize;
    int m_broadPhaseUpdateSize;
    hkEnum<hkpWorldCinfo::ContactPointGeneration, signed char> m_contactPointGeneration;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkpRigidBody const * hkpWorld::getFixedRigidBody() const
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    return m_fixedRigidBody;
}

#endif // __HKPWORLD_H__

