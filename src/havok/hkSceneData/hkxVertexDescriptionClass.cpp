#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxVertexDescriptionClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const DataTypeItems[] =
{
    { hkxVertexDescription::HKX_DT_NONE, "HKX_DT_NONE" },
    { hkxVertexDescription::HKX_DT_UINT8, "HKX_DT_UINT8" },
    { hkxVertexDescription::HKX_DT_INT16, "HKX_DT_INT16" },
    { hkxVertexDescription::HKX_DT_UINT32, "HKX_DT_UINT32" },
    { hkxVertexDescription::HKX_DT_FLOAT, "HKX_DT_FLOAT" },
    { hkxVertexDescription::HKX_DT_FLOAT2, "HKX_DT_FLOAT2" },
    { hkxVertexDescription::HKX_DT_FLOAT3, "HKX_DT_FLOAT3" },
    { hkxVertexDescription::HKX_DT_FLOAT4, "HKX_DT_FLOAT4" }
};

static hkInternalClassEnumItem const DataUsageItems[] =
{
    { hkxVertexDescription::HKX_DU_NONE, "HKX_DU_NONE" },
    { hkxVertexDescription::HKX_DU_POSITION, "HKX_DU_POSITION" },
    { hkxVertexDescription::HKX_DU_COLOR, "HKX_DU_COLOR" },
    { hkxVertexDescription::HKX_DU_NORMAL, "HKX_DU_NORMAL" },
    { hkxVertexDescription::HKX_DU_TANGENT, "HKX_DU_TANGENT" },
    { hkxVertexDescription::HKX_DU_BINORMAL, "HKX_DU_BINORMAL" },
    { hkxVertexDescription::HKX_DU_TEXCOORD, "HKX_DU_TEXCOORD" },
    { hkxVertexDescription::HKX_DU_BLENDWEIGHTS, "HKX_DU_BLENDWEIGHTS" },
    { hkxVertexDescription::HKX_DU_BLENDINDICES, "HKX_DU_BLENDINDICES" },
    { hkxVertexDescription::HKX_DU_USERDATA, "HKX_DU_USERDATA" }
};

static hkInternalClassEnum const hkxVertexDescriptionEnums[] =
{
    { "DataType", DataTypeItems, 8, 0, 0 },
    { "DataUsage", DataUsageItems, 10, 0, 0 }
};

hkClassEnum const * hkxVertexDescriptionDataTypeEnum = reinterpret_cast<hkClassEnum const *>(hkxVertexDescriptionEnums);
hkClassEnum const * hkxVertexDescriptionDataUsageEnum = reinterpret_cast<hkClassEnum const *>(hkxVertexDescriptionEnums + 1);

static hkInternalClassMember hkxVertexDescription_ElementDeclClass_Members[] =
{
    { "byteOffset", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexDescription::ElementDecl, m_byteOffset), 0 },
    { "type", 0, hkxVertexDescriptionDataTypeEnum, 24, 6, 0, 0, offsetof(hkxVertexDescription::ElementDecl, m_type), 0 },
    { "usage", 0, hkxVertexDescriptionDataUsageEnum, 24, 6, 0, 0, offsetof(hkxVertexDescription::ElementDecl, m_usage), 0 },
    { "byteStride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexDescription::ElementDecl, m_byteStride), 0 }
};

hkClass const hkxVertexDescriptionElementDeclClass(
    "hkxVertexDescriptionElementDecl", 0, sizeof(hkxVertexDescription::ElementDecl), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexDescription_ElementDeclClass_Members), 4,
    0, 0, 0, 1);

hkClass const & hkxVertexDescription::ElementDecl::staticClass()
{
    return hkxVertexDescriptionElementDeclClass;
}

void cleanupLoadedObjecthkxVertexDescriptionElementDecl(void * object)
{
    static_cast<hkxVertexDescription::ElementDecl *>(object)->~ElementDecl();
}

hkTypeInfo const hkxVertexDescriptionElementDeclTypeInfo("hkxVertexDescriptionElementDecl", 0, cleanupLoadedObjecthkxVertexDescriptionElementDecl, 0);

static hkInternalClassMember const hkxVertexDescriptionClass_Members[] =
{
    { "decls", &hkxVertexDescriptionElementDeclClass, 0, 22, 25, 0, 0, offsetof(hkxVertexDescription, m_decls), 0 }
};

hkClass const hkxVertexDescriptionClass(
    "hkxVertexDescription", 0, sizeof(hkxVertexDescription), 0, 0, reinterpret_cast<hkClassEnum const *>(hkxVertexDescriptionEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkxVertexDescriptionClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxVertexDescription::staticClass()
{
    return hkxVertexDescriptionClass;
}

void finishLoadedObjecthkxVertexDescription(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexDescription(flag);
}

void cleanupLoadedObjecthkxVertexDescription(void * object)
{
    static_cast<hkxVertexDescription *>(object)->~hkxVertexDescription();
}

hkTypeInfo const hkxVertexDescriptionTypeInfo("hkxVertexDescription", finishLoadedObjecthkxVertexDescription, cleanupLoadedObjecthkxVertexDescription, 0);
