/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpdynamics\hkpWorldCallbackUtil.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkputilities/hkpContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void worldCallbackUtil_cleanupNullPointers(hkArray<void *> & array)
{
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (!array[i])
        {
            array.removeAtAndCopy(i);
        }
    }
}

void worldCallbackUtil_cleanupNullPointers(hkSmallArray<void *> & array)
{
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (!array[i])
        {
            array.removeAtAndCopy(i);
        }
    }
}

void hkpWorldCallbackUtil::fireActionAdded(hkpWorld * world, hkpAction * action)
{
    hkArray<hkpActionListener *> & array = world->m_actionListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtactAddCb");
            array[i]->actionAddedCallback(action);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireActionRemoved(hkpWorld * world, hkpAction * action)
{
    hkArray<hkpActionListener *> & array = world->m_actionListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtactRemCb");
            array[i]->actionRemovedCallback(action);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireEntityAdded(hkpWorld * world, hkpEntity * entity)
{
    hkArray<hkpEntityListener *> & array = world->m_entityListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentAddCb");
            array[i]->entityAddedCallback(entity);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireEntityRemoved(hkpWorld * world, hkpEntity * entity)
{
    hkArray<hkpEntityListener *> & array = world->m_entityListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentRemCb");
            array[i]->entityRemovedCallback(entity);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireEntityShapeSet(hkpWorld * world, hkpEntity * entity)
{
    hkArray<hkpEntityListener *> & array = world->m_entityListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtsetShapeCb");
            array[i]->entityShapeSetCallback(entity);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireEntitySetMotionType(hkpWorld * world, hkpEntity * entity)
{
    hkArray<hkpEntityListener *> & array = world->m_entityListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtsetMotionTypeCb");
            array[i]->entitySetMotionTypeCallback(entity);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::firePhantomAdded(hkpWorld * world, hkpPhantom * phantom)
{
    hkArray<hkpPhantomListener *> & array = world->m_phantomListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtphntAddCb");
            array[i]->phantomAddedCallback(phantom);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::firePhantomRemoved(hkpWorld * world, hkpPhantom * phantom)
{
    hkArray<hkpPhantomListener *> & array = world->m_phantomListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtphntRemCb");
            array[i]->phantomRemovedCallback(phantom);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::firePhantomShapeSet(hkpWorld * world, hkpPhantom * phantom)
{
    hkArray<hkpPhantomListener *> & array = world->m_phantomListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtsetShapeCb");
            array[i]->phantomShapeSetCallback(phantom);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireConstraintAdded(hkpWorld * world, hkpConstraintInstance * constraint)
{
    hkArray<hkpConstraintListener *> & array = world->m_constraintListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconAddCb");
            array[i]->constraintAddedCallback(constraint);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireConstraintRemoved(hkpWorld * world, hkpConstraintInstance * constraint)
{
    hkArray<hkpConstraintListener *> & array = world->m_constraintListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconRemCb");
            array[i]->constraintRemovedCallback(constraint);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireConstraintBroken(hkpWorld * world, hkpConstraintBrokenEvent const & event)
{
    hkArray<hkpConstraintListener *> & array = world->m_constraintListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintListener * listener = array[i];
        if (listener)
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconBrokenCb");
            listener->constraintBreakingCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireConstraintRepaired(hkpWorld * world, hkpConstraintRepairedEvent const & event)
{
    hkArray<hkpConstraintListener *> & array = world->m_constraintListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintListener * listener = array[i];
        if (listener)
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconRepairedCb");
            listener->constraintRepairedCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactPointCallback(hkpWorld * world, hkpContactPointEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpCb");
            array[i]->contactPointCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactConstraintAddedCallback(hkpWorld * world, hkpCollisionEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtNewCollCb");
            array[i]->collisionAddedCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactConstraintRemovedCallback(hkpWorld * world, hkpCollisionEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtFinCollCb");
            array[i]->collisionRemovedCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireWorldDeleted(hkpWorld * world)
{
    hkArray<hkpWorldDeletionListener *> & array = world->m_worldDeletionListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtworldDelCb");
            array[i]->worldDeletedCallback(world);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireWorldRemoveAll(hkpWorld * world)
{
    hkArray<hkpWorldDeletionListener *> & array = world->m_worldDeletionListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtworldDelCb");
            array[i]->worldRemoveAllCallback(world);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireIslandActivated(hkpWorld * world, hkpSimulationIsland * island)
{
    world->lockCriticalOperations();
    {
        hkArray<hkpIslandActivationListener *> & array = world->m_islandActivationListeners;
        for (int i = array.getSize() - 1; i >= 0; --i)
        {
            if (array[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtislActCb");
                array[i]->islandActivatedCallback(island);
            }
        }
        hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
        worldCallbackUtil_cleanupNullPointers(listeners);
    }
    for (int i = 0; i < island->getEntities().getSize(); ++i)
    {
        hkpEntity * entity = island->getEntities()[i];
        if (entity->m_extendedListeners)
        {
            hkSmallArray<hkpEntityActivationListener *> & array = entity->m_extendedListeners->m_activationListeners;
            for (int j = array.getSize() - 1; j >= 0; --j)
            {
                if (array[j])
                {
                    hkTimeFunctionHelper timer;
                    HK_MONITOR_TIMER("TtentActCb");
                    array[j]->entityActivatedCallback(island->getEntities()[i]);
                }
            }
            hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(array);
            worldCallbackUtil_cleanupNullPointers(listeners);
        }
    }
    world->unlockAndAttemptToExecutePendingOperations();
}

void hkpWorldCallbackUtil::fireIslandDeactivated(hkpWorld * world, hkpSimulationIsland * island)
{
    world->lockCriticalOperations();
    {
        hkArray<hkpIslandActivationListener *> & array = world->m_islandActivationListeners;
        for (int i = array.getSize() - 1; i >= 0; --i)
        {
            if (array[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtislDeacCb");
                array[i]->islandDeactivatedCallback(island);
            }
        }
        hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
        worldCallbackUtil_cleanupNullPointers(listeners);
    }
    for (int i = 0; i < island->getEntities().getSize(); ++i)
    {
        hkpEntity * entity = island->getEntities()[i];
        if (entity->m_extendedListeners)
        {
            hkSmallArray<hkpEntityActivationListener *> & array = entity->m_extendedListeners->m_activationListeners;
            for (int j = array.getSize() - 1; j >= 0; --j)
            {
                if (array[j])
                {
                    hkTimeFunctionHelper timer;
                    HK_MONITOR_TIMER("TtentDeacCb");
                    array[j]->entityDeactivatedCallback(island->getEntities()[i]);
                }
            }
            hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(array);
            worldCallbackUtil_cleanupNullPointers(listeners);
        }
    }
    world->unlockAndAttemptToExecutePendingOperations();
}

void hkpWorldCallbackUtil::firePostSimulationCallback(hkpWorld * world)
{
    hkArray<hkpWorldPostSimulationListener *> & array = world->m_worldPostSimulationListeners;
    {
        int previousSize = array.getSize();
        for (int i = array.getSize() - 1; i >= 0; --i)
        {
            if (previousSize > array.getSize())
            {
                i -= previousSize - array.getSize();
                previousSize = array.getSize();
            }
            if (array[i])
            {
                hkTimeFunctionHelper timer;
                HK_MONITOR_TIMER("TtpostSimCb");
                array[i]->postSimulationCallback(world);
            }
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::firePostIntegrateCallback(hkpWorld * world, hkStepInfo const & step)
{
    hkArray<hkpWorldPostIntegrateListener *> & array = world->m_worldPostIntegrateListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtpostIntCb");
            array[i]->postIntegrateCallback(world, step);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::firePostCollideCallback(hkpWorld * world, hkStepInfo const & step)
{
    hkArray<hkpWorldPostCollideListener *> & array = world->m_worldPostCollideListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtpostCollCb");
            array[i]->postCollideCallback(world, step);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireIslandPostIntegrateCallback(hkpWorld * world, hkpSimulationIsland * island, hkStepInfo const & step)
{
    hkArray<hkpIslandPostIntegrateListener *> & array = world->m_islandPostIntegrateListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtpostIntCb");
            array[i]->postIntegrateCallback(island, step);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireIslandPostCollideCallback(hkpWorld * world, hkpSimulationIsland * island, hkStepInfo const & step)
{
    hkArray<hkpIslandPostCollideListener *> & array = world->m_islandPostCollideListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtpostCollCb");
            array[i]->postCollideCallback(island, step);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactImpulseLimitBreached(hkpWorld * world, hkpContactImpulseLimitBreachedListenerInfo const * info, int count)
{
    hkArray<hkpContactImpulseLimitBreachedListener *> & array = world->m_contactImpulseLimitBreachedListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtimpLimitCb");
            array[i]->contactImpulseLimitBreachedCallback(info, count);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireInactiveEntityMoved(hkpWorld * world, hkpEntity * entity)
{
    hkArray<hkpWorldPostSimulationListener *> & array = world->m_worldPostSimulationListeners;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtentMvdCb");
            array[i]->inactiveEntityMovedCallback(entity);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactPointAdded(hkpWorld * world, hkpContactPointAddedEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    event.m_callbackFiredFrom = HK_NULL;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpAddCb");
            array[i]->contactPointAddedCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactPointRemoved(hkpWorld * world, hkpContactPointRemovedEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    event.m_callbackFiredFrom = HK_NULL;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpRemCb");
            array[i]->contactPointRemovedCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

void hkpWorldCallbackUtil::fireContactProcess(hkpWorld * world, hkpContactProcessEvent & event)
{
    hkArray<hkpContactListener *> & array = world->m_contactListeners;
    event.m_callbackFiredFrom = HK_NULL;
    for (int i = array.getSize() - 1; i >= 0; --i)
    {
        if (array[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtcpProcCb");
            array[i]->contactProcessCallback(event);
        }
    }
    hkArray<void *> & listeners = reinterpret_cast<hkArray<void *> &>(array);
    worldCallbackUtil_cleanupNullPointers(listeners);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpWorldCallbackUtil::fireActionAdded(class hkpWorld *, class hkpAction *);
// void worldCallbackUtil_cleanupNullPointers(class hkArray<void *, struct hkContainerHeapAllocator> &);
// public: static void hkpWorldCallbackUtil::fireActionRemoved(class hkpWorld *, class hkpAction *);
// public: static void hkpWorldCallbackUtil::fireEntityAdded(class hkpWorld *, class hkpEntity *);
// public: static void hkpWorldCallbackUtil::fireEntityRemoved(class hkpWorld *, class hkpEntity *);
// public: static void hkpWorldCallbackUtil::fireEntityShapeSet(class hkpWorld *, class hkpEntity *);
// public: static void hkpWorldCallbackUtil::fireEntitySetMotionType(class hkpWorld *, class hkpEntity *);
// public: static void hkpWorldCallbackUtil::firePhantomAdded(class hkpWorld *, class hkpPhantom *);
// public: static void hkpWorldCallbackUtil::firePhantomRemoved(class hkpWorld *, class hkpPhantom *);
// public: static void hkpWorldCallbackUtil::firePhantomShapeSet(class hkpWorld *, class hkpPhantom *);
// public: static void hkpWorldCallbackUtil::fireConstraintAdded(class hkpWorld *, class hkpConstraintInstance *);
// public: static void hkpWorldCallbackUtil::fireConstraintRemoved(class hkpWorld *, class hkpConstraintInstance *);
// public: static void hkpWorldCallbackUtil::fireConstraintBroken(class hkpWorld *, struct hkpConstraintBrokenEvent const &);
// public: static void hkpWorldCallbackUtil::fireConstraintRepaired(class hkpWorld *, struct hkpConstraintRepairedEvent const &);
// public: static void hkpWorldCallbackUtil::fireContactPointCallback(class hkpWorld *, class hkpContactPointEvent &);
// public: static void hkpWorldCallbackUtil::fireContactConstraintAddedCallback(class hkpWorld *, class hkpCollisionEvent &);
// public: static void hkpWorldCallbackUtil::fireContactConstraintRemovedCallback(class hkpWorld *, class hkpCollisionEvent &);
// public: static void hkpWorldCallbackUtil::fireWorldDeleted(class hkpWorld *);
// public: static void hkpWorldCallbackUtil::fireWorldRemoveAll(class hkpWorld *);
// public: static void hkpWorldCallbackUtil::fireIslandActivated(class hkpWorld *, class hkpSimulationIsland *);
// void worldCallbackUtil_cleanupNullPointers(class hkSmallArray<void *> &);
// public: static void hkpWorldCallbackUtil::fireIslandDeactivated(class hkpWorld *, class hkpSimulationIsland *);
// public: static void hkpWorldCallbackUtil::firePostSimulationCallback(class hkpWorld *);
// public: static void hkpWorldCallbackUtil::firePostIntegrateCallback(class hkpWorld *, class hkStepInfo const &);
// public: static void hkpWorldCallbackUtil::firePostCollideCallback(class hkpWorld *, class hkStepInfo const &);
// public: static void hkpWorldCallbackUtil::fireIslandPostIntegrateCallback(class hkpWorld *, class hkpSimulationIsland *, class hkStepInfo const &);
// public: static void hkpWorldCallbackUtil::fireIslandPostCollideCallback(class hkpWorld *, class hkpSimulationIsland *, class hkStepInfo const &);
// public: static void hkpWorldCallbackUtil::fireContactImpulseLimitBreached(class hkpWorld *, class hkpContactImpulseLimitBreachedListenerInfo const *, int);
// public: static void hkpWorldCallbackUtil::fireInactiveEntityMoved(class hkpWorld *, class hkpEntity *);
// public: static void hkpWorldCallbackUtil::fireContactPointAdded(class hkpWorld *, struct hkpContactPointAddedEvent &);
// public: static void hkpWorldCallbackUtil::fireContactPointRemoved(class hkpWorld *, struct hkpContactPointRemovedEvent &);
// public: static void hkpWorldCallbackUtil::fireContactProcess(class hkpWorld *, struct hkpContactProcessEvent &);
// public: int hkArrayBase<class hkpActionListener *>::getSize(void) const;
// public: int hkArrayBase<class hkpIslandPostCollideListener *>::getSize(void) const;
// public: int hkArrayBase<class hkpContactImpulseLimitBreachedListener *>::getSize(void) const;
// public: void hkArrayBase<void *>::removeAtAndCopy(int);
// public: int hkSmallArray<void *>::getSize(void) const;
// public: void hkSmallArray<void *>::removeAtAndCopy(int);
// public: void *& hkSmallArray<void *>::operator[](int);

//public: static void hkpWorldCallbackUtil::fireActionAdded(class hkpWorld *, class hkpAction *)
//{
//    mangled_ppc("?fireActionAdded@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpAction@@@Z");
//};

//void worldCallbackUtil_cleanupNullPointers(class hkArray<void *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?worldCallbackUtil_cleanupNullPointers@@YAXAAV?$hkArray@PAXUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireActionRemoved(class hkpWorld *, class hkpAction *)
//{
//    mangled_ppc("?fireActionRemoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpAction@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireEntityAdded(class hkpWorld *, class hkpEntity *)
//{
//    mangled_ppc("?fireEntityAdded@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpEntity@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireEntityRemoved(class hkpWorld *, class hkpEntity *)
//{
//    mangled_ppc("?fireEntityRemoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpEntity@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireEntityShapeSet(class hkpWorld *, class hkpEntity *)
//{
//    mangled_ppc("?fireEntityShapeSet@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpEntity@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireEntitySetMotionType(class hkpWorld *, class hkpEntity *)
//{
//    mangled_ppc("?fireEntitySetMotionType@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpEntity@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePhantomAdded(class hkpWorld *, class hkpPhantom *)
//{
//    mangled_ppc("?firePhantomAdded@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpPhantom@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePhantomRemoved(class hkpWorld *, class hkpPhantom *)
//{
//    mangled_ppc("?firePhantomRemoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpPhantom@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePhantomShapeSet(class hkpWorld *, class hkpPhantom *)
//{
//    mangled_ppc("?firePhantomShapeSet@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpPhantom@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireConstraintAdded(class hkpWorld *, class hkpConstraintInstance *)
//{
//    mangled_ppc("?fireConstraintAdded@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpConstraintInstance@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireConstraintRemoved(class hkpWorld *, class hkpConstraintInstance *)
//{
//    mangled_ppc("?fireConstraintRemoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpConstraintInstance@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireConstraintBroken(class hkpWorld *, struct hkpConstraintBrokenEvent const &)
//{
//    mangled_ppc("?fireConstraintBroken@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@ABUhkpConstraintBrokenEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireConstraintRepaired(class hkpWorld *, struct hkpConstraintRepairedEvent const &)
//{
//    mangled_ppc("?fireConstraintRepaired@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@ABUhkpConstraintRepairedEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactPointCallback(class hkpWorld *, class hkpContactPointEvent &)
//{
//    mangled_ppc("?fireContactPointCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAVhkpContactPointEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactConstraintAddedCallback(class hkpWorld *, class hkpCollisionEvent &)
//{
//    mangled_ppc("?fireContactConstraintAddedCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAVhkpCollisionEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactConstraintRemovedCallback(class hkpWorld *, class hkpCollisionEvent &)
//{
//    mangled_ppc("?fireContactConstraintRemovedCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAVhkpCollisionEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireWorldDeleted(class hkpWorld *)
//{
//    mangled_ppc("?fireWorldDeleted@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireWorldRemoveAll(class hkpWorld *)
//{
//    mangled_ppc("?fireWorldRemoveAll@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireIslandActivated(class hkpWorld *, class hkpSimulationIsland *)
//{
//    mangled_ppc("?fireIslandActivated@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpSimulationIsland@@@Z");
//};

//void worldCallbackUtil_cleanupNullPointers(class hkSmallArray<void *> &)
//{
//    mangled_ppc("?worldCallbackUtil_cleanupNullPointers@@YAXAAV?$hkSmallArray@PAX@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireIslandDeactivated(class hkpWorld *, class hkpSimulationIsland *)
//{
//    mangled_ppc("?fireIslandDeactivated@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpSimulationIsland@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePostSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?firePostSimulationCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePostIntegrateCallback(class hkpWorld *, class hkStepInfo const &)
//{
//    mangled_ppc("?firePostIntegrateCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@ABVhkStepInfo@@@Z");
//};

//public: static void hkpWorldCallbackUtil::firePostCollideCallback(class hkpWorld *, class hkStepInfo const &)
//{
//    mangled_ppc("?firePostCollideCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@ABVhkStepInfo@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireIslandPostIntegrateCallback(class hkpWorld *, class hkpSimulationIsland *, class hkStepInfo const &)
//{
//    mangled_ppc("?fireIslandPostIntegrateCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpSimulationIsland@@ABVhkStepInfo@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireIslandPostCollideCallback(class hkpWorld *, class hkpSimulationIsland *, class hkStepInfo const &)
//{
//    mangled_ppc("?fireIslandPostCollideCallback@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpSimulationIsland@@ABVhkStepInfo@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactImpulseLimitBreached(class hkpWorld *, class hkpContactImpulseLimitBreachedListenerInfo const *, int)
//{
//    mangled_ppc("?fireContactImpulseLimitBreached@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PBVhkpContactImpulseLimitBreachedListenerInfo@@H@Z");
//};

//public: static void hkpWorldCallbackUtil::fireInactiveEntityMoved(class hkpWorld *, class hkpEntity *)
//{
//    mangled_ppc("?fireInactiveEntityMoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@PAVhkpEntity@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactPointAdded(class hkpWorld *, struct hkpContactPointAddedEvent &)
//{
//    mangled_ppc("?fireContactPointAdded@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAUhkpContactPointAddedEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactPointRemoved(class hkpWorld *, struct hkpContactPointRemovedEvent &)
//{
//    mangled_ppc("?fireContactPointRemoved@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAUhkpContactPointRemovedEvent@@@Z");
//};

//public: static void hkpWorldCallbackUtil::fireContactProcess(class hkpWorld *, struct hkpContactProcessEvent &)
//{
//    mangled_ppc("?fireContactProcess@hkpWorldCallbackUtil@@SAXPAVhkpWorld@@AAUhkpContactProcessEvent@@@Z");
//};

//public: int hkArrayBase<class hkpActionListener *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkpActionListener@@@@QBAHXZ");
//};

//public: int hkArrayBase<class hkpIslandPostCollideListener *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkpIslandPostCollideListener@@@@QBAHXZ");
//};

//public: int hkArrayBase<class hkpContactImpulseLimitBreachedListener *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkpContactImpulseLimitBreachedListener@@@@QBAHXZ");
//};

//public: void hkArrayBase<void *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@PAX@@QAAXH@Z");
//};

//public: int hkSmallArray<void *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkSmallArray@PAX@@QBAHXZ");
//};

//public: void hkSmallArray<void *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkSmallArray@PAX@@QAAXH@Z");
//};

//public: void *& hkSmallArray<void *>::operator[](int)
//{
//    mangled_ppc("??A?$hkSmallArray@PAX@@QAAAAPAXH@Z");
//};

