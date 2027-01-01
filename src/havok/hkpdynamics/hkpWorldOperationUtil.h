#pragma once
#ifndef __HKPWORLDOPERATIONUTIL_H__
#define __HKPWORLDOPERATIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename T, typename Allocator> class hkArray;
struct hkContainerHeapAllocator;
class hkpEntity;
class hkpWorld;
class hkpConstraintInstance;
class hkpAction;
class hkpRigidBody;
class hkBool;
struct hkpAgentNnTrack;
enum hkpEntityActivation;
enum hkpUpdateCollisionFilterOnEntityMode;
#include "havok/hkpdynamics/hkpMotion.h"

class hkpWorldOperationUtil
{
public:
    static void splitSimulationIslands(hkpWorld * world);
    static void updateEntityBP(hkpWorld * world, hkpEntity * entity);
    static void addPhantomBP(hkpWorld * world, class hkpPhantom * phantom);
    static void removePhantomBP(hkpWorld * world, hkpPhantom * phantom);
    static void mergeIslandsIfNeeded(class hkpEntity * a, class hkpEntity * b);
    static void splitSimulationIsland(hkpWorld * world, class hkpSimulationIsland * island);
    static void splitSimulationIsland(hkpSimulationIsland * island, hkpWorld * world, hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & newSplitIslands, hkArray<hkpEntity *, hkContainerHeapAllocator> * entitiesToReadd);
    static void addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint);
    static void removeConstraintFromCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * instance);
    static void markIslandInactiveMt(hkpWorld * world, hkpSimulationIsland * island);
    enum FireCallbacks { DO_NOT_FIRE_CALLBACKS = 0, FIRE_CALLBACKS = 1 };
    static void addEntityBP(hkpWorld * world, hkpEntity * entity);
    static void addEntitySI(hkpWorld * world, hkpEntity * entity, hkpEntityActivation initialActivationState);
    static void removeEntityBP(hkpWorld * world, hkpEntity * entity);
    static void removeEntitySI(hkpWorld * world, hkpEntity * entity);
    static void removeAttachedActionsFromFixedIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *, hkContainerHeapAllocator> & actionsOut);
    static void removeAttachedActionsFromDynamicIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *, hkContainerHeapAllocator> & actionsOut);
    static void addActionsToEntitysIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *, hkContainerHeapAllocator> & actions);
    static void removeIsland(hkpWorld * world, hkpSimulationIsland * island);
    static hkpConstraintInstance * addConstraintImmediately(hkpWorld * world, hkpConstraintInstance * constraint, FireCallbacks fireCallbacks);
    static void removeConstraintImmediately(hkpWorld * world, hkpConstraintInstance * constraint, FireCallbacks fireCallbacks);
    static void mergeIslands(hkpWorld * world, hkpEntity * entityA, hkpEntity * entityB);
    static void internalMergeTwoIslands(hkpWorld * world, hkpSimulationIsland * islandA, hkpSimulationIsland * islandB);
    static void validateWorld(hkpWorld * world);
    static void setRigidBodyMotionType(hkpRigidBody * body, hkpMotion::MotionType newState, hkpEntityActivation desiredActivationState, hkpUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode);
    static void cleanupDirtyIslands(hkpWorld * world);
    static void internalActivateIsland(hkpWorld * world, hkpSimulationIsland * island, hkBool fireCallbacks);
    static void internalDeactivateIsland(hkpWorld * world, hkpSimulationIsland * island);
    static void markIslandInactive(hkpWorld * world, hkpSimulationIsland * island);
    static void markIslandActive(hkpWorld * world, hkpSimulationIsland * island);
    static void removeIslandFromDirtyList(hkpWorld * world, hkpSimulationIsland * island);
    static void putIslandOnDirtyList(hkpWorld * world, hkpSimulationIsland * island);
    static int estimateIslandSize(int numEntities, int numConstraints);
    static bool canIslandBeSparse(hkpWorld * world, int estimatedSize);
private:
    static void removeAttachedConstraints(hkpEntity * entity, hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> & constraintsOut);
    static void removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(hkpAgentNnTrack & track, hkpEntity * entity, hkpAgentNnTrack & fixedTrack, hkpMotion::MotionType newMotionType);
    static void replaceMotionObject(hkpRigidBody * body, hkpMotion::MotionType newState, hkBool isFixed, hkBool isKeyframed, hkpWorld * world);
    static void sortBigIslandToFront(hkpWorld * world, hkpSimulationIsland * island);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONUTIL_H__

