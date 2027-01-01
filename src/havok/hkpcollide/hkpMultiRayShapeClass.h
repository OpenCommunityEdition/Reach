#pragma once
#ifndef __HKPMULTIRAYSHAPECLASS_H__
#define __HKPMULTIRAYSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMultiRayShape : public hkpShape
{
public:
    struct Ray
    {
        static hkClass const & staticClass();

        hkVector4 m_start;
        hkVector4 m_end;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpMultiRayShape(Ray const * rays, int numRays, float rayPenetrationDistance);

    explicit hkpMultiRayShape(hkFinishLoadedObjectFlag flag)
        : hkpShape(flag), m_rays(flag)
    {
        m_type = HK_SHAPE_MULTI_RAY;
    }

    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;

    hkArray<Ray> const & getRays() const;
    hkArray<Ray> m_rays;
    float m_rayPenetrationDistance;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeClass;
extern hkClass const hkpMultiRayShapeRayClass;
extern hkTypeInfo const hkpMultiRayShapeRayTypeInfo;
extern hkClass const hkpMultiRayShapeClass;
extern hkTypeInfo const hkpMultiRayShapeTypeInfo;

/* ---------- public code */

#endif // __HKPMULTIRAYSHAPECLASS_H__

