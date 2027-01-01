/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintCollisionFilter.h"

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpEntity.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpConstraintCollisionFilter::hkpConstraintCollisionFilter(hkpCollisionFilter const * childFilter)
    : hkpPairCollisionFilter(childFilter)
{
    m_type = HK_FILTER_CONSTRAINT;
}

hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter()
{
}

void hkpConstraintCollisionFilter::updateFromWorld(hkpWorld * world)
{
    m_disabledPairs.clear();
    hkArray<hkpSimulationIsland *> const * islands = &world->getActiveSimulationIslands();
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int i = 0; i < islands->getSize(); ++i)
        {
            hkpSimulationIsland * island = (*islands)[i];
            for (int j = 0; j < island->getEntities().getSize(); ++j)
            {
                hkpEntity * entity = island->getEntities()[j];
                int numConstraints = entity->getNumConstraints();
                for (int k = 0; k < numConstraints; ++k)
                {
                    constraintAddedCallback(entity->getConstraint(k));
                }
            }
        }
        islands = &world->getInactiveSimulationIslands();
    }
}

void hkpConstraintCollisionFilter::constraintAddedCallback(hkpConstraintInstance * constraint)
{
    if (constraint && constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT &&
        constraint->getEntityA()->getCollidable()->getShape() && constraint->getEntityB()->getCollidable()->getShape())
    {
        hkpEntity * entityA = constraint->getEntityA();
        hkpEntity * entityB = constraint->getEntityB();
        int count = disableCollisionsBetween(entityA, entityB);
        if (count == 1)
        {
            hkpAgentNnEntry * agent = hkAgentNnMachine_FindAgent(constraint->getEntityA()->getLinkedCollidable(),
                constraint->getEntityB()->getLinkedCollidable());
            if (agent)
            {
                hkpWorld * world = entityA->getWorld();
                if (!world)
                {
                    return;
                }
                world->lockCriticalOperations();
                hkpWorldAgentUtil::removeAgentAndItsToiEvents(agent);
                world->unlockAndAttemptToExecutePendingOperations();
            }
        }
    }
}

void hkpConstraintCollisionFilter::constraintRemovedCallback(hkpConstraintInstance * constraint)
{
    if (constraint && constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT &&
        constraint->getEntityA()->getCollidable()->getShape() && constraint->getEntityB()->getCollidable()->getShape())
    {
        hkpEntity * entityA = constraint->getEntityA();
        hkpEntity * entityB = constraint->getEntityB();
        int count = enableCollisionsBetween(entityA, entityB);
        if (count > 0)
        {
            return;
        }
        if (m_childFilter && !m_childFilter->isCollisionEnabled(*entityA->getCollidableMtUnchecked(),
            *entityB->getCollidableMtUnchecked()))
        {
            return;
        }
        hkpWorld * world = entityA->getWorld();
        if (!world)
        {
            return;
        }
        world->lockCriticalOperations();
        world->reenableCollisionBetweenEntityPair(entityA, entityB);
        world->unlockAndAttemptToExecutePendingOperations();
    }
}

void hkpConstraintCollisionFilter::_constraintBreakingCallbackImmediate(hkpConstraintInstance * constraint, hkBool broken)
{
    if (broken)
    {
        constraintRemovedCallback(constraint);
    }
    else
    {
        constraintAddedCallback(constraint);
    }
}

void hkpConstraintCollisionFilter::constraintBreakingCallback(hkpConstraintBrokenEvent const & event)
{
    if (event.m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::ConstraintCollisionFilterConstraintBroken operation;
        operation.m_filter = this;
        operation.m_constraint = event.m_constraintInstance;
        operation.m_broken = true;
        event.m_world->queueOperation(operation);
    }
    else
    {
        _constraintBreakingCallbackImmediate(event.m_constraintInstance, true);
    }
}

void hkpConstraintCollisionFilter::constraintRepairedCallback(hkpConstraintRepairedEvent const & event)
{
    if (event.m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::ConstraintCollisionFilterConstraintBroken operation;
        operation.m_filter = this;
        operation.m_constraint = event.m_constraintInstance;
        operation.m_broken = false;
        event.m_world->queueOperation(operation);
    }
    else
    {
        _constraintBreakingCallbackImmediate(event.m_constraintInstance, false);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConstraintCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpConstraintCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpConstraintCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpConstraintCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpConstraintCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpConstraintCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpConstraintCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpConstraintCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpConstraintCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpConstraintCollisionFilter@@6BhkReferencedObject@@@"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpConstraintCollisionFilter@@6BhkReferencedObject@@@"
// hkpConstraintCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintCollisionFilter@@8"
// hkpConstraintCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpConstraintCollisionFilter@@8"
// hkpConstraintCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintCollisionFilter@@8"
// hkpPairCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPairCollisionFilter@@8"
// hkpPairCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPairCollisionFilter@@8"
// hkpPairCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpPairCollisionFilter@@8"
// hkpConstraintListener::`RTTI Base Class Descriptor at (64, -1, 0, 64)'; // "??_R1EA@?0A@EA@hkpConstraintListener@@8"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpConstraintCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpConstraintCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpConstraintCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpConstraintCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpConstraintCollisionFilter::`RTTI Complete Object Locator'; // "??_R4hkpConstraintCollisionFilter@@6B@"
// class hkpConstraintCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintCollisionFilter@@@8"
// class hkpPairCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpPairCollisionFilter@@@8"

// public: hkpConstraintCollisionFilter::hkpConstraintCollisionFilter(class hkpCollisionFilter const *);
// public: virtual hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter(void);
// public: void hkpConstraintCollisionFilter::updateFromWorld(class hkpWorld *);
// public: virtual void hkpConstraintCollisionFilter::constraintAddedCallback(class hkpConstraintInstance *);
// public: virtual void hkpConstraintCollisionFilter::constraintRemovedCallback(class hkpConstraintInstance *);
// public: void hkpConstraintCollisionFilter::_constraintBreakingCallbackImmediate(class hkpConstraintInstance *, class hkBool);
// public: virtual void hkpConstraintCollisionFilter::constraintBreakingCallback(struct hkpConstraintBrokenEvent const &);
// public: virtual void hkpConstraintCollisionFilter::constraintRepairedCallback(struct hkpConstraintRepairedEvent const &);
// merged_846B7230;
// public: hkWorldOperation::ConstraintCollisionFilterConstraintBroken::ConstraintCollisionFilterConstraintBroken(void);
// [thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int);
// public: class hkpLinkedCollidable const * hkpWorldObject::getCollidableMtUnchecked(void) const;

//public: hkpConstraintCollisionFilter::hkpConstraintCollisionFilter(class hkpCollisionFilter const *)
//{
//    mangled_ppc("??0hkpConstraintCollisionFilter@@QAA@PBVhkpCollisionFilter@@@Z");
//};

//public: virtual hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter(void)
//{
//    mangled_ppc("??1hkpConstraintCollisionFilter@@UAA@XZ");
//};

//public: void hkpConstraintCollisionFilter::updateFromWorld(class hkpWorld *)
//{
//    mangled_ppc("?updateFromWorld@hkpConstraintCollisionFilter@@QAAXPAVhkpWorld@@@Z");
//};

//public: virtual void hkpConstraintCollisionFilter::constraintAddedCallback(class hkpConstraintInstance *)
//{
//    mangled_ppc("?constraintAddedCallback@hkpConstraintCollisionFilter@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: virtual void hkpConstraintCollisionFilter::constraintRemovedCallback(class hkpConstraintInstance *)
//{
//    mangled_ppc("?constraintRemovedCallback@hkpConstraintCollisionFilter@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: void hkpConstraintCollisionFilter::_constraintBreakingCallbackImmediate(class hkpConstraintInstance *, class hkBool)
//{
//    mangled_ppc("?_constraintBreakingCallbackImmediate@hkpConstraintCollisionFilter@@QAAXPAVhkpConstraintInstance@@VhkBool@@@Z");
//};

//public: virtual void hkpConstraintCollisionFilter::constraintBreakingCallback(struct hkpConstraintBrokenEvent const &)
//{
//    mangled_ppc("?constraintBreakingCallback@hkpConstraintCollisionFilter@@UAAXABUhkpConstraintBrokenEvent@@@Z");
//};

//public: virtual void hkpConstraintCollisionFilter::constraintRepairedCallback(struct hkpConstraintRepairedEvent const &)
//{
//    mangled_ppc("?constraintRepairedCallback@hkpConstraintCollisionFilter@@UAAXABUhkpConstraintRepairedEvent@@@Z");
//};

//merged_846B7230
//{
//    mangled_ppc("merged_846B7230");
//};

//public: hkWorldOperation::ConstraintCollisionFilterConstraintBroken::ConstraintCollisionFilterConstraintBroken(void)
//{
//    mangled_ppc("??0ConstraintCollisionFilterConstraintBroken@hkWorldOperation@@QAA@XZ");
//};

//[thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstraintCollisionFilter@@WBE@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstraintCollisionFilter@@WEA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstraintCollisionFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstraintCollisionFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstraintCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstraintCollisionFilter@@WBA@AAPAXI@Z");
//};

//public: class hkpLinkedCollidable const * hkpWorldObject::getCollidableMtUnchecked(void) const
//{
//    mangled_ppc("?getCollidableMtUnchecked@hkpWorldObject@@QBAPBVhkpLinkedCollidable@@XZ");
//};

