/* ---------- headers */

#include "havok\hkpcollide\hkpBvTreeShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const BvTreeTypeItems[] =
{
    { hkpBvTreeShape::BVTREE_MOPP, "BVTREE_MOPP" },
    { hkpBvTreeShape::BVTREE_TRISAMPLED_HEIGHTFIELD, "BVTREE_TRISAMPLED_HEIGHTFIELD" },
    { hkpBvTreeShape::BVTREE_USER, "BVTREE_USER" },
    { hkpBvTreeShape::BVTREE_MAX, "BVTREE_MAX" },
};

static hkInternalClassEnum const hkpBvTreeShapeEnums[] =
{
    { "BvTreeType", BvTreeTypeItems, 4, 0, 0 }
};

hkClassEnum const * hkpBvTreeShapeBvTreeTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpBvTreeShapeEnums);

static hkpBvTreeShapeDefaults const hkpBvTreeShapeDefaultValues =
{
    { offsetof(hkpBvTreeShapeDefaults, bvTreeType) }, hkpBvTreeShape::BVTREE_USER
};

static hkInternalClassMember hkpBvTreeShapeClass_Members[] =
{
    { "bvTreeType", 0, hkpBvTreeShapeBvTreeTypeEnum, 24, 4, 0, 0, offsetof(hkpBvTreeShape, m_bvTreeType), 0 },
};

hkClass const hkpBvTreeShapeClass(
    "hkpBvTreeShape", &hkpShapeClass, sizeof(hkpBvTreeShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpBvTreeShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpBvTreeShapeClass_Members), 1,
    &hkpBvTreeShapeDefaultValues, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpBvTreeShapeBvTreeTypeEnum; // "?hkpBvTreeShapeBvTreeTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpBvTreeShapeClass; // "?hkpBvTreeShapeClass@@3VhkClass@@B"

