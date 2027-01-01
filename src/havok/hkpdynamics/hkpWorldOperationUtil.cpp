/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpFixedRigidMotion.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpConstraintConstructionKit.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkAlgorithm.h"

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template<>
inline void hkDeallocateChunk<void>(void * data, int count, int memoryClass)
{
    hkMemoryRouter::getInstance().heap().blockFree(data, count);
}
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"

#include <stddef.h>

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Util\\hkpWorldOperationUtil.cpp"

/* ---------- constants */

static hkpEntityActivation const HK_ENTITY_ACTIVATION_DO_ACTIVATE = HK_ENTITY_ACTIVATION_ACTIVATE;
static hkUint16 const HK_INVALID_OBJECT_INDEX = 0xffff;

/* ---------- definitions */

/* ---------- prototypes */

template<> void hkCheckDeterminismUtil::checkMt<signed char>(int id, signed char const & value) {}

extern "C" float const hkUFloat8_intToReal[];
extern "C" bool hkRigidMotionUtilCanDeactivateFinal(hkStepInfo const & stepInfo, hkpEntity * const * entities, int numEntities, int motionOffset);

static hkpSimulationIsland * findSmallSparseActiveIsland(
    hkpWorld * world,
    hkArray<hkpSimulationIsland *> & islands,
    int newEntitiesSize,
    hkpSimulationIsland * excludeIsland);

/* ---------- globals */

/* ---------- public code */

// 0x8463fdd0
void hkpWorldOperationUtil::sortBigIslandToFront(hkpWorld * world, hkpSimulationIsland * island)
{
#line 64
    HK_ASSERT(0x3ada00c7, island->m_isInActiveIslandsArray);
    int storageIndex = island->m_storageIndex;
    if (storageIndex == 0)
    {
        return;
    }
    world->getActiveSimulationIslands();
    hkArray<hkpSimulationIsland *> & activeIslands = world->m_activeSimulationIslands;
    hkpSimulationIsland * firstIsland = activeIslands[0];
    if (island->getEntities().getSize() > firstIsland->getEntities().getSize())
    {
        island->m_storageIndex = 0;
        firstIsland->m_storageIndex = static_cast<hkUint16>(storageIndex);
        activeIslands[0] = island;
        activeIslands[storageIndex] = firstIsland;
    }
}

// 0x84035120
void hkpWorldOperationUtil::updateEntityBP(hkpWorld * world, hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 87
    HK_ASSERT(0x30d8a69d, world == entity->m_world);
    if (world->areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateEntityBP op;
        op.m_entity = entity;
        world->queueOperation(op);
        return;
    }

    hkpCollidable * collidable = entity->getCollidableRw();
    hkpShape const * shape = collidable->getShape();
    world->lockCriticalOperations();
    world->m_simulation->assertThereIsNoCollisionInformationForEntities(&entity, 1, world);

    if (shape != HK_NULL)
    {
        hkLocalArray<hkpBroadPhaseHandlePair> addPairs(world->m_broadPhaseQuerySize);
        hkLocalArray<hkpBroadPhaseHandlePair> removed(world->m_broadPhaseQuerySize);

        if (!collidable->m_boundingVolumeData.isValid())
        {
            hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
        }

#line 124
        HK_ASSERT2(0x46aefcee, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");

        hkAabbUint32 aabbUint;
        hkAabbUint32 const & bvData = reinterpret_cast<hkAabbUint32 const &>(collidable->m_boundingVolumeData);
        hkVector4Util::uncompressExpandedAabbUint32(bvData, aabbUint);

        hkpBroadPhaseHandle * h = collidable->getBroadPhaseHandle();
        world->m_broadPhase->updateAabbsUint32(&h, &aabbUint, 1, addPairs, removed);

        if (addPairs.getSize() + removed.getSize() > 0)
        {
            hkpTypedBroadPhaseDispatcher::removeDuplicates(addPairs, removed);
            world->m_broadPhaseDispatcher->removePairs(
                reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(removed.begin()),
                removed.getSize());
            world->m_broadPhaseDispatcher->addPairs(
                reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(addPairs.begin()),
                addPairs.getSize(),
                world->getCollisionFilter());
        }
    }

    world->unlockAndAttemptToExecutePendingOperations();
}

// 0x84035498
void hkpWorldOperationUtil::addEntityBP(hkpWorld * world, hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpCollidable * collidable = entity->getCollidableRw();
    hkpShape const * shape = collidable->getShape();
    if (shape != HK_NULL)
    {
        hkLocalArray<hkpBroadPhaseHandlePair> pairs(world->m_broadPhaseQuerySize);
        hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
#line 161
        HK_ASSERT2(0x1c577bfd, (((hkUlong)&entity->getCollidable()->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
        hkAabbUint32 aabb = reinterpret_cast<hkAabbUint32 const &>(entity->getCollidable()->m_boundingVolumeData);
        world->m_broadPhase->addObject(collidable->getBroadPhaseHandle(), aabb, pairs);
        if (pairs.getSize() > 0)
        {
            world->m_broadPhaseDispatcher->addPairs(
                reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(&pairs[0]),
                pairs.getSize(),
                world->getCollisionFilter());
        }
    }
}

// 0x84035710
void hkpWorldOperationUtil::addPhantomBP(hkpWorld * world, hkpPhantom * phantom)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, phantom->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkLocalArray<hkpBroadPhaseHandlePair> pairs(world->m_broadPhaseQuerySize);
    {
        hkAabb aabb;
        phantom->calcAabb(aabb);
        world->m_broadPhase->addObject(phantom->getCollidableRw()->getBroadPhaseHandle(), aabb, pairs);
        phantom->setBoundingVolumeData(aabb);
        if (pairs.getSize() != 0)
        {
            world->m_broadPhaseDispatcher->addPairs(
                reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(&pairs[0]),
                pairs.getSize(),
                world->getCollisionFilter());
        }
    }
}

// 0x84035888
void hkpWorldOperationUtil::addEntitySI(hkpWorld * world, hkpEntity * entity, hkpEntityActivation initialActivationState)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    entity->setWorld(world);
    if (entity->isFixed())
    {
        world->m_fixedIsland->internalAddEntity(entity);
        return;
    }

    hkpSimulationIsland * island;
    if (world->m_wantSimulationIslands)
    {
        bool active = (initialActivationState == HK_ENTITY_ACTIVATION_ACTIVATE);
        hkArray<hkpSimulationIsland *> & islands = active ? world->m_activeSimulationIslands : world->m_inactiveSimulationIslands;
        if (active)
        {
            hkpSimulationIsland * sparseIsland = findSmallSparseActiveIsland(world, islands, 4, HK_NULL);
            if (sparseIsland != HK_NULL)
            {
                sparseIsland->internalAddEntity(entity);
                return;
            }
        }
        else if (!world->m_wantDeactivation)
        {
#line 255
            HK_WARN(0xad000500, "Adding inactive entities while world.m_wantDeactivation == false");
        }

        island = new hkpSimulationIsland(world);
        island->m_activeMark = active;
        island->m_isInActiveIslandsArray = active;
        island->m_storageIndex = static_cast<hkUint16>(islands.getSize());
        hkCheckDeterminismUtil::checkMt(0xf00000f3, island->m_storageIndex);
        island->m_splitCheckFrameCounter = static_cast<hkUint8>(island->m_storageIndex);
        islands.pushBack(island);
    }
    else
    {
#line 272
        HK_ASSERT2(0x71c02c92, initialActivationState == HK_ENTITY_ACTIVATION_DO_ACTIVATE, "Error: Cannot add a deactivated entity when hkpWorld::m_wantSimulationIslands == false.");
        hkArray<hkpSimulationIsland *> const & activeIslands = world->getActiveSimulationIslands();
        island = activeIslands[0];
    }

    island->internalAddEntity(entity);
    island->m_splitCheckFrameCounter = static_cast<hkUint8>(entity->m_uid);
}

// 0x84035c10
static hkpSimulationIsland * findSmallSparseActiveIsland(
    hkpWorld * world,
    hkArray<hkpSimulationIsland *> & islands,
    int newEntitiesSize,
    hkpSimulationIsland * excludeIsland)
{
    if (!hkpWorldOperationUtil::canIslandBeSparse(world, newEntitiesSize))
    {
        return HK_NULL;
    }
    if (!world->m_wantSimulationIslands)
    {
        return HK_NULL;
    }
    int i = islands.getSize();
    {
        int minIndex = hkMath::max2(0, i - 20);
        while (--i >= minIndex)
        {
            hkpSimulationIsland * island = islands[i];
            if (excludeIsland == island)
            {
                continue;
            }
            int estimatedSize = hkpWorldOperationUtil::estimateIslandSize(island->m_entities.getSize(), island->m_numConstraints) + newEntitiesSize;
            if (island->m_activeMark && hkpWorldOperationUtil::canIslandBeSparse(world, estimatedSize))
            {
                island->m_isSparse = 1;
                return island;
            }
        }
    }
    return HK_NULL;
}

// 0x84035d70
void hkpWorldOperationUtil::removeEntityBP(hkpWorld * world, hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpCollidable * collidable = entity->getCollidableRw();
    if (collidable->getShape() != HK_NULL)
    {
        world->m_simulation->resetCollisionInformationForEntities(&entity, 1, world, hkpSimulation::RESET_TOI);
        hkLocalArray<hkpBroadPhaseHandlePair> pairs(world->m_broadPhaseQuerySize);
        world->m_broadPhase->removeObject(collidable->getBroadPhaseHandle(), pairs);
        if (pairs.getSize() > 0)
        {
            world->m_broadPhaseDispatcher->removePairs(
                reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(&pairs[0]),
                pairs.getSize());
        }
    }
}

// 0x84035eb0
void hkpWorldOperationUtil::removePhantomBP(hkpWorld * world, hkpPhantom * phantom)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, phantom->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkLocalArray<hkpBroadPhaseHandlePair> pairs(world->m_broadPhaseQuerySize);
    world->m_broadPhase->removeObject(phantom->getCollidableRw()->getBroadPhaseHandle(), pairs);
    if (pairs.getSize() != 0)
    {
        world->m_broadPhaseDispatcher->removePairs(
            reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(&pairs[0]),
            pairs.getSize());
    }
}

// 0x84035fa8
void hkpWorldOperationUtil::removeEntitySI(hkpWorld * world, hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    entity->setWorld(HK_NULL);
    hkpSimulationIsland * island = entity->getSimulationIsland();
    island->internalRemoveEntity(entity);
    if (!island->isFixed() && island->m_entities.getSize() == 0 && world->m_wantSimulationIslands)
    {
        removeIsland(world, island);
        delete island;
    }
}

// 0x840360d0
void hkpWorldOperationUtil::removeAttachedActionsFromFixedIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *> & actionsOut)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    for (int i = 0; i < entity->getNumActions(); ++i)
    {
        hkpAction * action = entity->getAction(i);
        if (action->getSimulationIsland() == world->m_fixedIsland)
        {
            actionsOut.pushBack(action);
            action->addReference();
            world->m_fixedIsland->removeAction(action);
            world->m_fixedIsland->m_actionListCleanupNeeded = 1;
#line 380
            HK_ASSERT2(0x5b68462e, world->m_fixedIsland->m_activeMark == world->m_fixedIsland->m_isInActiveIslandsArray, "Internal: just checking.");
            putIslandOnDirtyList(world, world->m_fixedIsland);
        }
    }
}

// 0x84036298
void hkpWorldOperationUtil::removeAttachedActionsFromDynamicIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *> & actionsOut)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    hkpSimulationIsland * island = entity->getSimulationIsland();
#line 398
    HK_ASSERT(0xf0ff0065, island);
    hkInplaceArray<hkpEntity *, 16> entities;
    for (int i = 0; i < entity->getNumActions(); ++i)
    {
        hkpAction * action = entity->getAction(i);
        action->getEntities(entities);
        hkBool onlyThisEntity(true);
        for (int j = 0; j < entities.getSize(); ++j)
        {
            hkpEntity * e = entities[j];
            if (!e->isFixed() && e != entity)
            {
                onlyThisEntity = false;
                break;
            }
        }
        if (onlyThisEntity)
        {
            actionsOut.pushBack(action);
            action->addReference();
#line 431
            HK_ASSERT(0xad000350, action->getSimulationIsland() == island);
            island->removeAction(action);
            island->m_actionListCleanupNeeded = 1;
            putIslandOnDirtyList(world, island);
        }
    }
}

// 0x840364f8
void hkpWorldOperationUtil::addActionsToEntitysIsland(hkpWorld * world, hkpEntity * entity, hkArray<hkpAction *> & actions)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    hkpSimulationIsland * entIsland = entity->getSimulationIsland();
    hkInplaceArray<hkpEntity *, 16> entities;
    for (int i = 0; i < actions.getSize(); ++i)
    {
        hkpAction * action = actions[i];
        if (entIsland != world->m_fixedIsland)
        {
            entIsland->addAction(action);
            action->removeReference();
            entities.clear();
            action->getEntities(entities);
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpEntity * e = entities[j];
                if (e != entity && !e->isFixed())
                {
                    mergeIslandsIfNeeded(entities[j], entity);
                }
            }
        }
        else
        {
            world->m_fixedIsland->addAction(action);
            action->removeReference();
        }
    }
}

// 0x840366a0
void hkpWorldOperationUtil::removeIsland(hkpWorld * world, hkpSimulationIsland * island)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (!island->m_isInActiveIslandsArray)
    {
        world->m_inactiveSimulationIslands[island->m_storageIndex] = world->m_inactiveSimulationIslands[world->m_inactiveSimulationIslands.getSize() - 1];
        world->m_inactiveSimulationIslands[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
        world->m_inactiveSimulationIslands.popBack();
    }
    else
    {
        world->getActiveSimulationIslands();
        hkArray<hkpSimulationIsland *> & activeIslands = world->m_activeSimulationIslands;
        activeIslands[island->m_storageIndex] = activeIslands.back();
        activeIslands[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
        activeIslands.popBack();
    }
    removeIslandFromDirtyList(world, island);
}

// 0x840367e8
void hkpWorldOperationUtil::addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint)
{
#line 520
    HK_ASSERT2(0xad000103, constraint->getOwner() == HK_NULL, "Error: you are trying to add a constraint, that has already been added to some world");
#line 521
    HK_ASSERT2(0xf0ff0066, constraint->getEntityA()->getWorld() == world && constraint->getEntityB()->getWorld() == world, "One of the constraint's entities has been already removed from the world (or has not been added yet?).");
#line 526
    HK_ASSERT(0xf0ee3234, world->areCriticalOperationsLocked());
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, constraint->getEntityA()->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, constraint->getEntityB()->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpWorldConstraintUtil::addConstraint(world, constraint);
    hkpWorldCallbackUtil::fireConstraintAdded(world, constraint);
}

// 0x84036a78
void hkpWorldOperationUtil::removeConstraintFromCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, constraint->getEntityA()->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, constraint->getEntityB()->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 544
    HK_ASSERT2(0x6c6f226b, constraint->getOwner() && static_cast<hkpSimulationIsland*>(constraint->getOwner())->getWorld() == world, "Trying to remove a constraint, that has not been added to the world or was added to a different world.");
#line 546
    HK_ASSERT(0xf0ee3234, world->areCriticalOperationsLockedUnchecked());
    if (world->m_constraintListeners.getSize() != 0)
    {
        hkpWorldCallbackUtil::fireConstraintRemoved(world, constraint);
    }
    hkpWorldConstraintUtil::removeConstraint(constraint);
}

// 0x84036c90
hkpConstraintInstance * hkpWorldOperationUtil::addConstraintImmediately(hkpWorld * world, hkpConstraintInstance * constraint, FireCallbacks fireCallbacks)
{
#line 563
    HK_ASSERT2(0xad000103, constraint->getOwner() == HK_NULL, "Error: you are trying to add a constraint, that has already been added to some world");
#line 564
    HK_ASSERT2(0xf0ff0066, constraint->getEntityA()->getWorld() == world && constraint->getEntityB()->getWorld() == world, "One of the constraint's entities has been already removed from the world (or has not been added yet?).");
#line 566
    HK_ASSERT(0xf0ee3234, !world->areCriticalOperationsLocked());
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    world->lockCriticalOperations();
    hkpWorldConstraintUtil::addConstraint(world, constraint);
    if (fireCallbacks)
    {
        hkpWorldCallbackUtil::fireConstraintAdded(world, constraint);
    }
    world->unlockAndAttemptToExecutePendingOperations();
    return constraint;
}

// 0x84036ed0
void hkpWorldOperationUtil::removeConstraintImmediately(hkpWorld * world, hkpConstraintInstance * constraint, FireCallbacks fireCallbacks)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
#line 609
    HK_ASSERT2(0x6c6f226b, constraint->getOwner() && static_cast<hkpSimulationIsland*>(constraint->getOwner())->getWorld() == world, "Trying to remove a constraint, that has not been added to the world or was added to a different world.");
    hkpSimulationIsland * island = static_cast<hkpSimulationIsland *>(constraint->getOwner());
    island->m_splitCheckRequested = 1;
    if (world->areCriticalOperationsLockedUnchecked())
    {
        if (fireCallbacks && world->m_constraintListeners.getSize() != 0)
        {
            hkpWorldCallbackUtil::fireConstraintRemoved(world, constraint);
        }
        hkpWorldConstraintUtil::removeConstraint(constraint);
    }
    else
    {
        if (world)
        {
            world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
        }
        world->lockCriticalOperations();
        if (fireCallbacks && world->m_constraintListeners.getSize() != 0)
        {
            hkpWorldCallbackUtil::fireConstraintRemoved(world, constraint);
        }
        hkpWorldConstraintUtil::removeConstraint(constraint);
        world->unlockAndAttemptToExecutePendingOperations();
    }
}

// 0x8403c140
hkWorldOperation::UpdateEntityBP::UpdateEntityBP()
    : BaseOperation(static_cast<Type>(3))
{
}

// 0x8463fd90
hkWorldOperation::MergeIslands::MergeIslands()
    : BaseOperation(static_cast<Type>(12))
{
}

// 0x8403c170
int hkpWorldOperationUtil::estimateIslandSize(int numEntities, int numConstraints)
{
    return hkMath::max2(numEntities, numConstraints);
}

// 0x8403c1a0
bool hkpWorldOperationUtil::canIslandBeSparse(hkpWorld * world, int estimatedSize)
{
    return estimatedSize < static_cast<int>(world->m_minDesiredIslandSize);
}

// 0x8403c300
void hkpWorldOperationUtil::mergeIslandsIfNeeded(hkpEntity * entityA, hkpEntity * entityB)
{
    if (entityA->getWorld())
    {
        entityA->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    if (!entityA->isFixed() && !entityB->isFixed() && entityA->getSimulationIsland() != entityB->getSimulationIsland())
    {
        mergeIslands(entityA->getWorld(), entityA, entityB);
    }
}

// 0x8403c3c8
int hkpWorld::areCriticalOperationsLockedUnchecked() const
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    return m_criticalOperationsLockCount;
}

// 0x8403c418
void hkpConstraintInstance::setOwner(hkpConstraintOwner * owner)
{
    m_owner = owner;
}

// 0x8403c430
void hkConstraintInternal::getConstraintInfo(hkpConstraintInfo & info) const
{
    info.m_maxSizeOfSchema = m_sizeOfSchemas;
    info.m_sizeOfSchemas = m_sizeOfSchemas;
    info.m_numSolverResults = m_numSolverResults;
    info.m_numSolverElemTemps = m_numSolverElemTemps;
}

// 0x8403c1e0
hkpAction * hkpEntity::getAction(int i)
{
    return m_actions[i];
}

// 0x8403c218
int hkpEntity::getNumActions() const
{
    return m_actions.getSize();
}

// 0x8463fc28
hkpNullAction * hkpNullAction::getNullAction()
{
    return HK_NULL;
}

// 0x8463fdc0
int hkpSimulationIsland::getStorageIndex()
{
    return m_storageIndex;
}

// 0x8463ff10
hkUFloat8::operator float() const
{
    return hkUFloat8_intToReal[m_value];
}

// 0x8463ff30
void * hkpMotion::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkpMotion * motion = static_cast<hkpMotion *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    motion->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return motion;
}

// 0x8463ff98
void hkpMotion::setLinearDamping(float damping)
{
    m_motionState.m_linearDamping = damping;
}

// 0x8463ffb0
void hkpMotion::setAngularDamping(float damping)
{
    m_motionState.m_angularDamping = damping;
}

// 0x8463fc30
int hkpMotion::getNumInactiveFramesMt(int index, int worldDeactivationNumInactiveFramesSelectFlag)
{
    int value = m_deactivationNumInactiveFrames[index];
    int ret;
    int flag = value >> 14;
    if ((worldDeactivationNumInactiveFramesSelectFlag & 0xfffffffc) != 0)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "(worldDeactivationNumInactiveFramesSelectFlag & 0xfffffffc) == 0" << "\n";
        ostr << "World's deactivation flag must be 0 or 1.";
        if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xad7654da, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Motion/hkpMotion.inl", 191))
        {
            __debugbreak();
        }
    }
    if (worldDeactivationNumInactiveFramesSelectFlag != flag)
    {
        ret = value & 0x7f;
    }
    else
    {
        ret = (value >> 7) & 0x7f;
    }
    return ret & 0x7f;
}

// 0x8463fb30
hkpAgentNnTrack::hkpAgentNnTrack()
    : m_sectors(0)
{
    m_bytesUsedInLastSector = 512;
    if (512 % 64 != 0)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "HK_AGENT3_SECTOR_SIZE % HK_AGENT3_AGENT_SIZE == 0" << "\n";
        ostr << "SectorSize must be a multiple of agentSize";
        if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xf0ff0088, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/Nn/hkpAgentNnTrack.h", 89))
        {
            __debugbreak();
        }
    }
}

// 0x8463fd60
hkpAgentNnTrack::~hkpAgentNnTrack()
{
}

// 0x84038628
void findInactiveGroupsAndEstimateSolverSize(
    hkUnionFind const & uf,
    hkArray<hkpEntity *> const & entities,
    int numGroups,
    hkFixedArray<int> & inactiveGroups,
    hkFixedArray<int> & groupSolverSizes,
    hkUint8 * worldDeactivationFlags)
{
    hkCheckDeterminismUtil::checkMt(0xf0000100, worldDeactivationFlags[0]);
    hkCheckDeterminismUtil::checkMt(0xf0000101, worldDeactivationFlags[1]);
    for (int i = 0; i < entities.getSize(); ++i)
    {
        hkpEntity * e = entities[i];
        int group = uf.m_parents[i];
        {
            int estSize;
            {
                int maxInactiveFrames = hkMath::max2(
                    e->m_motion.getNumInactiveFramesMt(0, worldDeactivationFlags[0]),
                    e->m_motion.getNumInactiveFramesMt(1, worldDeactivationFlags[1]));
                hkCheckDeterminismUtil::checkMt(0xf0000102, e->m_uid);
                hkCheckDeterminismUtil::checkMt(0xf0000103, e->m_motion.getNumInactiveFramesMt(0, worldDeactivationFlags[0]));
                hkCheckDeterminismUtil::checkMt(0xf0000104, e->m_motion.getNumInactiveFramesMt(1, worldDeactivationFlags[1]));
                if (maxInactiveFrames <= 5)
                {
                    inactiveGroups[group] = 1;
                }
            }
            estSize = hkpWorldOperationUtil::estimateIslandSize(1, e->getConstraintMasters().getSize());
            groupSolverSizes[group] += estSize;
        }
    }
}

// 0x840387f8
void estimateSolverSize(
    hkUnionFind const & uf,
    hkArray<hkpEntity *> const & entities,
    int numGroups,
    hkFixedArray<int> & activeGroups,
    hkFixedArray<int> & groupSolverSizes)
{
    for (int i = 0; i < entities.getSize(); ++i)
    {
        hkpEntity * e = entities[i];
        int group = uf.m_parents[i];
        activeGroups[group] = 1;
        {
            int estSize = hkpWorldOperationUtil::estimateIslandSize(1, e->getConstraintMasters().getSize());
            groupSolverSizes[group] += estSize;
        }
    }
}

// 0x840388e0
void hkpWorldOperationUtil::splitSimulationIsland(hkpWorld * world, hkpSimulationIsland * currentIsland)
{
    bool isActive = currentIsland->m_isInActiveIslandsArray;
    hkArray<hkpSimulationIsland *> & islandList = isActive
        ? const_cast<hkArray<hkpSimulationIsland *> &>(world->getActiveSimulationIslands())
        : world->m_inactiveSimulationIslands;
#line 1208
    HK_ASSERT2(0xad000192, currentIsland->getEntities().getSize(), "Internal error: any empty islands should have been removed in removeEntitySI.");
    currentIsland->m_splitCheckRequested = 0;
    {
        int oldNumIslands = islandList.getSize();
        splitSimulationIsland(currentIsland, world, islandList, HK_NULL);
        {
            hkBool isActiveAfterSplit(currentIsland->m_activeMark);
            for (int i = oldNumIslands; i < islandList.getSize(); ++i)
            {
                hkpSimulationIsland * newIsland = islandList[i];
                newIsland->m_activeMark = isActive;
                newIsland->m_isInActiveIslandsArray = isActive;
                if (isActive && !isActiveAfterSplit)
                {
                    markIslandInactive(world, newIsland);
                }
                newIsland->m_splitCheckFrameCounter = static_cast<hkUint8>(currentIsland->m_splitCheckFrameCounter - oldNumIslands + i);
            }
        }
    }
}

// 0x84038b28
void hkpWorldOperationUtil::splitSimulationIslands(hkpWorld * world)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 1245
    HK_ASSERT(0xad000083, !world->m_pendingOperationsCount);
    if (!world->m_wantSimulationIslands)
    {
        return;
    }
    hkArray<hkpSimulationIsland *> & activeIslands = const_cast<hkArray<hkpSimulationIsland *> &>(world->getActiveSimulationIslands());
    int numIslands = activeIslands.getSize();
    for (int i = numIslands - 1; i >= 0; --i)
    {
        hkpSimulationIsland * island = activeIslands[i];
        hkCheckDeterminismUtil::checkMt(0xf0000130, activeIslands[i]->m_storageIndex);
        if (!island->m_splitCheckRequested)
        {
            continue;
        }
        splitSimulationIsland(world, island);
    }
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        hkCheckDeterminismUtil::checkMt(0xf0000131, activeIslands[i]->m_storageIndex);
    }
}

// 0x84038cd0
void hkpWorldOperationUtil::mergeIslands(hkpWorld * world, hkpEntity * entityA, hkpEntity * entityB)
{
    hkpSimulationIsland * islandA = entityA->getSimulationIsland();
    hkpSimulationIsland * islandB = entityB->getSimulationIsland();
#line 1292
    HK_ASSERT(0xf0ff0067, islandA != islandB);
    if (world->areCriticalOperationsLocked())
    {
        hkWorldOperation::MergeIslands op;
        op.m_entities[0] = entityA;
        op.m_entities[1] = entityB;
        world->queueOperation(op);
        return;
    }
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    internalMergeTwoIslands(world, islandA, islandB);
}

// 0x8403a490
void hkpWorldOperationUtil::removeAttachedConstraints(hkpEntity * entity, hkArray<hkpConstraintInstance *> & constraintsOut)
{
    hkpWorld * world = entity->getWorld();
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    hkSmallArray<hkConstraintInternal> & masters = entity->m_constraintsMaster;
    for (int i = masters.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintInstance * c = masters[i].m_constraint;
        c->addReference();
        removeConstraintImmediately(world, c, DO_NOT_FIRE_CALLBACKS);
        constraintsOut.pushBack(c);
    }
    {
        hkArray<hkpConstraintInstance *> & slaves = entity->m_constraintsSlave;
        for (int i = slaves.getSize() - 1; i >= 0; --i)
        {
            hkpConstraintInstance * c = slaves[i];
            c->addReference();
            removeConstraintImmediately(world, c, DO_NOT_FIRE_CALLBACKS);
            constraintsOut.pushBack(c);
        }
    }
}

// 0x8403a5c8
void hkpWorldOperationUtil::removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(
    hkpAgentNnTrack & trackToScan,
    hkpEntity * entity,
    hkpAgentNnTrack & fixedTrack,
    hkpMotion::MotionType newMotionType)
{
    if (entity->getWorld())
    {
        entity->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (&trackToScan != &entity->m_simulationIsland->m_agentNnTrack && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x0e6c6078,
            "&trackToScan == &entity->m_simulationIsland->m_agentTrack",
            ".\\World\\Util\\hkpWorldOperationUtil.cpp", 1750))
    {
        __debugbreak();
    }
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = entity->getLinkedCollidable()->getCollisionEntriesDeterministicUnchecked();
    for (int i = 0; i < entries.getSize(); ++i)
    {
        hkpLinkedCollidable::CollisionEntry const & ce = entries[i];
        hkpEntity * partner = static_cast<hkpEntity *>(ce.m_partner->getOwner());
        if (partner->isFixed())
        {
            hkpAgentNnEntry * entry = ce.m_agentEntry;
            hkAgentNnMachine_CopyAndRelinkAgentEntry(fixedTrack, entry);
            hkAgentNnMachine_InternalDeallocateEntry(trackToScan, entry);
        }
        else if (newMotionType == hkpMotion::MOTION_FIXED)
        {
            hkpSimulationIsland * island = hkpWorldAgentUtil::getIslandFromAgentEntry(ce.m_agentEntry, entity->m_simulationIsland, partner->m_simulationIsland);
            if (island == entity->m_simulationIsland)
            {
                hkpAgentNnEntry * entry = ce.m_agentEntry;
                hkAgentNnMachine_CopyAndRelinkAgentEntry(partner->m_simulationIsland->m_agentNnTrack, ce.m_agentEntry);
                hkAgentNnMachine_InternalDeallocateEntry(trackToScan, entry);
            }
        }
    }
}

// 0x8403ac08
hkBool worldOperationUtil_less_hkSimulationIslandPtr(hkpSimulationIsland const * a, hkpSimulationIsland const * b)
{
    if (!b)
    {
        return false;
    }
    if (!a)
    {
        return true;
    }
    return a->m_entities[0]->getUid() < b->m_entities[0]->getUid();
}

// 0x8403a790
void hkpWorldOperationUtil::cleanupDirtyIslands(hkpWorld * world)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (world->m_dirtySimulationIslands.getSize() == 0)
    {
        return;
    }
    hkAlgorithm::quickSort(world->m_dirtySimulationIslands.begin(), world->m_dirtySimulationIslands.getSize(), worldOperationUtil_less_hkSimulationIslandPtr);
    for (int i = 0; i < world->m_dirtySimulationIslands.getSize(); ++i)
    {
        hkpSimulationIsland * island = world->m_dirtySimulationIslands[i];
        if (island)
        {
            island->m_dirtyListIndex = static_cast<hkUint16>(i);
        }
    }
    while (world->m_dirtySimulationIslands.getSize() != 0)
    {
        hkpSimulationIsland * island = world->m_dirtySimulationIslands.back();
        world->m_dirtySimulationIslands.popBack();
        if (island)
        {
#line 1833
            HK_ASSERT2(0xad807021, island->getWorld() == world, "The island doesn't belong to a world anymore!!");
            island->m_dirtyListIndex = 0xffff;
            if (island->m_actionListCleanupNeeded)
            {
                int i;
                {
                    hkArray<hkpAction *> & actions = island->m_actions;
                    int dst = -1;
                    for (i = 0; i < actions.getSize(); ++i)
                    {
                        if (actions[i] == hkpNullAction::getNullAction())
                        {
                            dst = i;
                            ++i;
                            break;
                        }
                    }
                    for (; i < actions.getSize(); ++i)
                    {
                        if (actions[i] != hkpNullAction::getNullAction())
                        {
                            actions[dst++] = actions[i];
                        }
                    }
                    if (dst != -1)
                    {
                        actions.setSize(dst);
                    }
                }
                island->m_actionListCleanupNeeded = 0;
            }
            if (island->m_activeMark != island->m_isInActiveIslandsArray)
            {
                if (island->m_activeMark)
                {
                    internalActivateIsland(world, island, true);
                }
                else
                {
                    internalDeactivateIsland(world, island);
                }
            }
            else if (island->m_inPostCollideJob)
            {
                island->m_inPostCollideJob = 0;
                int estSize = estimateIslandSize(island->m_entities.getSize(), island->m_numConstraints);
                hkpSimulationIsland * other = findSmallSparseActiveIsland(world, world->m_activeSimulationIslands, estSize, island);
                if (other)
                {
                    mergeIslands(world, island->m_entities[0], other->m_entities[0]);
                }
            }
        }
    }
    world->checkDeterminism();
}

// 0x8403acc8
void hkpWorldOperationUtil::internalActivateIsland(hkpWorld * world, hkpSimulationIsland * island, hkBool fireCallbacks)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 1915
    HK_ASSERT(0x3ada00c7, island->m_activeMark && !island->m_isInActiveIslandsArray);
#line 1916
    HK_ASSERT(0xf0381288, world->m_wantSimulationIslands);
#line 1917
    HK_ASSERT(0xf0ff0073, !island->isFixed());

    world->m_inactiveSimulationIslands[island->m_storageIndex] = world->m_inactiveSimulationIslands[world->m_inactiveSimulationIslands.getSize() - 1];
    world->m_inactiveSimulationIslands[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
    world->m_inactiveSimulationIslands.popBack();

    hkCheckDeterminismUtil::checkMt(0xf0000158, island->m_storageIndex);
    world->m_activeSimulationIslands.pushBack(island);
    island->m_storageIndex = static_cast<hkUint16>(world->m_activeSimulationIslands.getSize() - 1);
    hkCheckDeterminismUtil::checkMt(0xf0000159, island->m_storageIndex);
    island->m_isInActiveIslandsArray = 1;
    island->m_timeSinceLastHighFrequencyCheck = 0.0f;
    island->m_timeSinceLastLowFrequencyCheck = 0.0f;

    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        hkpEntity * e = island->m_entities[i];
        hkMotionState * ms = static_cast<hkpRigidBody *>(e)->getRigidMotion()->getMotionState();
        hkSweptTransformUtil::setTimeInformation(0.0f, 0.0f, *ms);
        hkpMotion * motion = static_cast<hkpRigidBody *>(e)->getRigidMotion();
        motion->m_deactivationNumInactiveFrames[0] = 0;
        motion->m_deactivationNumInactiveFrames[1] = 0;
        {
            hkUint8 const * flags = world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
            motion->setWorldSelectFlagsNeg(flags[0], flags[1], world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag[2]);
        }
    }

    hkpWorldAgentUtil::warpTime(island, island->m_timeOfDeactivation, world->m_dynamicsStepInfo.m_stepInfo.m_startTime, *reinterpret_cast<hkpCollisionInput const *>(world->m_collisionInput));
    hkpEntity * anEntity = island->m_entities[0];
    anEntity->addReference();
    hkpWorldCallbackUtil::fireIslandActivated(world, island);
    if (anEntity->getSimulationIsland() == island)
    {
#line 1971
        HK_ASSERT2(0xad903171, anEntity->getWorld() == world && anEntity->getReferenceCount() != 1, "hkpWorld corruption.");
        anEntity->removeReference();
        if (fireCallbacks)
        {
            int estSize = estimateIslandSize(island->m_entities.getSize() + 1, island->m_numConstraints + 3);
            hkpSimulationIsland * other = findSmallSparseActiveIsland(world, world->m_activeSimulationIslands, estSize, island);
            if (other)
            {
                internalMergeTwoIslands(world, other, island);
                return;
            }
        }
        sortBigIslandToFront(world, island);
        return;
    }
    else
    {
        anEntity->removeReference();
    }
}

// 0x8403b1e0
void hkpWorldOperationUtil::internalDeactivateIsland(hkpWorld * world, hkpSimulationIsland * island)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 2002
    HK_ASSERT(0xf0381287, world->m_wantSimulationIslands);
#line 2003
    HK_ASSERT(0x6f1641eb, !island->m_activeMark && island->m_isInActiveIslandsArray);

    hkpEntity * const * entities = island->getEntities().begin();
    int numEntities = island->getEntities().getSize();
    bool canDeactivate = hkRigidMotionUtilCanDeactivateFinal(world->m_dynamicsStepInfo.m_stepInfo, entities, numEntities, offsetof(hkpEntity, m_motion));
    if (!canDeactivate)
    {
        island->m_activeMark = 1;
        return;
    }

    world->m_inactiveSimulationIslands.pushBack(island);
    world->m_activeSimulationIslands[island->m_storageIndex] = world->m_activeSimulationIslands[world->m_activeSimulationIslands.getSize() - 1];
    world->m_activeSimulationIslands[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
    world->m_activeSimulationIslands.popBack();
    island->m_storageIndex = static_cast<hkUint16>(world->m_inactiveSimulationIslands.getSize() - 1);
    island->m_isInActiveIslandsArray = 0;
    island->m_timeOfDeactivation = world->m_dynamicsStepInfo.m_stepInfo.m_startTime;

    for (int i = 0; i < island->m_entities.getSize(); ++i)
    {
        hkpEntity * e = island->m_entities[i];
        hkMotionState * ms = static_cast<hkpRigidBody *>(e)->getRigidMotion()->getMotionState();
        hkSweptTransformUtil::freezeMotionState(island->m_timeOfDeactivation, *ms);
        static_cast<hkpRigidBody *>(e)->getRigidMotion()->setLinearVelocity(hkVector4::getZero());
        static_cast<hkpRigidBody *>(e)->getRigidMotion()->setAngularVelocity(hkVector4::getZero());
    }

    hkpWorldCallbackUtil::fireIslandDeactivated(world, island);
}

// 0x8403b510
void hkpWorldOperationUtil::markIslandInactive(hkpWorld * world, hkpSimulationIsland * island)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    island->m_activeMark = 0;
    putIslandOnDirtyList(world, island);
}

// 0x8403b578
void hkpWorldOperationUtil::markIslandInactiveMt(hkpWorld * world, hkpSimulationIsland * island)
{
#line 2063
    HK_ASSERT2(0xf02184ed, (!world->m_multiThreadCheck.isCheckingEnabled()) || (!world->m_multiThreadCheck.isMarkedForWrite()), "You can only call this function when the engine is in multithreaded mode");
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    island->m_activeMark = 0;
    world->m_islandDirtyListCriticalSection->enter();
    if (island->m_dirtyListIndex == 0xffff)
    {
        island->m_dirtyListIndex = static_cast<hkUint16>(world->m_dirtySimulationIslands.getSize());
        world->m_dirtySimulationIslands.pushBack(island);
    }
    world->m_islandDirtyListCriticalSection->leave();
}

// 0x8403b6e8
void hkpWorldOperationUtil::markIslandActive(hkpWorld * world, hkpSimulationIsland * island)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, island->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!island->m_activeMark && island->m_isInActiveIslandsArray)
    {
        island->m_inPostCollideJob = 1;
    }
    island->m_activeMark = 1;
    putIslandOnDirtyList(world, island);
}

// 0x8403b7c8
void hkpWorldOperationUtil::removeIslandFromDirtyList(hkpWorld * world, hkpSimulationIsland * island)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 2093
    HK_ASSERT(0xf0ff0076, world == island->getWorld());
    if (island->m_dirtyListIndex != 0xffff)
    {
#line 2097
        HK_ASSERT2(0xad807023, world->m_dirtySimulationIslands[island->m_dirtyListIndex] == island, "The dirtyListIndex is invalid!");
        world->m_dirtySimulationIslands[island->m_dirtyListIndex] = HK_NULL;
        island->m_dirtyListIndex = 0xffff;
    }
}

// 0x840370a0
void hkpWorldOperationUtil::splitSimulationIsland(
    hkpSimulationIsland * currentIsland,
    hkpWorld * world,
    hkArray<hkpSimulationIsland *> & newSplitIslands,
    hkArray<hkpEntity *> * entitiesToReadd)
{
    hkCheckDeterminismUtil::checkMt(0xf0000109, currentIsland->m_entities.getSize());
    hkLocalBuffer<int> pParents(currentIsland->m_entities.getSize(), HK_NULL);
    hkFixedArray<int> & nodeParentsRef = pParents;
    hkUnionFind checker(nodeParentsRef, currentIsland->m_entities.getSize());
    hkBool isConnected(currentIsland->isFullyConnected(checker));
    if (isConnected)
    {
        currentIsland->m_isSparse = 0;
        return;
    }

    hkInplaceArray<int, 32> groupSizeList;
    checker.assignGroups(groupSizeList);
    hkLocalBuffer<signed char> sparseMap(groupSizeList.getSize() + 1, HK_NULL);

    if (currentIsland->m_isSparse)
    {
        if (world->m_wantDeactivation)
        {
            identifyDeactivatedSubgroups(checker, currentIsland->m_entities, world, groupSizeList, sparseMap);
            if (groupSizeList.getSize() == 1)
            {
                return;
            }
        }
        else
        {
            mergeSmallSubgroups(world, checker, currentIsland->m_entities, groupSizeList, sparseMap);
        }
    }
    else if (world->m_minDesiredIslandSize != 0)
    {
        mergeSmallSubgroups(world, checker, currentIsland->m_entities, groupSizeList, sparseMap);
    }
    else
    {
        hkString::memSet(sparseMap.begin(), 0, groupSizeList.getSize() + 1);
    }

    int biggestIndex = checker.moveBiggestGroupToIndexZero(groupSizeList);
    signed char oldByte = sparseMap[0];
    sparseMap[0] = sparseMap[biggestIndex];
    sparseMap[biggestIndex] = oldByte;

    int biggestSize = groupSizeList[0];
    int origNumEntities = currentIsland->getEntities().getSize();
    int numGrps = groupSizeList.getSize();
    if (numGrps == 1)
    {
        return;
    }

    hkLocalBuffer<hkpSimulationIsland *> islandBuf(numGrps, HK_NULL);
    currentIsland->m_isSparse = (sparseMap[0] != 0);
    hkCheckDeterminismUtil::checkMt(0xf0000110, sparseMap[0]);
    hkBool wasIslActive(currentIsland->m_activeMark);
    islandBuf[0] = currentIsland;

    for (int i = 1; i < numGrps; ++i)
    {
        hkpSimulationIsland * island = new hkpSimulationIsland(world);
        island->m_activeMark = 1;
        island->m_isInActiveIslandsArray = 1;
        island->m_isSparse = (sparseMap[i] != 0);
        hkCheckDeterminismUtil::checkMt(0xf0000111, sparseMap[i]);
        island->m_storageIndex = static_cast<hkUint16>(newSplitIslands.getSize());
        newSplitIslands.pushBack(island);
        islandBuf[i] = island;
        int grpSize = groupSizeList[i];
        island->m_entities.reserveExactly(grpSize);
        island->m_inIntegrateJob = currentIsland->m_inIntegrateJob;
        if (currentIsland->m_multiThreadCheck.isMarkedForWrite())
        {
            island->markForWrite();
        }
    }

    {
        hkpEntity ** oldEntities = currentIsland->m_entities.begin();
        int oldNumEntities = currentIsland->getEntities().getSize();
        if (entitiesToReadd)
        {
            currentIsland->m_entities.swap(*entitiesToReadd);
            currentIsland->m_entities.clear();
            currentIsland->m_entities.reserveExactly(groupSizeList[0]);
        }
        else
        {
            currentIsland->m_entities.clear();
        }

        for (int i = 0; i < oldNumEntities; ++i)
        {
            hkpSimulationIsland * newIsland = islandBuf[pParents[i]];
            hkpEntity * entity = oldEntities[i];
            entity->m_simulationIsland = newIsland;
            entity->m_storageIndex = static_cast<hkUint16>(newIsland->m_entities.getSize());
            newIsland->m_entities.pushBackUnchecked(entity);
            hkCheckDeterminismUtil::checkMt(0xf0000112, entity->m_storageIndex);
            if (currentIsland != newIsland)
            {
                hkConstraintInternal * ci = entity->m_constraintsMaster.begin();
                for (int c = 0; c < entity->m_constraintsMaster.getSize(); ++ci, ++c)
                {
                    hkpConstraintInfo info;
                    ci->getConstraintInfo(info);
                    info.m_maxSizeOfSchema = currentIsland->m_constraintInfo.m_maxSizeOfSchema;
                    --currentIsland->m_numConstraints;
                    currentIsland->subConstraintInfo(ci->m_constraint, info);
                    ++newIsland->m_numConstraints;
                    ci->m_constraint->setOwner(newIsland);
                    newIsland->addConstraintInfo(ci->m_constraint, info);
                }
            }
        }
    }

    {
        hkpSimulationIsland const * fixedIsland = world->getFixedIsland();
        hkpAction ** oldActions = currentIsland->m_actions.begin();
        int prevNumActions = currentIsland->m_actions.getSize();
        currentIsland->m_actions.clear();
        for (int i = 0; i < prevNumActions; ++i)
        {
            hkpAction * action = oldActions[i];
            if (action != hkpNullAction::getNullAction())
            {
                hkpSimulationIsland * movingIsland = HK_NULL;
                {
                    hkInplaceArray<hkpEntity *, 16> entities;
                    action->getEntities(entities);
                    for (int j = 0; j < entities.getSize(); ++j)
                    {
                        movingIsland = entities[j]->getSimulationIsland();
                        if (movingIsland != fixedIsland)
                        {
                            break;
                        }
                    }
#line 1061
                    HK_ASSERT(0x4287f3f7, movingIsland != HK_NULL && movingIsland != fixedIsland);
                }
                action->setSimulationIsland(movingIsland);
                movingIsland->m_actions.pushBack(action);
            }
        }
    }

    world->lockForIslandSplit(currentIsland);
    int movedCount = origNumEntities - biggestSize;
    if (movedCount * 8 < origNumEntities)
    {
        hkpAgentNnTrack & track = currentIsland->m_agentNnTrack;
        for (int s = 0; s < track.m_sectors.getSize(); ++s)
        {
            hkpAgentNnSector * pSector = track.m_sectors[s];
            hkpAgentNnEntry * nnEntry = pSector->getBegin();
            while (nnEntry < hkAddByteOffset(pSector->getBegin(), track.getSectorSize(s)))
            {
                hkpSimulationIsland * island = static_cast<hkpEntity *>(nnEntry->getCollidableA()->getOwner())->getSimulationIsland();
                if (island->isFixed())
                {
                    island = static_cast<hkpEntity *>(nnEntry->getCollidableB()->getOwner())->getSimulationIsland();
                }
                if (island == currentIsland)
                {
                    nnEntry = hkAddByteOffset(nnEntry, static_cast<long>(nnEntry->m_size));
                }
                else
                {
                    long offset = hkGetByteOffset(pSector, nnEntry);
                    hkAgentNnMachine_CopyAndRelinkAgentEntry(island->m_agentNnTrack, nnEntry);
                    hkAgentNnMachine_InternalDeallocateEntry(track, nnEntry);
                    if (s >= track.m_sectors.getSize())
                    {
                        break;
                    }
                    pSector = track.m_sectors[s];
                    nnEntry = hkAddByteOffset(pSector->getBegin(), offset);
                }
            }
        }
    }
    else
    {
        hkpAgentNnTrack track;
        if (currentIsland->m_agentNnTrack.m_sectors.getSize() == 1)
        {
            track.m_sectors.pushBackUnchecked(currentIsland->m_agentNnTrack.m_sectors[0]);
            currentIsland->m_agentNnTrack.m_sectors.clear();
        }
        else if (currentIsland->m_agentNnTrack.m_sectors.getSize() > 1)
        {
            track.m_sectors.reserveExactly(2);
#line 1126
            HK_ASSERT(0xf0322345, track.m_sectors.begin() != &track.m_sectors.m_storage[0]);
            track.m_sectors.swap(currentIsland->m_agentNnTrack.m_sectors);
        }
        hkAlgorithm::swap(track.m_bytesUsedInLastSector, currentIsland->m_agentNnTrack.m_bytesUsedInLastSector);
        for (int s = 0; s < track.m_sectors.getSize(); ++s)
        {
            hkpAgentNnSector * pSector = track.m_sectors[s];
            hkpAgentNnEntry * nnEntry = pSector->getBegin();
            hkpAgentNnEntry * sectorEnd = hkAddByteOffset(nnEntry, track.getSectorSize(s));
            for (; nnEntry < sectorEnd; nnEntry = hkAddByteOffset(nnEntry, static_cast<long>(nnEntry->m_size)))
            {
                hkpSimulationIsland * island = static_cast<hkpEntity *>(nnEntry->getCollidableA()->getOwner())->getSimulationIsland();
                if (island->isFixed())
                {
                    island = static_cast<hkpEntity *>(nnEntry->getCollidableB()->getOwner())->getSimulationIsland();
                }
                hkAgentNnMachine_CopyAndRelinkAgentEntry(island->m_agentNnTrack, nnEntry);
            }
            hkDeallocateChunk<void>(pSector, 512, 40);
        }
        track.m_sectors.clear();
    }

    world->unlockForIslandSplit(currentIsland);
    currentIsland->m_agentNnTrack.m_sectors.optimizeCapacity(4, 0);

#line 1174
    if (currentIsland != islandBuf[0] && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0xad8766dd, "currentIsland == islands[0]",
            ".\\World\\Util\\hkpWorldOperationUtil.cpp", 1174))
    {
        __debugbreak();
    }
    for (int i = 1; i < numGrps; ++i)
    {
#line 1177
        if (currentIsland == islandBuf[i] && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xad8766dd, "currentIsland != islands[i]",
                ".\\World\\Util\\hkpWorldOperationUtil.cpp", 1177))
        {
            __debugbreak();
        }
        islandBuf[i]->m_splitCheckFrameCounter = static_cast<hkUint8>(currentIsland->m_splitCheckFrameCounter + static_cast<hkUint8>(i));
    }
}

// 0x84037e60
void identifyDeactivatedSubgroups(
    hkUnionFind & checker,
    hkArray<hkpEntity *> const & entities,
    hkpWorld const * world,
    hkArray<int> & groupsSizes,
    hkFixedArray<signed char> & groupSparse)
{
#line 674
    HK_ASSERT(0xf0323f89, entities.getSize() == checker.m_numNodes);
#line 675
    HK_ASSERT(0xf04df223, groupSparse.getSizeDebug() >= groupsSizes.getSize()+1);
    int numGroups = groupsSizes.getSize();
    int newGroupIdx;
    int * reindex;
    {
        hkLocalBuffer<int> groupActive(numGroups, HK_NULL);
        findInactiveGroups(checker, entities, world, numGroups, groupActive);
        newGroupIdx = 1;
        reindex = groupActive.begin();
        groupSparse[0] = 1;
        for (int i = 0; i < numGroups; ++i)
        {
            if (groupActive[i])
            {
                reindex[i] = 0;
            }
            else
            {
                reindex[i] = newGroupIdx;
                groupSparse[newGroupIdx] = 0;
                ++newGroupIdx;
            }
        }
        if (newGroupIdx > numGroups)
        {
            groupSparse[0] = 0;
            return;
        }
        checker.reindex(groupActive, newGroupIdx, groupsSizes);
    }
}

// 0x840380a0
void findInactiveGroups(
    hkUnionFind const & checker,
    hkArray<hkpEntity *> const & entities,
    hkpWorld const * world,
    int numGroups,
    hkFixedArray<int> & groupActive)
{
    for (int i = 0; i < numGroups; ++i)
    {
        groupActive[i] = 0;
    }
    hkUint8 const * selectFlags = world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
    for (int i = 0; i < entities.getSize(); ++i)
    {
        hkpEntity * e = entities[i];
        hkCheckDeterminismUtil::checkMt(0xf00000f8, e->m_motion.getNumInactiveFramesMt(0, selectFlags[0]));
        hkCheckDeterminismUtil::checkMt(0xf00000f9, e->m_motion.getNumInactiveFramesMt(1, selectFlags[1]));
        {
            int maxInactiveFrames = hkMath::max2(
                e->m_motion.getNumInactiveFramesMt(0, selectFlags[0]),
                e->m_motion.getNumInactiveFramesMt(1, selectFlags[1]));
            if (maxInactiveFrames <= 5)
            {
                int group = checker.m_parents[i];
                groupActive[group] = 1;
            }
        }
    }
}

// 0x84038238
void mergeSmallSubgroups(
    hkpWorld * world,
    hkUnionFind & checker,
    hkArray<hkpEntity *> const & entities,
    hkArray<int> & groupsSizes,
    hkFixedArray<signed char> & groupSparse)
{
#line 763
    HK_ASSERT(0xf0323f89, entities.getSize() == checker.m_numNodes);
#line 764
    HK_ASSERT(0xf0323f89, entities.getSize() == checker.m_numNodes);
    int numGroups = groupsSizes.getSize();
    hkLocalBuffer<int> solverSize(numGroups, HK_NULL);
    int newGroupIdx;
    int * reindex;
    {
        hkLocalBuffer<int> groupActive(numGroups, HK_NULL);
        for (int i = 0; i < numGroups; ++i)
        {
            groupActive[i] = 0;
            solverSize[i] = 0;
        }
        if (world->m_wantDeactivation)
        {
            findInactiveGroupsAndEstimateSolverSize(
                checker, entities, numGroups, groupActive, solverSize,
                world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag);
        }
        else
        {
            estimateSolverSize(checker, entities, numGroups, groupActive, solverSize);
        }
        for (int i = 0; i < numGroups; ++i)
        {
            if (!groupActive[i])
            {
                solverSize[i] = -1;
            }
        }
        newGroupIdx = 0;
        reindex = groupActive.begin();
        {
            int minSize = hkpWorldOperationUtil::estimateIslandSize(10, 10);
            for (int i = 0; i < numGroups; ++i)
            {
                int curSize = solverSize[i];
                if (curSize == -2)
                {
                    continue;
                }
                int grpIdx = newGroupIdx++;
                groupSparse[grpIdx] = 0;
                reindex[i] = grpIdx;
                if (curSize < 0)
                {
                    continue;
                }
                for (int j = i + 1; j < numGroups; ++j)
                {
                    if (!hkpWorldOperationUtil::canIslandBeSparse(world, curSize + minSize))
                    {
                        break;
                    }
                    int sizeJ = solverSize[j];
                    if (sizeJ < 0)
                    {
                        continue;
                    }
                    if (hkpWorldOperationUtil::canIslandBeSparse(world, curSize + sizeJ))
                    {
                        groupSparse[grpIdx] = 1;
                        reindex[j] = grpIdx;
                        curSize += sizeJ;
                        solverSize[j] = -2;
                    }
                }
            }
        }
        checker.reindex(groupActive, newGroupIdx, groupsSizes);
    }
}

// 0x84038dd0
void hkpWorldOperationUtil::internalMergeTwoIslands(hkpWorld * world, hkpSimulationIsland * islandA, hkpSimulationIsland * islandB)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 1311
    HK_ASSERT(0x21dd55c1, world->m_wantSimulationIslands);
#line 1314
    HK_ASSERT(0xf0ff0068, islandA != islandB);
#line 1316
    HK_ASSERT2(0x63082c41, (islandA != world->m_fixedIsland) && (islandB != world->m_fixedIsland), "Internal error: an island-merge-request executed for which at least one of the entities is fixed");

    if (islandA->m_entities.getSize() <= islandB->m_entities.getSize() &&
        (islandA->m_entities.getSize() < islandB->m_entities.getSize() || islandA->m_storageIndex > islandB->m_storageIndex))
    {
        hkCheckDeterminismUtil::checkMt(0xf0000140, islandA->m_storageIndex);
        hkCheckDeterminismUtil::checkMt(0xf0000141, islandB->m_storageIndex);
        hkAlgorithm::swap(islandA, islandB);
        hkCheckDeterminismUtil::checkMt(0xf0000142, islandA->m_storageIndex);
        hkCheckDeterminismUtil::checkMt(0xf0000143, islandB->m_storageIndex);
    }

    hkCheckDeterminismUtil::checkMt(0xf0000144, islandA->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf0000145, islandB->m_storageIndex);
    hkCheckDeterminismUtil::checkMt(0xf0000146, islandA->getEntities().getSize());
    hkCheckDeterminismUtil::checkMt(0xf0000147, islandB->getEntities().getSize());

    world->lockCriticalOperations();

    hkBool activate(islandA->m_isInActiveIslandsArray || islandB->m_isInActiveIslandsArray);
    hkBool activeMark(islandA->m_activeMark || islandB->m_activeMark);
    if (activate)
    {
        if (!islandA->m_isInActiveIslandsArray)
        {
#line 1352
            HK_ASSERT(0xf0ff0069, islandB->m_isInActiveIslandsArray);
            islandA->m_activeMark = 1;
            internalActivateIsland(world, islandA, false);
        }
        else if (!islandB->m_isInActiveIslandsArray)
        {
#line 1358
            HK_ASSERT(0xf0ff0069, islandA->m_isInActiveIslandsArray);
            islandB->m_activeMark = 1;
            internalActivateIsland(world, islandB, false);
        }
    }

    islandA->m_isSparse = static_cast<hkUint8>(islandA->m_isSparse | islandB->m_isSparse);
    islandA->markForWrite();
    islandB->markForWrite();
    world->m_fixedIsland->markForWrite();
    hkAgentNnMachine_AppendTrack(islandA->m_agentNnTrack, islandB->m_agentNnTrack);
    islandA->unmarkForWrite();
    islandB->unmarkForWrite();
    world->m_fixedIsland->unmarkForWrite();

    hkCheckDeterminismUtil::checkMt(0xf0000150, islandA->m_entities.getSize());
    hkCheckDeterminismUtil::checkMt(0xf0000151, islandB->m_entities.getSize());

    {
        hkUint16 dstIndex = static_cast<hkUint16>(islandA->m_entities.getSize());
        islandA->m_entities.setSize(islandA->m_entities.getSize() + islandB->m_entities.getSize());
        for (int i = 0; i < islandB->m_entities.getSize(); ++i, ++dstIndex)
        {
            islandA->m_entities[dstIndex] = islandB->m_entities[i];
            islandB->m_entities[i]->m_simulationIsland = islandA;
            islandB->m_entities[i]->m_storageIndex = dstIndex;
        }
        {
            int dstActIdx = islandA->m_actions.getSize();
            islandA->m_actions.setSize(islandA->m_actions.getSize() + islandB->m_actions.getSize());
            for (int i = 0; i < islandB->m_actions.getSize(); ++i)
            {
                if (islandB->m_actions[i] != hkpNullAction::getNullAction())
                {
                    islandA->m_actions[dstActIdx] = islandB->m_actions[i];
                    islandA->m_actions[dstActIdx]->setSimulationIsland(islandA);
                    ++dstActIdx;
                }
            }
            islandA->m_actions.setSize(dstActIdx);

            for (int i = 0; i < islandB->m_entities.getSize(); ++i)
            {
                hkpEntity * e = islandB->m_entities[i];
                hkConstraintInternal * ci = e->m_constraintsMaster.begin();
                for (int c = e->m_constraintsMaster.getSize() - 1; c >= 0; ++ci, --c)
                {
                    hkpConstraintInstance * inst = ci->m_constraint;
                    inst->setOwner(islandA);
                }
            }

            islandA->mergeConstraintInfo(*islandB);
            islandA->m_numConstraints += islandB->m_numConstraints;
            islandB->m_numConstraints = 0;

            {
                hkArray<hkpSimulationIsland *> * pRemoveFrom;
                hkUint16 eraseIdx;
#line 1431
                HK_ASSERT2(0xf0ff00a7, !(activate && !islandA->m_isInActiveIslandsArray), "Internal error");
                if (islandB->m_isInActiveIslandsArray)
                {
                    pRemoveFrom = &world->m_activeSimulationIslands;
                    eraseIdx = static_cast<hkUint16>(islandB->getStorageIndex());
                }
                else
                {
                    pRemoveFrom = &world->m_inactiveSimulationIslands;
                    eraseIdx = static_cast<hkUint16>(islandB->getStorageIndex());
                }
                hkCheckDeterminismUtil::checkMt(0xf0000152, eraseIdx);
                if (!((*pRemoveFrom)[eraseIdx] == islandA || (*pRemoveFrom)[eraseIdx] == islandB))
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "(*arrayToRemoveFrom)[indexToRemoveAt] == islandA || (*arrayToRemoveFrom)[indexToRemoveAt] == islandB" << "\n";
                    ostr << "internal error";
                    if (hkSingleton<hkError>::getInstance().message(
                            hkError::MESSAGE_ASSERT, 0x69b9e470, buf,
                            ".\\World\\Util\\hkpWorldOperationUtil.cpp", 1456))
                    {
                        __debugbreak();
                    }
                }
                if (eraseIdx < pRemoveFrom->getSize() - 1)
                {
                    (*pRemoveFrom)[eraseIdx] = (*pRemoveFrom)[pRemoveFrom->getSize() - 1];
                    (*pRemoveFrom)[eraseIdx]->m_storageIndex = eraseIdx;
                    hkCheckDeterminismUtil::checkMt(0xf0000153, eraseIdx);
                }
                pRemoveFrom->popBack();
            }
        }
    }

    islandA->m_splitCheckRequested = islandA->m_splitCheckRequested || islandB->m_splitCheckRequested;
    islandA->m_actionListCleanupNeeded = islandA->m_actionListCleanupNeeded || islandB->m_actionListCleanupNeeded;
    islandA->m_activeMark = activeMark;
    if (islandB->m_dirtyListIndex != 0xffff)
    {
        putIslandOnDirtyList(world, islandA);
    }
#line 1480
    HK_ASSERT(0xf0ff0071, islandA->m_activeMark == islandA->m_isInActiveIslandsArray || islandA->m_dirtyListIndex != HK_INVALID_OBJECT_INDEX);

    islandB->m_entities.clear();
    islandB->m_actions.clear();
    removeIslandFromDirtyList(world, islandB);
    delete islandB;

    if (islandA->m_isInActiveIslandsArray)
    {
        sortBigIslandToFront(world, islandA);
    }
    world->checkDeterminismOfIslandBroadPhase(islandA);
    world->unlockAndAttemptToExecutePendingOperations();
}

// 0x84039b90
void hkpWorldOperationUtil::validateWorld(hkpWorld * world)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    hkArray<hkpSimulationIsland *> const & activeIslands = world->getActiveSimulationIslands();
    for (int i = activeIslands.getSize() - 1; i >= 0; --i)
    {
        activeIslands[i]->isValid();
    }
    for (int i = world->m_inactiveSimulationIslands.getSize() - 1; i >= 0; --i)
    {
        world->m_inactiveSimulationIslands[i]->isValid();
    }
    world->m_fixedIsland->isValid();
}

// 0x84039c78
void hkpWorldOperationUtil::setRigidBodyMotionType(
    hkpRigidBody * body,
    hkpMotion::MotionType newState,
    hkpEntityActivation desiredActivationState,
    hkpUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode)
{
    if (body->getWorld())
    {
        body->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 1537
    HK_ASSERT2(0xad4848b3, !body->getWorld() || body->getWorld()->getFixedRigidBody() != body, "Cannot call setMotionType for hkpWorld::getFixedRigidBody.");

    hkpMotion::MotionType oldState = body->getMotionType();
    if (oldState == newState)
    {
        return;
    }
    if (oldState == hkpMotion::MOTION_FIXED)
    {
        body->getLinkedCollidable()->sortEntries();
        body->sortConstraintsSlavesDeterministically();
    }

    bool newIsDynamic = (newState != hkpMotion::MOTION_FIXED && newState != hkpMotion::MOTION_KEYFRAMED);
    bool oldIsDyn = (oldState != hkpMotion::MOTION_FIXED && oldState != hkpMotion::MOTION_KEYFRAMED);
    {
        bool badQuality = (
            body->getCollidable()->getQualityType() == 0 ||
            body->getCollidable()->getQualityType() == 1 ||
            body->getCollidable()->getQualityType() == 9);
        if (oldIsDyn == badQuality)
        {
#line 1564
            HK_WARN(0xad4bb4de, "Old quality type doesn't correspond to the old motionType. DO NOT call entity->getCollidable()->setQualityType(HK_COLLIDABLE_QUALITY_chosen_type) before the call to hkpRigidBody::setMotionType(). Quality type changes are now handled by setMotionType internally. ");
#line 1565
            HK_WARN(0xad4bb4de, "This is important as the default collision filtering relies on qualityTypes of bodies (and filters out fixed-fixed, fixed-keyframed, keyframed-keyframed interactions). Also further asserts may be fired when processing TOI events for bodies with such inconsistent motion-quality types settings.");
        }
    }

    if (newIsDynamic && !oldIsDyn && body->getMotion()->m_savedMotion == HK_NULL)
    {
#line 1572
        HK_ASSERT2(0x7585f7ab, false, "Attempting to change hkpRigidBody's hkMotionType to a dynamic type. This cannot be performed for bodies which were not initially constructed as dynamic.");
        return;
    }

    body->addReference();
    hkpWorld * world = body->getWorld();
    bool becameFixed = ((oldState == hkpMotion::MOTION_FIXED) != (newState == hkpMotion::MOTION_FIXED));
    if (world && becameFixed)
    {
        hkInplaceArray<hkpConstraintInstance *, 16> constraints;
        hkInplaceArray<hkpAction *, 16> removedActions;
        hkpAgentNnTrack agentTrack;

        world->blockExecutingPendingOperations(true);
        world->allowCriticalOperations(false);

        removeAttachedConstraints(body, constraints);
        if (newState != hkpMotion::MOTION_FIXED)
        {
            removeAttachedActionsFromFixedIsland(world, body, removedActions);
        }
        else
        {
            removeAttachedActionsFromDynamicIsland(world, body, removedActions);
        }
        removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(
            body->getSimulationIsland()->m_agentNnTrack, body, agentTrack, newState);

        if (oldState != hkpMotion::MOTION_FIXED && body->m_simulationIsland->m_entities.getSize() > 2)
        {
            body->m_simulationIsland->m_splitCheckRequested = 1;
        }

        removeEntitySI(world, body);
        replaceMotionObject(body, newState, newIsDynamic, oldIsDyn, world);
        addEntitySI(world, body, desiredActivationState);
        addActionsToEntitysIsland(world, body, removedActions);
        world->allowCriticalOperations(true);

        hkArray<hkpLinkedCollidable::CollisionEntry> entries;
        for (int i = 0; i < constraints.getSize(); ++i)
        {
            hkpConstraintInstance * c = constraints[i];
            addConstraintImmediately(world, c, DO_NOT_FIRE_CALLBACKS);
            c->removeReference();
        }

        if (newState != hkpMotion::MOTION_FIXED)
        {
            body->getLinkedCollidable()->getCollisionEntriesSorted(entries);
            hkArray<hkpLinkedCollidable::CollisionEntry> const & sortedEntries = entries;
            for (int i = 0; i < sortedEntries.getSize(); ++i)
            {
                hkpEntity * partner = static_cast<hkpEntity *>(sortedEntries[i].m_partner->getOwner());
                mergeIslandsIfNeeded(body, partner);
            }
        }

        hkAgentNnMachine_AppendTrack(body->getSimulationIsland()->m_agentNnTrack, agentTrack);

        if (newState == hkpMotion::MOTION_FIXED)
        {
            hkMotionState * ms = body->getRigidMotion()->getMotionState();
            hkSweptTransformUtil::freezeMotionState(world->m_dynamicsStepInfo.m_stepInfo.m_startTime, *ms);
            world->lockCriticalOperations();
            world->m_simulation->resetCollisionInformationForEntities(reinterpret_cast<hkpEntity **>(&body), 1, world, hkpSimulation::RESET_ALL);
            hkpSimulation::collideEntitiesBroadPhaseDiscrete(reinterpret_cast<hkpEntity **>(&body), 1, world);
            hkpWorldCallbackUtil::fireInactiveEntityMoved(body->m_world, body);
            world->unlockCriticalOperations();
        }

        world->updateCollisionFilterOnEntity(body, collisionFilterUpdateMode, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
        world->blockExecutingPendingOperations(false);
        world->attemptToExecutePendingOperations(true);
    }
    else
    {
        replaceMotionObject(body, newState, newIsDynamic, oldIsDyn, world);
        if (world)
        {
            world->updateCollisionFilterOnEntity(body, collisionFilterUpdateMode, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
        }
    }
    body->removeReference();
}

// 0x8403b960
void hkpWorldOperationUtil::replaceMotionObject(
    hkpRigidBody * body,
    hkpMotion::MotionType newState,
    hkBool newIsDynamic,
    hkBool oldIsDynamic,
    hkpWorld * world)
{
    if (body->getWorld())
    {
        body->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }

    if (newIsDynamic)
    {
        if (!oldIsDynamic)
        {
            hkpMotion * motion = body->getMotion();
            hkpMaxSizeMotion * savedMotion = motion->m_savedMotion;
#line 2124
            HK_ASSERT2(0xad675ddd, savedMotion, "Cannot change a fixed or keyframed body into a dynamic body if it has not been initially created as dynamic.");
            motion->getMotionStateAndVelocitiesAndDeactivationType(savedMotion);
            hkCheckDeterminismUtil::checkMt(0xf0000160, savedMotion->getNumInactiveFrames(0));
            hkCheckDeterminismUtil::checkMt(0xf0000161, savedMotion->getNumInactiveFrames(1));
            savedMotion->m_deactivationNumInactiveFrames[0] = 0;
            savedMotion->m_deactivationNumInactiveFrames[1] = 0;
            body->setQualityType(static_cast<hkpCollidableQualityType>(motion->m_savedQualityTypeIndex));
            hkString::memCpy16NonEmpty(&body->m_motion, savedMotion, sizeof(hkpMaxSizeMotion) / 16);
            hkString::memSet(hkAddByteOffset(&body->m_motion, sizeof(hkpMaxSizeMotion)), 0, 0);
            savedMotion->removeReference();
            body->setCachedShapeData(world, body->getCollidable()->getShape());
        }
        if (body->m_motion.getType() != newState && newState != hkpMotion::MOTION_DYNAMIC)
        {
            hkpMaxSizeMotion oldMotion;
            hkString::memCpy16NonEmpty(&oldMotion, &body->m_motion, sizeof(hkpMaxSizeMotion) / 16);
            hkMatrix3 inertiaLocal;
            hkpMotion * curMotion = &body->m_motion;
            curMotion->getInertiaLocal(inertiaLocal);
            hkMotionState * motionState = oldMotion.getMotionState();
            hkpRigidBody::createDynamicRigidMotion(
                newState,
                oldMotion.getPosition(),
                oldMotion.getRotation(),
                oldMotion.getMass(),
                inertiaLocal,
                oldMotion.getCenterOfMassLocal(),
                motionState->m_maxLinearVelocity,
                motionState->m_maxAngularVelocity,
                &body->m_motion);
            hkpMotion * newMotion = &body->m_motion;
            oldMotion.getMotionStateAndVelocitiesAndDeactivationType(newMotion);
            newMotion->setLinearDamping(oldMotion.getLinearDamping());
            newMotion->setAngularDamping(oldMotion.getAngularDamping());
        }
    }
    else
    {
        hkpMaxSizeMotion oldMotion;
        hkString::memCpy16NonEmpty(&oldMotion, &body->m_motion, sizeof(hkpMaxSizeMotion) / 16);
        hkpMotion * newMotion;
        if (newState == hkpMotion::MOTION_FIXED)
        {
            newMotion = new (&body->m_motion) hkpFixedRigidMotion(body->getPosition(), body->getRotation());
            newMotion->m_motionState = oldMotion.m_motionState;
            newMotion->m_deactivationIntegrateCounter = oldMotion.m_deactivationIntegrateCounter;
            if (oldMotion.m_motionState.getSweptTransform().getInvDeltaTime() != 0.0f)
            {
                float freezeTime = world
                    ? world->getCurrentTime()
                    : (oldMotion.m_motionState.getSweptTransform().getBaseTime() + (1.0f / oldMotion.m_motionState.getSweptTransform().getInvDeltaTime()));
                hkSweptTransformUtil::freezeMotionState(freezeTime, newMotion->m_motionState);
            }
        }
        else
        {
            newMotion = new (&body->m_motion) hkpKeyframedRigidMotion(body->getPosition(), body->getRotation());
            oldMotion.getMotionStateAndVelocitiesAndDeactivationType(newMotion);
        }

        if (oldIsDynamic)
        {
            hkUint16 memSize;
            {
                hkpMaxSizeMotion * savedMotion = new hkpMaxSizeMotion();
                memSize = savedMotion->m_memSizeAndFlags;
                hkString::memCpy16NonEmpty(savedMotion, &oldMotion, sizeof(hkpMaxSizeMotion) / 16);
                savedMotion->m_memSizeAndFlags = memSize;
                savedMotion->m_referenceCount = 1;
                newMotion->m_savedMotion = savedMotion;
                newMotion->m_savedQualityTypeIndex = static_cast<hkUint16>(body->getCollidable()->getQualityType());
                body->setCachedShapeData(world, body->getCollidable()->getShape());
            }
        }
        else
        {
            hkpKeyframedRigidMotion * oldKf = static_cast<hkpKeyframedRigidMotion *>(static_cast<hkpMotion *>(&oldMotion));
            static_cast<hkpKeyframedRigidMotion *>(newMotion)->setStoredMotion(oldKf->m_savedMotion);
            newMotion->m_savedQualityTypeIndex = oldKf->m_savedQualityTypeIndex;
        }
        body->m_solverData = 0;
        body->setQualityType(static_cast<hkpCollidableQualityType>(newState != hkpMotion::MOTION_FIXED ? 1 : 0));
    }

    body->m_collidable.setMotionState(body->getRigidMotion()->getMotionState());
    if (world)
    {
        hkpSolverInfo & solverInfo = world->m_dynamicsStepInfo.m_solverInfo;
        hkUint8 * flags = solverInfo.m_deactivationNumInactiveFramesSelectFlag;
        body->getMotion()->setWorldSelectFlagsNeg(flags[0], flags[1], solverInfo.m_deactivationNumInactiveFramesSelectFlag[2]);
    }
#line 2264
    HK_ASSERT2(0xad56bccd, body->m_collidable.m_allowedPenetrationDepth > 0.0f, "Incorrect motion after a call to setMotionType.");
#line 2265
    HK_ASSERT2(0xad56bcce, body->getRigidMotion()->m_motionState.m_objectRadius > 0.0f, "Incorrect motion after a call to setMotionType.");
}

/* ---------- private code */
