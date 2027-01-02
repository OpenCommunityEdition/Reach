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
class hkVector4Comparison;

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

    hkBool castRayIterative(hkKdTree const * tree, hkpWorldRayCastInput const & input, hkpWorldRayCastOutput & output);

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

class hkKdTreeBundleCastCollector
{
public:
    virtual ~hkKdTreeBundleCastCollector() {}
    virtual void addMidPhaseHit(unsigned long primitiveId, hkVector4Comparison const & mask) = 0;
    virtual void getHitFractions(hkVector4 & hitFractions) const = 0;
};

class hkKdTreeCollidableRayBundleCaster : public hkKdTreeBundleCastCollector
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkKdTreeCollidableRayBundleCaster));
        }
    }

    hkKdTreeCollidableRayBundleCaster();
    virtual void addMidPhaseHit(unsigned long primitiveId, hkVector4Comparison const & mask);
    virtual void getHitFractions(hkVector4 & hitFractions) const;

    hkpWorldRayCastInput * m_input;
    hkpRayCollidableFilter const * m_filter;
    hkpRayShapeCollectionFilter const * m_collectionFilter;
    hkpWorldRayCastOutput * m_output;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREECOLLIDABLERAYCASTER_H__

