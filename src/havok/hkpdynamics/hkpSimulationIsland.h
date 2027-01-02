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

    void addConstraintInfo(class hkpConstraintInstance * constraint, hkpConstraintInfo & info);
    void subConstraintInfo(class hkpConstraintInstance * constraint, hkpConstraintInfo & info);

    hkpConstraintInfo m_constraintInfo;
};

class hkpSimulationIsland
    : public hkpConstraintOwner
{
public:
    friend class hkpWorld;
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpSimulationIsland * island = static_cast<hkpSimulationIsland *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        island->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return island;
    }
    static void operator delete(void * p)
    {
        hkpSimulationIsland * island = static_cast<hkpSimulationIsland *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, island->m_memSizeAndFlags);
    }

    static hkClass const & staticClass();
    virtual hkClass const * getClassType() const;

    hkArray<hkpEntity *> const & getEntities() const;
    bool isFullyConnected();
    void isValid();
    void mergeConstraintInfo(hkpSimulationIsland & other);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

protected:
    hkpSimulationIsland(hkpWorld * world);
    virtual ~hkpSimulationIsland();
    void internalAddEntity(hkpEntity * entity);
    void internalRemoveEntity(hkpEntity * entity);
    void addAction(hkpAction * action);
    void removeAction(hkpAction * action);
    bool isFullyConnected(class hkUnionFind & unionFind);
    virtual void addConstraintToCriticalLockedIsland(class hkpConstraintInstance * constraint);
    virtual void removeConstraintFromCriticalLockedIsland(class hkpConstraintInstance * constraint);
    virtual void addCallbackRequest(hkpConstraintInstance * constraint, int request);
    virtual void checkAccessRw();

public:

    hkBool isFixed() const { return m_storageIndex == 0xffff; }
    void markForWrite();
    void unmarkForWrite() { m_multiThreadCheck.unmarkForWrite(); }
    hkMultiThreadCheck & getMultiThreadCheck() const;
    hkArray<hkpAction *> const & getActions() const { return m_actions; }
    int getMemUsageForIntegration();
    hkpWorld * getWorld() { return m_world; }
    int getStorageIndex();
    friend class hkpWorldOperationUtil;
    void markAllEntitiesReadOnly() const;
    void unmarkAllEntitiesReadOnly() const;

    hkpWorld * m_world;
    int m_numConstraints;
    hkUint16 m_storageIndex;
    hkUint16 m_dirtyListIndex;
    hkUint8 m_splitCheckFrameCounter;
    hkUint8 m_splitCheckRequested : 2;
    hkUint8 m_isSparse : 2;
    hkUint8 m_actionListCleanupNeeded : 2;
    hkUint8 m_allowIslandLocking : 2;
    bool m_isInActiveIslandsArray : 2;
    bool m_activeMark : 2;
    bool m_inPostCollideJob : 2;
    bool m_inIntegrateJob : 2;
    hkMultiThreadCheck m_multiThreadCheck;
    float m_timeSinceLastHighFrequencyCheck;
    float m_timeSinceLastLowFrequencyCheck;
    hkArray<hkpAction *> m_actions;
    float m_timeOfDeactivation;
    hkInplaceArray<hkpEntity *, 1> m_entities;
    hkpAgentNnTrack m_agentNnTrack;
};

extern hkClass const hkpSimulationIslandClass;
hkBool hkSimulationIsland_isSameIslandOrToBeMerged(hkpWorld * world, hkpSimulationIsland * islandA, hkpSimulationIsland * islandB);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONISLAND_H__

