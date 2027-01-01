#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxMaterialEffectClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const EffectTypeItems[] =
{
    { hkxMaterialEffect::EFFECT_TYPE_INVALID, "EFFECT_TYPE_INVALID" },
    { hkxMaterialEffect::EFFECT_TYPE_UNKNOWN, "EFFECT_TYPE_UNKNOWN" },
    { hkxMaterialEffect::EFFECT_TYPE_HLSL_FX_INLINE, "EFFECT_TYPE_HLSL_FX_INLINE" },
    { hkxMaterialEffect::EFFECT_TYPE_CG_FX_INLINE, "EFFECT_TYPE_CG_FX_INLINE" },
    { hkxMaterialEffect::EFFECT_TYPE_HLSL_FX_FILENAME, "EFFECT_TYPE_HLSL_FX_FILENAME" },
    { hkxMaterialEffect::EFFECT_TYPE_CG_FX_FILENAME, "EFFECT_TYPE_CG_FX_FILENAME" },
    { hkxMaterialEffect::EFFECT_TYPE_MAX_ID, "EFFECT_TYPE_MAX_ID" }
};

static hkInternalClassEnum const hkxMaterialEffectEnums[] =
{
    { "EffectType", EffectTypeItems, 7, 0, 0 }
};

hkClassEnum const * hkxMaterialEffectEffectTypeEnum = reinterpret_cast<hkClassEnum const *>(hkxMaterialEffectEnums);

static hkInternalClassMember hkxMaterialEffectClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterialEffect, m_name), 0 },
    { "type", 0, hkxMaterialEffectEffectTypeEnum, 24, 4, 0, 0, offsetof(hkxMaterialEffect, m_type), 0 },
    { "data", 0, 0, 22, 4, 0, 0, offsetof(hkxMaterialEffect, m_data), 0 }
};

hkClass const hkxMaterialEffectClass(
    "hkxMaterialEffect", &hkReferencedObjectClass, sizeof(hkxMaterialEffect), 0, 0, reinterpret_cast<hkClassEnum const *>(hkxMaterialEffectEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxMaterialEffectClass_Members), 3,
    0, 0, 0, 1);

hkClass const & hkxMaterialEffect::staticClass()
{
    return hkxMaterialEffectClass;
}

void finishLoadedObjecthkxMaterialEffect(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMaterialEffect(flag);
}

void cleanupLoadedObjecthkxMaterialEffect(void * object)
{
    static_cast<hkxMaterialEffect *>(object)->~hkxMaterialEffect();
}

void const * getVtablehkxMaterialEffect()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMaterialEffect)];
    } storage;
    new (storage.bytes) hkxMaterialEffect(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMaterialEffectTypeInfo("hkxMaterialEffect", finishLoadedObjecthkxMaterialEffect, cleanupLoadedObjecthkxMaterialEffect, getVtablehkxMaterialEffect());
