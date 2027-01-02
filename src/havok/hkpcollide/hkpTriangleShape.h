#pragma once
#ifndef __HKPTRIANGLESHAPE_H__
#define __HKPTRIANGLESHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#ifdef HK_LIBRARY_BUILD
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpcollide/hkpWeldingUtility.h"
#include "havok/hkbase/hkVector4.h"
#else
#include "omaha/physics/havok.h"
#endif

/* ---------- constants */

/* ---------- definitions */

class hkpTriangleShape : public hkpConvexShape
{
public:
#ifdef HK_LIBRARY_BUILD
    hkpTriangleShape(float radius, unsigned short weldingInfo, hkpWeldingUtility::WeldingType type);
    hkVector4 const & getExtrusion() const;
    unsigned short getWeldingInfo() const;
    hkpWeldingUtility::WeldingType getWeldingType() const;
    hkVector4 & getVertex(int i);
    void setVertex(int i, hkVector4 const & value);
    void setExtrusion(hkVector4 const & extrusion);
    void setWeldingInfo(unsigned short weldingInfo);
    void setWeldingType(hkpWeldingUtility::WeldingType type);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getFirstVertex(hkVector4 & vertex) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const;
    virtual void getCentreImpl(hkVector4 & centre) const;
    virtual int weldContactPointImpl(unsigned short * ids, unsigned char & count, hkVector4 & point,
        hkTransform const * transform, hkpConvexShape const * other, hkTransform const * otherTransform,
        hkVector4 & normal) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * buffer) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input,
        hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;
#endif
    bool isExtruded() const { return m_isExtruded != 0; }
    hkVector4 const * getVertices() const;
    hkpTriangleShape(hkFinishLoadedObjectFlag flag);
    hkVector4 const & getVertex(int index) const;

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    unsigned short m_weldingInfo;
#ifdef HK_LIBRARY_BUILD
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
#else
    unsigned char m_weldingType;
#endif
    unsigned char m_isExtruded;
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
    hkVector4 m_extrusion;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRIANGLESHAPE_H__

