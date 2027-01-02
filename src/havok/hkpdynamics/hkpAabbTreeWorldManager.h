#pragma once
#ifndef __HKPAABBTREEWORLDMANAGER_H__
#define __HKPAABBTREEWORLDMANAGER_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpKdTreeWorldManager.h"
#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkbase/hkMap.h"
#ifndef HK_SOURCE_ROOT
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#endif
#include "havok/hkinternal/hkAabbTree.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

/* ---------- constants */

/* ---------- definitions */

class hkSemaphore;
struct hkpCollisionQueryJobHeader;

class hkpAabbTreeWorldManager
    : public hkpTreeWorldManager
    , public hkpEntityListener
    , public hkpPhantomListener
    , public hkpIslandActivationListener
    , public hkpWorldPostSimulationListener
{
public:
    static void operator delete(void * p)
    {
        hkpAabbTreeWorldManager * obj = static_cast<hkpAabbTreeWorldManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
    }

    hkpAabbTreeWorldManager(hkpWorld * world, hkpWorldCinfo::TreeUpdateType updateType, float rebuildRate);
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpAabbTreeWorldManager * obj = static_cast<hkpAabbTreeWorldManager *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    virtual ~hkpAabbTreeWorldManager();

    void reset();

    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void entitySetMotionTypeCallback(hkpEntity * entity);
    virtual void entityDeletedCallback(hkpEntity * entity);

    virtual void phantomAddedCallback(hkpPhantom * phantom);
    virtual void phantomRemovedCallback(hkpPhantom * phantom);

    virtual void islandDeactivatedCallback(hkpSimulationIsland * island);
    virtual void islandActivatedCallback(hkpSimulationIsland * island);

    virtual void postSimulationCallback(hkpWorld * world);
    virtual void inactiveEntityMovedCallback(hkpEntity * entity);

    virtual void updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool);
    virtual bool isUpToDate() const { return m_isUpToDate; }
    virtual void setUpToDate(bool upToDate) { m_isUpToDate = upToDate; }

    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output) const;
    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpRayHitCollector & collector) const;
    virtual void linearCast(hkpCollidable const * collidable, hkpLinearCastInput const & input,
        hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collisionInput,
        hkpCollisionAgentConfig * config, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);

    virtual int calcWorkingBufferSize(int maxNumObjects);
    virtual void setWorkingBuffer(void * buffer);

    static void gatherCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world);
    static void gatherActiveCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world);
    static void gatherInactiveCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world);

    void checkConsistency();

protected:
    void removeObjectFromTree(hkpWorldObject const * object);
    void buildActiveTree(hkArray<hkpCollidable const *> & collidables, hkJobQueue * queue, hkJobThreadPool * threadPool);
    void buildInactiveTree(hkArray<hkpCollidable const *> & collidables, hkJobQueue * queue, hkJobThreadPool * threadPool);
    void buildKdTree(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkpWorld * world, hkJobQueue * queue, hkJobThreadPool * threadPool);
    void setTreeIsClean();
    void clearActiveTree();
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * getNode(hkpCollidable const * collidable);
    unsigned short getNodeIdx(hkpCollidable const * collidable) const;
    static void setNode(hkpCollidable const * collidable, unsigned short idx);
    void incrementalBuild(hkJobQueue * queue, hkJobThreadPool * threadPool);
    void fullBuild(hkJobQueue * queue, hkJobThreadPool * threadPool);
    bool scanActiveListAndGetInactivated(hkArray<hkpCollidable const *> & inactivated);
    void pushBackToActiveList(hkpCollidable const * collidable);
    void queueActivated(hkpCollidable const * collidable);
    void queueInactivated(hkpCollidable const * collidable);

    bool objIsActive(int & value, hkpCollidable const * collidable) const
    {
        unsigned short idx = getNodeIdx(collidable);
        return value == 1 && idx != 0xffff;
    }

    void objActivated(int & value) const
    {
        value++;
    }

    void objInactivated(int & value) const
    {
        value--;
    }

    bool m_useInactiveTree;
    hkpWorld * m_world;
    bool m_initialized;
    hkKdTreeBuildInput::WorkingSet m_kdTreeWorkingSet;
    int m_maxObjects;
    hkpCollisionQueryJobHeader * m_jobHeader;
    float m_rebuildRate;
    hkArray<hkpCollidable const *> m_activeList;
    hkPointerMap<hkpCollidable const *, int> m_activationMap;
    bool m_checkAllActive;
    int m_activeListCheckIdx;
    int m_numObjectsToCheck;
    bool m_isUpToDate;
    bool m_isDirty;
    hkSemaphore * m_semaphore;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAABBTREEWORLDMANAGER_H__
