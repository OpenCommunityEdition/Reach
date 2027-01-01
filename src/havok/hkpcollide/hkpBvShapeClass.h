#pragma once
#ifndef __HKPBVSHAPECLASS_H__
#define __HKPBVSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpBvShape : public hkpShape
{
public:
    static hkClass const & staticClass();

    explicit hkpBvShape(hkFinishLoadedObjectFlag flag);
    hkpBvShape(hkpShape const * boundingVolumeShape, hkpShape const * childShape);
    virtual ~hkpBvShape();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual hkpShapeContainer const * getContainer() const;

    hkpShape const * getBoundingVolumeShape() const;
    hkpShape const * getChildShape() const;

    hkpShape const * m_boundingVolumeShape;
    hkpSingleShapeContainer m_childShape;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeClass;
extern hkClass const hkpSingleShapeContainerClass;
extern hkClass const hkpBvShapeClass;
extern hkTypeInfo const hkpBvShapeTypeInfo;

/* ---------- public code */

#endif // __HKPBVSHAPECLASS_H__

