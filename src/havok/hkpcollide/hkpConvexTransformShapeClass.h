#pragma once
#ifndef __HKPCONVEXTRANSFORMSHAPECLASS_H__
#define __HKPCONVEXTRANSFORMSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexTransformShape : public hkpConvexTransformShapeBase
{
public:
    hkpConvexTransformShape(hkpConvexShape const * childShape, hkTransform const & transform, hkpShapeContainer::ReferencePolicy ref = hkpShapeContainer::REFERENCE_POLICY_INCREMENT);
    void setTransform(hkTransform const & transform);
    hkTransform const & getTransform() const;
    hkpConvexShape const * getChildShape() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpConvexTransformShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexTransformShape();
    virtual void getAabbImpl(hkTransform const &, float, hkAabb &) const;
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere *) const;
    virtual void getFirstVertex(hkVector4 &) const;
    virtual void getSupportingVertexImpl(hkVector4 const &, hkpCdVertex &) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const *, int, hkpCdVertex *) const;
    virtual void getCentreImpl(hkVector4 & centreOut) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;


    hkTransform m_transform;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexTransformShapeBaseClass;
extern hkClass const hkpConvexTransformShapeClass;
extern hkTypeInfo const hkpConvexTransformShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXTRANSFORMSHAPECLASS_H__

