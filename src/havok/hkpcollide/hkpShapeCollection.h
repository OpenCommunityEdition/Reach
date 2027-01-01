#pragma once
#ifndef __HKPSHAPECOLLECTION_H__
#define __HKPSHAPECOLLECTION_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpWeldingUtility.h"

#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
public:
    enum CollectionType;

    enum CollectionType
    {
        COLLECTION_LIST,
        COLLECTION_EXTENDED_MESH,
        COLLECTION_TRISAMPLED_HEIGHTFIELD,
        COLLECTION_USER,
        COLLECTION_SIMPLE_MESH,
        COLLECTION_MESH_SHAPE,
        COLLECTION_COMPRESSED_MESH,
        COLLECTION_MAX
    };

    hkpShapeCollection(hkpShapeType type, CollectionType collectionType);
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    explicit hkpShapeCollection(hkFinishLoadedObjectFlag flag);
    virtual ~hkpShapeCollection();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual bool isWeldingEnabled() const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType type);
    virtual void setWeldingInfo(hkpShapeKey key, short info);

    hkBool m_disableWelding;
    hkEnum<CollectionType, unsigned char> m_collectionType;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECOLLECTION_H__

