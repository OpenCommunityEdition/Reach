#pragma once
#ifndef __HKPKDTREECOLLIDABLERAYCASTER_H__
#define __HKPKDTREECOLLIDABLERAYCASTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkNew.h"
#include "havok/hkinternal/hkKdTreeAabbCastUtils.h"

struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;
class hkpRayCollidableFilter;
class hkpRayShapeCollectionFilter;
class hkpRayHitCollector;

class hkpKdTreeCollidableRaycaster : public hkKdTreeCastCollector
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpKdTreeCollidableRaycaster));
        }
    }

    hkpKdTreeCollidableRaycaster()
        : m_input(HK_NULL),
          m_collidableFilter(HK_NULL),
          m_shapeCollectionFilter(HK_NULL),
          m_result(HK_NULL),
          m_collector(HK_NULL)
    {
    }

    hkpWorldRayCastInput const * m_input;
    hkpRayCollidableFilter const * m_collidableFilter;
    hkpRayShapeCollectionFilter const * m_shapeCollectionFilter;
    hkpWorldRayCastOutput * m_result;
    hkpRayHitCollector * m_collector;

public:
    virtual hkBool addMidPhaseHit(unsigned long primitiveId);
    virtual hkBool hasHit();
    virtual float getHitFraction();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREECOLLIDABLERAYCASTER_H__

