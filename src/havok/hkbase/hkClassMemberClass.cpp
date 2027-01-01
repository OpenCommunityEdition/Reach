/* ---------- headers */

#include "havok\hkbase\hkClassMemberClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const TypeItems[] =
{
    { hkClassMember::TYPE_VOID, "TYPE_VOID" },
    { hkClassMember::TYPE_BOOL, "TYPE_BOOL" },
    { hkClassMember::TYPE_CHAR, "TYPE_CHAR" },
    { hkClassMember::TYPE_INT8, "TYPE_INT8" },
    { hkClassMember::TYPE_UINT8, "TYPE_UINT8" },
    { hkClassMember::TYPE_INT16, "TYPE_INT16" },
    { hkClassMember::TYPE_UINT16, "TYPE_UINT16" },
    { hkClassMember::TYPE_INT32, "TYPE_INT32" },
    { hkClassMember::TYPE_UINT32, "TYPE_UINT32" },
    { hkClassMember::TYPE_INT64, "TYPE_INT64" },
    { hkClassMember::TYPE_UINT64, "TYPE_UINT64" },
    { hkClassMember::TYPE_REAL, "TYPE_REAL" },
    { hkClassMember::TYPE_VECTOR4, "TYPE_VECTOR4" },
    { hkClassMember::TYPE_QUATERNION, "TYPE_QUATERNION" },
    { hkClassMember::TYPE_MATRIX3, "TYPE_MATRIX3" },
    { hkClassMember::TYPE_ROTATION, "TYPE_ROTATION" },
    { hkClassMember::TYPE_QSTRANSFORM, "TYPE_QSTRANSFORM" },
    { hkClassMember::TYPE_MATRIX4, "TYPE_MATRIX4" },
    { hkClassMember::TYPE_TRANSFORM, "TYPE_TRANSFORM" },
    { hkClassMember::TYPE_ZERO, "TYPE_ZERO" },
    { hkClassMember::TYPE_POINTER, "TYPE_POINTER" },
    { hkClassMember::TYPE_FUNCTIONPOINTER, "TYPE_FUNCTIONPOINTER" },
    { hkClassMember::TYPE_ARRAY, "TYPE_ARRAY" },
    { hkClassMember::TYPE_INPLACEARRAY, "TYPE_INPLACEARRAY" },
    { hkClassMember::TYPE_ENUM, "TYPE_ENUM" },
    { hkClassMember::TYPE_STRUCT, "TYPE_STRUCT" },
    { hkClassMember::TYPE_SIMPLEARRAY, "TYPE_SIMPLEARRAY" },
    { hkClassMember::TYPE_HOMOGENEOUSARRAY, "TYPE_HOMOGENEOUSARRAY" },
    { hkClassMember::TYPE_VARIANT, "TYPE_VARIANT" },
    { hkClassMember::TYPE_CSTRING, "TYPE_CSTRING" },
    { hkClassMember::TYPE_ULONG, "TYPE_ULONG" },
    { hkClassMember::TYPE_FLAGS, "TYPE_FLAGS" },
    { hkClassMember::TYPE_HALF, "TYPE_HALF" },
    { hkClassMember::TYPE_STRINGPTR, "TYPE_STRINGPTR" },
    { hkClassMember::TYPE_MAX, "TYPE_MAX" }
};

static hkInternalClassEnumItem const FlagValuesItems[] =
{
    { hkClassMember::FLAGS_NONE, "FLAGS_NONE" },
    { hkClassMember::ALIGN_8, "ALIGN_8" },
    { hkClassMember::ALIGN_16, "ALIGN_16" },
    { hkClassMember::NOT_OWNED, "NOT_OWNED" },
    { hkClassMember::SERIALIZE_IGNORED, "SERIALIZE_IGNORED" }
};

static hkInternalClassEnumItem const DeprecatedFlagValuesItems[] =
{
    { hkClassMember::DEPRECATED_SIZE_8, "DEPRECATED_SIZE_8" },
    { hkClassMember::DEPRECATED_ENUM_8, "DEPRECATED_ENUM_8" },
    { hkClassMember::DEPRECATED_SIZE_16, "DEPRECATED_SIZE_16" },
    { hkClassMember::DEPRECATED_ENUM_16, "DEPRECATED_ENUM_16" },
    { hkClassMember::DEPRECATED_SIZE_32, "DEPRECATED_SIZE_32" },
    { hkClassMember::DEPRECATED_ENUM_32, "DEPRECATED_ENUM_32" }
};

static hkInternalClassEnum const hkClassMemberEnums[] =
{
    { "Type", TypeItems, 35, 0, 0 },
    { "FlagValues", FlagValuesItems, 5, 0, 0 },
    { "DeprecatedFlagValues", DeprecatedFlagValuesItems, 6, 0, 0 }
};

hkClassEnum const * hkClassMemberTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberEnums[0]);
hkClassEnum const * hkClassMemberFlagValuesEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberEnums[1]);
hkClassEnum const * hkClassMemberDeprecatedFlagValuesEnum = reinterpret_cast<hkClassEnum const *>(&hkClassMemberEnums[2]);

hkInternalClassMember const hkClassMember::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassMember, m_name), 0 },
    { "class", &hkClassClass, 0, 20, 25, 0, 0, offsetof(hkClassMember, m_class), 0 },
    { "enum", &hkClassEnumClass, 0, 20, 25, 0, 0, offsetof(hkClassMember, m_enum), 0 },
    { "type", 0, hkClassMemberTypeEnum, 24, 4, 0, 0, offsetof(hkClassMember, m_type), 0 },
    { "subtype", 0, hkClassMemberTypeEnum, 24, 4, 0, 0, offsetof(hkClassMember, m_subtype), 0 },
    { "cArraySize", 0, 0, 5, 0, 0, 0, offsetof(hkClassMember, m_cArraySize), 0 },
    { "flags", 0, hkClassMemberFlagValuesEnum, 31, 6, 0, 0, offsetof(hkClassMember, m_flags), 0 },
    { "offset", 0, 0, 6, 0, 0, 0, offsetof(hkClassMember, m_offset), 0 },
    { "attributes", &hkCustomAttributesClass, 0, 20, 25, 0, 1024, offsetof(hkClassMember, m_attributes), 0 }
};

hkClass const hkClassMemberClass(
    "hkClassMember", 0, sizeof(hkClassMember), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkClassMemberEnums), 3,
    reinterpret_cast<hkClassMember const *>(hkClassMember::Members), 9, 0, 0, 0, 0);

hkClass const & hkClassMember::staticClass()
{
    return hkClassMemberClass;
}

void cleanupLoadedObjecthkClassMember(void * object)
{
    static_cast<hkClassMember *>(object)->~hkClassMember();
}

hkTypeInfo const hkClassMemberTypeInfo("hkClassMember", 0, cleanupLoadedObjecthkClassMember, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkClassMemberTypeEnum; // "?hkClassMemberTypeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkClassMemberFlagValuesEnum; // "?hkClassMemberFlagValuesEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkClassMemberDeprecatedFlagValuesEnum; // "?hkClassMemberDeprecatedFlagValuesEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkClassMember::Members; // "?Members@hkClassMember@@2QBUhkInternalClassMember@@B"
// class hkClass const hkClassMemberClass; // "?hkClassMemberClass@@3VhkClass@@B"
// class hkTypeInfo const hkClassMemberTypeInfo; // "?hkClassMemberTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkClassMember::staticClass(void);
// void cleanupLoadedObjecthkClassMember(void *);

//public: static class hkClass const & hkClassMember::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkClassMember@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkClassMember(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkClassMember@@YAXPAX@Z");
//};

