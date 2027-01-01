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

class hkpEntity;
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

class hkpWorld : public hkReferencedObject
{
public:
    class hkpAction * addAction(class hkpAction * action);
    void removeAction(class hkpAction * action);
    void addEntityListener(class hkpEntityListener * listener);
    void removeEntityListener(class hkpEntityListener * listener);
    void addWorldPostSimulationListener(class hkpWorldPostSimulationListener * listener);
    void removeWorldPostSimulationListener(class hkpWorldPostSimulationListener * listener);
    hkpSimulationIsland const * getFixedIsland() const;
    void markForWrite();
    void unmarkForWrite();
    hkArray<hkpSimulationIsland *> const & getActiveSimulationIslands() const;
    hkArray<hkpSimulationIsland *> const & getInactiveSimulationIslands() const;
    void removeActionImmediately(class hkpAction * action);
    void lockCriticalOperations();
    void unlockAndAttemptToExecutePendingOperations();
    int areCriticalOperationsLocked() const;
    void queueOperation(hkWorldOperation::BaseOperation const & operation);
    void reenableCollisionBetweenEntityPair(hkpEntity * a, hkpEntity * b);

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
    hkpWorldOperationQueue ** m_pendingOperationQueues;
    int m_pendingOperationQueueCount;
    hkMultiThreadCheck m_multiThreadCheck;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLD_H__

