#pragma once
#ifndef __HKPAABBTREECOLLIDABLERAYCASTER_H__
#define __HKPAABBTREECOLLIDABLERAYCASTER_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkinternal/hkAabbTreeQueryUtils.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollidable;
class hkpRayCollidableFilter;
class hkpRayHitCollector;
class hkpRayShapeCollectionFilter;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

class hkpAabbTreeCollidableRaycaster
    : public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Collector
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpAabbTreeCollidableRaycaster));
        }
    }

    hkpAabbTreeCollidableRaycaster();
    virtual ~hkpAabbTreeCollidableRaycaster() {}

    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf);

private:
    void testCollidable(hkpCollidable const * collidable);

public:
    hkpWorldRayCastInput const * m_input;
    hkpRayCollidableFilter const * m_filter;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
    hkpWorldRayCastOutput * m_output;
    hkpRayHitCollector * m_collector;
    float m_earlyOutHitFraction;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAABBTREECOLLIDABLERAYCASTER_H__

