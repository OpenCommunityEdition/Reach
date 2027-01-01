#pragma once
#ifndef __HKPCPUWORLDLINEARCASTJOB_H__
#define __HKPCPUWORLDLINEARCASTJOB_H__

/* ---------- headers */

#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkinternal/hkKdTreeAabbCastUtils.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpWorldLinearCaster.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollidable;
class hkpCollidableCollidableFilter;
class hkpFixedBufferCdPointCollector;

class hkCpuWorldLinearCastCollector
    : public hkpBroadPhaseCastCollector
    , public hkKdTreeCastCollector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Collector
    , public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Collector
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCpuWorldLinearCastCollector));
        }
    }

    hkCpuWorldLinearCastCollector() {}

    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf);
    virtual hkBool addMidPhaseHit(unsigned long primitiveId);
    virtual hkBool hasHit();
    virtual float getHitFraction();

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadphaseHandle, int castIndex);
    float testCollidable(hkpCollidable const * collidable);

public:
    hkpCollisionFilter const * m_filter;
    hkpFixedBufferCdPointCollector * m_castCollector;
    hkpCollidable const * m_collidable;
    hkpShapeType m_shapeType;
    hkpLinearCastCollisionInput m_castInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUWORLDLINEARCASTJOB_H__

