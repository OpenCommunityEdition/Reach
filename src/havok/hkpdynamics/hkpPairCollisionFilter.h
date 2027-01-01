#pragma once
#ifndef __HKPPAIRCOLLISIONFILTER_H__
#define __HKPPAIRCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkbase/hkMap.h"

class hkpEntity;

class hkpPairCollisionFilter : public hkpCollisionFilter
{
public:
    explicit hkpPairCollisionFilter(hkpCollisionFilter const * childFilter);
    virtual ~hkpPairCollisionFilter();
    hkBool isCollisionEnabled(hkpEntity const * entityA, hkpEntity const * entityB) const;
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;
    int enableCollisionsBetween(hkpEntity const * entityA, hkpEntity const * entityB);
    int disableCollisionsBetween(hkpEntity const * entityA, hkpEntity const * entityB);

protected:
    typedef unsigned __int64 PairKey;
    hkMap<PairKey, unsigned __int64> m_disabledPairs;
    hkpCollisionFilter const * m_childFilter;

private:
    void calcKey(hkpEntity const * entityA, hkpEntity const * entityB, PairKey & key) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPAIRCOLLISIONFILTER_H__

