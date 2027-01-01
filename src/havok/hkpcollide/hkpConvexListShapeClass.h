#pragma once
#ifndef __HKPCONVEXLISTSHAPECLASS_H__
#define __HKPCONVEXLISTSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpConvexShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexListShape : public hkpConvexShape, public hkpShapeContainer
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpConvexListShape(hkFinishLoadedObjectFlag flag)
        : hkpConvexShape(flag), m_childShapes(flag)
    {
        m_type = HK_SHAPE_CONVEX_LIST;
    }

    hkpConvexListShape(hkpConvexShape const * const * shapeArray, int numShapes);
    virtual ~hkpConvexListShape();
    void setUseCachedAabb(bool useCachedAabb);
    bool getUseCachedAabb();
    virtual hkpShapeContainer const * getContainer() const;
    virtual int getNumChildShapes() const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * buffer) const;
    virtual void getFirstVertex(hkVector4 & vertex) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const;

    float m_minDistanceToUseConvexHullForGetClosestPoints;
    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    bool m_useCachedAabb;
    hkArray<hkpConvexShape const *> m_childShapes;

protected:
    void setShapesAndRadius(hkpConvexShape const * const * shapeArray, int numShapes);
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpConvexListShapeClass;
extern hkTypeInfo const hkpConvexListShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXLISTSHAPECLASS_H__

