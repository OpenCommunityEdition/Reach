#pragma once
#ifndef __HKPWORLDOPERATIONQUEUE_H__
#define __HKPWORLDOPERATIONQUEUE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpWorld.h"

class hkpConstraintCollisionFilter;
class hkpConstraintInstance;
class hkpWorldObject;
class hkpShape;
class hkpPhantom;
class hkpEntity;
class hkpRigidBody;
class hkpAction;
class hkpSimulationIsland;
class hkAabb;
class hkVector4;

class hkpBodyOperation : public hkReferencedObject
{
public:
    enum ExecutionState
    {
        EXECUTE_BEFORE = 0,
        EXECUTE_AFTER = 1
    };

    struct UpdateInfo
    {
        UpdateInfo() : m_isActive(false) {}
        hkBool m_isActive;
    };

    virtual void execute(hkpEntity * entity, UpdateInfo & info) = 0;
};

struct hkpBodyOperationEntry
{
    hkpEntity * m_entity;
    hkpBodyOperation * m_operation;
    unsigned int m_priority;
    hkpBodyOperation::ExecutionState m_executionState;
};

namespace hkWorldOperation
{
    enum Type
    {
        ADD_ENTITY = 1,
        REMOVE_ENTITY = 2,
        UPDATE_ENTITY_BP = 3,
        SET_RIGID_BODY_MOTION_TYPE = 4,
        SET_WORLD_OBJECT_SHAPE = 5,
        ADD_ENTITY_BATCH = 6,
        REMOVE_ENTITY_BATCH = 7,
        ADD_CONSTRAINT = 8,
        REMOVE_CONSTRAINT = 9,
        ADD_ACTION = 10,
        REMOVE_ACTION = 11,
        MERGE_ISLANDS = 12,
        ADD_PHANTOM = 13,
        REMOVE_PHANTOM = 14,
        ADD_PHANTOM_BATCH = 15,
        REMOVE_PHANTOM_BATCH = 16,
        UPDATE_PHANTOM_BP = 17,
        UPDATE_FILTER_ON_ENTITY = 18,
        UPDATE_FILTER_ON_ENTITY_PAIR = 19,
        UPDATE_FILTER_ON_PHANTOM = 20,
        UPDATE_FILTER_ON_WORLD = 21,
        UPDATE_MOVED_BODY_INFO = 22,
        REINTEGRATE_AND_RECOLLIDE_ENTITY_BATCH = 23,
        SET_RIGID_BODY_POSITION_AND_ROTATION = 24,
        SET_RIGID_BODY_LINEAR_VELOCITY = 25,
        SET_RIGID_BODY_ANGULAR_VELOCITY = 26,
        APPLY_RIGID_BODY_LINEAR_IMPULSE = 27,
        APPLY_RIGID_BODY_POINT_IMPULSE = 28,
        APPLY_RIGID_BODY_ANGULAR_IMPULSE = 29,
        ADD_REFERENCE = 30,
        REMOVE_REFERENCE = 31,
        ACTIVATE_REGION = 32,
        ACTIVATE_ENTITY = 33,
        DEACTIVATE_ENTITY = 34,
        CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN = 35,
        USER_CALLBACK = 36
    };

    class UserCallback : public hkReferencedObject
    {
    public:
        virtual void worldOperationUserCallback(unsigned long userData) = 0;
    };

    struct BaseOperation
    {
        explicit BaseOperation(Type type);
        hkEnum<Type, unsigned char> m_type;
    };

    enum Result { POSTPONED, DONE };

    struct BiggestOperation : public BaseOperation
    {
        BiggestOperation() : BaseOperation(static_cast<Type>(0)) {}
        unsigned int m_data[4];
    };

    struct AddEntity : public BaseOperation
    {
        AddEntity();
        hkpEntity * m_entity;
        hkpEntityActivation m_activation;
    };

    struct RemoveEntity : public BaseOperation
    {
        RemoveEntity();
        hkpEntity * m_entity;
    };

    struct UpdateEntityBP : public BaseOperation
    {
        UpdateEntityBP();
        hkpEntity * m_entity;
    };

    struct SetRigidBodyMotionType : public BaseOperation
    {
        SetRigidBodyMotionType();
        hkpRigidBody * m_rigidBody;
        hkEnum<hkpMotion::MotionType, unsigned char> m_type;
        hkEnum<hkpEntityActivation, unsigned char> m_activationState;
        hkEnum<hkpUpdateCollisionFilterOnEntityMode, unsigned char> m_collisionFilterUpdateMode;
        hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollectionFilter;
    };

    struct SetWorldObjectShape : public BaseOperation
    {
        SetWorldObjectShape();
        hkpWorldObject * m_worldObject;
        hkpShape const * m_shape;
    };

    struct AddEntityBatch : public BaseOperation
    {
        AddEntityBatch();
        hkpEntity ** m_entities;
        hkUint16 m_numEntities;
        hkEnum<hkpEntityActivation, unsigned char> m_activation;
    };

    struct RemoveEntityBatch : public BaseOperation
    {
        RemoveEntityBatch();
        hkpEntity ** m_entities;
        hkUint16 m_numEntities;
    };

    struct AddConstraint : public BaseOperation
    {
        AddConstraint();
        hkpConstraintInstance * m_constraint;
    };

    struct RemoveConstraint : public BaseOperation
    {
        RemoveConstraint();
        hkpConstraintInstance * m_constraint;
    };

    struct AddAction : public BaseOperation
    {
        AddAction();
        hkpAction * m_action;
    };

    struct RemoveAction : public BaseOperation
    {
        RemoveAction();
        hkpAction * m_action;
    };

    struct MergeIslands : public BaseOperation
    {
        MergeIslands();
        hkpEntity * m_entities[2];
    };

    struct AddPhantom : public BaseOperation
    {
        AddPhantom();
        hkpPhantom * m_phantom;
    };

    struct RemovePhantom : public BaseOperation
    {
        RemovePhantom();
        hkpPhantom * m_phantom;
    };

    struct AddPhantomBatch : public BaseOperation
    {
        AddPhantomBatch();
        hkpPhantom ** m_phantoms;
        hkUint16 m_numPhantoms;
    };

    struct RemovePhantomBatch : public BaseOperation
    {
        RemovePhantomBatch();
        hkpPhantom ** m_phantoms;
        hkUint16 m_numPhantoms;
    };

    struct UpdatePhantomBP : public BaseOperation
    {
        UpdatePhantomBP();
        hkpPhantom * m_phantom;
        hkAabb const * m_aabb;
    };

    struct UpdateFilterOnEntity : public BaseOperation
    {
        UpdateFilterOnEntity();
        hkpEntity * m_entity;
        hkEnum<hkpUpdateCollisionFilterOnEntityMode, unsigned char> m_collisionFilterUpdateMode;
        hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollectionFilter;
    };

    struct UpdateFilterOnEntityPair : public BaseOperation
    {
        UpdateFilterOnEntityPair();
        hkpEntity * m_entityA;
        hkpEntity * m_entityB;
    };

    struct UpdateFilterOnPhantom : public BaseOperation
    {
        UpdateFilterOnPhantom();
        hkpPhantom * m_phantom;
        hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollectionFilter;
    };

    struct UpdateFilterOnWorld : public BaseOperation
    {
        UpdateFilterOnWorld();
        hkEnum<hkpUpdateCollisionFilterOnWorldMode, unsigned char> m_collisionFilterUpdateMode;
        hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollectionFilter;
    };

    struct UpdateMovedBodyInfo : public BaseOperation
    {
        UpdateMovedBodyInfo();
        hkpEntity * m_entity;
    };

    struct ReintegrateAndRecollideEntityBatch : public BaseOperation
    {
        ReintegrateAndRecollideEntityBatch();
        hkpEntity ** m_entities;
        hkUint16 m_numEntities;
        hkUint8 m_mode;
        hkEnum<hkpEntityActivation, unsigned char> m_activation;
    };

    struct SetRigidBodyPositionAndRotation : public BaseOperation
    {
        SetRigidBodyPositionAndRotation();
        hkpRigidBody * m_rigidBody;
        hkVector4 * m_posAndRot;
    };

    struct SetRigidBodyLinearVelocity : public BaseOperation
    {
        SetRigidBodyLinearVelocity();
        hkpRigidBody * m_rigidBody;
        float m_linVel[3];
    };

    struct SetRigidBodyAngularVelocity : public BaseOperation
    {
        SetRigidBodyAngularVelocity();
        hkpRigidBody * m_rigidBody;
        float m_angVel[3];
    };

    struct ApplyRigidBodyLinearImpulse : public BaseOperation
    {
        ApplyRigidBodyLinearImpulse();
        hkpRigidBody * m_rigidBody;
        float m_impulse[3];
    };

    struct ApplyRigidBodyPointImpulse : public BaseOperation
    {
        ApplyRigidBodyPointImpulse();
        hkpRigidBody * m_rigidBody;
        hkVector4 * m_pointAndImpulse;
    };

    struct ApplyRigidBodyAngularImpulse : public BaseOperation
    {
        ApplyRigidBodyAngularImpulse();
        hkpRigidBody * m_rigidBody;
        float m_impulse[3];
    };

    struct AddReference : public BaseOperation
    {
        AddReference();
        hkReferencedObject * m_worldObject;
    };

    struct RemoveReference : public BaseOperation
    {
        RemoveReference();
        hkReferencedObject * m_worldObject;
    };

    struct ActivateRegion : public BaseOperation
    {
        ActivateRegion();
        hkAabb * m_aabb;
    };

    struct ActivateEntity : public BaseOperation
    {
        ActivateEntity();
        hkpEntity * m_entity;
    };

    struct DeactivateEntity : public BaseOperation
    {
        DeactivateEntity();
        hkpEntity * m_entity;
    };

    struct ConstraintCollisionFilterConstraintBroken : public BaseOperation
    {
        ConstraintCollisionFilterConstraintBroken()
            : BaseOperation(CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN)
        {
        }

        hkpConstraintCollisionFilter * m_filter;
        hkpConstraintInstance * m_constraint;
        hkBool m_broken;
    };

    struct UserCallbackOperation : public BaseOperation
    {
        UserCallbackOperation();
        UserCallback * m_userCallback;
        unsigned long m_userData;
    };
}

struct hkpDebugInfoOnPendingOperationQueues
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpDebugInfoOnPendingOperationQueues) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpDebugInfoOnPendingOperationQueues)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Util/hkpWorldOperationQueue.h", 492))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpDebugInfoOnPendingOperationQueues));
        }
    }

    hkpDebugInfoOnPendingOperationQueues(hkArray<hkWorldOperation::BiggestOperation> * pending)
        : m_pending(pending)
        , m_nextPendingOperationIndex(0)
        , m_nextQueue(HK_NULL)
        , m_prevQueue(HK_NULL)
    {
    }

    static hkpDebugInfoOnPendingOperationQueues * getLastQueue(hkpDebugInfoOnPendingOperationQueues * queue)
    {
        while (queue->m_nextQueue != HK_NULL)
        {
            queue = queue->m_nextQueue;
        }
        return queue;
    }

    static void init(hkpWorld * world);
    static void cleanup(hkpWorld * world);
    static void updateNextPendingOperationIndex(hkpWorld * world, int index);
    static void addNextPendingOperationQueue(hkpWorld * world, hkArray<hkWorldOperation::BiggestOperation> * tmpOldPending);
    static void removeLastPendingOperationQueue(hkpWorld * world, hkArray<hkWorldOperation::BiggestOperation> * tmpOldPending);
    static int getNumPendingOperationQueues(hkpWorld * world);
    static hkWorldOperation::BaseOperation const * findFirstPendingIslandMerge(hkpWorld * world, hkpSimulationIsland * isleA, hkpSimulationIsland * isleB);
    static hkBool const areEmpty(hkpWorld * world);

    hkArray<hkWorldOperation::BiggestOperation> * m_pending;
    int m_nextPendingOperationIndex;
    hkpDebugInfoOnPendingOperationQueues * m_nextQueue;
    hkpDebugInfoOnPendingOperationQueues * m_prevQueue;
};

class hkpWorldOperationQueue
{
public:
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpWorldOperationQueue) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpWorldOperationQueue)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Util/hkpWorldOperationQueue.h", 458))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpWorldOperationQueue));
        }
    }
    explicit hkpWorldOperationQueue(hkpWorld * world);
    ~hkpWorldOperationQueue();

    void queueOperation(hkWorldOperation::BaseOperation const & operation);
    void queueBodyOperation(hkpEntity * entity, hkpBodyOperation * operation, int priority, hkpBodyOperation::ExecutionState executionState);
    void executeAllPendingBodyOperations();
    void executeAllPending();

    hkArray<hkWorldOperation::BiggestOperation> m_pending;
    hkpWorld * m_world;
    hkArray<hkWorldOperation::MergeIslands> m_islandMerges;
    hkArray<hkpBodyOperationEntry> m_pendingBodyOperations;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONQUEUE_H__

