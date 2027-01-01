/* ---------- headers */

#include "havok\hkbase\hkClassVersion1PaddedClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkClassVersion1Padded::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassVersion1Padded, m_name), 0 },
    { "parent", &hkClassVersion1PaddedClass, 0, 20, 25, 0, 0, offsetof(hkClassVersion1Padded, m_parent), 0 },
    { "objectSize", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion1Padded, m_objectSize), 0 },
    { "numImplementedInterfaces", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion1Padded, m_numImplementedInterfaces), 0 },
    { "declaredEnums", &hkClassEnumVersion1PaddedClass, 0, 26, 25, 0, 0, offsetof(hkClassVersion1Padded, m_declaredEnums), 0 },
    { "declaredMembers", &hkClassMemberVersion1PaddedClass, 0, 26, 25, 0, 0, offsetof(hkClassVersion1Padded, m_declaredMembers), 0 },
    { "hasVtable", 0, 0, 1, 0, 0, 0, offsetof(hkClassVersion1Padded, m_hasVtable), 0 },
    { "customAttributes", 0, 0, 20, 0, 0, 0, offsetof(hkClassVersion1Padded, m_customAttributes), 0 },
    { "flags", 0, 0, 8, 0, 0, 0, offsetof(hkClassVersion1Padded, m_flags), 0 },
    { "describedVersion", 0, 0, 8, 0, 0, 0, offsetof(hkClassVersion1Padded, m_describedVersion), 0 }
};

hkClass const hkClassVersion1PaddedClass(
    "hkClass", 0, sizeof(hkClassVersion1Padded), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassVersion1Padded::Members), 10, 0, 0, 0, 0);

hkInternalClassMember const hkClassVersion2Padded::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassVersion2Padded, m_name), 0 },
    { "parent", &hkClassVersion2PaddedClass, 0, 20, 25, 0, 0, offsetof(hkClassVersion2Padded, m_parent), 0 },
    { "objectSize", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion2Padded, m_objectSize), 0 },
    { "numImplementedInterfaces", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion2Padded, m_numImplementedInterfaces), 0 },
    { "declaredEnums", &hkClassEnumVersion1PaddedClass, 0, 26, 25, 0, 0, offsetof(hkClassVersion2Padded, m_declaredEnums), 0 },
    { "declaredMembers", &hkClassMemberVersion1PaddedClass, 0, 26, 25, 0, 0, offsetof(hkClassVersion2Padded, m_declaredMembers), 0 },
    { "defaults", 0, 0, 20, 0, 0, 0, offsetof(hkClassVersion2Padded, m_defaults), 0 },
    { "customAttributes", 0, 0, 20, 0, 0, 0, offsetof(hkClassVersion2Padded, m_customAttributes), 0 },
    { "flags", 0, 0, 8, 0, 0, 0, offsetof(hkClassVersion2Padded, m_flags), 0 },
    { "describedVersion", 0, 0, 8, 0, 0, 0, offsetof(hkClassVersion2Padded, m_describedVersion), 0 }
};

hkClass const hkClassVersion2PaddedClass(
    "hkClass", 0, sizeof(hkClassVersion2Padded), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassVersion2Padded::Members), 10, 0, 0, 0, 0);

static hkInternalClassEnumItem const TypeItems[] =
{
    { hkClassMemberVersion1Padded::TYPE_VOID, "TYPE_VOID" },
    { hkClassMemberVersion1Padded::TYPE_BOOL, "TYPE_BOOL" },
    { hkClassMemberVersion1Padded::TYPE_CHAR, "TYPE_CHAR" },
    { hkClassMemberVersion1Padded::TYPE_INT8, "TYPE_INT8" },
    { hkClassMemberVersion1Padded::TYPE_UINT8, "TYPE_UINT8" },
    { hkClassMemberVersion1Padded::TYPE_INT16, "TYPE_INT16" },
    { hkClassMemberVersion1Padded::TYPE_UINT16, "TYPE_UINT16" },
    { hkClassMemberVersion1Padded::TYPE_INT32, "TYPE_INT32" },
    { hkClassMemberVersion1Padded::TYPE_UINT32, "TYPE_UINT32" },
    { hkClassMemberVersion1Padded::TYPE_INT64, "TYPE_INT64" },
    { hkClassMemberVersion1Padded::TYPE_UINT64, "TYPE_UINT64" },
    { hkClassMemberVersion1Padded::TYPE_REAL, "TYPE_REAL" },
    { hkClassMemberVersion1Padded::TYPE_VECTOR4, "TYPE_VECTOR4" },
    { hkClassMemberVersion1Padded::TYPE_QUATERNION, "TYPE_QUATERNION" },
    { hkClassMemberVersion1Padded::TYPE_MATRIX3, "TYPE_MATRIX3" },
    { hkClassMemberVersion1Padded::TYPE_ROTATION, "TYPE_ROTATION" },
    { hkClassMemberVersion1Padded::TYPE_QSTRANSFORM, "TYPE_QSTRANSFORM" },
    { hkClassMemberVersion1Padded::TYPE_MATRIX4, "TYPE_MATRIX4" },
    { hkClassMemberVersion1Padded::TYPE_TRANSFORM, "TYPE_TRANSFORM" },
    { hkClassMemberVersion1Padded::TYPE_ZERO, "TYPE_ZERO" },
    { hkClassMemberVersion1Padded::TYPE_POINTER, "TYPE_POINTER" },
    { hkClassMemberVersion1Padded::TYPE_FUNCTIONPOINTER, "TYPE_FUNCTIONPOINTER" },
    { hkClassMemberVersion1Padded::TYPE_ARRAY, "TYPE_ARRAY" },
    { hkClassMemberVersion1Padded::TYPE_INPLACEARRAY, "TYPE_INPLACEARRAY" },
    { hkClassMemberVersion1Padded::TYPE_ENUM, "TYPE_ENUM" },
    { hkClassMemberVersion1Padded::TYPE_STRUCT, "TYPE_STRUCT" },
    { hkClassMemberVersion1Padded::TYPE_SIMPLEARRAY, "TYPE_SIMPLEARRAY" },
    { hkClassMemberVersion1Padded::TYPE_HOMOGENEOUSARRAY, "TYPE_HOMOGENEOUSARRAY" },
    { hkClassMemberVersion1Padded::TYPE_VARIANT, "TYPE_VARIANT" },
    { hkClassMemberVersion1Padded::TYPE_CSTRING, "TYPE_CSTRING" },
    { hkClassMemberVersion1Padded::TYPE_ULONG, "TYPE_ULONG" },
    { hkClassMemberVersion1Padded::TYPE_FLAGS, "TYPE_FLAGS" },
    { hkClassMemberVersion1Padded::TYPE_MAX, "TYPE_MAX" }
};

static hkInternalClassEnumItem const FlagsItems[] =
{
    { hkClassMemberVersion1Padded::POINTER_OPTIONAL, "POINTER_OPTIONAL" },
    { hkClassMemberVersion1Padded::POINTER_VOIDSTAR, "POINTER_VOIDSTAR" },
    { hkClassMemberVersion1Padded::ENUM_8, "ENUM_8" },
    { hkClassMemberVersion1Padded::ENUM_16, "ENUM_16" },
    { hkClassMemberVersion1Padded::ENUM_32, "ENUM_32" },
    { hkClassMemberVersion1Padded::ARRAY_RAWDATA, "ARRAY_RAWDATA" }
};

static hkInternalClassEnumItem const RangeItems[] =
{
    { hkClassMemberVersion1Padded::INVALID, "INVALID" },
    { hkClassMemberVersion1Padded::DEFAULT, "DEFAULT" },
    { hkClassMemberVersion1Padded::ABS_MIN, "ABS_MIN" },
    { hkClassMemberVersion1Padded::ABS_MAX, "ABS_MAX" },
    { hkClassMemberVersion1Padded::SOFT_MIN, "SOFT_MIN" },
    { hkClassMemberVersion1Padded::SOFT_MAX, "SOFT_MAX" },
    { hkClassMemberVersion1Padded::RANGE_MAX, "RANGE_MAX" }
};

static hkInternalClassEnum const hkClassMemberVersion1PaddedEnums[] =
{
    { "Type", TypeItems, 33, 0, 0 },
    { "Flags", FlagsItems, 6, 0, 0 },
    { "Range", RangeItems, 7, 0, 0 }
};

static hkClassEnum const * hkClassMemberVersion1PaddedTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1PaddedEnums[0]);
static hkClassEnum const * hkClassMemberVersion1PaddedFlagsEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1PaddedEnums[1]);
static hkClassEnum const * hkClassMemberVersion1PaddedRangeEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1PaddedEnums[2]);

static hkInternalClassMember hkClassMemberVersion1PaddedClass_Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassMemberVersion1Padded, m_name), 0 },
    { "class", &hkClassVersion1PaddedClass, 0, 20, 25, 0, 0, offsetof(hkClassMemberVersion1Padded, m_class), 0 },
    { "enum", &hkClassEnumVersion1PaddedClass, 0, 20, 25, 0, 0, offsetof(hkClassMemberVersion1Padded, m_enum), 0 },
    { "type", 0, hkClassMemberVersion1PaddedTypeEnum, 24, 3, 0, 0, offsetof(hkClassMemberVersion1Padded, m_type), 0 },
    { "subtype", 0, hkClassMemberVersion1PaddedTypeEnum, 24, 3, 0, 0, offsetof(hkClassMemberVersion1Padded, m_subtype), 0 },
    { "cArraySize", 0, 0, 5, 0, 0, 0, offsetof(hkClassMemberVersion1Padded, m_cArraySize), 0 },
    { "flags", 0, 0, 6, 0, 0, 0, offsetof(hkClassMemberVersion1Padded, m_flags), 0 },
    { "offset", 0, 0, 6, 0, 0, 0, offsetof(hkClassMemberVersion1Padded, m_offset), 0 },
    { "customAttributes", 0, 0, 20, 0, 0, 0, offsetof(hkClassMemberVersion1Padded, m_customAttributes), 0 }
};

hkClass const hkClassMemberVersion1PaddedClass(
    "hkClassMember", 0, sizeof(hkClassMemberVersion1Padded), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkClassMemberVersion1PaddedEnums), 3,
    reinterpret_cast<hkClassMember const *>(hkClassMemberVersion1PaddedClass_Members), 9, 0, 0, 0, 0);

hkInternalClassMember const hkClassEnumVersion1Padded::Item::Members[] =
{
    { "value", 0, 0, 7, 0, 0, 0, offsetof(hkClassEnumVersion1Padded::Item, m_value), 0 },
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnumVersion1Padded::Item, m_name), 0 }
};

hkClass const hkClassEnumItemVersion1PaddedClass(
    "hkClassEnumItem", 0, sizeof(hkClassEnumVersion1Padded::Item), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassEnumVersion1Padded::Item::Members), 2, 0, 0, 0, 0);

hkInternalClassMember const hkClassEnumVersion1Padded::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnumVersion1Padded, m_name), 0 },
    { "items", &hkClassEnumItemVersion1PaddedClass, 0, 26, 25, 0, 0, offsetof(hkClassEnumVersion1Padded, m_items), 0 },
    { "attributes", 0, 0, 20, 0, 0, 0, offsetof(hkClassEnumVersion1Padded, m_attributes), 0 },
    { "flags", 0, 0, 31, 8, 0, 0, offsetof(hkClassEnumVersion1Padded, m_flags), 0 }
};

hkClass const hkClassEnumVersion1PaddedClass(
    "hkClassEnum", 0, sizeof(hkClassEnumVersion1Padded), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassEnumVersion1Padded::Members), 4, 0, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkClassVersion1Padded::Members; // "?Members@hkClassVersion1Padded@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassVersion2Padded::Members; // "?Members@hkClassVersion2Padded@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassEnumVersion1Padded::Item::Members; // "?Members@Item@hkClassEnumVersion1Padded@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassEnumVersion1Padded::Members; // "?Members@hkClassEnumVersion1Padded@@2QBUhkInternalClassMember@@B"
// class hkClass const hkClassVersion1PaddedClass; // "?hkClassVersion1PaddedClass@@3VhkClass@@B"
// class hkClass const hkClassVersion2PaddedClass; // "?hkClassVersion2PaddedClass@@3VhkClass@@B"
// class hkClass const hkClassMemberVersion1PaddedClass; // "?hkClassMemberVersion1PaddedClass@@3VhkClass@@B"
// class hkClass const hkClassEnumVersion1PaddedClass; // "?hkClassEnumVersion1PaddedClass@@3VhkClass@@B"

