#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxSparselyAnimatedEnumClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxEnumItemClass_Members[] =
{
    { "value", 0, 0, 7, 0, 0, 0, offsetof(hkxEnum::Item, m_value), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxEnum::Item, m_name), 0 }
};

hkClass const hkxEnumItemClass(
    "hkxEnumItem", 0, sizeof(hkxEnum::Item), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxEnumItemClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxEnum::Item::staticClass()
{
    return hkxEnumItemClass;
}

void finishLoadedObjecthkxEnumItem(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxEnum::Item(flag);
}

void cleanupLoadedObjecthkxEnumItem(void * object)
{
    static_cast<hkxEnum::Item *>(object)->~Item();
}

hkTypeInfo const hkxEnumItemTypeInfo("hkxEnumItem", finishLoadedObjecthkxEnumItem, cleanupLoadedObjecthkxEnumItem, 0);

static hkInternalClassMember const hkxEnumClass_Members[] =
{
    { "items", &hkxEnumItemClass, 0, 22, 25, 0, 0, offsetof(hkxEnum, m_items), 0 }
};

hkClass const hkxEnumClass(
    "hkxEnum", &hkReferencedObjectClass, sizeof(hkxEnum), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxEnumClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkxEnum::staticClass()
{
    return hkxEnumClass;
}

void finishLoadedObjecthkxEnum(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxEnum(flag);
}

void cleanupLoadedObjecthkxEnum(void * object)
{
    static_cast<hkxEnum *>(object)->~hkxEnum();
}

void const * getVtablehkxEnum()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxEnum)];
    } storage;
    new (storage.bytes) hkxEnum(flag);
    return storage.vtable;
}

hkTypeInfo const hkxEnumTypeInfo("hkxEnum", finishLoadedObjecthkxEnum, cleanupLoadedObjecthkxEnum, getVtablehkxEnum());

static hkInternalClassMember const hkxSparselyAnimatedEnumClass_Members[] =
{
    { "enum", &hkxEnumClass, 0, 20, 25, 0, 0, offsetof(hkxSparselyAnimatedEnum, m_enum), 0 }
};

hkClass const hkxSparselyAnimatedEnumClass(
    "hkxSparselyAnimatedEnum", &hkxSparselyAnimatedIntClass, sizeof(hkxSparselyAnimatedEnum), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSparselyAnimatedEnumClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxSparselyAnimatedEnum::staticClass()
{
    return hkxSparselyAnimatedEnumClass;
}

void finishLoadedObjecthkxSparselyAnimatedEnum(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxSparselyAnimatedEnum(flag);
}

void cleanupLoadedObjecthkxSparselyAnimatedEnum(void * object)
{
    static_cast<hkxSparselyAnimatedEnum *>(object)->~hkxSparselyAnimatedEnum();
}

void const * getVtablehkxSparselyAnimatedEnum()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxSparselyAnimatedEnum)];
    } storage;
    new (storage.bytes) hkxSparselyAnimatedEnum(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSparselyAnimatedEnumTypeInfo("hkxSparselyAnimatedEnum", finishLoadedObjecthkxSparselyAnimatedEnum, cleanupLoadedObjecthkxSparselyAnimatedEnum, getVtablehkxSparselyAnimatedEnum());
