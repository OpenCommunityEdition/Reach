#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxMaterialShaderSetClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxMaterialShaderSetClass_Members[] =
{
    { "shaders", &hkxMaterialShaderClass, 0, 22, 20, 0, 0, offsetof(hkxMaterialShaderSet, m_shaders), 0 }
};

hkClass const hkxMaterialShaderSetClass(
    "hkxMaterialShaderSet", &hkReferencedObjectClass, sizeof(hkxMaterialShaderSet), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxMaterialShaderSetClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxMaterialShaderSet::staticClass()
{
    return hkxMaterialShaderSetClass;
}

void finishLoadedObjecthkxMaterialShaderSet(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMaterialShaderSet(flag);
}

void cleanupLoadedObjecthkxMaterialShaderSet(void * object)
{
    static_cast<hkxMaterialShaderSet *>(object)->~hkxMaterialShaderSet();
}

void const * getVtablehkxMaterialShaderSet()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMaterialShaderSet)];
    } storage;
    new (storage.bytes) hkxMaterialShaderSet(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMaterialShaderSetTypeInfo("hkxMaterialShaderSet", finishLoadedObjecthkxMaterialShaderSet, cleanupLoadedObjecthkxMaterialShaderSet, getVtablehkxMaterialShaderSet());
