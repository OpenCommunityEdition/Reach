/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include <stddef.h>

#include "havok/hkpdynamics/hkpSimulationIsland.h"

#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpResponseModifier.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

/* ---------- constants */

/* ---------- definitions */

extern hkClass const hkReferencedObjectClass;

class hkpDebugInfoOnPendingOperationQueues
{
public:
    static hkWorldOperation::BaseOperation const * findFirstPendingIslandMerge(
        hkpWorld * world,
        hkpSimulationIsland * islandA,
        hkpSimulationIsland * islandB);
};

extern "C" void hkAgentNnMachine_AssertTrackValidity(hkpAgentNnTrack * track);

// Compile-time layout verification for hkConstraintInternal (48 bytes, align 16)
typedef char hkConstraintInternal_size_check[(sizeof(hkConstraintInternal) == 48) ? 1 : -1];
typedef char hkConstraintInternal_who_check[(offsetof(hkConstraintInternal, m_whoIsMaster) == 26) ? 1 : -1];
typedef char hkConstraintInternal_normal_check[(offsetof(hkConstraintInternal, m_isNormalType) == 27) ? 1 : -1];
typedef char hkConstraintInternal_runtime_check[(offsetof(hkConstraintInternal, m_runtime) == 28) ? 1 : -1];
typedef char hkConstraintInternal_rsize_check[(offsetof(hkConstraintInternal, m_runtimeSize) == 32) ? 1 : -1];
typedef char hkConstraintInternal_slave_check[(offsetof(hkConstraintInternal, m_slaveIndex) == 34) ? 1 : -1];
typedef char hkpSimulationIsland_size_check[(sizeof(hkpSimulationIsland) == 108) ? 1 : -1];

// Force out-of-line emission of inline helper methods belonging to this TU
inline hkBool hkUnionFind::isOneGroup()
{
    return m_parents[0] == -m_numNodes;
}

inline hkpEntity * hkConstraintInternal::getSlaveEntity() const
{
    return m_entities[1 - m_whoIsMaster];
}

inline void hkpConstraintInfo::merge(hkpConstraintInfo const & other)
{
    m_maxSizeOfSchema = hkMath::max2(m_maxSizeOfSchema, other.m_maxSizeOfSchema);
    m_sizeOfSchemas += other.m_sizeOfSchemas;
    m_numSolverResults += other.m_numSolverResults;
    m_numSolverElemTemps += other.m_numSolverElemTemps;
}

/* ---------- globals */

hkClass const hkpSimulationIslandClass(
    "hkpSimulationIsland",
    &hkReferencedObjectClass,
    sizeof(hkpSimulationIsland),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

/* ---------- helpers */

#define HK_INVALID_OBJECT_INDEX 0xffff
#define getWorldMultiThreadCheck(world) ((world) ? &(world)->getMultiThreadCheck() : HK_NULL)

/* ---------- public code */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\hkpSimulationIsland.cpp"

hkpSimulationIsland::hkpSimulationIsland(hkpWorld * world)
    : m_world(world),
      m_dirtyListIndex(0xffff),
      m_splitCheckRequested(0),
      m_actionListCleanupNeeded(0),
      m_isInActiveIslandsArray(1),
      m_activeMark(1),
      m_inIntegrateJob(0),
      m_inPostCollideJob(0),
      m_timeSinceLastHighFrequencyCheck(0.0f),
      m_timeSinceLastLowFrequencyCheck(0.0f),
      m_timeOfDeactivation(-10.0f),
      m_entities(0)
{
    m_allowIslandLocking = 0;
    m_constraintInfo.clear();
    m_numConstraints = 0;
    m_isSparse = 0;
}

hkpSimulationIsland::~hkpSimulationIsland()
{
#line 105
    HK_ASSERT2(0x27b43fdd, m_dirtyListIndex == HK_INVALID_OBJECT_INDEX, "Island was not properly removed from the hkpWorld::m_dirtySimulationIsland list.");
    for (int i = 0; i < m_actions.getSize(); ++i)
    {
#line 108
        HK_ASSERT2(0xf0ff0093, m_actions[i] == hkpNullAction::getNullAction(), "Internal error: actions present in a simulation island upon its destruction.");
    }
#line 110
    HK_ASSERT(0xf0ff0023, m_numConstraints == 0);
#line 111
    HK_ASSERT2(0xf0ff0094, !m_entities.getSize(), "Internal error: entities present in a simulation island upon its destruction.");
#define m_agentTrack m_agentNnTrack
#line 112
    HK_ASSERT2(0xf0ff0095, !m_agentTrack.m_sectors.getSize(), "Internal error: agents present in a simulation island upon its destruction.");
#undef m_agentTrack
}

void hkpSimulationIsland::internalAddEntity(hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
#line 118
    HK_ASSERT2(0x6cf66cf2, entity->getSimulationIsland() == HK_NULL, "addEntity - entity already added to an island");
    entity->m_simulationIsland = this;
    entity->m_storageIndex = static_cast<hkUint16>(m_entities.getSize());
    m_entities.pushBack(entity);
    hkCheckDeterminismUtil::checkMt(0xf0000166, entity->m_storageIndex);
}

void hkpSimulationIsland::internalRemoveEntity(hkpEntity * entity)
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
#line 130
    HK_ASSERT2(0x42cea5f3, entity->getSimulationIsland() == this, "removeEntity - entity not added to this island");
#line 134
    HK_ASSERT2(0x74438d73, m_entities.indexOf( entity ) == entity->m_storageIndex, "Internal error");
    m_entities[entity->m_storageIndex] = m_entities[m_entities.getSize() - 1];
    m_entities[entity->m_storageIndex]->m_storageIndex = entity->m_storageIndex;
    m_entities.popBack(1);
    hkCheckDeterminismUtil::checkMt(0xf0000167, entity->m_storageIndex);
    entity->m_simulationIsland = HK_NULL;
    entity->m_storageIndex = 0xffff;
    hkCheckDeterminismUtil::checkMt(0xf0000168, entity->m_storageIndex);
    m_splitCheckRequested = 1;
}

void hkpSimulationIsland::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);
    collector->addArray("EntityPtrs", m_entities);
    int e;
    for (e = 0; e < m_entities.getSize(); ++e)
    {
        hkpEntity const * entity = m_entities[e];
        collector->addReferencedObject("Entity", entity, 0);
        collector->pushDir("Constraints");
        collector->addSmallArray("ConMstPtr", entity->m_constraintsMaster);
        for (int c = 0; c < entity->m_constraintsMaster.getSize(); ++c)
        {
            hkpConstraintInstance const * instance = const_cast<hkpEntity *>(entity)->m_constraintsMaster[c].m_constraint;
            if (instance->getAllocatedSize())
            {
                collector->addReferencedObject("ConInstance", instance, 0);
            }
            hkpConstraintData const * data = const_cast<hkpEntity *>(entity)->m_constraintsMaster[c].m_constraint->getData();
            if (data->getAllocatedSize())
            {
                collector->addReferencedObject("ConData", data, 0);
            }
        }
        collector->popDir();
    }
    collector->addArray("ActionPtrs", m_actions);
    for (int a = 0; a < m_actions.getSize(); ++a)
    {
        collector->addReferencedObject("Actions", m_actions[a], 0);
    }
    hkpAgentMachineUtil::calcNnStatisticsContactMgrsOnly(m_agentNnTrack, collector);
    collector->pushDir("CollAgents");
    hkpAgentMachineUtil::calcNnStatistics(m_agentNnTrack, *m_world->getCollisionInput(), collector);
    collector->popDir();
}

void hkpSimulationIsland::addAction(hkpAction * act)
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
#line 224
    HK_ASSERT(0xf0ff0028, act->getSimulationIsland() == HK_NULL);
    m_actions.pushBack(act);
    act->setSimulationIsland(this);
}

void hkpSimulationIsland::removeAction(hkpAction * act)
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
    int actIdx = m_actions.indexOf(act);
#line 236
    HK_ASSERT2(0x1aa2186f, actIdx >= 0, "Action is unknown to the physics");
    m_actions[actIdx] = hkpNullAction::getNullAction();
    act->setSimulationIsland(HK_NULL);
    m_splitCheckRequested = 1;
    m_actionListCleanupNeeded = 1;
}

bool hkpSimulationIsland::isFullyConnected()
{
    hkLocalBuffer<int> parents(m_entities.getSize(), HK_NULL);
    hkFixedArray<int> & parentArray = parents;
    hkUnionFind unionFind(parentArray, m_entities.getSize());
    bool res = isFullyConnected(unionFind);
    return res;
}

bool hkpSimulationIsland::isFullyConnected(hkUnionFind & unionFind)
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);
    int numEdges = 0;
    int numConstraints = 0;
    for (int e = 0; e < m_entities.getSize(); ++e)
    {
        hkpLinkedCollidable & collidable = m_entities[e]->m_collidable;
        hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = collidable.getCollisionEntriesNonDeterministic();
        for (int i = 0; i < entries.getSize(); ++i)
        {
            ++numEdges;
            hkpCollidable * partnerCollidable = entries[i].m_partner;
            hkpEntity * partnerEntity = static_cast<hkpEntity *>(partnerCollidable->getOwner());
            if (!partnerEntity->isFixed())
            {
#line 285
                HK_ASSERT2(0xad805131, partnerEntity->getSimulationIsland() == this, "Some non-fixed partner entities are not in this island. The engine will crash now.");
                int partnerIdx = partnerEntity->m_storageIndex;
                hkCheckDeterminismUtil::checkMt(0xf0000169, partnerIdx);
                unionFind.addEdge(e, partnerIdx);
                if (unionFind.isOneGroup())
                {
                    return true;
                }
            }
        }
    }
    for (int e = 0; e < m_entities.getSize(); ++e)
    {
        hkpEntity * entity = m_entities[e];
        for (int c = 0; c < entity->m_constraintsMaster.getSize(); ++c)
        {
            ++numConstraints;
            hkConstraintInternal * intern = &entity->m_constraintsMaster[c];
            if (!intern->m_entities[0]->isFixed() && !intern->m_entities[1]->isFixed())
            {
                int a = intern->m_entities[0]->m_storageIndex;
                int b = intern->m_entities[1]->m_storageIndex;
                hkCheckDeterminismUtil::checkMt(0xf0000170, a);
                hkCheckDeterminismUtil::checkMt(0xf0000171, b);
                unionFind.addEdge(a, b);
                if (unionFind.isOneGroup())
                {
                    return true;
                }
            }
        }
    }
    {
        hkInplaceArray<hkpEntity *, 10> entities;
        for (int a = 0; a < m_actions.getSize(); ++a)
        {
            if (m_actions[a] != hkpNullAction::getNullAction())
            {
                entities.clear();
                m_actions[a]->getEntities(entities);
                int i = 0;
                int first = -1;
                while (first == -1 && i < entities.getSize())
                {
                    if (!entities[i]->isFixed())
                    {
                        first = i;
                    }
                    ++i;
                }
                for (; i < entities.getSize(); ++i)
                {
                    if (!entities[i]->isFixed())
                    {
                        int a = entities[first]->m_storageIndex;
                        int b = entities[i]->m_storageIndex;
                        hkCheckDeterminismUtil::checkMt(0xf0000172, a);
                        hkCheckDeterminismUtil::checkMt(0xf0000173, b);
                        unionFind.addEdge(a, b);
                        if (unionFind.isOneGroup())
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return unionFind.isOneGroup();
}

hkBool hkSimulationIsland_isSameIslandOrToBeMerged(hkpWorld * world, hkpSimulationIsland * islandA, hkpSimulationIsland * islandB)
{
    if (islandA == islandB)
    {
        return true;
    }
#line 407
    HK_ASSERT(0xf0458745, islandA->m_world == islandB->m_world);
    if (islandA->isFixed())
    {
        return true;
    }
    if (islandB->isFixed())
    {
        return true;
    }
    hkWorldOperation::BaseOperation const * op = hkpDebugInfoOnPendingOperationQueues::findFirstPendingIslandMerge(world, islandA, islandB);
    if (op != HK_NULL)
    {
        return true;
    }
    return false;
}

void hkpSimulationIsland::isValid()
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_RO,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);
#line 431
    HK_ASSERT(0x5ac9bc59, m_dirtyListIndex == HK_INVALID_OBJECT_INDEX || m_world->m_dirtySimulationIslands[m_dirtyListIndex] == this);
    for (int e = 0; e < m_entities.getSize(); ++e)
    {
#line 436
        HK_ASSERT(0xf045dfed, m_entities[e]->m_storageIndex == e);
    }
    if (false)
    {
        if (!isFixed())
        {
            if (m_isInActiveIslandsArray)
            {
#line 446
                HK_ASSERT(0x2f4b5bff, m_world->getActiveSimulationIslands().indexOf(this) == m_storageIndex);
            }
            else
            {
#line 450
                HK_ASSERT(0x6d89676a, m_world->getInactiveSimulationIslands().indexOf(this) == m_storageIndex);
            }
        }
    }
    hkCheckDeterminismUtil::checkMt(0xad00040a, m_entities.getSize());
    {
        hkpConstraintInfo sumInfo;
        sumInfo.clear();
    for (int e = 0; e < m_entities.getSize(); ++e)
    {
        hkpEntity * entity = m_entities[e];
        hkCheckDeterminismUtil::checkMt(0xad00040b, entity->getUid());
#line 467
        HK_ASSERT(0xad000106, entity->getSimulationIsland() == this);
        for (int c = 0; c < entity->m_constraintsMaster.getSize(); ++c)
        {
            hkConstraintInternal * intern = &entity->m_constraintsMaster[c];
            hkpEntity * masterEntity = intern->getMasterEntity();
            hkpEntity * slaveEntity = intern->getSlaveEntity();
#line 477
            HK_ASSERT(0x624a30ff, masterEntity->getSimulationIsland() == this);
#line 478
            HK_ASSERT(0xad000700, intern->m_priority == intern->m_constraint->getPriority());
            if (slaveEntity->getWorld() == getWorld() && !slaveEntity->isFixed() && slaveEntity->getSimulationIsland() != this)
            {
#line 484
                HK_ASSERT2(0x23cdd060, hkSimulationIsland_isSameIslandOrToBeMerged( m_world, slaveEntity->getSimulationIsland(), this ), "Constraints connected to two islands, which are not going to be merged");
            }
#line 494
            HK_ASSERT(0x3c719c12, slaveEntity->isFixed() || (masterEntity->getSimulationIsland() == this));
            {
                unsigned char usedFlags;
                {
                    hkpConstraintData::ConstraintInfo cinfo;
                    intern->m_constraint->getData()->getConstraintInfo(cinfo);
                    usedFlags = 0;
                    if (intern->m_constraint->m_constraintModifiers != HK_NULL)
                    {
                        hkpModifierConstraintAtom::addAllModifierDataToConstraintInfo(intern->m_constraint->m_constraintModifiers, cinfo, usedFlags);
                    }
                    if (intern->getAtoms()->getType() == hkpConstraintAtom::TYPE_CONTACT)
                    {
                        unsigned char extraFlags = intern->m_constraint->m_entities[0]->m_responseModifierFlags | intern->m_constraint->m_entities[1]->m_responseModifierFlags;
                        extraFlags -= extraFlags & usedFlags;
                        cinfo.m_sizeOfSchemas += hkpResponseModifier::getAdditionalSchemaSize(extraFlags);
                    }
                    sumInfo.add(cinfo);
                }
            }
#line 519
            HK_ASSERT(0x3bd0155e, masterEntity == entity);
#line 520
            HK_ASSERT2(0x285d5d6d, intern->m_constraint->getInternal() == intern, "intern points to a wrong constraint");
#line 521
            HK_ASSERT2(0x5052cc14, slaveEntity->m_constraintsSlave[intern->m_slaveIndex] == intern->m_constraint, "Constraint slave does not point to the right constraint");
        }
        for (int c = 0; c < entity->m_constraintsSlave.getSize(); ++c)
        {
            hkpConstraintInstance * inst = entity->m_constraintsSlave[c];
            hkConstraintInternal * intern = inst->getInternal();
            hkpEntity * masterEntity = intern->getMasterEntity();
            hkpEntity * slaveEntity = intern->getSlaveEntity();
            if (masterEntity->getWorld() == getWorld() && !masterEntity->isFixed() && masterEntity->getSimulationIsland() != this)
            {
#line 540
                HK_ASSERT2(0x23cdd060, hkSimulationIsland_isSameIslandOrToBeMerged( m_world, masterEntity->getSimulationIsland(), this ), "Constraints connected to two islands, which are not going to be merged");
            }
#line 550
            HK_ASSERT(0x3bd0155e, slaveEntity == entity);
#line 551
            HK_ASSERT2(0x49809ddf, intern->m_constraint->getInternal() == intern, "intern points to a wrong constraint");
#line 552
            HK_ASSERT2(0x22bb9606, slaveEntity->m_constraintsSlave[intern->m_slaveIndex] == intern->m_constraint, "Constraint slave does not point to the right constraint");
        }
    }
#line 559
    HK_ASSERT(0x471403ec, this->m_constraintInfo.m_maxSizeOfSchema >= sumInfo.m_maxSizeOfSchema);
#line 560
    HK_ASSERT(0x6135edae, this->m_constraintInfo.m_sizeOfSchemas == sumInfo.m_sizeOfSchemas);
#line 561
    HK_ASSERT(0x4a8cb6cf, this->m_constraintInfo.m_numSolverResults == sumInfo.m_numSolverResults);
#line 562
    HK_ASSERT(0x4a8cb6d0, this->m_constraintInfo.m_numSolverElemTemps == sumInfo.m_numSolverElemTemps);
    for (int e = 0; e < m_entities.getSize(); ++e)
    {
        hkpLinkedCollidable const * collidable = static_cast<hkpWorldObject const *>(m_entities[e])->getLinkedCollidable();
        hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = collidable->getCollisionEntriesNonDeterministic();
        for (int i = 0; i < entries.getSize(); ++i)
        {
            hkpCollidable * partner = entries[i].m_partner;
            for (int j = i + 1; j < entries.getSize(); ++j)
            {
#line 600
                HK_ASSERT2(0xf0ff0028, entries[j].m_partner != partner, "There are two top level agents between one pair of entities");
            }
        }
    }
    if (!isFixed())
    {
        for (int i = 0; i < m_actions.getSize(); ++i)
        {
            if (m_actions[i] != hkpNullAction::getNullAction())
            {
                hkArray<hkpEntity *> actionEntities;
                m_actions[i]->getEntities(actionEntities);
#line 619
                HK_ASSERT(0x49414a00, m_actions[i]->getSimulationIsland() == this || m_actions[i] == hkpNullAction::getNullAction());
                for (int j = 0; j < actionEntities.getSize(); ++j)
                {
#line 623
                    HK_ASSERT(0x58f9423f, hkSimulationIsland_isSameIslandOrToBeMerged( m_world, actionEntities[j]->getSimulationIsland(), this ));
                }
            }
        }
    }
    for (int i = 0; i < m_entities.getSize(); ++i)
    {
        for (int j = 0; j < m_entities[i]->getNumActions(); ++j)
        {
            hkpAction * action = m_entities[i]->getAction(j);
#line 636
            HK_ASSERT(0xf0ff0029, action == hkpNullAction::getNullAction() || action->getWorld() != getWorld() || action->getSimulationIsland() == this);
        }
    }
    }
    hkAgentNnMachine_AssertTrackValidity(&m_agentNnTrack);
}

#pragma pop_macro("__FILE_HAVOK__")

void hkpSimulationIsland::addConstraintToCriticalLockedIsland(hkpConstraintInstance * constraint)
{
    hkpWorldOperationUtil::addConstraintToCriticalLockedIsland(constraint->getEntityA()->getWorld(), constraint);
}

void hkpSimulationIsland::removeConstraintFromCriticalLockedIsland(hkpConstraintInstance * constraint)
{
    hkpWorldOperationUtil::removeConstraintFromCriticalLockedIsland(constraint->getEntityA()->getWorld(), constraint);
}

void hkpSimulationIsland::addCallbackRequest(hkpConstraintInstance * constraint, int request)
{
    if (constraint->getSimulationIsland()->getWorld() != HK_NULL)
    {
        constraint->getSimulationIsland()->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    constraint->m_internal->m_callbackRequest |= request;
}

void hkpSimulationIsland::mergeConstraintInfo(hkpSimulationIsland & other)
{
    m_constraintInfo.merge(other.m_constraintInfo);
}

void hkpSimulationIsland::markForWrite()
{
    m_multiThreadCheck.markForWrite();
}

void hkpSimulationIsland::checkAccessRw()
{
    hkMultiThreadCheck::accessCheckWithParent(
        getWorldMultiThreadCheck(m_world),
        hkMultiThreadCheck::HK_ACCESS_IGNORE,
        getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
}

hkClass const * hkpSimulationIsland::getClassType() const
{
    return &hkpSimulationIslandClass;
}

// Explicit template instantiations emitted in this TU
template void hkStatisticsCollector::addArray<hkpEntity *>(char const *, hkArray<hkpEntity *> const &);
template void hkStatisticsCollector::addSmallArray<hkConstraintInternal>(char const *, hkSmallArray<hkConstraintInternal> const &);
template void hkStatisticsCollector::addArray<hkpAction *>(char const *, hkArray<hkpAction *> const &);
template class hkInplaceArray<hkpEntity *, 1>;
template class hkInplaceArray<hkpEntity *, 10>;
template int hkArrayBase<hkpSimulationIsland *>::indexOf(hkpSimulationIsland * const &, int, int) const;
template int hkArrayBase<hkpAction *>::indexOf(hkpAction * const &, int, int) const;
template void hkArrayBase<hkpEntity *>::popBack(int);
template hkpAction * const * hkArrayBase<hkpAction *>::begin() const;

/* ---------- private code */
