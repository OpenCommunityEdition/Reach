#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAnimatedFloatClass.h"
#include <stddef.h>

static hkInternalClassMember hkxAnimatedFloatClass_Members[] =
{
    { "floats", 0, 0, 22, 11, 0, 0, offsetof(hkxAnimatedFloat, m_floats), 0 },
    { "hint", 0, hkxAttributeHintEnum, 24, 4, 0, 0, offsetof(hkxAnimatedFloat, m_hint), 0 }
};

hkClass const hkxAnimatedFloatClass(
    "hkxAnimatedFloat", &hkReferencedObjectClass, sizeof(hkxAnimatedFloat), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAnimatedFloatClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxAnimatedFloat::staticClass()
{
    return hkxAnimatedFloatClass;
}

void finishLoadedObjecthkxAnimatedFloat(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAnimatedFloat(flag);
}

void cleanupLoadedObjecthkxAnimatedFloat(void * object)
{
    static_cast<hkxAnimatedFloat *>(object)->~hkxAnimatedFloat();
}

void const * getVtablehkxAnimatedFloat()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxAnimatedFloat)];
    } storage;
    new (storage.bytes) hkxAnimatedFloat(flag);
    return storage.vtable;
}

hkTypeInfo const hkxAnimatedFloatTypeInfo("hkxAnimatedFloat", finishLoadedObjecthkxAnimatedFloat, cleanupLoadedObjecthkxAnimatedFloat, getVtablehkxAnimatedFloat());
