#pragma once
#ifndef __HKPAABBTREEWORLDLINEARCASTER_H__
#define __HKPAABBTREEWORLDLINEARCASTER_H__

/* ---------- headers */

#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCdPointCollector;
class hkpCollidable;
class hkpCollidableCollidableFilter;
struct hkpLinearCastInput;

template<class Aabb>
class hkpAabbTreeWorldLinearCaster
    : public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Collector
{
public:
    hkpAabbTreeWorldLinearCaster() {}
    virtual ~hkpAabbTreeWorldLinearCaster() {}

    void linearCast(hkAabbTree<Aabb, unsigned short> const * tree, hkpCollidable const * collA,
        hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
        hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
        hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector);

protected:
    virtual float addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf);
    virtual float addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf);
    virtual float addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf);
    virtual float addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf);

    void testCollidable(hkpCollidable const * collidable);

    hkpLinearCastInput const * m_input;
    hkpCollidableCollidableFilter const * m_filter;
    hkpCdPointCollector * m_castCollector;
    hkpCdPointCollector * m_startCollector;
    hkpCollidable const * m_collidable;
    hkpShapeType m_type;
    hkpLinearCastCollisionInput m_castInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAABBTREEWORLDLINEARCASTER_H__

