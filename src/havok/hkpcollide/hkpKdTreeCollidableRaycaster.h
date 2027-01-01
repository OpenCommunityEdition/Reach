#pragma once
#ifndef __HKPKDTREECOLLIDABLERAYCASTER_H__
#define __HKPKDTREECOLLIDABLERAYCASTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkinternal/hkKdTreeAabbCastUtils.h"

struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;
class hkpRayCollidableFilter;
class hkpRayShapeCollectionFilter;
class hkpRayHitCollector;

class hkpKdTreeCollidableRaycaster : public hkKdTreeCastCollector
{
public:
    hkpKdTreeCollidableRaycaster();
    virtual ~hkpKdTreeCollidableRaycaster();

    hkpWorldRayCastInput const * m_input;
    hkpRayCollidableFilter const * m_collidableFilter;
    hkpRayShapeCollectionFilter const * m_shapeCollectionFilter;
    hkpWorldRayCastOutput * m_result;
    hkpRayHitCollector * m_collector;

protected:
    virtual hkBool addMidPhaseHit(unsigned long primitiveId);
    virtual hkBool hasHit();
    virtual float getHitFraction();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREECOLLIDABLERAYCASTER_H__

