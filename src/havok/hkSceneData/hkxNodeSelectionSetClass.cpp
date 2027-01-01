#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxNodeSelectionSetClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxNodeSelectionSetClass_Members[] =
{
    { "selectedNodes", &hkxNodeClass, 0, 22, 20, 0, 0, offsetof(hkxNodeSelectionSet, m_selectedNodes), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxNodeSelectionSet, m_name), 0 }
};

hkClass const hkxNodeSelectionSetClass(
    "hkxNodeSelectionSet", &hkxAttributeHolderClass, sizeof(hkxNodeSelectionSet), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxNodeSelectionSetClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxNodeSelectionSet::staticClass()
{
    return hkxNodeSelectionSetClass;
}

void finishLoadedObjecthkxNodeSelectionSet(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxNodeSelectionSet(flag);
}

void cleanupLoadedObjecthkxNodeSelectionSet(void * object)
{
    static_cast<hkxNodeSelectionSet *>(object)->~hkxNodeSelectionSet();
}

void const * getVtablehkxNodeSelectionSet()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxNodeSelectionSet)];
    } storage;
    new (storage.bytes) hkxNodeSelectionSet(flag);
    return storage.vtable;
}

hkTypeInfo const hkxNodeSelectionSetTypeInfo("hkxNodeSelectionSet", finishLoadedObjecthkxNodeSelectionSet, cleanupLoadedObjecthkxNodeSelectionSet, getVtablehkxNodeSelectionSet());
