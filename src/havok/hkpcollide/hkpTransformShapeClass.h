#pragma once
#ifndef __HKPTRANSFORMSHAPECLASS_H__
#define __HKPTRANSFORMSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpTransformShape : public hkpShape
{
public:
    hkQuaternion const & getRotation() const;
    hkTransform const & getTransform() const;
    hkpShape const * getChildShape() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * p);
    hkpTransformShape(hkpShape const * childShape, hkTransform const & transform);
    void setTransform(hkTransform const & transform);

    explicit hkpTransformShape(hkFinishLoadedObjectFlag flag)
        : hkpShape(flag), m_childShape(flag)
    {
        m_type = HK_SHAPE_TRANSFORM;
    }

    virtual ~hkpTransformShape();
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;

    hkpSingleShapeContainer m_childShape;
    int m_childShapeSize;
    hkQuaternion m_rotation;
    hkTransform m_transform;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeClass;
extern hkClass const hkpSingleShapeContainerClass;
extern hkClass const hkpTransformShapeClass;
extern hkTypeInfo const hkpTransformShapeTypeInfo;

/* ---------- public code */

#endif // __HKPTRANSFORMSHAPECLASS_H__

