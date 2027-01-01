/* ---------- headers */

#include "havok\hkbase\hkClassVersion1Class.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkClassVersion1::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassVersion1, m_name), 0 },
    { "parent", &hkClassVersion1Class, 0, 20, 25, 0, 0, offsetof(hkClassVersion1, m_parent), 0 },
    { "objectSize", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion1, m_objectSize), 0 },
    { "numImplementedInterfaces", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion1, m_numImplementedInterfaces), 0 },
    { "declaredEnums", &hkClassEnumVersion1Class, 0, 26, 25, 0, 0, offsetof(hkClassVersion1, m_declaredEnums), 0 },
    { "declaredMembers", &hkClassMemberVersion1Class, 0, 26, 25, 0, 0, offsetof(hkClassVersion1, m_declaredMembers), 0 },
    { "hasVtable", 0, 0, 1, 0, 0, 0, offsetof(hkClassVersion1, m_hasVtable), 0 }
};

hkClass const hkClassVersion1Class(
    "hkClass", 0, sizeof(hkClassVersion1), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassVersion1::Members), 7, 0, 0, 0, 0);

hkInternalClassMember const hkClassVersion2::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassVersion2, m_name), 0 },
    { "parent", &hkClassVersion2Class, 0, 20, 25, 0, 0, offsetof(hkClassVersion2, m_parent), 0 },
    { "objectSize", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion2, m_objectSize), 0 },
    { "numImplementedInterfaces", 0, 0, 7, 0, 0, 0, offsetof(hkClassVersion2, m_numImplementedInterfaces), 0 },
    { "declaredEnums", &hkClassEnumVersion1Class, 0, 26, 25, 0, 0, offsetof(hkClassVersion2, m_declaredEnums), 0 },
    { "declaredMembers", &hkClassMemberVersion1Class, 0, 26, 25, 0, 0, offsetof(hkClassVersion2, m_declaredMembers), 0 },
    { "defaults", 0, 0, 20, 0, 0, 0, offsetof(hkClassVersion2, m_defaults), 0 }
};

hkClass const hkClassVersion2Class(
    "hkClass", 0, sizeof(hkClassVersion2), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassVersion2::Members), 7, 0, 0, 0, 0);

static hkInternalClassEnumItem const TypeItems[] =
{
    { hkClassMemberVersion1::TYPE_VOID, "TYPE_VOID" },
    { hkClassMemberVersion1::TYPE_BOOL, "TYPE_BOOL" },
    { hkClassMemberVersion1::TYPE_CHAR, "TYPE_CHAR" },
    { hkClassMemberVersion1::TYPE_INT8, "TYPE_INT8" },
    { hkClassMemberVersion1::TYPE_UINT8, "TYPE_UINT8" },
    { hkClassMemberVersion1::TYPE_INT16, "TYPE_INT16" },
    { hkClassMemberVersion1::TYPE_UINT16, "TYPE_UINT16" },
    { hkClassMemberVersion1::TYPE_INT32, "TYPE_INT32" },
    { hkClassMemberVersion1::TYPE_UINT32, "TYPE_UINT32" },
    { hkClassMemberVersion1::TYPE_INT64, "TYPE_INT64" },
    { hkClassMemberVersion1::TYPE_UINT64, "TYPE_UINT64" },
    { hkClassMemberVersion1::TYPE_REAL, "TYPE_REAL" },
    { hkClassMemberVersion1::TYPE_VECTOR4, "TYPE_VECTOR4" },
    { hkClassMemberVersion1::TYPE_QUATERNION, "TYPE_QUATERNION" },
    { hkClassMemberVersion1::TYPE_MATRIX3, "TYPE_MATRIX3" },
    { hkClassMemberVersion1::TYPE_ROTATION, "TYPE_ROTATION" },
    { hkClassMemberVersion1::TYPE_QSTRANSFORM, "TYPE_QSTRANSFORM" },
    { hkClassMemberVersion1::TYPE_MATRIX4, "TYPE_MATRIX4" },
    { hkClassMemberVersion1::TYPE_TRANSFORM, "TYPE_TRANSFORM" },
    { hkClassMemberVersion1::TYPE_ZERO, "TYPE_ZERO" },
    { hkClassMemberVersion1::TYPE_POINTER, "TYPE_POINTER" },
    { hkClassMemberVersion1::TYPE_FUNCTIONPOINTER, "TYPE_FUNCTIONPOINTER" },
    { hkClassMemberVersion1::TYPE_ARRAY, "TYPE_ARRAY" },
    { hkClassMemberVersion1::TYPE_INPLACEARRAY, "TYPE_INPLACEARRAY" },
    { hkClassMemberVersion1::TYPE_ENUM, "TYPE_ENUM" },
    { hkClassMemberVersion1::TYPE_STRUCT, "TYPE_STRUCT" },
    { hkClassMemberVersion1::TYPE_SIMPLEARRAY, "TYPE_SIMPLEARRAY" },
    { hkClassMemberVersion1::TYPE_HOMOGENEOUSARRAY, "TYPE_HOMOGENEOUSARRAY" },
    { hkClassMemberVersion1::TYPE_VARIANT, "TYPE_VARIANT" },
    { hkClassMemberVersion1::TYPE_CSTRING, "TYPE_CSTRING" },
    { hkClassMemberVersion1::TYPE_ULONG, "TYPE_ULONG" },
    { hkClassMemberVersion1::TYPE_FLAGS, "TYPE_FLAGS" },
    { hkClassMemberVersion1::TYPE_MAX, "TYPE_MAX" }
};

static hkInternalClassEnumItem const FlagsItems[] =
{
    { hkClassMemberVersion1::POINTER_OPTIONAL, "POINTER_OPTIONAL" },
    { hkClassMemberVersion1::POINTER_VOIDSTAR, "POINTER_VOIDSTAR" },
    { hkClassMemberVersion1::ENUM_8, "ENUM_8" },
    { hkClassMemberVersion1::ENUM_16, "ENUM_16" },
    { hkClassMemberVersion1::ENUM_32, "ENUM_32" },
    { hkClassMemberVersion1::ARRAY_RAWDATA, "ARRAY_RAWDATA" }
};

static hkInternalClassEnumItem const RangeItems[] =
{
    { hkClassMemberVersion1::INVALID, "INVALID" },
    { hkClassMemberVersion1::DEFAULT, "DEFAULT" },
    { hkClassMemberVersion1::ABS_MIN, "ABS_MIN" },
    { hkClassMemberVersion1::ABS_MAX, "ABS_MAX" },
    { hkClassMemberVersion1::SOFT_MIN, "SOFT_MIN" },
    { hkClassMemberVersion1::SOFT_MAX, "SOFT_MAX" },
    { hkClassMemberVersion1::RANGE_MAX, "RANGE_MAX" }
};

static hkInternalClassEnum const hkClassMemberVersion1Enums[] =
{
    { "Type", TypeItems, 33, 0, 0 },
    { "Flags", FlagsItems, 6, 0, 0 },
    { "Range", RangeItems, 7, 0, 0 }
};

static hkClassEnum const * hkClassMemberVersion1TypeEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1Enums[0]);
static hkClassEnum const * hkClassMemberVersion1FlagsEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1Enums[1]);
static hkClassEnum const * hkClassMemberVersion1RangeEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberVersion1Enums[2]);

static hkInternalClassMember hkClassMemberVersion1Class_Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassMemberVersion1, m_name), 0 },
    { "class", &hkClassVersion1Class, 0, 20, 25, 0, 0, offsetof(hkClassMemberVersion1, m_class), 0 },
    { "enum", &hkClassEnumVersion1Class, 0, 20, 25, 0, 0, offsetof(hkClassMemberVersion1, m_enum), 0 },
    { "type", 0, hkClassMemberVersion1TypeEnum, 24, 3, 0, 0, offsetof(hkClassMemberVersion1, m_type), 0 },
    { "subtype", 0, hkClassMemberVersion1TypeEnum, 24, 3, 0, 0, offsetof(hkClassMemberVersion1, m_subtype), 0 },
    { "cArraySize", 0, 0, 5, 0, 0, 0, offsetof(hkClassMemberVersion1, m_cArraySize), 0 },
    { "flags", 0, 0, 6, 0, 0, 0, offsetof(hkClassMemberVersion1, m_flags), 0 },
    { "offset", 0, 0, 6, 0, 0, 0, offsetof(hkClassMemberVersion1, m_offset), 0 }
};

hkClass const hkClassMemberVersion1Class(
    "hkClassMember", 0, sizeof(hkClassMemberVersion1), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkClassMemberVersion1Enums), 3,
    reinterpret_cast<hkClassMember const *>(hkClassMemberVersion1Class_Members), 8, 0, 0, 0, 0);

hkInternalClassMember const hkClassEnumVersion1::Item::Members[] =
{
    { "value", 0, 0, 7, 0, 0, 0, offsetof(hkClassEnumVersion1::Item, m_value), 0 },
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnumVersion1::Item, m_name), 0 }
};

hkClass const hkClassEnumItemVersion1Class(
    "hkClassEnumItem", 0, sizeof(hkClassEnumVersion1::Item), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassEnumVersion1::Item::Members), 2, 0, 0, 0, 0);

hkInternalClassMember const hkClassEnumVersion1::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnumVersion1, m_name), 0 },
    { "items", &hkClassEnumItemVersion1Class, 0, 26, 25, 0, 0, offsetof(hkClassEnumVersion1, m_items), 0 }
};

hkClass const hkClassEnumVersion1Class(
    "hkClassEnum", 0, sizeof(hkClassEnumVersion1), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkClassEnumVersion1::Members), 2, 0, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkClassVersion1::Members; // "?Members@hkClassVersion1@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassVersion2::Members; // "?Members@hkClassVersion2@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassEnumVersion1::Item::Members; // "?Members@Item@hkClassEnumVersion1@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkClassEnumVersion1::Members; // "?Members@hkClassEnumVersion1@@2QBUhkInternalClassMember@@B"
// class hkClass const hkClassVersion1Class; // "?hkClassVersion1Class@@3VhkClass@@B"
// class hkClass const hkClassVersion2Class; // "?hkClassVersion2Class@@3VhkClass@@B"
// class hkClass const hkClassMemberVersion1Class; // "?hkClassMemberVersion1Class@@3VhkClass@@B"
// class hkClass const hkClassEnumVersion1Class; // "?hkClassEnumVersion1Class@@3VhkClass@@B"

