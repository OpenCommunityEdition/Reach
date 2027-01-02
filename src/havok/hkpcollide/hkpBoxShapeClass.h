#pragma once
#ifndef __HKPBOXSHAPECLASS_H__
#define __HKPBOXSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpBoxShape : public hkpConvexShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpBoxShape(hkFinishLoadedObjectFlag flag);
    hkpBoxShape(hkVector4 const & halfExtents, float radius);
    virtual ~hkpBoxShape();
    void setHalfExtents(hkVector4 const & halfExtents);
    virtual void calcContentStatistics(class hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual void getAabbImpl(class hkTransform const & localToWorld, float tolerance, class hkAabb & out) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, class hkpCdVertex & supportingVertexOut) const;
    virtual void getCentreImpl(hkVector4 & centreOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual class hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuffer) const;
    virtual hkBool castRayImpl(struct hkpShapeRayCastInput const & input, struct hkpShapeRayCastOutput & results) const;
    hkVector4 const & getHalfExtents() const;

    hkVector4 m_halfExtents;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpBoxShapeClass;
extern hkTypeInfo const hkpBoxShapeTypeInfo;

/* ---------- public code */

#endif // __HKPBOXSHAPECLASS_H__

