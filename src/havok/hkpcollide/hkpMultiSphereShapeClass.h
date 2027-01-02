#pragma once
#ifndef __HKPMULTISPHERESHAPECLASS_H__
#define __HKPMULTISPHERESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMultiSphereShape : public hkpSphereRepShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    enum { MAX_SPHERES = 8 };

    hkpMultiSphereShape(hkVector4 const * spheres, int numSpheres);
    virtual int getNumCollisionSpheresImpl() const;
    virtual class hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuffer) const;
    virtual void calcContentStatistics(class hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(class hkTransform const & localToWorld, float tolerance, class hkAabb & out) const;
    virtual hkBool castRayImpl(struct hkpShapeRayCastInput const & input, struct hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(struct hkpShapeRayCastInput const & input, class hkpCdBody const & cdBody, class hkpRayHitCollector & collector) const;

    explicit hkpMultiSphereShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMultiSphereShape();

    int getNumSpheres() const;
    hkVector4 const * getSpheres() const;

    int m_numSpheres;
    hkVector4 m_spheres[8];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpSphereRepShapeClass;
extern hkClass const hkpMultiSphereShapeClass;
extern hkTypeInfo const hkpMultiSphereShapeTypeInfo;

/* ---------- public code */

#endif // __HKPMULTISPHERESHAPECLASS_H__

