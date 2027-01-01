/* ---------- headers */

#include "havok\hkpcollide\hkpSampledHeightFieldShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const HeightFieldTypeItems[] =
{
    { hkpSampledHeightFieldShape::HEIGHTFIELD_STORAGE, "HEIGHTFIELD_STORAGE" },
    { hkpSampledHeightFieldShape::HEIGHTFIELD_COMPRESSED, "HEIGHTFIELD_COMPRESSED" },
    { hkpSampledHeightFieldShape::HEIGHTFIELD_USER, "HEIGHTFIELD_USER" },
    { hkpSampledHeightFieldShape::HEIGHTFIELD_MAX_ID, "HEIGHTFIELD_MAX_ID" },
};

static hkInternalClassEnum const hkpSampledHeightFieldShapeEnums[] =
{
    { "HeightFieldType", HeightFieldTypeItems, 4, 0, 0 }
};

hkClassEnum const * hkpSampledHeightFieldShapeHeightFieldTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpSampledHeightFieldShapeEnums);

static hkpSampledHeightFieldShapeDefaults const hkpSampledHeightFieldShapeDefaultValues =
{
    { -1, -1, -1, -1, offsetof(hkpSampledHeightFieldShapeDefaults, heightfieldType), -1, -1, -1, -1 },
    hkpSampledHeightFieldShape::HEIGHTFIELD_USER
};

static hkInternalClassMember hkpSampledHeightFieldShapeClass_Members[] =
{
    { "xRes", 0, 0, 7, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_xRes), 0 },
    { "zRes", 0, 0, 7, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_zRes), 0 },
    { "heightCenter", 0, 0, 11, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_heightCenter), 0 },
    { "useProjectionBasedHeight", 0, 0, 1, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_useProjectionBasedHeight), 0 },
    { "heightfieldType", 0, hkpSampledHeightFieldShapeHeightFieldTypeEnum, 24, 4, 0, 0, offsetof(hkpSampledHeightFieldShape, m_heightfieldType), 0 },
    { "intToFloatScale", 0, 0, 12, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_intToFloatScale), 0 },
    { "floatToIntScale", 0, 0, 12, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_floatToIntScale), 0 },
    { "floatToIntOffsetFloorCorrected", 0, 0, 12, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_floatToIntOffsetFloorCorrected), 0 },
    { "extents", 0, 0, 12, 0, 0, 0, offsetof(hkpSampledHeightFieldShape, m_extents), 0 },
};

hkClass const hkpSampledHeightFieldShapeClass(
    "hkpSampledHeightFieldShape", &hkpHeightFieldShapeClass, sizeof(hkpSampledHeightFieldShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpSampledHeightFieldShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpSampledHeightFieldShapeClass_Members), 9,
    &hkpSampledHeightFieldShapeDefaultValues, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpSampledHeightFieldShapeHeightFieldTypeEnum; // "?hkpSampledHeightFieldShapeHeightFieldTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpSampledHeightFieldShapeClass; // "?hkpSampledHeightFieldShapeClass@@3VhkClass@@B"

