#pragma once
#ifndef __HKPTRISAMPLEDHEIGHTFIELDCOLLECTIONCLASS_H__
#define __HKPTRISAMPLEDHEIGHTFIELDCOLLECTIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSampledHeightFieldShape;

class hkpTriSampledHeightFieldCollection : public hkpShapeCollection
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpTriSampledHeightFieldCollection(hkFinishLoadedObjectFlag flag)
        : hkpShapeCollection(flag), m_weldingInfo(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_COLLECTION;
            m_collectionType = COLLECTION_TRISAMPLED_HEIGHTFIELD;
        }
    }

    hkpTriSampledHeightFieldCollection(hkpSampledHeightFieldShape const * shape, float radius);
    hkVector4 const & getTriangleExtrusion() const;
    virtual ~hkpTriSampledHeightFieldCollection();
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType type);
    virtual void setWeldingInfo(hkpShapeKey key, short info);

    hkpSampledHeightFieldShape const * getHeightFieldShape() const;
    float getRadius() const
    {
        return m_radius;
    }

    hkpSampledHeightFieldShape const * m_heightfield;
    int m_childSize;
    float m_radius;
    hkArray<unsigned short> m_weldingInfo;
    hkVector4 m_triangleExtrusion;

protected:
    int getXFromShapeKey(hkpShapeKey key) const;
    int getZFromShapeKey(hkpShapeKey key) const;
    int getIndexFromShapeKey(hkpShapeKey key) const;
    unsigned short getWeldingInfo(hkpShapeKey key) const;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeCollectionClass;
extern hkClass const hkpSampledHeightFieldShapeClass;
extern hkClass const hkpTriSampledHeightFieldCollectionClass;
extern hkTypeInfo const hkpTriSampledHeightFieldCollectionTypeInfo;

/* ---------- public code */

#endif // __HKPTRISAMPLEDHEIGHTFIELDCOLLECTIONCLASS_H__

