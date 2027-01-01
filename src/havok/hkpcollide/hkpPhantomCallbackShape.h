#pragma once
#ifndef __HKPPHANTOMCALLBACKSHAPE_H__
#define __HKPPHANTOMCALLBACKSHAPE_H__

/* ---------- headers */

#ifdef HK_LIBRARY_BUILD
#include "havok/hkpcollide/hkpShape.h"
#else
#include "omaha\physics\havok.h"
#endif

/* ---------- constants */

/* ---------- definitions */

struct hkpCollisionInput;
extern hkClass const hkpShapeClass;

class hkpPhantomCallbackShape : public hkpShape
{
public:
    virtual ~hkpPhantomCallbackShape();
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    virtual void phantomEnterEvent(hkpCollidable const * phantom, hkpCollidable const * other, hkpCollisionInput const & input) = 0;
    virtual void phantomLeaveEvent(hkpCollidable const * phantom, hkpCollidable const * other) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOMCALLBACKSHAPE_H__

