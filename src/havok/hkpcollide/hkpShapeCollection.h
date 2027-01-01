#pragma once
#ifndef __HKPSHAPECOLLECTION_H__
#define __HKPSHAPECOLLECTION_H__

/* ---------- headers */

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

    bool m_disableWelding;
    hkEnum<CollectionType, unsigned char> m_collectionType;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECOLLECTION_H__

