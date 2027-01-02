#pragma once
#ifndef __HKPCYLINDERSHAPECLASS_H__
#define __HKPCYLINDERSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpCylinderShapeDefaults
{
    int offsets[6];
    float cylBaseRadiusFactorForHeightFieldCollisions;
};

class hkpCylinderShape : public hkpConvexShape
{
public:
    float getCylinderRadius() const;
    hkVector4 const * getVertices() const;
    hkVector4 const & getVertex(int index) const;
    enum VertexIdEncoding
    {
        VERTEX_ID_ENCODING_IS_BASE_A_SHIFT = 7,
        VERTEX_ID_ENCODING_SIN_SIGN_SHIFT = 6,
        VERTEX_ID_ENCODING_COS_SIGN_SHIFT = 5,
        VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT = 4,
        VERTEX_ID_ENCODING_VALUE_MASK = 15
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpCylinderShape(hkVector4 const & a, hkVector4 const & b, float radius, float convexRadius);
    explicit hkpCylinderShape(hkFinishLoadedObjectFlag flag);
#ifndef __HKPCYLINDERSHAPE_H__
    virtual ~hkpCylinderShape();
#endif
    static void setNumberOfVirtualSideSegements(int numSegments);
    void presetPerpendicularVector();
    void setCylinderRadius(float radius);
    virtual void calcContentStatistics(class hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getAabbImpl(class hkTransform const & localToWorld, float tolerance, class hkAabb & out) const;
    virtual hkBool castRayImpl(struct hkpShapeRayCastInput const & input, struct hkpShapeRayCastOutput & results) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual class hkSphere const * getCollisionSpheresImpl(class hkSphere * sphereBuffer) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, class hkpCdVertex & supportingVertexOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, class hkpCdVertex * verticesOut) const;
    virtual void getCentreImpl(hkVector4 & centreOut) const;

private:
    static void initRoundUpThreshold();
    void decodeVertexId(unsigned short code, hkVector4 & result) const;

    static float s_virtualTesselationParameter;
    static float s_virtualTesselationParameterInv;
    static float s_intRoundUpThreshold;

public:

    float m_cylRadius;
    float m_cylBaseRadiusFactorForHeightFieldCollisions;
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_perpendicular1;
    hkVector4 m_perpendicular2;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpCylinderShapeVertexIdEncodingEnum;
extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpCylinderShapeClass;
extern hkTypeInfo const hkpCylinderShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCYLINDERSHAPECLASS_H__

