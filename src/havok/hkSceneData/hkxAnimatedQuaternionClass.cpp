#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAnimatedQuaternionClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxAnimatedQuaternionClass_Members[] =
{
    { "quaternions", 0, 0, 22, 13, 0, 0, offsetof(hkxAnimatedQuaternion, m_quaternions), 0 }
};

hkClass const hkxAnimatedQuaternionClass(
    "hkxAnimatedQuaternion", &hkReferencedObjectClass, sizeof(hkxAnimatedQuaternion), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAnimatedQuaternionClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxAnimatedQuaternion::staticClass()
{
    return hkxAnimatedQuaternionClass;
}

void finishLoadedObjecthkxAnimatedQuaternion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAnimatedQuaternion(flag);
}

void cleanupLoadedObjecthkxAnimatedQuaternion(void * object)
{
    static_cast<hkxAnimatedQuaternion *>(object)->~hkxAnimatedQuaternion();
}

void const * getVtablehkxAnimatedQuaternion()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxAnimatedQuaternion)];
    } storage;
    new (storage.bytes) hkxAnimatedQuaternion(flag);
    return storage.vtable;
}

hkTypeInfo const hkxAnimatedQuaternionTypeInfo("hkxAnimatedQuaternion", finishLoadedObjecthkxAnimatedQuaternion, cleanupLoadedObjecthkxAnimatedQuaternion, getVtablehkxAnimatedQuaternion());
