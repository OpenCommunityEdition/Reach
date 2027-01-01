#include "havok/hkSceneData/hkxLightClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const LightTypeItems[] =
{
    { hkxLight::POINT_LIGHT, "POINT_LIGHT" },
    { hkxLight::DIRECTIONAL_LIGHT, "DIRECTIONAL_LIGHT" },
    { hkxLight::SPOT_LIGHT, "SPOT_LIGHT" }
};

static hkInternalClassEnum const hkxLightEnums[] =
{
    { "LightType", LightTypeItems, 3, 0, 0 }
};

hkClassEnum const * const hkxLightLightTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkxLightEnums[0]);

static hkInternalClassMember hkxLightClass_Members[] =
{
    { "type", 0, hkxLightLightTypeEnum, 24, 3, 0, 0, offsetof(hkxLight, m_type), 0 },
    { "position", 0, 0, 12, 0, 0, 0, offsetof(hkxLight, m_position), 0 },
    { "direction", 0, 0, 12, 0, 0, 0, offsetof(hkxLight, m_direction), 0 },
    { "color", 0, 0, 8, 0, 0, 0, offsetof(hkxLight, m_color), 0 },
    { "angle", 0, 0, 11, 0, 0, 0, offsetof(hkxLight, m_angle), 0 }
};

hkClass const hkxLightClass(
    "hkxLight", &hkReferencedObjectClass, sizeof(hkxLight), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkxLightEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxLightClass_Members), 5,
    0, 0, 0, 1);

hkClass const & hkxLight::staticClass()
{
    return hkxLightClass;
}

void finishLoadedObjecthkxLight(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxLight(flag);
}

void cleanupLoadedObjecthkxLight(void * object)
{
    static_cast<hkxLight *>(object)->~hkxLight();
}

void const * getVtablehkxLight()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkxLight)];
    } storage;
    new (storage.bytes) hkxLight(flag);
    return storage.vtable;
}

hkTypeInfo const hkxLightTypeInfo("hkxLight", finishLoadedObjecthkxLight, cleanupLoadedObjecthkxLight, getVtablehkxLight());
