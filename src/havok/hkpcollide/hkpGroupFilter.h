#pragma once
#ifndef __HKPGROUPFILTER_H__
#define __HKPGROUPFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkbase/hkVector4.h"

class hkpGroupFilter : public hkpCollisionFilter
{
public:
    hkpGroupFilter();
    explicit hkpGroupFilter(hkFinishLoadedObjectFlag flag);
    virtual ~hkpGroupFilter();
    virtual int dummyUnused();
    static hkClass const & staticClass();

    hkBool isCollisionEnabled(unsigned int infoA, unsigned int infoB) const;
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;

    void enableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);
    void disableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);
    void enableCollisionsBetween(int layerA, int layerB);
    void disableCollisionsBetween(int layerA, int layerB);

    int m_nextFreeSystemGroup;
    unsigned int m_collisionLookupTable[32];
    hkVector4 m_pad256[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGROUPFILTER_H__

