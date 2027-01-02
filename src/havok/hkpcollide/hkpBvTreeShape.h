#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayUtil.h"

#include "havok/hkpcollide/hkpShape.h"

class hkpBvTreeShape : public hkpShape
{
public:
    explicit hkpBvTreeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBvTreeShape();
    virtual hkpShapeContainer const * getContainer() const = 0;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const = 0;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const = 0;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const = 0;
    virtual void queryObb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkArray<unsigned int> & hits) const = 0;
    unsigned int queryAabb(hkAabb const & aabb, unsigned int * hits, int maxHits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const = 0;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxHits) const = 0;


    enum BvTreeType
    {
        BVTREE_MOPP,
        BVTREE_TRISAMPLED_HEIGHTFIELD,
        BVTREE_USER,
        BVTREE_MAX
    };

    hkpBvTreeShape(hkpShapeType type, BvTreeType treeType);

    hkEnum<BvTreeType, unsigned char> m_bvTreeType;
};
