#pragma once
#ifndef __HKPSPHERESHAPECLASS_H__
#define __HKPSPHERESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkStatisticsCollector;

class hkpSphereShape : public hkpConvexShape
{
public:
    explicit hkpSphereShape(float radius);

    static hkClass const & staticClass();

    explicit hkpSphereShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpSphereShape();
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const;
    virtual void getCentreImpl(hkVector4 & centreOut) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuffer) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const;
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & results, hkVector4Comparison const & mask) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    unsigned int m_pad16[3];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpSphereShapeClass;
extern hkTypeInfo const hkpSphereShapeTypeInfo;

/* ---------- public code */

#endif // __HKPSPHERESHAPECLASS_H__

