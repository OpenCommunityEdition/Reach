#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAnimatedVectorClass.h"
#include <stddef.h>

static hkInternalClassMember hkxAnimatedVectorClass_Members[] =
{
    { "vectors", 0, 0, 22, 12, 0, 0, offsetof(hkxAnimatedVector, m_vectors), 0 },
    { "hint", 0, hkxAttributeHintEnum, 24, 4, 0, 0, offsetof(hkxAnimatedVector, m_hint), 0 }
};

hkClass const hkxAnimatedVectorClass(
    "hkxAnimatedVector", &hkReferencedObjectClass, sizeof(hkxAnimatedVector), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAnimatedVectorClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxAnimatedVector::staticClass()
{
    return hkxAnimatedVectorClass;
}

void finishLoadedObjecthkxAnimatedVector(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAnimatedVector(flag);
}

void cleanupLoadedObjecthkxAnimatedVector(void * object)
{
    static_cast<hkxAnimatedVector *>(object)->~hkxAnimatedVector();
}

void const * getVtablehkxAnimatedVector()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxAnimatedVector)];
    } storage;
    new (storage.bytes) hkxAnimatedVector(flag);
    return storage.vtable;
}

hkTypeInfo const hkxAnimatedVectorTypeInfo("hkxAnimatedVector", finishLoadedObjecthkxAnimatedVector, cleanupLoadedObjecthkxAnimatedVector, getVtablehkxAnimatedVector());
