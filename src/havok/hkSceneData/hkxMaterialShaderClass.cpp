#include "havok/hkSceneData/hkxMaterialShaderClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const ShaderTypeItems[] =
{
    { hkxMaterialShader::EFFECT_TYPE_INVALID, "EFFECT_TYPE_INVALID" },
    { hkxMaterialShader::EFFECT_TYPE_UNKNOWN, "EFFECT_TYPE_UNKNOWN" },
    { hkxMaterialShader::EFFECT_TYPE_HLSL_INLINE, "EFFECT_TYPE_HLSL_INLINE" },
    { hkxMaterialShader::EFFECT_TYPE_CG_INLINE, "EFFECT_TYPE_CG_INLINE" },
    { hkxMaterialShader::EFFECT_TYPE_HLSL_FILENAME, "EFFECT_TYPE_HLSL_FILENAME" },
    { hkxMaterialShader::EFFECT_TYPE_CG_FILENAME, "EFFECT_TYPE_CG_FILENAME" },
    { hkxMaterialShader::EFFECT_TYPE_MAX_ID, "EFFECT_TYPE_MAX_ID" },
};

static hkInternalClassEnum const hkxMaterialShaderEnums[] =
{
    { "ShaderType", ShaderTypeItems, 7, 0, 0 }
};

hkClassEnum const * hkxMaterialShaderShaderTypeEnum = reinterpret_cast<hkClassEnum const *>(hkxMaterialShaderEnums);

static hkInternalClassMember hkxMaterialShaderClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterialShader, m_name), 0 },
    { "type", 0, hkxMaterialShaderShaderTypeEnum, 24, 4, 0, 0, offsetof(hkxMaterialShader, m_type), 0 },
    { "vertexEntryName", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterialShader, m_vertexEntryName), 0 },
    { "geomEntryName", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterialShader, m_geomEntryName), 0 },
    { "pixelEntryName", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterialShader, m_pixelEntryName), 0 },
    { "data", 0, 0, 22, 4, 0, 0, offsetof(hkxMaterialShader, m_data), 0 }
};

hkClass const hkxMaterialShaderClass(
    "hkxMaterialShader", &hkReferencedObjectClass, sizeof(hkxMaterialShader), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkxMaterialShaderEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxMaterialShaderClass_Members), 6, 0, 0, 0, 1);

hkClass const & hkxMaterialShader::staticClass()
{
    return hkxMaterialShaderClass;
}

void finishLoadedObjecthkxMaterialShader(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMaterialShader(flag);
}

void cleanupLoadedObjecthkxMaterialShader(void * object)
{
    static_cast<hkxMaterialShader *>(object)->~hkxMaterialShader();
}

void const * getVtablehkxMaterialShader()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkxMaterialShader)];
    } storage;
    new (storage.bytes) hkxMaterialShader(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMaterialShaderTypeInfo("hkxMaterialShader", finishLoadedObjecthkxMaterialShader, cleanupLoadedObjecthkxMaterialShader, getVtablehkxMaterialShader());
