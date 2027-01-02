#pragma once
#ifndef __HKPCAPSULESHAPECLASS_H__
#define __HKPCAPSULESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

class hkAabb;
class hkSphere;
class hkStatisticsCollector;
class hkTransform;
class hkpCdVertex;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpCapsuleShape : public hkpConvexShape
{
public:
    enum RayHitType
    {
        HIT_CAP0,
        HIT_CAP1,
        HIT_BODY
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpCapsuleShape(hkVector4 const & a, hkVector4 const & b, float radius);
    explicit hkpCapsuleShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpCapsuleShape();
    hkVector4 const * getVertices() const;
    hkVector4 const & getVertex(int index) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const;
    virtual void getCentreImpl(hkVector4 & centreOut) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuffer) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    static void closestInfLineSegInfLineSeg(hkVector4 const & a, hkVector4 const & dA, hkVector4 const & b, hkVector4 const & dB,
        float & distSquared, float & t, float & u, hkVector4 & p, hkVector4 & q);
    static void closestPointLineSeg(hkVector4 const & a, hkVector4 const & b, hkVector4 const & b2, hkVector4 & pt);
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpCapsuleShapeRayHitTypeEnum;
extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpCapsuleShapeClass;
extern hkTypeInfo const hkpCapsuleShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCAPSULESHAPECLASS_H__

