#pragma once
#ifndef __HKPPHANTOM_H__
#define __HKPPHANTOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldObject.h"

#include "havok/hkbase/hkMemoryRouter.h"

class hkpPhantomListener;
class hkpPhantomOverlapListener;
class hkpCollidable;
class hkAabb;
extern hkClass const hkpPhantomClass;
enum hkpCollidableAccept { HK_COLLIDABLE_ACCEPT, HK_COLLIDABLE_REJECT };
enum hkpPhantomType { HK_PHANTOM_AABB, HK_PHANTOM_SIMPLE_SHAPE, HK_PHANTOM_CACHING_SHAPE };
enum hkpPhantomType;

class hkpPhantom : public hkpWorldObject
{
public:
    friend class hkpWorld;
    static void * operator new(unsigned int size);
    hkReferencedObject const * iMustBeDerivedFromReferencedObject() const { return this; }
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpPhantom(hkFinishLoadedObjectFlag flag)
        : hkpWorldObject(flag)
    {
    }

    virtual ~hkpPhantom();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpPhantomType getType() const = 0;
    virtual void calcAabb(hkAabb & aabb) = 0;
    virtual void addOverlappingCollidable(hkpCollidable * collidable) = 0;
    virtual hkBool isOverlappingCollidableAdded(hkpCollidable const * collidable) = 0;
    virtual void removeOverlappingCollidable(hkpCollidable * collidable) = 0;
    virtual void ensureDeterministicOrder() = 0;
    virtual hkpPhantom * clone() const = 0;

    // Only phantoms that cache collection filters need an update.
    virtual void updateShapeCollectionFilter() {}
    virtual void deallocateInternalArrays();

    void addPhantomOverlapListener(hkpPhantomOverlapListener * listener);
    void removePhantomOverlapListener(hkpPhantomOverlapListener * listener);
    void updateBroadPhase(hkAabb const & aabb);
    void firePhantomShapeSet();
    void firePhantomAdded();
    void firePhantomRemoved();
    void setBoundingVolumeData(hkAabb const & aabb);
    void addPhantomListener(hkpPhantomListener * el);
    void removePhantomListener(hkpPhantomListener * el);

protected:
    void firePhantomDeleted();
    void removeNullOverlapListeners();
    void removeNullPhantomListeners();
    hkpCollidableAccept fireCollidableAdded(hkpCollidable const * collidable);
    void fireCollidableRemoved(hkpCollidable const * collidable, hkBool wasAdded);

    explicit hkpPhantom(hkpShape const * shape)
        : hkpWorldObject(shape, BROAD_PHASE_PHANTOM)
    {
        m_collidable.setOwner(this);
    }

public:
    hkArray<hkpPhantomOverlapListener *> m_overlapListeners;
    hkArray<hkpPhantomListener *> m_phantomListeners;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOM_H__

