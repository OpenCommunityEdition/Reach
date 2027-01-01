/* ---------- headers */

#include "havok/hkpdynamics/hkpConstraintChainInstanceAction.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#include "havok\hkpdynamics\hkpConstraintChainInstance.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpConstraintChainInstance.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpConstraintChainInstance::hkpConstraintChainInstance(hkpConstraintChainData * data)
    : hkpConstraintInstance(PRIORITY_PSI)
{
#line 19
    HK_ASSERT2(0xad675544, data->getType() >= hkpConstraintData::BEGIN_CONSTRAINT_CHAIN_TYPES, "You're passing a non-chain-constraint data to a hkpConstraintChainInstance's ctor.");
    m_data = data;
    data->addReference();
    m_entities[0] = HK_NULL;
    m_entities[1] = HK_NULL;
    m_action = new hkpConstraintChainInstanceAction(this);
}

void hkpConstraintChainInstance::addEntity(hkpEntity * entity)
{
#line 33
    HK_ASSERT2(0xad6d5d44, m_owner == HK_NULL, "Cannot add entities when constraint chain is added to the world");
    if (m_chainedEntities.getSize() < 2)
    {
        int idx = m_chainedEntities.getSize();
#line 38
        HK_ASSERT2(0xad6888d0, m_entities[idx] == HK_NULL || m_entities[idx] == entity, "First or second entity added is different from that passed in the hkpConstraintChainInstance's constructor.");
        if (m_entities[idx] == HK_NULL)
        {
            m_entities[idx] = entity;
            entity->addReference();
        }
    }
    m_chainedEntities.pushBack(entity);
    entity->addReference();
}

hkpConstraintChainInstance::~hkpConstraintChainInstance()
{
    for (int i = 0; i < m_chainedEntities.getSize(); ++i)
    {
        m_chainedEntities[i]->removeReference();
    }
#line 57
    HK_ASSERT2(0xad78dd33, m_action->getWorld() == HK_NULL && m_action->getReferenceCount() <= 1, "hkpConstraintChainInstanceAction's lifetime cannot exceed that of its hkpConstraintChainInstance.");
    m_action->removeReference();
}

void hkpConstraintChainInstance::entityRemovedCallback(hkpEntity * entity)
{
#line 64
    HK_ASSERT2(0xad6777dd, m_owner != HK_NULL, "internal error.");

    HK_ASSERT2(0xad4bd4d3, entity->getWorld(), "Internal error: entity passed in hkpConstraintInstance::entityRemovedCallback is already removed from the world (Constraints must be removed first).");
    hkpWorld * world = entity->getWorld();
    world->lockCriticalOperations();
    world->removeActionImmediately(m_action);
    hkpWorldOperationUtil::removeConstraintFromCriticalLockedIsland(world, this);
    world->unlockAndAttemptToExecutePendingOperations();
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Chain/hkpConstraintChainInstanceAction.h"

hkpConstraintChainInstanceAction::hkpConstraintChainInstanceAction(hkpConstraintChainInstance * instance)
    : hkpAction(0)
    , m_constraintInstance(instance)
{
#line 35
    HK_ASSERT2(0xad78855d, m_constraintInstance->m_chainedEntities.getSize() == 0, "hkpConstraintChainInstanceAction can only be created in the constructor of hkpConstraintChainInstance.");
}

hkpAction::hkpAction(unsigned long userData)
    : m_world(HK_NULL)
    , m_island(HK_NULL)
    , m_userData(userData)
{
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpConstraintChainInstance::hkpConstraintChainInstance(class hkpConstraintChainData *);
// public: void hkpConstraintChainInstance::addEntity(class hkpEntity *);
// public: virtual hkpConstraintChainInstance::~hkpConstraintChainInstance(void);
// public: virtual void hkpConstraintChainInstance::entityRemovedCallback(class hkpEntity *);
// protected: hkpConstraintChainInstanceAction::hkpConstraintChainInstanceAction(class hkpConstraintChainInstance *);
// public: hkpAction::hkpAction(unsigned long);

//public: hkpConstraintChainInstance::hkpConstraintChainInstance(class hkpConstraintChainData *)
//{
//    mangled_ppc("??0hkpConstraintChainInstance@@QAA@PAVhkpConstraintChainData@@@Z");
//};

//public: void hkpConstraintChainInstance::addEntity(class hkpEntity *)
//{
//    mangled_ppc("?addEntity@hkpConstraintChainInstance@@QAAXPAVhkpEntity@@@Z");
//};

//public: virtual hkpConstraintChainInstance::~hkpConstraintChainInstance(void)
//{
//    mangled_ppc("??1hkpConstraintChainInstance@@UAA@XZ");
//};

//public: virtual void hkpConstraintChainInstance::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpConstraintChainInstance@@UAAXPAVhkpEntity@@@Z");
//};

//protected: hkpConstraintChainInstanceAction::hkpConstraintChainInstanceAction(class hkpConstraintChainInstance *)
//{
//    mangled_ppc("??0hkpConstraintChainInstanceAction@@IAA@PAVhkpConstraintChainInstance@@@Z");
//};

//public: hkpAction::hkpAction(unsigned long)
//{
//    mangled_ppc("??0hkpAction@@QAA@K@Z");
//};

