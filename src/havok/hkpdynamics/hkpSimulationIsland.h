#pragma once
#ifndef __HKPSIMULATIONISLAND_H__
#define __HKPSIMULATIONISLAND_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMultiThreadCheck.h"

#include "havok/hkbase/hkMemoryRouter.h"

class hkpAction;
class hkpEntity;

class hkpWorld;

#include "havok/hkpdynamics/hkpConstraintConstructionKit.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"

class hkpConstraintOwner : public hkReferencedObject
{
public:
    static void operator delete(void * p)
    {
        hkpConstraintOwner * owner = static_cast<hkpConstraintOwner *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, owner->m_memSizeAndFlags);
    }

    // Query-only collision agents have no island or constraint callbacks.
    virtual void addConstraintToCriticalLockedIsland(class hkpConstraintInstance *) {}
    virtual void removeConstraintFromCriticalLockedIsland(hkpConstraintInstance *) {}
    virtual void addCallbackRequest(hkpConstraintInstance *, int) {}
    virtual void checkAccessRw() {}

    hkpConstraintInfo m_constraintInfo;
};

class hkpSimulationIsland
    : public hkpConstraintOwner
{
public:
    hkArray<hkpEntity *> const & getEntities() const;

    hkBool isFixed() const;
    void markForWrite();
    void unmarkForWrite();
    hkMultiThreadCheck & getMultiThreadCheck() const;
    hkpWorld * getWorld();

    hkpWorld * m_world;
    int m_numConstraints;
    hkUint16 m_storageIndex;
    hkUint16 m_dirtyListIndex;
    hkUint8 m_splitCheckFrameCounter;
    hkUint8 m_splitCheckRequested : 2;
    hkUint8 m_isSparse : 2;
    hkUint8 m_actionListCleanupNeeded : 2;
    hkUint8 m_allowIslandLocking : 2;
    hkUint8 m_isInActiveIslandsArray : 2;
    hkUint8 m_activeMark : 2;
    hkUint8 m_inIntegrateJob : 2;
    hkUint8 m_inPostCollideJob : 2;
    hkMultiThreadCheck m_multiThreadCheck;
    float m_timeSinceLastHighFrequencyCheck;
    float m_timeSinceLastLowFrequencyCheck;
    hkArray<hkpAction *> m_actions;
    float m_timeOfDeactivation;
    hkInplaceArray<hkpEntity *, 1> m_entities;
    hkpAgentNnTrack m_agentNnTrack;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONISLAND_H__

