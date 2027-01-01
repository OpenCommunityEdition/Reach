#pragma once
#ifndef __HKPCPUWORLDRAYCASTJOB_H__
#define __HKPCPUWORLDRAYCASTJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkinternal/hkKdTreeAabbCastUtils.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpFixedBufferRayHitCollector.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpWorldRayCaster.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollidable;
struct hkpWorldRayCastOutput;

class hkCpuWorldRayCastCollector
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
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCpuWorldRayCastCollector));
        }
    }

    hkCpuWorldRayCastCollector();

    void resetHitInfo();

    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf);
    virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf);

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex);
    virtual hkBool addMidPhaseHit(unsigned long primitiveId);
    virtual hkBool hasHit();
    virtual float getHitFraction();

    hkBool testCollidable(hkpCollidable const * collidable);

public:
    hkpCollisionFilter const * m_filter;
    float m_hitFraction;
    hkBool m_hit;
    hkpWorldRayCastCommand * m_command;
    hkpWorldRayCastInput const * m_input;
    hkpWorldRayCastOutput * m_result;
    hkpWorldRayCastOutput * m_nextFreeResult;
    hkpShapeRayCastInput m_shapeInput;
    hkpFixedBufferRayHitCollector * m_fixedBufferCollector;
    hkVector4 m_earlyOutHitFraction;
};

/* ---------- prototypes */

void castRayBroadPhase(hkpBroadPhase const * broadPhase, hkpWorldRayCastCommand * command,
    hkCpuWorldRayCastCollector * collector, hkpFixedBufferRayHitCollector * fixedBufferCollector);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUWORLDRAYCASTJOB_H__


