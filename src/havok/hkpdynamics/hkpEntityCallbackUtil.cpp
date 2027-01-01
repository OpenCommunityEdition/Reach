/* ---------- headers */

#include "havok\hkpdynamics\hkpEntityCallbackUtil.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpActionClass.h"

#define __FILE_HAVOK__ ".\\Entity\\Util\\hkpEntityCallbackUtil.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpEntityCallbackUtil::fireEntityAdded(hkpEntity * entity)
{
    if (entity->m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & listeners = entity->m_extendedListeners->m_entityListeners;
        for (int i = listeners.getSize() - 1; i >= 0; --i)
        {
            if (listeners[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtentAddCb");
                listeners[i]->entityAddedCallback(entity);
            }
        }
    }

#line 43
    HK_ASSERT2(0xf0356434, entity->getNumConstraints()==0, "Constraints are alreade attached to the entity before the entity is added to the world");
    HK_ASSERT2(0xad000240, entity->getNumActions() ==0, "Actions are already attached to the entity before the entity is added to the world");
}

void hkpEntityCallbackUtil::fireEntityRemoved(hkpEntity * entity)
{
    if (entity->m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & listeners = entity->m_extendedListeners->m_entityListeners;
        for (int i = listeners.getSize() - 1; i >= 0; --i)
        {
            if (listeners[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtentRemCb");
                listeners[i]->entityRemovedCallback(entity);
            }
        }
    }

    {
        hkSmallArray<hkConstraintInternal> & constraints = entity->m_constraintsMaster;
        while (constraints.getSize())
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentRemCb");
            int oldsize = constraints.getSize();
            constraints[0].m_constraint->entityRemovedCallback(entity);
#line 71
            HK_ASSERT2(0xf0403423, constraints.getSize() < oldsize, "You have to remove the constraint in the entityRemovedCallback");
        }
    }

    {
        hkArray<hkpConstraintInstance *> & constraints = entity->m_constraintsSlave;
        entity->sortConstraintsSlavesDeterministically();
        while (constraints.getSize())
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentRemCb");
            int oldsize = constraints.getSize();
            constraints[0]->entityRemovedCallback(entity);
#line 87
            HK_ASSERT2(0xf0403423, constraints.getSize() < oldsize, "You have to remove the constraint in the entityRemovedCallback");
        }
    }

    {
        hkSmallArray<hkpAction *> & actions = entity->m_actions;
        while (actions.getSize())
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentRemCb");
            int oldsize = actions.getSize();
            actions[0]->entityRemovedCallback(entity);
#line 99
            HK_ASSERT2(0xad78dd56, actions.getSize() < oldsize, "You have to remove the action in the entityRemovedCallback.");
        }
    }
}

void hkpEntityCallbackUtil::fireEntityShapeSet(hkpEntity * entity)
{
    if (entity->m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & listeners = entity->m_extendedListeners->m_entityListeners;
        for (int i = listeners.getSize() - 1; i >= 0; --i)
        {
            if (listeners[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtsetShapeCb");
                listeners[i]->entityShapeSetCallback(entity);
            }
        }
    }
}

void hkpEntityCallbackUtil::fireEntitySetMotionType(hkpEntity * entity)
{
    if (entity->m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & listeners = entity->m_extendedListeners->m_entityListeners;
        for (int i = listeners.getSize() - 1; i >= 0; --i)
        {
            if (listeners[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtsetMotionTypeCb");
                listeners[i]->entitySetMotionTypeCallback(entity);
            }
        }
    }
}

void hkpEntityCallbackUtil::fireEntityDeleted(hkpEntity * entity)
{
    if (entity->m_extendedListeners)
    {
        hkSmallArray<hkpEntityListener *> & listeners = entity->m_extendedListeners->m_entityListeners;
        for (int i = listeners.getSize() - 1; i >= 0; --i)
        {
            if (listeners[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtentDelCb");
                listeners[i]->entityDeletedCallback(entity);
            }
        }
    }
}

void cleanupNullPointers(hkSmallArray<void *> & array)
{
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (!array[i])
        {
            array.removeAtAndCopy(i);
        }
    }
}

void hkpEntityCallbackUtil::fireContactPointCallbackInternal(hkpEntity * entity, hkpContactPointEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpCb");
            array[i]->contactPointCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

void hkpEntityCallbackUtil::fireContactConstraintAddedCallback(hkpEntity * entity, hkpCollisionEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtNewCollCb");
            array[i]->collisionAddedCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

void hkpEntityCallbackUtil::fireContactConstraintRemovedCallback(hkpEntity * entity, hkpCollisionEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtFinCollCb");
            array[i]->collisionRemovedCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

void hkpEntityCallbackUtil::fireContactPointAddedInternal(hkpEntity * entity, hkpContactPointAddedEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    event.m_callbackFiredFrom = entity;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpAddCb");
            array[i]->contactPointAddedCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

void hkpEntityCallbackUtil::fireContactPointRemovedInternal(hkpEntity * entity, hkpContactPointRemovedEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    event.m_callbackFiredFrom = entity;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpRemCb");
            array[i]->contactPointRemovedCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

void hkpEntityCallbackUtil::fireContactProcessInternal(hkpEntity * entity, hkpContactProcessEvent & event)
{
    hkSmallArray<hkpContactListener *> & array = entity->m_contactListeners;
    event.m_callbackFiredFrom = entity;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpProCb");
            array[i]->contactProcessCallback(event);
        }
    }
    hkSmallArray<void *> & contactListeners = reinterpret_cast<hkSmallArray<void *> &>(array);
    cleanupNullPointers(contactListeners);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpEntityCallbackUtil::fireEntityAdded(class hkpEntity *);
// public: static void hkpEntityCallbackUtil::fireEntityRemoved(class hkpEntity *);
// public: static void hkpEntityCallbackUtil::fireEntityShapeSet(class hkpEntity *);
// public: static void hkpEntityCallbackUtil::fireEntitySetMotionType(class hkpEntity *);
// public: static void hkpEntityCallbackUtil::fireEntityDeleted(class hkpEntity *);
// protected: static void hkpEntityCallbackUtil::fireContactPointCallbackInternal(class hkpEntity *, class hkpContactPointEvent &);
// void cleanupNullPointers(class hkSmallArray<void *> &);
// public: static void hkpEntityCallbackUtil::fireContactConstraintAddedCallback(class hkpEntity *, class hkpCollisionEvent &);
// public: static void hkpEntityCallbackUtil::fireContactConstraintRemovedCallback(class hkpEntity *, class hkpCollisionEvent &);
// protected: static void hkpEntityCallbackUtil::fireContactPointAddedInternal(class hkpEntity *, struct hkpContactPointAddedEvent &);
// protected: static void hkpEntityCallbackUtil::fireContactPointRemovedInternal(class hkpEntity *, struct hkpContactPointRemovedEvent &);
// protected: static void hkpEntityCallbackUtil::fireContactProcessInternal(class hkpEntity *, struct hkpContactProcessEvent &);

//public: static void hkpEntityCallbackUtil::fireEntityAdded(class hkpEntity *)
//{
//    mangled_ppc("?fireEntityAdded@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireEntityRemoved(class hkpEntity *)
//{
//    mangled_ppc("?fireEntityRemoved@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireEntityShapeSet(class hkpEntity *)
//{
//    mangled_ppc("?fireEntityShapeSet@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireEntitySetMotionType(class hkpEntity *)
//{
//    mangled_ppc("?fireEntitySetMotionType@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireEntityDeleted(class hkpEntity *)
//{
//    mangled_ppc("?fireEntityDeleted@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@@Z");
//};

//protected: static void hkpEntityCallbackUtil::fireContactPointCallbackInternal(class hkpEntity *, class hkpContactPointEvent &)
//{
//    mangled_ppc("?fireContactPointCallbackInternal@hkpEntityCallbackUtil@@KAXPAVhkpEntity@@AAVhkpContactPointEvent@@@Z");
//};

//void cleanupNullPointers(class hkSmallArray<void *> &)
//{
//    mangled_ppc("?cleanupNullPointers@@YAXAAV?$hkSmallArray@PAX@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireContactConstraintAddedCallback(class hkpEntity *, class hkpCollisionEvent &)
//{
//    mangled_ppc("?fireContactConstraintAddedCallback@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@AAVhkpCollisionEvent@@@Z");
//};

//public: static void hkpEntityCallbackUtil::fireContactConstraintRemovedCallback(class hkpEntity *, class hkpCollisionEvent &)
//{
//    mangled_ppc("?fireContactConstraintRemovedCallback@hkpEntityCallbackUtil@@SAXPAVhkpEntity@@AAVhkpCollisionEvent@@@Z");
//};

//protected: static void hkpEntityCallbackUtil::fireContactPointAddedInternal(class hkpEntity *, struct hkpContactPointAddedEvent &)
//{
//    mangled_ppc("?fireContactPointAddedInternal@hkpEntityCallbackUtil@@KAXPAVhkpEntity@@AAUhkpContactPointAddedEvent@@@Z");
//};

//protected: static void hkpEntityCallbackUtil::fireContactPointRemovedInternal(class hkpEntity *, struct hkpContactPointRemovedEvent &)
//{
//    mangled_ppc("?fireContactPointRemovedInternal@hkpEntityCallbackUtil@@KAXPAVhkpEntity@@AAUhkpContactPointRemovedEvent@@@Z");
//};

//protected: static void hkpEntityCallbackUtil::fireContactProcessInternal(class hkpEntity *, struct hkpContactProcessEvent &)
//{
//    mangled_ppc("?fireContactProcessInternal@hkpEntityCallbackUtil@@KAXPAVhkpEntity@@AAUhkpContactProcessEvent@@@Z");
//};

