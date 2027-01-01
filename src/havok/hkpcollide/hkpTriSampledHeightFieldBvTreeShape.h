#pragma once
#ifndef __HKPTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H__
#define __HKPTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpTriSampledHeightFieldCollection.h"

class hkpTriSampledHeightFieldBvTreeShape : public hkpBvTreeShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpTriSampledHeightFieldBvTreeShape(hkpTriSampledHeightFieldCollection const * collection, hkBool wantAabbRejectionTest);

protected:
    static hkBool getExtentsForQueryAabb(hkAabb & aabb, hkpTriSampledHeightFieldCollection const * collection,
        unsigned int & minX, unsigned int & maxX, unsigned int & minZ, unsigned int & maxZ);

public:
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int sizeLeft) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual void queryObb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkArray<unsigned int> & hits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxHits) const;


    explicit hkpTriSampledHeightFieldBvTreeShape(hkFinishLoadedObjectFlag flag)
        : hkpBvTreeShape(flag), m_childContainer(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_BV_TREE;
            m_bvTreeType = BVTREE_TRISAMPLED_HEIGHTFIELD;
        }
    }

    virtual hkpShapeContainer const * getContainer() const
    {
        return getShapeCollection()->getContainer();
    }

    hkpTriSampledHeightFieldCollection const * getShapeCollection() const
    {
        return static_cast<hkpTriSampledHeightFieldCollection const *>(m_childContainer.getChild());
    }

    hkpSingleShapeContainer m_childContainer;
    int m_childSize;
    hkBool m_wantAabbRejectionTest;
    unsigned char m_padding[12];
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H__

