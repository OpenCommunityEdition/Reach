#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxSparselyAnimatedIntClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxSparselyAnimatedIntClass_Members[] =
{
    { "ints", 0, 0, 22, 7, 0, 0, offsetof(hkxSparselyAnimatedInt, m_ints), 0 },
    { "times", 0, 0, 22, 11, 0, 0, offsetof(hkxSparselyAnimatedInt, m_times), 0 }
};

hkClass const hkxSparselyAnimatedIntClass(
    "hkxSparselyAnimatedInt", &hkReferencedObjectClass, sizeof(hkxSparselyAnimatedInt), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSparselyAnimatedIntClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxSparselyAnimatedInt::staticClass()
{
    return hkxSparselyAnimatedIntClass;
}

void finishLoadedObjecthkxSparselyAnimatedInt(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxSparselyAnimatedInt(flag);
}

void cleanupLoadedObjecthkxSparselyAnimatedInt(void * object)
{
    static_cast<hkxSparselyAnimatedInt *>(object)->~hkxSparselyAnimatedInt();
}

void const * getVtablehkxSparselyAnimatedInt()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxSparselyAnimatedInt)];
    } storage;
    new (storage.bytes) hkxSparselyAnimatedInt(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSparselyAnimatedIntTypeInfo("hkxSparselyAnimatedInt", finishLoadedObjecthkxSparselyAnimatedInt, cleanupLoadedObjecthkxSparselyAnimatedInt, getVtablehkxSparselyAnimatedInt());
