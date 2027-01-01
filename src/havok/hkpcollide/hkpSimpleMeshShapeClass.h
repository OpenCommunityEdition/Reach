#pragma once
#ifndef __HKPSIMPLEMESHSHAPECLASS_H__
#define __HKPSIMPLEMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSimpleMeshShape : public hkpShapeCollection
{
public:
    struct Triangle
    {
        static hkClass const & staticClass();

        int m_a;
        int m_b;
        int m_c;
        unsigned short m_weldingInfo;
    };

    static hkClass const & staticClass();

    explicit hkpSimpleMeshShape(float radius);
    explicit hkpSimpleMeshShape(hkFinishLoadedObjectFlag flag)
        : hkpShapeCollection(flag), m_vertices(flag), m_triangles(flag), m_materialIndices(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_TRIANGLE_COLLECTION;
            m_collectionType = COLLECTION_SIMPLE_MESH;
        }
    }

    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType type);
    virtual void setWeldingInfo(hkpShapeKey key, short info);

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
    hkArray<unsigned char> m_materialIndices;
    float m_radius;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
};

struct hkpSimpleMeshShapeDefaults
{
    int offsets[5];
    unsigned char weldingType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeCollectionClass;
extern hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum;
extern hkClass const hkpSimpleMeshShapeTriangleClass;
extern hkTypeInfo const hkpSimpleMeshShapeTriangleTypeInfo;
extern hkClass const hkpSimpleMeshShapeClass;
extern hkTypeInfo const hkpSimpleMeshShapeTypeInfo;

/* ---------- public code */

#endif // __HKPSIMPLEMESHSHAPECLASS_H__

