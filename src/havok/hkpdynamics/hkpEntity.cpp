/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpPropertyClass.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpSphereMotion.h"
#include "havok/hkpdynamics/hkpBoxMotion.h"
#include "havok/hkpdynamics/hkpFixedRigidMotion.h"
#include "havok/hkpdynamics/hkpThinBoxMotion.h"
#include "havok/hkpdynamics/hkpCharacterMotion.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpLimitContactImpulseUtil.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkStatisticsCollectorUtil.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Entity\\hkpEntity.cpp"

/* ---------- definitions */

extern hkClass const hkpEntityClass;
extern hkClass const hkpWorldObjectClass;

namespace
{
    class cmpLessConstraint
    {
    public:
        cmpLessConstraint(hkpEntity const * entity)
            : m_entity(entity)
        {
        }

        bool operator()(hkpConstraintInstance * a, hkpConstraintInstance * b)
        {
            if (a->m_uid < b->m_uid)
            {
                return true;
            }
            if (a->m_uid > b->m_uid)
            {
                return false;
            }
            hkpEntity * otherA = a->getOtherEntity(m_entity);
            hkpEntity * otherB = b->getOtherEntity(m_entity);
            return otherA->getUid() < otherB->getUid();
        }

        hkpEntity const * m_entity;
    };
}

template<>
void hkCheckDeterminismUtil::checkMt<unsigned short>(int id, unsigned short const & value)
{
}

hkWorldOperation::BaseOperation::BaseOperation(Type type)
    : m_type(type)
{
}

hkWorldOperation::ActivateEntity::ActivateEntity()
    : BaseOperation(ACTIVATE_ENTITY)
{
}

hkWorldOperation::DeactivateEntity::DeactivateEntity()
    : BaseOperation(DEACTIVATE_ENTITY)
{
}

/* ---------- public code */

hkpEntity::hkpEntity(hkpShape const * shape)
    : hkpWorldObject(shape, BROAD_PHASE_ENTITY)
    , m_material()
    , m_constraintsMaster()
    , m_constraintsSlave()
    , m_constraintRuntime()
    , m_spuCollisionCallback()
    , m_motion()
    , m_contactListeners()
    , m_actions()
    , m_localFrame()
{
    m_storageIndex = static_cast<hkUint16>(-1);
    m_simulationIsland = HK_NULL;
    m_extendedListeners = HK_NULL;
    m_limitContactImpulseUtil = HK_NULL;
    m_uid = 0xffffffff;
    m_solverData = 0;
    m_numShapeKeysInContactPointProperties = 0;
    m_breakableBody = HK_NULL;
    m_damageMultiplier = 1.0f;
}

hkpEntity::hkpEntity(hkFinishLoadedObjectFlag flag)
    : hkpWorldObject(flag)
    , m_material(flag)
    , m_constraintsMaster()
    , m_constraintsSlave()
    , m_constraintRuntime()
    , m_spuCollisionCallback(flag)
    , m_motion(flag)
    , m_contactListeners()
    , m_actions()
    , m_localFrame(flag)
{
    if (flag.m_finishing)
    {
        void * motionStorage = &m_motion;
        switch (m_motion.getType())
        {
        case hkpMotion::MOTION_SPHERE_INERTIA:
            new (motionStorage) hkpSphereMotion(flag);
            break;
        case hkpMotion::MOTION_BOX_INERTIA:
            new (motionStorage) hkpBoxMotion(flag);
            break;
        case hkpMotion::MOTION_KEYFRAMED:
            new (motionStorage) hkpKeyframedRigidMotion(flag);
            break;
        case hkpMotion::MOTION_FIXED:
            new (motionStorage) hkpFixedRigidMotion(flag);
            break;
        case hkpMotion::MOTION_THIN_BOX_INERTIA:
            new (motionStorage) hkpThinBoxMotion(flag);
            break;
        case hkpMotion::MOTION_CHARACTER:
            new (motionStorage) hkpCharacterMotion(flag);
            break;
        default:
#line 91
            HK_ASSERT(0x5ba44035, 0);
            break;
        }
    }
}

void hkpEntity::setCachedShapeData(hkpWorld const * world, hkpShape const * shape)
{
    if (m_collidable.m_boundingVolumeData.hasAllocations())
    {
        m_collidable.m_boundingVolumeData.deallocate();
    }
    while (true)
    {
        if (!world)
        {
            break;
        }
        if (!shape)
        {
            break;
        }
        bool bvTree = false;
        hkpShapeContainer const * container;
        if (world->m_collisionDispatcher->hasAlternateType(shape->getType(), HK_SHAPE_COLLECTION))
        {
            container = shape->getContainer();
        }
        else if (world->m_collisionDispatcher->hasAlternateType(shape->getType(), HK_SHAPE_BV_TREE))
        {
            container = shape->getContainer();
            bvTree = true;
        }
        else
        {
            return;
        }
        if (isFixedOrKeyframed() && bvTree)
        {
            return;
        }
        int numChildShapes = container->getNumChildShapes();
        m_collidable.m_boundingVolumeData.allocate(numChildShapes);
        m_collidable.m_boundingVolumeData.invalidate();
        if (isFixed())
        {
            updateCachedAabb();
        }
        break;
    }
}

void hkpEntity::updateCachedAabb()
{
    if (m_world && m_collidable.m_shape)
    {
        hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        hkpEntity * entity = this;
        hkpEntityAabbUtil::entityBatchRecalcAabb(reinterpret_cast<hkpCollisionInput const *>(m_world->m_collisionInput), &entity, 1);
    }
}

void hkpEntity::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    collector->addChunk(hkStatisticsCollector::MEMORY_ARRAY, "constraintsSlave", m_constraintsSlave.begin(),
        m_constraintsSlave.getSize() * sizeof(hkpConstraintInstance *),
        m_constraintsSlave.getCapacity() * sizeof(hkpConstraintInstance *));
    hkStatisticsCollectorUtil::addClassContents(this, hkpEntityClass, collector);
    collector->addSmallArray("CollisionListnr", m_contactListeners);
    if (m_extendedListeners)
    {
        collector->addNormalChunk("ExtendedListenersStruct", m_extendedListeners, sizeof(ExtendedListeners), 0);
        collector->addSmallArray("EntityListeners", m_extendedListeners->m_entityListeners);
        collector->addSmallArray("ActivatonListners", m_extendedListeners->m_activationListeners);
    }
    collector->addReferencedObject("SavedMotion", m_motion.m_savedMotion, 0);
    hkpWorldObject::calcContentStatistics(collector, &hkpWorldObjectClass);
}

hkpEntity::~hkpEntity()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpLimitContactImpulseUtil * util = m_limitContactImpulseUtil;
    if (util)
    {
        removeContactListener(util);
        delete util;
        m_limitContactImpulseUtil = HK_NULL;
    }
#line 265
    HK_ASSERT(0xad000212, m_actions.isEmpty());
#line 266
    HK_ASSERT(0xad000213, m_constraintsMaster.isEmpty());
#line 267
    HK_ASSERT(0xad000214, m_constraintsSlave.isEmpty());
    hkpEntityCallbackUtil::fireEntityDeleted(this);
    delete m_extendedListeners;
#line 280
    HK_ASSERT2(0x140a19b8, getWorld() == HK_NULL, "removeReference() or destructor called while hkpEntity is still in simulation");
}

void hkpEntity::addEntityListener(hkpEntityListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!m_extendedListeners)
    {
        m_extendedListeners = new ExtendedListeners();
    }
    hkSmallArray<hkpEntityListener *> & arr = m_extendedListeners->m_entityListeners;
#line 294
    HK_ASSERT2(0x63a5ad5d, arr.indexOf( el ) < 0, "You tried to add an entity listener twice");
    int i = arr.indexOf(HK_NULL);
    if (i >= 0)
    {
        arr[i] = el;
    }
    else
    {
        arr.pushBack(el);
    }
}

void hkpEntity::removeEntityListener(hkpEntityListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!m_extendedListeners)
    {
        m_extendedListeners = new ExtendedListeners();
    }
    hkSmallArray<hkpEntityListener *> & arr = m_extendedListeners->m_entityListeners;
    int i = arr.indexOf(el);
#line 315
    HK_ASSERT2(0x79e1d7d7, i >= 0, "You tried to remove an entity listener, which was never added");
    arr[i] = HK_NULL;
}

void hkpEntity::addEntityActivationListener(hkpEntityActivationListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!m_extendedListeners)
    {
        m_extendedListeners = new ExtendedListeners();
    }
    hkSmallArray<hkpEntityActivationListener *> & arr = m_extendedListeners->m_activationListeners;
#line 328
    HK_ASSERT2(0x6515b54d, arr.indexOf( el ) < 0, "You tried to add an entity activation listener twice");
    int i = arr.indexOf(HK_NULL);
    if (i >= 0)
    {
        arr[i] = el;
    }
    else
    {
        arr.pushBack(el);
    }
}

void hkpEntity::removeEntityActivationListener(hkpEntityActivationListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 344
    HK_ASSERT2(0x271bc75a, m_extendedListeners, "You tried to remove an entity activation listener, which was never added");
    hkSmallArray<hkpEntityActivationListener *> & arr = m_extendedListeners->m_activationListeners;
    int i = arr.indexOf(el);
#line 348
    HK_ASSERT2(0x271bc759, i >= 0, "You tried to remove an entity activation listener, which was never added");
    arr[i] = HK_NULL;
}

void hkpEntity::addContactListener(hkpContactListener * cl)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 356
    HK_ASSERT2(0x6515b54e, m_contactListeners.indexOf( cl ) < 0, "You tried to add a contact listener twice");
    int i = m_contactListeners.indexOf(HK_NULL);
    if (i >= 0)
    {
        m_contactListeners[i] = cl;
    }
    else
    {
        m_contactListeners.pushBack(cl);
    }
}

void hkpEntity::removeContactListener(hkpContactListener * cl)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    int i = m_contactListeners.indexOf(cl);
#line 375
    HK_ASSERT2(0x403757e4, i >= 0, "You tried to remove a contact listener, which was never added");
    m_contactListeners[i] = HK_NULL;
}

hkpDynamicsContactMgr * hkpEntity::findContactMgrTo(hkpEntity const * entity) const
{
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = getLinkedCollidable()->getCollisionEntriesNonDeterministic();
    int num = entries.getSize();
    for (int i = 0; i < num; ++i)
    {
        hkpLinkedCollidable::CollisionEntry const & entry = entries[i];
        hkpLinkedCollidable * partner = entry.m_partner;
        if (partner == entity->getCollidable())
        {
            return static_cast<hkpDynamicsContactMgr *>(entry.m_agentEntry->m_contactMgr);
        }
    }
    return HK_NULL;
}

hkBool hkEntity_isActive(hkpEntity const * entity)
{
    if (entity->getSimulationIsland() == HK_NULL)
    {
        return false;
    }
    else
    {
        return entity->getSimulationIsland()->m_activeMark;
    }
}

hkBool hkpEntity::isActive() const
{
    return hkEntity_isActive(this);
}

void hkpEntity::activate()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000010, m_motion.getNumInactiveFrames(0));
    hkCheckDeterminismUtil::checkMt(0xf0000011, m_motion.getNumInactiveFrames(1));
    hkCheckDeterminismUtil::checkMt(0xf0000012, m_motion.m_deactivationNumInactiveFrames[0]);
    hkCheckDeterminismUtil::checkMt(0xf0000013, m_motion.m_deactivationNumInactiveFrames[1]);
    if (!hkEntity_isActive(this) && !isFixed() && m_world)
    {
        m_motion.m_deactivationNumInactiveFrames[0] = 0;
        m_motion.m_deactivationNumInactiveFrames[1] = 0;
        hkpWorldOperationUtil::markIslandActive(m_world, m_simulationIsland);
        hkUint8 const * selectFlags = m_world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
        m_motion.setWorldSelectFlagsNeg(selectFlags[0], selectFlags[1], m_world->m_dynamicsStepInfo.m_solverInfo.m_deactivationIntegrateCounter);
    }
}

void hkpEntity::deactivate()
{
#line 443
    HK_ASSERT2(0xf0ff0091, m_world, "hkpEntity::deactivate() called for hkpEntity which has not been added to an hkpWorld");
#line 444
    HK_ASSERT2(0xf0ff0092, !isFixed() || !hkEntity_isActive(this), "hkpEntity::deactivate() about to be executed for a fixed body");
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (hkEntity_isActive(this))
    {
        if (m_simulationIsland->m_isSparse || m_simulationIsland->m_splitCheckRequested)
        {
#line 452
            HK_ASSERT2(0xf02343de, !m_world->areCriticalOperationsLocked(), "You cannot call this function from a callback. Call deactivateAsCriticalOperation instead");
            unsigned int savedMinSize = m_world->m_minDesiredIslandSize;
            m_world->m_minDesiredIslandSize = 0;
            m_simulationIsland->m_isSparse = 0;
            m_simulationIsland->m_splitCheckRequested = 1;
            hkpWorldOperationUtil::splitSimulationIsland(m_world, m_simulationIsland);
            m_world->m_minDesiredIslandSize = savedMinSize;
        }
        for (int i = 0; i < m_simulationIsland->m_entities.getSize(); ++i)
        {
            hkpEntity * e = m_simulationIsland->m_entities[i];
            e->m_motion.m_deactivationRefPosition[0](3) = 3.40282e38f;
            e->m_motion.m_deactivationRefPosition[1](3) = 3.40282e38f;
        }
        hkpWorldOperationUtil::markIslandInactive(m_world, m_simulationIsland);
    }
}

void hkpEntity::activateAsCriticalOperation()
{
    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::ActivateEntity operation;
        operation.m_entity = this;
        m_world->queueOperation(operation);
    }
    else
    {
        activate();
    }
}

void hkpEntity::deactivateAsCriticalOperation()
{
    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::DeactivateEntity operation;
        operation.m_entity = this;
        m_world->queueOperation(operation);
    }
    else
    {
        deactivate();
    }
}

void hkpEntity::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpLimitContactImpulseUtil * util = m_limitContactImpulseUtil;
    if (util)
    {
        removeContactListener(util);
        delete util;
        m_limitContactImpulseUtil = HK_NULL;
    }
    if (m_motion.m_memSizeAndFlags)
    {
#line 527
        HK_WARN(0x234f224a, "Entity at address " << this << " was loaded from a packfile but has a user allocated hkMotionState.\nPlease call in-place destructor to deallocate.\n");
    }
    hkArray<hkpLinkedCollidable::CollisionEntry> & collisionEntries = getLinkedCollidable()->getCollisionEntriesNonDeterministic();
    if (collisionEntries.getSize() == 0)
    {
        collisionEntries.clearAndDeallocate();
    }
    else
    {
#line 539
        HK_ASSERT2(0x234f223a, 0, "Entity at address " << this << " has linked collidables with non-zero collision entries array.\nPlease call in-place destructor to deallocate.\n");
    }
    if (m_constraintsMaster.getSize() == 0)
    {
        m_constraintsMaster.clearAndDeallocate();
    }
    else
    {
#line 549
        HK_WARN(0x234f2249, "Entity at address " << this << " has non-zero m_constraintsMaster array.\nPlease call in-place destructor to deallocate.\n");
    }
    if (m_constraintsSlave.getSize() == 0)
    {
        m_constraintsSlave.clearAndDeallocate();
    }
    else
    {
#line 559
        HK_WARN(0x234f2248, "Entity at address " << this << " has non-zero m_constraintsSlave array.\nPlease call in-place destructor to deallocate.\n");
    }
    if (m_constraintRuntime.getSize() == 0)
    {
        m_constraintRuntime.clearAndDeallocate();
    }
    else
    {
#line 569
        HK_WARN(0x234f2247, "Entity at address " << this << " has non-zero m_constraintRuntime array.\nPlease call in-place destructor to deallocate.\n");
    }
    {
        hkBool found = false;
        for (int i = 0; i < m_contactListeners.getSize(); ++i)
        {
            if (m_contactListeners[i] != HK_NULL)
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            m_contactListeners.clearAndDeallocate();
        }
        else
        {
#line 592
            HK_WARN(0x234f2246, "Entity at address " << this << " has non-zero m_collisionListeners array.\nPlease call in-place destructor to deallocate.\n");
        }
    }
    hkBool hasActivationListeners = false;
    if (m_extendedListeners)
    {
        hkSmallArray<hkpEntityActivationListener *> & activationListeners = m_extendedListeners->m_activationListeners;
        for (int i = 0; i < activationListeners.getSize(); ++i)
        {
            if (activationListeners[i] != HK_NULL)
            {
                hasActivationListeners = true;
                break;
            }
        }
        if (!hasActivationListeners)
        {
            activationListeners.clearAndDeallocate();
        }
        else
        {
#line 617
            HK_WARN(0x234f224b, "Entity at address " << this << " has non-zero m_activationListeners array.\nPlease call in-place destructor to deallocate.\n");
        }
    }
    hkBool hasEntityListeners = false;
    if (m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & entityListeners = m_extendedListeners->m_entityListeners;
        for (int i = 0; i < entityListeners.getSize(); ++i)
        {
            if (entityListeners[i] != HK_NULL)
            {
                hasEntityListeners = true;
                break;
            }
        }
        if (!hasEntityListeners)
        {
            entityListeners.clearAndDeallocate();
        }
        else
        {
#line 643
            HK_WARN(0x234f224c, "Entity at address " << this << " has non-zero m_entityListeners array.\nPlease call in-place destructor to deallocate.\n");
        }
    }
    if (!hasActivationListeners && !hasEntityListeners)
    {
        delete m_extendedListeners;
        m_extendedListeners = HK_NULL;
    }
    if (m_actions.isEmpty())
    {
        m_actions.clearAndDeallocate();
    }
    else
    {
#line 663
        HK_WARN(0x234f224d, "Entity at address " << this << " has non-zero m_actions array.\nPlease call in-place destructor to deallocate.\n");
    }
}

int hkpEntity::getNumConstraints() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    return m_constraintsMaster.getSize() + m_constraintsSlave.getSize();
}

hkpConstraintInstance * hkpEntity::getConstraint(int i)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 676
    HK_ASSERT2(0x52bba259, i >=0 && i < getNumConstraints(), "Constraint index out of range.");
    return (i < m_constraintsMaster.getSize())
        ? m_constraintsMaster[i].m_constraint
        : m_constraintsSlave[i - m_constraintsMaster.getSize()];
}

hkpConstraintInstance const * hkpEntity::getConstraint(int i) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 683
    HK_ASSERT2(0x2314c376, i >=0 && i < getNumConstraints(), "Constraint index out of range.");
    return (i < m_constraintsMaster.getSize())
        ? m_constraintsMaster[i].m_constraint
        : m_constraintsSlave[i - m_constraintsMaster.getSize()];
}

void hkpEntity::getAllConstraints(hkArray<hkpConstraintInstance *> & constraints)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    int numConstraints = getNumConstraints();
    constraints.setSize(numConstraints);
    int index = 0;
    for (int i = 0; i < m_constraintsMaster.getSize(); ++i)
    {
        constraints[index++] = m_constraintsMaster[i].m_constraint;
    }
    for (int i = 0; i < m_constraintsSlave.getSize(); ++i)
    {
        constraints[index++] = m_constraintsSlave[i];
    }
}

hkSmallArray<hkConstraintInternal> const & hkpEntity::getConstraintMastersImpl() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    return m_constraintsMaster;
}

hkSmallArray<hkConstraintInternal> & hkpEntity::getConstraintMastersRwImpl()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    return m_constraintsMaster;
}

hkArray<hkpConstraintInstance *> const & hkpEntity::getConstraintSlavesImpl() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    if (isFixed())
    {
#line 726
        HK_WARN_ONCE(0xad901260, "Calling hkpEntity::getConstraintSlavesImpl() for a fixed objects. Constraints' order is nondeterministic.");
    }
    return m_constraintsSlave;
}

void hkpEntity::sortConstraintsSlavesDeterministically()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, m_simulationIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (isFixed())
    {
        hkBool prevEnabled = hkSingleton<hkError>::getInstance().isEnabled(0xad901260);
        hkSingleton<hkError>::getInstance().setEnabled(0xad901260, false);
        hkpEntity * self = this;
        hkAlgorithm::quickSort(self->m_constraintsSlave.begin(), self->m_constraintsSlave.getSize(), cmpLessConstraint(this));
        for (int i = 0; i < self->getConstraintSlaves().getSize(); ++i)
        {
            hkpConstraintInstance * c = self->getConstraintSlaves()[i];
            hkpEntity * other = c->getOtherEntity(self);
            for (int j = 0; j < other->getConstraintMasters().getSize(); ++j)
            {
                if (other->getConstraintMasters()[j].m_constraint == c)
                {
                    other->getConstraintMastersRw()[j].m_slaveIndex = static_cast<hkUint16>(i);
                    break;
                }
            }
        }
        hkSingleton<hkError>::getInstance().setEnabled(0xad901260, prevEnabled);
    }
}

hkMotionState * hkpEntity::getMotionState()
{
    return HK_NULL;
}
