#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAttributeHolderClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxAttributeHolderClass_Members[] =
{
    { "attributeGroups", &hkxAttributeGroupClass, 0, 22, 25, 0, 0, offsetof(hkxAttributeHolder, m_attributeGroups), 0 }
};

hkClass const hkxAttributeHolderClass(
    "hkxAttributeHolder", &hkReferencedObjectClass, sizeof(hkxAttributeHolder), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAttributeHolderClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxAttributeHolder::staticClass()
{
    return hkxAttributeHolderClass;
}

void finishLoadedObjecthkxAttributeHolder(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAttributeHolder(flag);
}

void cleanupLoadedObjecthkxAttributeHolder(void * object)
{
    static_cast<hkxAttributeHolder *>(object)->~hkxAttributeHolder();
}

void const * getVtablehkxAttributeHolder()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxAttributeHolder)];
    } storage;
    new (storage.bytes) hkxAttributeHolder(flag);
    return storage.vtable;
}

hkTypeInfo const hkxAttributeHolderTypeInfo("hkxAttributeHolder", finishLoadedObjecthkxAttributeHolder, cleanupLoadedObjecthkxAttributeHolder, getVtablehkxAttributeHolder());
