#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxMaterialClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const TextureTypeItems[] =
{
    { hkxMaterial::TEX_UNKNOWN, "TEX_UNKNOWN" },
    { hkxMaterial::TEX_DIFFUSE, "TEX_DIFFUSE" },
    { hkxMaterial::TEX_REFLECTION, "TEX_REFLECTION" },
    { hkxMaterial::TEX_BUMP, "TEX_BUMP" },
    { hkxMaterial::TEX_NORMAL, "TEX_NORMAL" },
    { hkxMaterial::TEX_DISPLACEMENT, "TEX_DISPLACEMENT" },
    { hkxMaterial::TEX_SPECULAR, "TEX_SPECULAR" },
    { hkxMaterial::TEX_SPECULARANDGLOSS, "TEX_SPECULARANDGLOSS" },
    { hkxMaterial::TEX_OPACITY, "TEX_OPACITY" },
    { hkxMaterial::TEX_EMISSIVE, "TEX_EMISSIVE" },
    { hkxMaterial::TEX_REFRACTION, "TEX_REFRACTION" },
    { hkxMaterial::TEX_GLOSS, "TEX_GLOSS" },
    { hkxMaterial::TEX_NOTEXPORTED, "TEX_NOTEXPORTED" }
};

static hkInternalClassEnum const hkxMaterialEnums[] =
{
    { "TextureType", TextureTypeItems, 13, 0, 0 }
};

hkClassEnum const * hkxMaterialTextureTypeEnum = reinterpret_cast<hkClassEnum const *>(hkxMaterialEnums);

static hkxMaterialTextureStageDefaults const hkxMaterialTextureStage_Defaults =
{
    { -1, -1, offsetof(hkxMaterialTextureStageDefaults, tcoordChannel) },
    -1
};

static hkInternalClassMember hkxMaterial_TextureStageClass_Members[] =
{
    { "texture", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkxMaterial::TextureStage, m_texture), 0 },
    { "usageHint", 0, hkxMaterialTextureTypeEnum, 24, 7, 0, 0, offsetof(hkxMaterial::TextureStage, m_usageHint), 0 },
    { "tcoordChannel", 0, 0, 7, 0, 0, 0, offsetof(hkxMaterial::TextureStage, m_tcoordChannel), 0 }
};

hkClass const hkxMaterialTextureStageClass(
    "hkxMaterialTextureStage", 0, sizeof(hkxMaterial::TextureStage), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxMaterial_TextureStageClass_Members), 3,
    &hkxMaterialTextureStage_Defaults, 0, 0, 0);

hkClass const & hkxMaterial::TextureStage::staticClass()
{
    return hkxMaterialTextureStageClass;
}

void finishLoadedObjecthkxMaterialTextureStage(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMaterial::TextureStage(flag);
}

void cleanupLoadedObjecthkxMaterialTextureStage(void * object)
{
    static_cast<hkxMaterial::TextureStage *>(object)->~TextureStage();
}

hkTypeInfo const hkxMaterialTextureStageTypeInfo("hkxMaterialTextureStage", finishLoadedObjecthkxMaterialTextureStage, cleanupLoadedObjecthkxMaterialTextureStage, 0);

static hkInternalClassMember const hkxMaterialClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxMaterial, m_name), 0 },
    { "stages", &hkxMaterialTextureStageClass, 0, 22, 25, 0, 0, offsetof(hkxMaterial, m_stages), 0 },
    { "diffuseColor", 0, 0, 12, 0, 0, 0, offsetof(hkxMaterial, m_diffuseColor), 0 },
    { "ambientColor", 0, 0, 12, 0, 0, 0, offsetof(hkxMaterial, m_ambientColor), 0 },
    { "specularColor", 0, 0, 12, 0, 0, 0, offsetof(hkxMaterial, m_specularColor), 0 },
    { "emissiveColor", 0, 0, 12, 0, 0, 0, offsetof(hkxMaterial, m_emissiveColor), 0 },
    { "subMaterials", &hkxMaterialClass, 0, 22, 20, 0, 0, offsetof(hkxMaterial, m_subMaterials), 0 },
    { "extraData", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkxMaterial, m_extraData), 0 }
};

hkClass const hkxMaterialClass(
    "hkxMaterial", &hkxAttributeHolderClass, sizeof(hkxMaterial), 0, 0, reinterpret_cast<hkClassEnum const *>(hkxMaterialEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxMaterialClass_Members), 8,
    0, 0, 0, 0);

hkClass const & hkxMaterial::staticClass()
{
    return hkxMaterialClass;
}

void finishLoadedObjecthkxMaterial(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMaterial(flag);
}

void cleanupLoadedObjecthkxMaterial(void * object)
{
    static_cast<hkxMaterial *>(object)->~hkxMaterial();
}

void const * getVtablehkxMaterial()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMaterial)];
    } storage;
    new (storage.bytes) hkxMaterial(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMaterialTypeInfo("hkxMaterial", finishLoadedObjecthkxMaterial, cleanupLoadedObjecthkxMaterial, getVtablehkxMaterial());
