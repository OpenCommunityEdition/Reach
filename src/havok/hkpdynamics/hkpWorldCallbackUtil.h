#pragma once
#ifndef __HKPWORLDCALLBACKUTIL_H__
#define __HKPWORLDCALLBACKUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpContactListener.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"

class hkStepInfo;
class hkpContactImpulseLimitBreachedListenerInfo;
class hkpContactImpulseLimitBreachedListenerInfo
{
public:
    void set(hkpConstraintInstance * constraintInstance, hkpContactPointProperties * properties, hkContactPoint * cp, bool toi);

    unsigned int m_data[4];
};

class hkpEntityActivationListener
{
public:
    virtual ~hkpEntityActivationListener();
    virtual void entityDeactivatedCallback(hkpEntity * entity) = 0;
    virtual void entityActivatedCallback(hkpEntity * entity) = 0;
};

class hkpActionListener
{
public:
    virtual ~hkpActionListener();
    virtual void actionAddedCallback(hkpAction * action);
    virtual void actionRemovedCallback(hkpAction * action);
};

class hkpPhantomListener
{
public:
    virtual ~hkpPhantomListener();
    virtual void phantomAddedCallback(hkpPhantom * phantom);
    virtual void phantomRemovedCallback(hkpPhantom * phantom);
    virtual void phantomShapeSetCallback(hkpPhantom * phantom);
    virtual void phantomDeletedCallback(hkpPhantom * phantom);
};

class hkpWorldDeletionListener
{
public:
    virtual ~hkpWorldDeletionListener();
    virtual void worldDeletedCallback(hkpWorld * world) = 0;
    virtual void worldRemoveAllCallback(hkpWorld * world);
};

class hkpIslandActivationListener
{
public:
    virtual ~hkpIslandActivationListener();
    virtual void islandActivatedCallback(hkpSimulationIsland * island) = 0;
    virtual void islandDeactivatedCallback(hkpSimulationIsland * island) = 0;
};

class hkpWorldPostIntegrateListener
{
public:
    virtual ~hkpWorldPostIntegrateListener();
    virtual void postIntegrateCallback(hkpWorld * world, hkStepInfo const & step) = 0;
};

class hkpWorldPostCollideListener
{
public:
    virtual ~hkpWorldPostCollideListener();
    virtual void postCollideCallback(hkpWorld * world, hkStepInfo const & step) = 0;
};

class hkpIslandPostIntegrateListener
{
public:
    virtual ~hkpIslandPostIntegrateListener();
    virtual void postIntegrateCallback(hkpSimulationIsland * island, hkStepInfo const & step) = 0;
};

class hkpIslandPostCollideListener
{
public:
    virtual ~hkpIslandPostCollideListener();
    virtual void postCollideCallback(hkpSimulationIsland * island, hkStepInfo const & step) = 0;
};

class hkpContactImpulseLimitBreachedListener
{
public:
    virtual ~hkpContactImpulseLimitBreachedListener();
    virtual void contactImpulseLimitBreachedCallback(hkpContactImpulseLimitBreachedListenerInfo const * info, int count) = 0;
};

class hkpWorldCallbackUtil
{
public:
    static void fireActionAdded(hkpWorld * world, hkpAction * action);
    static void fireActionRemoved(hkpWorld * world, hkpAction * action);
    static void fireEntityAdded(hkpWorld * world, hkpEntity * entity);
    static void fireEntityRemoved(hkpWorld * world, hkpEntity * entity);
    static void fireEntityShapeSet(hkpWorld * world, hkpEntity * entity);
    static void fireEntitySetMotionType(hkpWorld * world, hkpEntity * entity);
    static void firePhantomAdded(hkpWorld * world, hkpPhantom * phantom);
    static void firePhantomRemoved(hkpWorld * world, hkpPhantom * phantom);
    static void firePhantomShapeSet(hkpWorld * world, hkpPhantom * phantom);
    static void fireConstraintAdded(hkpWorld * world, hkpConstraintInstance * constraint);
    static void fireConstraintRemoved(hkpWorld * world, hkpConstraintInstance * constraint);
    static void fireConstraintBroken(hkpWorld * world, hkpConstraintBrokenEvent const & event);
    static void fireConstraintRepaired(hkpWorld * world, hkpConstraintRepairedEvent const & event);
    static void fireContactPointCallback(hkpWorld * world, hkpContactPointEvent & event);
    static void fireContactConstraintAddedCallback(hkpWorld * world, hkpCollisionEvent & event);
    static void fireContactConstraintRemovedCallback(hkpWorld * world, hkpCollisionEvent & event);
    static void fireWorldDeleted(hkpWorld * world);
    static void fireWorldRemoveAll(hkpWorld * world);
    static void fireIslandActivated(hkpWorld * world, hkpSimulationIsland * island);
    static void fireIslandDeactivated(hkpWorld * world, hkpSimulationIsland * island);
    static void firePostSimulationCallback(hkpWorld * world);
    static void firePostIntegrateCallback(hkpWorld * world, hkStepInfo const & step);
    static void firePostCollideCallback(hkpWorld * world, hkStepInfo const & step);
    static void fireIslandPostIntegrateCallback(hkpWorld * world, hkpSimulationIsland * island, hkStepInfo const & step);
    static void fireIslandPostCollideCallback(hkpWorld * world, hkpSimulationIsland * island, hkStepInfo const & step);
    static void fireContactImpulseLimitBreached(hkpWorld * world, hkpContactImpulseLimitBreachedListenerInfo const * info, int count);
    static void fireInactiveEntityMoved(hkpWorld * world, hkpEntity * entity);
    static void fireContactPointAdded(hkpWorld * world, hkpContactPointAddedEvent & event);
    static void fireContactPointRemoved(hkpWorld * world, hkpContactPointRemovedEvent & event);
    static void fireContactProcess(hkpWorld * world, hkpContactProcessEvent & event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkpIslandActivationListener::~hkpIslandActivationListener()
{
}

inline void hkpContactImpulseLimitBreachedListenerInfo::set(hkpConstraintInstance * constraintInstance, hkpContactPointProperties * properties, hkContactPoint * cp, bool toi)
{
    reinterpret_cast<unsigned short *>(m_data)[0] = static_cast<unsigned short>(toi + 1);
    reinterpret_cast<unsigned short *>(m_data)[1] = 1;
    m_data[1] = reinterpret_cast<unsigned int>(constraintInstance);
    m_data[3] = reinterpret_cast<unsigned int>(cp);
    m_data[2] = reinterpret_cast<unsigned int>(properties);
}

#endif // __HKPWORLDCALLBACKUTIL_H__

