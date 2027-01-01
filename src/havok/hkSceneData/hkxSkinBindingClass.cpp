#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxSkinBindingClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxSkinBindingClass_Members[] =
{
    { "mesh", &hkxMeshClass, 0, 20, 25, 0, 0, offsetof(hkxSkinBinding, m_mesh), 0 },
    { "mapping", &hkxNodeClass, 0, 22, 20, 0, 0, offsetof(hkxSkinBinding, m_mapping), 0 },
    { "bindPose", 0, 0, 22, 17, 0, 0, offsetof(hkxSkinBinding, m_bindPose), 0 },
    { "initSkinTransform", 0, 0, 17, 0, 0, 0, offsetof(hkxSkinBinding, m_initSkinTransform), 0 }
};

hkClass const hkxSkinBindingClass(
    "hkxSkinBinding", &hkReferencedObjectClass, sizeof(hkxSkinBinding), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSkinBindingClass_Members), 4,
    0, 0, 0, 1);

hkClass const & hkxSkinBinding::staticClass()
{
    return hkxSkinBindingClass;
}

void finishLoadedObjecthkxSkinBinding(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxSkinBinding(flag);
}

void cleanupLoadedObjecthkxSkinBinding(void * object)
{
    static_cast<hkxSkinBinding *>(object)->~hkxSkinBinding();
}

void const * getVtablehkxSkinBinding()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxSkinBinding)];
    } storage;
    new (storage.bytes) hkxSkinBinding(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSkinBindingTypeInfo("hkxSkinBinding", finishLoadedObjecthkxSkinBinding, cleanupLoadedObjecthkxSkinBinding, getVtablehkxSkinBinding());
