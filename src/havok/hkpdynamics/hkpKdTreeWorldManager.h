#pragma once
#ifndef __HKPKDTREEWORLDMANAGER_H__
#define __HKPKDTREEWORLDMANAGER_H__

/* ---------- headers */
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"

class hkJobQueue;
class hkJobThreadPool;
class hkKdTree;
class hkpCollidable;
class hkpCollidableCollidableFilter;
class hkpCollisionFilter;
class hkpCdPointCollector;
class hkpRayHitCollector;
class hkpWorld;
class hkpWorldObject;
struct hkpCollisionAgentConfig;
struct hkpCollisionInput;
struct hkpLinearCastInput;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

namespace hkAabbTreeData
{
    struct hkAabbTreeAabb16;
}
template<class Aabb, class hkIdxType> class hkAabbTree;

class hkpTreeWorldManager : public hkReferencedObject
{
public:
    enum Type
    {
        MANAGER_KDTREE = 0,
        MANAGER_AABBTREE = 1
    };

    hkpTreeWorldManager()
        : m_aabbTree(HK_NULL),
          m_tree(HK_NULL)
    {
    }
    virtual void updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool) = 0;
    virtual bool isUpToDate() const = 0;
    virtual void setUpToDate(bool upToDate) = 0;
    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output) const = 0;
    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpRayHitCollector & collector) const = 0;
    virtual void linearCast(hkpCollidable const * collA, hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
        hkpCollisionInput const & collInput, hkpCollisionAgentConfig * config, hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector) = 0;
    virtual int calcWorkingBufferSize(int maxSize) { return 0; }
    virtual void setWorkingBuffer(void * buffer) {}

    Type m_type;
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * m_aabbTree;
    hkKdTree * m_tree;

    hkKdTree const * getKdTree() const { return m_tree; }
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const * getAabbTree() const
    {
        return m_aabbTree;
    }
};

class hkpKdTreeWorldManager : public hkpTreeWorldManager, public hkpEntityListener, public hkpPhantomListener
{
public:
    enum ObjectRemovedBehavior
    {
        BEHAVIOR_SET_OUT_OF_DATE = 0,
        BEHAVIOR_INVALIDATE_IN_TREE = 1
    };

    static void operator delete(void * p)
    {
        hkpKdTreeWorldManager * manager = static_cast<hkpKdTreeWorldManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, manager->m_memSizeAndFlags);
    }

    hkpKdTreeWorldManager(hkpWorld * world, ObjectRemovedBehavior objectRemovedBehavior = BEHAVIOR_SET_OUT_OF_DATE);
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpKdTreeWorldManager * obj = static_cast<hkpKdTreeWorldManager *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    virtual ~hkpKdTreeWorldManager();

    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void entitySetMotionTypeCallback(hkpEntity * entity);

    virtual void phantomAddedCallback(hkpPhantom * phantom);
    virtual void phantomRemovedCallback(hkpPhantom * phantom);

    virtual void updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool);
    void buildTree(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkJobQueue * jobQueue, hkJobThreadPool * jobThreadPool);

    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output) const;
    virtual void castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpRayHitCollector & collector) const;
    virtual void linearCast(hkpCollidable const * collA, hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
        hkpCollisionInput const & collInput, hkpCollisionAgentConfig * config, hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector);

    virtual bool isUpToDate() const;
    virtual void setUpToDate(bool upToDate);

protected:
    void removeObjectFromTree(hkpWorldObject const * object);
    void gatherCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables);
    void buildTreeSingleThreaded(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables);
    void buildTreeDistributed(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkJobQueue * jobQueue, hkJobThreadPool * jobThreadPool);

    hkpWorld * m_world;
    hkBool m_mustUpdateTree;
    hkEnum<ObjectRemovedBehavior, hkUint8> m_objectRemovedBehavior;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREEWORLDMANAGER_H__
