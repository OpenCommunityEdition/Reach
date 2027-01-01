#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpConstraintCollisionFilter.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldObject.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Util\\hkpWorldOperationQueue.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void addReferenceTo(hkReferencedObject * obj);
void removeReferenceFrom(hkReferencedObject * obj);
bool hkpWorldBodyOperationQueueSortCmp(hkpBodyOperationEntry const & a, hkpBodyOperationEntry const & b);
hkBool islandLess(hkWorldOperation::MergeIslands const & mia, hkWorldOperation::MergeIslands const & mib);

/* ---------- globals */

/* ---------- public code */

hkpWorldOperationQueue::hkpWorldOperationQueue(hkpWorld * world)
{
    m_world = world;
}

hkpWorldOperationQueue::~hkpWorldOperationQueue()
{
}

void hkpWorldOperationQueue::queueOperation(hkWorldOperation::BaseOperation const & op)
{
    hkReferencedObject::lockAll();
    hkWorldOperation::BiggestOperation & newOp = m_pending.expandOne();
    m_world->m_pendingOperationsCount++;

    if (m_world &&
        m_world->m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED &&
        newOp.m_type != hkWorldOperation::MERGE_ISLANDS &&
        (m_world->m_multiThreadCheck.m_threadId == hkMultiThreadCheck::MARKED_RO || m_world->m_multiThreadCheck.m_threadId == hkMultiThreadCheck::UNMARKED))
    {
#line 63
        HK_WARN_ONCE(0x0f0e546a, "CriticalOperation executed. If you are running the physic on multiple threads, this results in a non deterministic simulation");
    }

    hkString::memCpy4(&newOp, &op, sizeof(hkWorldOperation::BiggestOperation) / 4);

    switch (newOp.m_type)
    {
    case hkWorldOperation::ADD_ENTITY:
    {
        hkWorldOperation::AddEntity & cop = reinterpret_cast<hkWorldOperation::AddEntity &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::REMOVE_ENTITY:
    {
        hkWorldOperation::RemoveEntity & cop = reinterpret_cast<hkWorldOperation::RemoveEntity &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::SET_RIGID_BODY_MOTION_TYPE:
    {
        hkWorldOperation::SetRigidBodyMotionType & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyMotionType &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::SET_WORLD_OBJECT_SHAPE:
    {
        hkWorldOperation::SetWorldObjectShape & cop = reinterpret_cast<hkWorldOperation::SetWorldObjectShape &>(newOp);
        addReferenceTo(cop.m_worldObject);
        cop.m_shape->addReference();
        break;
    }
    case hkWorldOperation::ADD_ENTITY_BATCH:
    {
        hkWorldOperation::AddEntityBatch & cop = reinterpret_cast<hkWorldOperation::AddEntityBatch &>(newOp);
        cop.m_entities = hkAllocateChunk<hkpEntity *>(cop.m_numEntities, 4);
        hkpEntity ** e;
        hkWorldOperation::AddEntityBatch const & src = reinterpret_cast<hkWorldOperation::AddEntityBatch const &>(op);
        hkString::memCpy(cop.m_entities, src.m_entities, src.m_numEntities * sizeof(hkpEntity *));
        e = cop.m_entities;
        hkpEntity ** end = e + cop.m_numEntities;
        while (e < end)
        {
            addReferenceTo(*e++);
        }
        break;
    }
    case hkWorldOperation::REMOVE_ENTITY_BATCH:
    {
        hkWorldOperation::RemoveEntityBatch & cop = reinterpret_cast<hkWorldOperation::RemoveEntityBatch &>(newOp);
        cop.m_entities = hkAllocateChunk<hkpEntity *>(cop.m_numEntities, 4);
        hkpEntity ** e;
        hkWorldOperation::RemoveEntityBatch const & src = reinterpret_cast<hkWorldOperation::RemoveEntityBatch const &>(op);
        hkString::memCpy(cop.m_entities, src.m_entities, src.m_numEntities * sizeof(hkpEntity *));
        e = cop.m_entities;
        hkpEntity ** end = e + cop.m_numEntities;
        while (e < end)
        {
            addReferenceTo(*e++);
        }
        break;
    }
    case hkWorldOperation::ADD_CONSTRAINT:
    {
        hkWorldOperation::AddConstraint & cop = reinterpret_cast<hkWorldOperation::AddConstraint &>(newOp);
        addReferenceTo(cop.m_constraint);
        break;
    }
    case hkWorldOperation::REMOVE_CONSTRAINT:
    {
        hkWorldOperation::RemoveConstraint & cop = reinterpret_cast<hkWorldOperation::RemoveConstraint &>(newOp);
        addReferenceTo(cop.m_constraint);
        break;
    }
    case hkWorldOperation::ADD_ACTION:
    {
        hkWorldOperation::AddAction & cop = reinterpret_cast<hkWorldOperation::AddAction &>(newOp);
        addReferenceTo(cop.m_action);
        break;
    }
    case hkWorldOperation::REMOVE_ACTION:
    {
        hkWorldOperation::RemoveAction & cop = reinterpret_cast<hkWorldOperation::RemoveAction &>(newOp);
        addReferenceTo(cop.m_action);
        break;
    }
    case hkWorldOperation::MERGE_ISLANDS:
    {
        hkWorldOperation::MergeIslands & cop = reinterpret_cast<hkWorldOperation::MergeIslands &>(newOp);
        addReferenceTo(cop.m_entities[0]);
        addReferenceTo(cop.m_entities[1]);
        m_islandMerges.pushBack(cop);
        m_pending.popBack(1);
        break;
    }
    case hkWorldOperation::ADD_PHANTOM:
    {
        hkWorldOperation::AddPhantom & cop = reinterpret_cast<hkWorldOperation::AddPhantom &>(newOp);
        addReferenceTo(cop.m_phantom);
        break;
    }
    case hkWorldOperation::REMOVE_PHANTOM:
    {
        hkWorldOperation::RemovePhantom & cop = reinterpret_cast<hkWorldOperation::RemovePhantom &>(newOp);
        addReferenceTo(cop.m_phantom);
        break;
    }
    case hkWorldOperation::ADD_PHANTOM_BATCH:
    {
        hkWorldOperation::AddPhantomBatch & cop = reinterpret_cast<hkWorldOperation::AddPhantomBatch &>(newOp);
        cop.m_phantoms = hkAllocateChunk<hkpPhantom *>(cop.m_numPhantoms, 4);
        hkWorldOperation::AddPhantomBatch const & src = reinterpret_cast<hkWorldOperation::AddPhantomBatch const &>(op);
        hkString::memCpy(cop.m_phantoms, src.m_phantoms, src.m_numPhantoms * sizeof(hkpPhantom *));
        hkpPhantom ** p = cop.m_phantoms;
        hkpPhantom ** end = p + cop.m_numPhantoms;
        while (p < end)
        {
            addReferenceTo(*p++);
        }
        break;
    }
    case hkWorldOperation::REMOVE_PHANTOM_BATCH:
    {
        hkWorldOperation::RemovePhantomBatch & cop = reinterpret_cast<hkWorldOperation::RemovePhantomBatch &>(newOp);
        cop.m_phantoms = hkAllocateChunk<hkpPhantom *>(cop.m_numPhantoms, 4);
        hkWorldOperation::RemovePhantomBatch const & src = reinterpret_cast<hkWorldOperation::RemovePhantomBatch const &>(op);
        hkString::memCpy(cop.m_phantoms, src.m_phantoms, src.m_numPhantoms * sizeof(hkpPhantom *));
        hkpPhantom ** p = cop.m_phantoms;
        hkpPhantom ** end = p + cop.m_numPhantoms;
        while (p < end)
        {
            addReferenceTo(*p++);
        }
        break;
    }
    case hkWorldOperation::UPDATE_ENTITY_BP:
    {
        hkWorldOperation::UpdateEntityBP & cop = reinterpret_cast<hkWorldOperation::UpdateEntityBP &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::UPDATE_PHANTOM_BP:
    {
        hkWorldOperation::UpdatePhantomBP & cop = reinterpret_cast<hkWorldOperation::UpdatePhantomBP &>(newOp);
        hkWorldOperation::UpdatePhantomBP const & src = reinterpret_cast<hkWorldOperation::UpdatePhantomBP const &>(op);
        addReferenceTo(cop.m_phantom);
        cop.m_aabb = new hkAabb(src.m_aabb->m_min, src.m_aabb->m_max);
        break;
    }
    case hkWorldOperation::UPDATE_FILTER_ON_ENTITY:
    {
        hkWorldOperation::UpdateFilterOnEntity & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnEntity &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::UPDATE_FILTER_ON_ENTITY_PAIR:
    {
        hkWorldOperation::UpdateFilterOnEntityPair & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnEntityPair &>(newOp);
        addReferenceTo(cop.m_entityA);
        addReferenceTo(cop.m_entityB);
        break;
    }
    case hkWorldOperation::UPDATE_FILTER_ON_PHANTOM:
    {
        hkWorldOperation::UpdateFilterOnPhantom & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnPhantom &>(newOp);
        addReferenceTo(cop.m_phantom);
        break;
    }
    case hkWorldOperation::UPDATE_FILTER_ON_WORLD:
    {
        break;
    }
    case hkWorldOperation::REINTEGRATE_AND_RECOLLIDE_ENTITY_BATCH:
    {
        hkWorldOperation::ReintegrateAndRecollideEntityBatch & cop = reinterpret_cast<hkWorldOperation::ReintegrateAndRecollideEntityBatch &>(newOp);
        cop.m_entities = hkAllocateChunk<hkpEntity *>(cop.m_numEntities, 4);
        hkpEntity ** e;
        hkWorldOperation::ReintegrateAndRecollideEntityBatch const & src = reinterpret_cast<hkWorldOperation::ReintegrateAndRecollideEntityBatch const &>(op);
        hkString::memCpy(cop.m_entities, src.m_entities, src.m_numEntities * sizeof(hkpEntity *));
        e = cop.m_entities;
        hkpEntity ** end = e + cop.m_numEntities;
        while (e < end)
        {
            addReferenceTo(*e++);
        }
        break;
    }
    case hkWorldOperation::UPDATE_MOVED_BODY_INFO:
    {
        hkWorldOperation::UpdateMovedBodyInfo & cop = reinterpret_cast<hkWorldOperation::UpdateMovedBodyInfo &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::SET_RIGID_BODY_POSITION_AND_ROTATION:
    {
        hkWorldOperation::SetRigidBodyPositionAndRotation & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyPositionAndRotation &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::SET_RIGID_BODY_LINEAR_VELOCITY:
    {
        hkWorldOperation::SetRigidBodyLinearVelocity & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyLinearVelocity &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::SET_RIGID_BODY_ANGULAR_VELOCITY:
    {
        hkWorldOperation::SetRigidBodyAngularVelocity & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyAngularVelocity &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::APPLY_RIGID_BODY_LINEAR_IMPULSE:
    {
        hkWorldOperation::ApplyRigidBodyLinearImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyLinearImpulse &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::APPLY_RIGID_BODY_POINT_IMPULSE:
    {
        hkWorldOperation::ApplyRigidBodyPointImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyPointImpulse &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::APPLY_RIGID_BODY_ANGULAR_IMPULSE:
    {
        hkWorldOperation::ApplyRigidBodyAngularImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyAngularImpulse &>(newOp);
        addReferenceTo(cop.m_rigidBody);
        break;
    }
    case hkWorldOperation::ADD_REFERENCE:
    {
        hkWorldOperation::AddReference & cop = reinterpret_cast<hkWorldOperation::AddReference &>(newOp);
        addReferenceTo(cop.m_worldObject);
        m_pending.popBack(1);
        m_world->m_pendingOperationsCount--;
        break;
    }
    case hkWorldOperation::REMOVE_REFERENCE:
    {
        hkWorldOperation::RemoveReference & cop = reinterpret_cast<hkWorldOperation::RemoveReference &>(newOp);
#line 329
        HK_ASSERT2(0xad67ddbb, cop.m_worldObject->getReferenceCount() > 1, "Error. Deleting a hkpWorldObject which is still in hkpWorld.");
        removeReferenceFrom(cop.m_worldObject);
        m_pending.popBack(1);
        m_world->m_pendingOperationsCount--;
        break;
    }
    case hkWorldOperation::ACTIVATE_REGION:
    {
        break;
    }
    case hkWorldOperation::ACTIVATE_ENTITY:
    {
        hkWorldOperation::ActivateEntity & cop = reinterpret_cast<hkWorldOperation::ActivateEntity &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::DEACTIVATE_ENTITY:
    {
        hkWorldOperation::DeactivateEntity & cop = reinterpret_cast<hkWorldOperation::DeactivateEntity &>(newOp);
        addReferenceTo(cop.m_entity);
        break;
    }
    case hkWorldOperation::CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN:
    {
        hkWorldOperation::ConstraintCollisionFilterConstraintBroken & cop = reinterpret_cast<hkWorldOperation::ConstraintCollisionFilterConstraintBroken &>(newOp);
        cop.m_filter->addReference();
        cop.m_constraint->addReference();
        break;
    }
    case hkWorldOperation::USER_CALLBACK:
    {
        hkWorldOperation::UserCallbackOperation & cop = reinterpret_cast<hkWorldOperation::UserCallbackOperation &>(newOp);
        addReferenceTo(cop.m_userCallback);
        break;
    }
    default:
    {
#line 370
        HK_ASSERT2(0xf0ff0062, 0, "Unknown/invalid operation type");
        break;
    }
    }

    hkReferencedObject::unlockAll();
}

void addReferenceTo(hkReferencedObject * obj)
{
    obj->addReference();
}

void removeReferenceFrom(hkReferencedObject * obj)
{
    obj->removeReference();
}

void hkpWorldOperationQueue::queueBodyOperation(hkpEntity * entity, hkpBodyOperation * operation, int priority, hkpBodyOperation::ExecutionState executionState)
{
    hkReferencedObject::lockAll();
    m_world->m_pendingBodyOperationsCount++;
    hkpBodyOperationEntry & entry = m_pendingBodyOperations.expandOne();
    entry.m_entity = entity;
    entry.m_operation = operation;
    entry.m_priority = priority;
    entry.m_executionState = executionState;
    entity->addReference();
    operation->addReference();
    hkReferencedObject::unlockAll();
}

bool hkpWorldBodyOperationQueueSortCmp(hkpBodyOperationEntry const & a, hkpBodyOperationEntry const & b)
{
    if (a.m_entity == b.m_entity)
    {
        return a.m_priority > b.m_priority;
    }
    else
    {
        return a.m_entity->getUid() < b.m_entity->getUid();
    }
}

void hkpWorldOperationQueue::executeAllPendingBodyOperations()
{
    while (m_pendingBodyOperations.getSize() != 0)
    {
        hkArray<hkpBodyOperationEntry> pending;
        pending.swap(m_pendingBodyOperations);
        m_world->m_pendingBodyOperationsCount = 0;
        m_pendingBodyOperations.reserve(16);
        hkAlgorithm::quickSort(pending.begin(), pending.getSize(), hkpWorldBodyOperationQueueSortCmp);
        for (int i = 0; i < pending.getSize(); i++)
        {
            hkpBodyOperation::UpdateInfo info;
            info.m_isActive = false;
            hkpBodyOperationEntry & boe = pending[i];
            hkpEntity * entity = boe.m_entity;
            hkpBodyOperation * operation = boe.m_operation;
            operation->execute(entity, info);
        }
        hkReferencedObject::lockAll();
        for (int i = 0; i < pending.getSize(); i++)
        {
            hkpBodyOperationEntry & boe = pending[i];
            hkpEntity * entity = boe.m_entity;
            hkpBodyOperation * operation = boe.m_operation;
            entity->removeReferenceLockUnchecked();
            operation->removeReferenceLockUnchecked();
        }
        hkReferencedObject::unlockAll();
        pending.clear();
    }
}

void hkpWorldOperationQueue::executeAllPending()
{
    hkReferencedObject::lockAll();
#line 478
    HK_ASSERT(0xad000100, m_pending.getSize() || m_islandMerges.getSize());
#line 479
    HK_ASSERT2(0xad005002, !m_world->areCriticalOperationsLocked() && !m_world->m_blockExecutingPendingOperations, "Attempting to execute pending operations while the world is still hkpWorld::areCriticalOperationsLocked() or blocked by hkpWorld::m_blockExecutingPendingOperations.");

    hkArray<hkWorldOperation::BiggestOperation> tmpPending;
    tmpPending.swap(m_pending);
    hkpDebugInfoOnPendingOperationQueues::addNextPendingOperationQueue(m_world, &tmpPending);
    m_world->m_pendingOperationQueueCount++;

    if (m_islandMerges.getSize() != 0)
    {
        hkAlgorithm::quickSort(m_islandMerges.begin(), m_islandMerges.getSize(), islandLess);
        while (m_islandMerges.getSize() != 0)
        {
            hkWorldOperation::MergeIslands cop = m_islandMerges.back();
            m_islandMerges.popBack(1);
            if (cop.m_entities[0]->getWorld() == m_world && cop.m_entities[1]->getWorld() == m_world)
            {
                hkpWorldOperationUtil::mergeIslandsIfNeeded(cop.m_entities[0], cop.m_entities[1]);
            }
            removeReferenceFrom(cop.m_entities[0]);
            removeReferenceFrom(cop.m_entities[1]);
        }
    }

    for (int i = 0; i < tmpPending.getSize(); i++)
    {
        hkpDebugInfoOnPendingOperationQueues::updateNextPendingOperationIndex(m_world, i + 1);
        hkWorldOperation::BiggestOperation & op = tmpPending[i];
        switch (op.m_type)
        {
        case hkWorldOperation::ADD_ENTITY:
        {
            hkWorldOperation::AddEntity & cop = reinterpret_cast<hkWorldOperation::AddEntity &>(op);
            if (cop.m_entity->getWorld() == HK_NULL)
            {
                m_world->addEntity(cop.m_entity, cop.m_activation);
            }
            else
            {
#line 536
                HK_WARN_ONCE(0xf0ff00a0, "Attempting to add an entity twice)");
            }
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::REMOVE_ENTITY:
        {
            hkWorldOperation::RemoveEntity & cop = reinterpret_cast<hkWorldOperation::RemoveEntity &>(op);
            if (cop.m_entity->getWorld() == m_world)
            {
                m_world->removeEntity(cop.m_entity);
            }
            else
            {
#line 553
                HK_WARN_ONCE(0xf0ff00a1, "Attempting to remove an entity twice)");
            }
#line 556
            HK_ASSERT2(0xf0ff009f, cop.m_entity->getWorld() == HK_NULL, "Warning: have you removed an entity and then immediately added it to another world in a callback ?");
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::SET_RIGID_BODY_MOTION_TYPE:
        {
            hkWorldOperation::SetRigidBodyMotionType & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyMotionType &>(op);
            cop.m_rigidBody->setMotionType(cop.m_type, cop.m_activationState, cop.m_collisionFilterUpdateMode);
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::SET_WORLD_OBJECT_SHAPE:
        {
            hkWorldOperation::SetWorldObjectShape & cop = reinterpret_cast<hkWorldOperation::SetWorldObjectShape &>(op);
            cop.m_worldObject->setShape(cop.m_shape);
            removeReferenceFrom(cop.m_worldObject);
            cop.m_shape->removeReference();
            break;
        }
        case hkWorldOperation::ADD_ENTITY_BATCH:
        {
            hkWorldOperation::AddEntityBatch & cop = reinterpret_cast<hkWorldOperation::AddEntityBatch &>(op);
            m_world->addEntityBatch(cop.m_entities, cop.m_numEntities, cop.m_activation);
            hkReferencedObject::removeReferences(cop.m_entities, cop.m_numEntities, 4);
            hkDeallocateChunk(cop.m_entities, cop.m_numEntities, 4);
            break;
        }
        case hkWorldOperation::REMOVE_ENTITY_BATCH:
        {
            hkWorldOperation::RemoveEntityBatch & cop = reinterpret_cast<hkWorldOperation::RemoveEntityBatch &>(op);
            m_world->removeEntityBatch(cop.m_entities, cop.m_numEntities);
            hkReferencedObject::removeReferences(cop.m_entities, cop.m_numEntities, 4);
            hkDeallocateChunk(cop.m_entities, cop.m_numEntities, 4);
            break;
        }
        case hkWorldOperation::ADD_CONSTRAINT:
        {
            hkWorldOperation::AddConstraint & cop = reinterpret_cast<hkWorldOperation::AddConstraint &>(op);
            if (cop.m_constraint->getOwner() == HK_NULL)
            {
                if (cop.m_constraint->getEntityA()->getWorld() == m_world &&
                    cop.m_constraint->getEntityB()->getWorld() == m_world)
                {
                    m_world->addConstraint(cop.m_constraint);
                }
            }
            else
            {
#line 610
                HK_WARN_ONCE(0xf0ff00a2, "Attempting to add a constraint twice)");
            }
            removeReferenceFrom(cop.m_constraint);
            break;
        }
        case hkWorldOperation::REMOVE_CONSTRAINT:
        {
            hkWorldOperation::RemoveConstraint & cop = reinterpret_cast<hkWorldOperation::RemoveConstraint &>(op);
            if (cop.m_constraint->getOwner() != HK_NULL)
            {
                m_world->removeConstraint(cop.m_constraint);
            }
            else
            {
#line 627
                HK_WARN_ONCE(0xf0ff00a3, "Attempting to remove a constraint twice)");
            }
            cop.m_constraint->removeReference();
            break;
        }
        case hkWorldOperation::ADD_ACTION:
        {
            hkWorldOperation::AddAction & cop = reinterpret_cast<hkWorldOperation::AddAction &>(op);
            if (cop.m_action->getWorld() == HK_NULL)
            {
                hkBool ok = true;
                hkArray<hkpEntity *> entities;
                cop.m_action->getEntities(entities);
                for (int j = 0; j < entities.getSize(); j++)
                {
                    if (entities[j]->getWorld() != m_world)
                    {
                        ok = false;
                        break;
                    }
                }
                if (ok)
                {
                    m_world->addAction(cop.m_action);
                }
            }
            else
            {
#line 659
                HK_WARN_ONCE(0xf0ff00d2, "Attempting to add an action twice)");
            }
            cop.m_action->removeReference();
            break;
        }
        case hkWorldOperation::REMOVE_ACTION:
        {
            hkWorldOperation::RemoveAction & cop = reinterpret_cast<hkWorldOperation::RemoveAction &>(op);
            if (cop.m_action->getSimulationIsland() != HK_NULL)
            {
                m_world->removeAction(cop.m_action);
            }
            else
            {
#line 676
                HK_WARN_ONCE(0xf0ff00a3, "Attempting to remove a action twice)");
            }
            cop.m_action->removeReference();
            break;
        }
        case hkWorldOperation::MERGE_ISLANDS:
        {
#line 686
            HK_ASSERT2(0xad805130, false, "Merge island operations cannot be placed on the standard pending-operations queue.");
            break;
        }
        case hkWorldOperation::ADD_PHANTOM:
        {
            hkWorldOperation::AddPhantom & cop = reinterpret_cast<hkWorldOperation::AddPhantom &>(op);
            if (cop.m_phantom->getWorld() == HK_NULL)
            {
                m_world->addPhantom(cop.m_phantom);
            }
            else
            {
#line 701
                HK_WARN_ONCE(0xf0ff00a0, "Attempting to add a phantom twice)");
            }
            removeReferenceFrom(cop.m_phantom);
            break;
        }
        case hkWorldOperation::REMOVE_PHANTOM:
        {
            hkWorldOperation::RemovePhantom & cop = reinterpret_cast<hkWorldOperation::RemovePhantom &>(op);
            if (cop.m_phantom->getWorld() == m_world)
            {
                m_world->removePhantom(cop.m_phantom);
            }
            else
            {
#line 718
                HK_WARN_ONCE(0xf0ff00a1, "Attempting to remove a phantom twice)");
            }
#line 721
            HK_ASSERT2(0xf0ff009f, cop.m_phantom->getWorld() == HK_NULL, "Warning: have you removed a phantom and then immediately added it to another world in a callback ?");
            removeReferenceFrom(cop.m_phantom);
            break;
        }
        case hkWorldOperation::ADD_PHANTOM_BATCH:
        {
            hkWorldOperation::AddPhantomBatch & cop = reinterpret_cast<hkWorldOperation::AddPhantomBatch &>(op);
            m_world->addPhantomBatch(cop.m_phantoms, cop.m_numPhantoms);
            hkReferencedObject::removeReferences(cop.m_phantoms, cop.m_numPhantoms, 4);
            hkDeallocateChunk(cop.m_phantoms, cop.m_numPhantoms, 4);
            break;
        }
        case hkWorldOperation::REMOVE_PHANTOM_BATCH:
        {
            hkWorldOperation::RemovePhantomBatch & cop = reinterpret_cast<hkWorldOperation::RemovePhantomBatch &>(op);
            m_world->removePhantomBatch(cop.m_phantoms, cop.m_numPhantoms);
            hkReferencedObject::removeReferences(cop.m_phantoms, cop.m_numPhantoms, 4);
            hkDeallocateChunk(cop.m_phantoms, cop.m_numPhantoms, 4);
            break;
        }
        case hkWorldOperation::UPDATE_ENTITY_BP:
        {
            hkWorldOperation::UpdateEntityBP & cop = reinterpret_cast<hkWorldOperation::UpdateEntityBP &>(op);
            if (cop.m_entity->getWorld() == m_world)
            {
                hkpWorldOperationUtil::updateEntityBP(m_world, cop.m_entity);
            }
            else
            {
#line 755
                HK_WARN_ONCE(0xf0ff00a1, "Attempting to update broadphase of an entity which was removed from the world)");
            }
            cop.m_entity->removeReference();
            break;
        }
        case hkWorldOperation::UPDATE_PHANTOM_BP:
        {
            hkWorldOperation::UpdatePhantomBP & cop = reinterpret_cast<hkWorldOperation::UpdatePhantomBP &>(op);
            if (cop.m_phantom->getWorld() == m_world)
            {
                cop.m_phantom->updateBroadPhase(*cop.m_aabb);
            }
            else
            {
#line 772
                HK_WARN_ONCE(0xf0ff00a1, "Attempting to update broadphase of a phantom which was removed from the world)");
            }
            removeReferenceFrom(cop.m_phantom);
            delete const_cast<hkAabb *>(cop.m_aabb);
            break;
        }
        case hkWorldOperation::UPDATE_FILTER_ON_ENTITY:
        {
            hkWorldOperation::UpdateFilterOnEntity & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnEntity &>(op);
            if (cop.m_entity->getWorld() == m_world)
            {
                m_world->updateCollisionFilterOnEntity(cop.m_entity, cop.m_collisionFilterUpdateMode, cop.m_updateShapeCollectionFilter);
            }
            else
            {
#line 790
                HK_ASSERT2(0xf0ff00a4, cop.m_entity->getWorld() == HK_NULL, "Warning: have you removed an entity and then immediately added it to another world in a callback ?");
            }
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::UPDATE_FILTER_ON_ENTITY_PAIR:
        {
            hkWorldOperation::UpdateFilterOnEntityPair & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnEntityPair &>(op);
            if (cop.m_entityA->getWorld() == m_world && cop.m_entityB->getWorld() == m_world)
            {
                m_world->reenableCollisionBetweenEntityPair(cop.m_entityA, cop.m_entityB);
            }
            removeReferenceFrom(cop.m_entityA);
            removeReferenceFrom(cop.m_entityB);
            break;
        }
        case hkWorldOperation::UPDATE_FILTER_ON_PHANTOM:
        {
            hkWorldOperation::UpdateFilterOnPhantom & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnPhantom &>(op);
            if (cop.m_phantom->getWorld() == m_world)
            {
                m_world->updateCollisionFilterOnPhantom(cop.m_phantom, cop.m_updateShapeCollectionFilter);
            }
            else
            {
#line 817
                HK_ASSERT2(0xf0ff00a5, cop.m_phantom->getWorld() == HK_NULL, "Warning: have you removed an phantom and then immediately added it to another world in a callback ?");
            }
            removeReferenceFrom(cop.m_phantom);
            break;
        }
        case hkWorldOperation::UPDATE_FILTER_ON_WORLD:
        {
            hkWorldOperation::UpdateFilterOnWorld & cop = reinterpret_cast<hkWorldOperation::UpdateFilterOnWorld &>(op);
            m_world->updateCollisionFilterOnWorld(cop.m_collisionFilterUpdateMode, cop.m_updateShapeCollectionFilter);
            break;
        }
        case hkWorldOperation::UPDATE_MOVED_BODY_INFO:
        {
            hkWorldOperation::UpdateMovedBodyInfo & cop = reinterpret_cast<hkWorldOperation::UpdateMovedBodyInfo &>(op);
            hkpRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(cop.m_entity);
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::SET_RIGID_BODY_POSITION_AND_ROTATION:
        {
            hkWorldOperation::SetRigidBodyPositionAndRotation & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyPositionAndRotation &>(op);
            cop.m_rigidBody->setPositionAndRotation(cop.m_posAndRot[0], reinterpret_cast<hkQuaternion const &>(cop.m_posAndRot[1]));
            hkDeallocateChunk(cop.m_posAndRot, 2, 4);
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::SET_RIGID_BODY_LINEAR_VELOCITY:
        {
            hkWorldOperation::SetRigidBodyLinearVelocity & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyLinearVelocity &>(op);
            {
                hkVector4 v;
                v.set(cop.m_linVel[0], cop.m_linVel[1], cop.m_linVel[2], 0.0f);
                cop.m_rigidBody->setLinearVelocity(v);
            }
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::SET_RIGID_BODY_ANGULAR_VELOCITY:
        {
            hkWorldOperation::SetRigidBodyAngularVelocity & cop = reinterpret_cast<hkWorldOperation::SetRigidBodyAngularVelocity &>(op);
            {
                hkVector4 v;
                v.set(cop.m_angVel[0], cop.m_angVel[1], cop.m_angVel[2], 0.0f);
                cop.m_rigidBody->setAngularVelocity(v);
            }
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::APPLY_RIGID_BODY_LINEAR_IMPULSE:
        {
            hkVector4 v;
            hkWorldOperation::ApplyRigidBodyLinearImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyLinearImpulse &>(op);
            v.set(cop.m_impulse[0], cop.m_impulse[1], cop.m_impulse[2], 0.0f);
            cop.m_rigidBody->applyLinearImpulse(v);
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::APPLY_RIGID_BODY_POINT_IMPULSE:
        {
            hkWorldOperation::ApplyRigidBodyPointImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyPointImpulse &>(op);
            hkVector4 * point = &cop.m_pointAndImpulse[0];
            hkVector4 * impulse = &cop.m_pointAndImpulse[1];
            cop.m_rigidBody->applyPointImpulse(*impulse, *point);
            hkDeallocateChunk(cop.m_pointAndImpulse, 2, 4);
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::APPLY_RIGID_BODY_ANGULAR_IMPULSE:
        {
            hkVector4 v;
            hkWorldOperation::ApplyRigidBodyAngularImpulse & cop = reinterpret_cast<hkWorldOperation::ApplyRigidBodyAngularImpulse &>(op);
            v.set(cop.m_impulse[0], cop.m_impulse[1], cop.m_impulse[2], 0.0f);
            cop.m_rigidBody->applyAngularImpulse(v);
            removeReferenceFrom(cop.m_rigidBody);
            break;
        }
        case hkWorldOperation::ACTIVATE_REGION:
        {
            hkWorldOperation::ActivateRegion & cop = reinterpret_cast<hkWorldOperation::ActivateRegion &>(op);
            hkAabb * aabb = cop.m_aabb;
            m_world->activateRegion(*aabb);
            hkDeallocateChunk(cop.m_aabb, 1, 4);
            break;
        }
        case hkWorldOperation::ACTIVATE_ENTITY:
        {
            hkWorldOperation::ActivateEntity & cop = reinterpret_cast<hkWorldOperation::ActivateEntity &>(op);
            cop.m_entity->activate();
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::DEACTIVATE_ENTITY:
        {
            hkWorldOperation::DeactivateEntity & cop = reinterpret_cast<hkWorldOperation::DeactivateEntity &>(op);
#line 909
            HK_ASSERT2(0xad367838, cop.m_entity->getWorld() == m_world || cop.m_entity->getWorld() == HK_NULL, "Deactivating an entity in a different world, than that in which the deactivation function was initally called.");
            if (cop.m_entity->getWorld() == m_world)
            {
                cop.m_entity->deactivate();
            }
            removeReferenceFrom(cop.m_entity);
            break;
        }
        case hkWorldOperation::CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN:
        {
            hkWorldOperation::ConstraintCollisionFilterConstraintBroken & cop = reinterpret_cast<hkWorldOperation::ConstraintCollisionFilterConstraintBroken &>(op);
            cop.m_filter->_constraintBreakingCallbackImmediate(cop.m_constraint, cop.m_broken);
            removeReferenceFrom(cop.m_filter);
            removeReferenceFrom(cop.m_constraint);
            break;
        }
        case hkWorldOperation::REINTEGRATE_AND_RECOLLIDE_ENTITY_BATCH:
        {
            hkWorldOperation::ReintegrateAndRecollideEntityBatch & cop = reinterpret_cast<hkWorldOperation::ReintegrateAndRecollideEntityBatch &>(op);
            hkpEntity ** stop;
            hkpEntity ** e;
            {
                hkpEntity ** end = cop.m_entities + cop.m_numEntities - 1;
                int numEntities = cop.m_numEntities;
                for (hkpEntity ** it = end; it >= cop.m_entities; it--)
                {
                    if ((*it)->getWorld() != m_world)
                    {
                        hkAlgorithm::swap(*it, *end);
                        end--;
                        numEntities--;
                    }
                }
                if (numEntities != 0)
                {
                    m_world->m_simulation->reintegrateAndRecollideEntities(cop.m_entities, numEntities, m_world, cop.m_mode);
                }
            }
            e = cop.m_entities;
            stop = e + cop.m_numEntities;
            while (e < stop)
            {
                removeReferenceFrom(*e++);
            }
            hkDeallocateChunk(cop.m_entities, cop.m_numEntities, 4);
            break;
        }
        case hkWorldOperation::USER_CALLBACK:
        {
            hkWorldOperation::UserCallbackOperation & cop = reinterpret_cast<hkWorldOperation::UserCallbackOperation &>(op);
            cop.m_userCallback->worldOperationUserCallback(cop.m_userData);
            removeReferenceFrom(cop.m_userCallback);
            break;
        }
        default:
        {
#line 974
            HK_ASSERT2(0xf0ff0063, 0, "Unknown/invalid operation type");
            break;
        }
        }

#line 978
        HK_ASSERT2(0xad005001, !m_world->areCriticalOperationsLocked() && !m_world->m_blockExecutingPendingOperations, "An operation executed from the pending list did not properly set hkpWorld::areCriticalOperationsLocked() or hkpWorld::m_blockExecutingPendingOperations state to its initial value");

        if (m_pending.getSize() != 0)
        {
#line 985
            HK_ASSERT2(0xadbc6bec, 0, "Internal inconsistency. Should be safe to ignore. One of critical operations did not execute pending operation at its end.");
            executeAllPending();
        }
    }

    hkpDebugInfoOnPendingOperationQueues::removeLastPendingOperationQueue(m_world, &tmpPending);
    tmpPending.swap(m_pending);
    m_pending.clear();
    m_world->m_pendingOperationQueueCount--;
    hkReferencedObject::unlockAll();
}

hkBool islandLess(hkWorldOperation::MergeIslands const & mia, hkWorldOperation::MergeIslands const & mib)
{
#line 452
    HK_ASSERT2(0xad6ae78d, mia.m_entities[0]->getWorld() && mia.m_entities[1]->getWorld() && mib.m_entities[0]->getWorld() && mib.m_entities[1]->getWorld(), "Internal error: all entities in the hkWorldOperation::MergeIslands are expected to be still in the world.");
    unsigned int ida = mia.m_entities[0]->getSimulationIsland()->m_storageIndex;
    unsigned int idb = mib.m_entities[0]->getSimulationIsland()->m_storageIndex;
    return (ida < idb) || (ida == idb && mia.m_entities[1]->getSimulationIsland()->m_storageIndex < mib.m_entities[1]->getSimulationIsland()->m_storageIndex);
}

void hkpDebugInfoOnPendingOperationQueues::init(hkpWorld * world)
{
#line 1004
    HK_ASSERT2(0x46f20434, world->m_pendingOperations != HK_NULL, "Internal: Just checking");
    world->m_pendingOperationQueues = new hkpDebugInfoOnPendingOperationQueues(&world->m_pendingOperations->m_pending);
}

void hkpDebugInfoOnPendingOperationQueues::cleanup(hkpWorld * world)
{
#line 1010
    HK_ASSERT2(0x0ead067a, world->m_pendingOperationQueues && world->m_pendingOperationQueues->m_prevQueue == HK_NULL, "Internal error: upon world deletion all pending operations should have been processed and only the initial pendingQueue should be still allocated.");
#line 1011
    HK_ASSERT2(0x51891395, world->m_pendingOperationQueues->m_nextPendingOperationIndex >= world->m_pendingOperationQueues->m_pending->getSize(), "Internal error: upon world deletion all pending operations should have been processed and only the initial pendingQueue should be still allocated.");
#line 1012
    HK_ASSERT2(0x0ddd874f, world->m_pendingOperationQueues->m_pending->getSize() == 0, "Internal error: upon world deletion all pending operations should have been processed and only the initial pendingQueue should be still allocated.");
    delete world->m_pendingOperationQueues;
    world->m_pendingOperationQueues = HK_NULL;
}

void hkpDebugInfoOnPendingOperationQueues::updateNextPendingOperationIndex(hkpWorld * world, int index)
{
    hkpDebugInfoOnPendingOperationQueues * queue = world->m_pendingOperationQueues;
    queue = getLastQueue(queue);
#line 1022
    HK_ASSERT(0x11d42988, queue->m_prevQueue);
#line 1023
    HK_ASSERT2(0x2fe7bab4, queue->m_prevQueue->m_nextPendingOperationIndex < index, "Internal: just checking");
    queue->m_prevQueue->m_nextPendingOperationIndex = index;
}

void hkpDebugInfoOnPendingOperationQueues::addNextPendingOperationQueue(hkpWorld * world, hkArray<hkWorldOperation::BiggestOperation> * tmpOldPending)
{
    hkpDebugInfoOnPendingOperationQueues * queue = world->m_pendingOperationQueues;
    queue = getLastQueue(queue);
#line 1032
    HK_ASSERT(0x03dde1b3, queue->m_nextQueue == HK_NULL);
#line 1033
    HK_ASSERT2(0x4d7fd5eb, queue->m_pending == &world->m_pendingOperations->m_pending, "Internal: checking whether current m_pending (operations) array is properly recoginzed by debug code.");
    queue->m_nextQueue = new hkpDebugInfoOnPendingOperationQueues(&world->m_pendingOperations->m_pending);
    queue->m_pending = tmpOldPending;
    queue->m_nextQueue->m_prevQueue = queue;
}

void hkpDebugInfoOnPendingOperationQueues::removeLastPendingOperationQueue(hkpWorld * world, hkArray<hkWorldOperation::BiggestOperation> * tmpOldPending)
{
    hkpDebugInfoOnPendingOperationQueues * queue = world->m_pendingOperationQueues;
    queue = getLastQueue(queue);
#line 1045
    HK_ASSERT(0x14b0aabb, queue->m_pending->getSize() == 0);
#line 1046
    HK_ASSERT(0x4befdd66, queue->m_prevQueue->m_nextPendingOperationIndex == queue->m_prevQueue->m_pending->getSize());
    queue->m_prevQueue->m_nextPendingOperationIndex = 0;
#line 1050
    HK_ASSERT2(0x4f5c18af, queue->m_prevQueue->m_pending == tmpOldPending, "Internal: checking whether current m_pending (operations) array is properly recoginzed by debug code.");
    queue->m_prevQueue->m_nextQueue = HK_NULL;
    queue->m_prevQueue->m_pending = &world->m_pendingOperations->m_pending;
    delete queue;
}

int hkpDebugInfoOnPendingOperationQueues::getNumPendingOperationQueues(hkpWorld * world)
{
    hkpDebugInfoOnPendingOperationQueues * queue = world->m_pendingOperationQueues;
    queue = getLastQueue(queue);
    int numQueues = 0;
    while (queue != HK_NULL)
    {
        numQueues++;
        queue = queue->m_prevQueue;
    }
    return numQueues;
}

hkWorldOperation::BaseOperation const * hkpDebugInfoOnPendingOperationQueues::findFirstPendingIslandMerge(hkpWorld * world, hkpSimulationIsland * isleA, hkpSimulationIsland * isleB)
{
#line 1081
    HK_ASSERT(0x653bc53f, world == isleA->m_world && world == isleB->m_world);
    hkArray<hkWorldOperation::MergeIslands> * pending = &world->m_pendingOperations->m_islandMerges;
    for (int i = 0; i < pending->getSize(); i++)
    {
        hkWorldOperation::MergeIslands & op = (*pending)[i];
        hkpSimulationIsland * opIsleA = op.m_entities[0]->getSimulationIsland();
        hkpSimulationIsland * opIsleB = op.m_entities[1]->getSimulationIsland();
        if (opIsleA == isleA && opIsleB == isleB)
        {
            return &op;
        }
        if (opIsleA == isleB && opIsleB == isleA)
        {
            return &op;
        }
    }
    return HK_NULL;
}

hkBool const hkpDebugInfoOnPendingOperationQueues::areEmpty(hkpWorld * world)
{
    hkpDebugInfoOnPendingOperationQueues * queue = world->m_pendingOperationQueues;
    queue = getLastQueue(queue);
    while (queue != HK_NULL)
    {
        if (queue->m_nextPendingOperationIndex < queue->m_pending->getSize())
        {
            return false;
        }
        queue = queue->m_prevQueue;
    }
    return true;
}

/* ---------- private code */
