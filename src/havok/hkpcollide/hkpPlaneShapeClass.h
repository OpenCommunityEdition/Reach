#pragma once
#ifndef __HKPPLANESHAPECLASS_H__
#define __HKPPLANESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkpPlaneShape : public hkpHeightFieldShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpPlaneShape(hkVector4 const & direction, hkAabb const & aabb);
    hkpPlaneShape(hkVector4 const & direction, hkVector4 const & center, hkVector4 const & halfExtents);

    explicit hkpPlaneShape(hkFinishLoadedObjectFlag flag)
        : hkpHeightFieldShape(flag)
    {
        m_type = HK_SHAPE_PLANE;
    }

    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual void collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const;
    virtual void castSphere(hkpSphereCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;

    hkVector4 const & getPlane() const;
    hkVector4 m_plane;
    hkVector4 m_aabbCenter;
    hkVector4 m_aabbHalfExtents;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpPlaneShapeClass;
extern hkTypeInfo const hkpPlaneShapeTypeInfo;

/* ---------- public code */

#endif // __HKPPLANESHAPECLASS_H__

