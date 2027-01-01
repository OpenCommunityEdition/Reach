/* ---------- headers */

#include "havok\hkpcollide\hkpGroupFilterClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpGroupFilterClass_Members[] =
{
    { "nextFreeSystemGroup", 0, 0, 7, 0, 0, 0, offsetof(hkpGroupFilter, m_nextFreeSystemGroup), 0 },
    { "collisionLookupTable", 0, 0, 8, 0, 32, 0, offsetof(hkpGroupFilter, m_collisionLookupTable), 0 },
    { "pad256", 0, 0, 12, 0, 4, 0, offsetof(hkpGroupFilter, m_pad256), 0 }
};

hkClass const hkpGroupFilterClass(
    "hkpGroupFilter", &hkpCollisionFilterClass, sizeof(hkpGroupFilter), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGroupFilterClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpGroupFilter::staticClass()
{
    return hkpGroupFilterClass;
}

void finishLoadedObjecthkpGroupFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpGroupFilter(flag);
}

void cleanupLoadedObjecthkpGroupFilter(void * object)
{
    static_cast<hkpGroupFilter *>(object)->~hkpGroupFilter();
}

void const * getVtablehkpGroupFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpGroupFilter)];
    } storage;
    new (storage.bytes) hkpGroupFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpGroupFilterTypeInfo("hkpGroupFilter", finishLoadedObjecthkpGroupFilter,
    cleanupLoadedObjecthkpGroupFilter, getVtablehkpGroupFilter());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpGroupFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpGroupFilter@@6BhkpRayCollidableFilter@@@"
// const hkpGroupFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpGroupFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpGroupFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpGroupFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpGroupFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpGroupFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpGroupFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpGroupFilter@@6BhkReferencedObject@@@"
// const hkpGroupFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpGroupFilter@@6BhkReferencedObject@@@"
// hkpGroupFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpGroupFilter@@8"
// hkpGroupFilter::`RTTI Base Class Array'; // "??_R2hkpGroupFilter@@8"
// hkpGroupFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpGroupFilter@@8"
// const hkpGroupFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpGroupFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpGroupFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpGroupFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpGroupFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpGroupFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpGroupFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpGroupFilter@@6BhkpRayCollidableFilter@@@"
// class hkpGroupFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpGroupFilter@@@8"
// class hkClass const hkpGroupFilterClass; // "?hkpGroupFilterClass@@3VhkClass@@B"
// class hkTypeInfo const hkpGroupFilterTypeInfo; // "?hkpGroupFilterTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpGroupFilter::staticClass(void);
// void finishLoadedObjecthkpGroupFilter(void *, int);
// void cleanupLoadedObjecthkpGroupFilter(void *);
// void const * getVtablehkpGroupFilter(void);

//public: static class hkClass const & hkpGroupFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpGroupFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpGroupFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpGroupFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpGroupFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpGroupFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpGroupFilter(void)
//{
//    mangled_ppc("?getVtablehkpGroupFilter@@YAPBXXZ");
//};

