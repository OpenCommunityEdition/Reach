/* ---------- headers */

#include "havok\hkpcollide\hkpShapeCollectionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const CollectionTypeItems[] =
{
    { hkpShapeCollection::COLLECTION_LIST, "COLLECTION_LIST" },
    { hkpShapeCollection::COLLECTION_EXTENDED_MESH, "COLLECTION_EXTENDED_MESH" },
    { hkpShapeCollection::COLLECTION_TRISAMPLED_HEIGHTFIELD, "COLLECTION_TRISAMPLED_HEIGHTFIELD" },
    { hkpShapeCollection::COLLECTION_USER, "COLLECTION_USER" },
    { hkpShapeCollection::COLLECTION_SIMPLE_MESH, "COLLECTION_SIMPLE_MESH" },
    { hkpShapeCollection::COLLECTION_MESH_SHAPE, "COLLECTION_MESH_SHAPE" },
    { hkpShapeCollection::COLLECTION_COMPRESSED_MESH, "COLLECTION_COMPRESSED_MESH" },
    { hkpShapeCollection::COLLECTION_MAX, "COLLECTION_MAX" },
};

static hkInternalClassEnum const hkpShapeCollectionEnums[] =
{
    { "CollectionType", CollectionTypeItems, 8, 0, 0 }
};

hkClassEnum const * hkpShapeCollectionCollectionTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpShapeCollectionEnums);

static hkpShapeCollectionDefaults const hkpShapeCollectionDefaultValues =
{
    { -1, offsetof(hkpShapeCollectionDefaults, collectionType) }, hkpShapeCollection::COLLECTION_USER
};

static hkInternalClassMember hkpShapeCollectionClass_Members[] =
{
    { "disableWelding", 0, 0, 1, 0, 0, 0, offsetof(hkpShapeCollection, m_disableWelding), 0 },
    { "collectionType", 0, hkpShapeCollectionCollectionTypeEnum, 24, 4, 0, 0, offsetof(hkpShapeCollection, m_collectionType), 0 },
};

hkClass const hkpShapeCollectionClass(
    "hkpShapeCollection", &hkpShapeClass, sizeof(hkpShapeCollection), 0, 1, reinterpret_cast<hkClassEnum const *>(hkpShapeCollectionEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpShapeCollectionClass_Members), 2,
    &hkpShapeCollectionDefaultValues, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpShapeCollectionCollectionTypeEnum; // "?hkpShapeCollectionCollectionTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpShapeCollectionClass; // "?hkpShapeCollectionClass@@3VhkClass@@B"

