/* ---------- headers */

#include "havok\hkpdynamics\hkpCachingShapePhantomClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpCachingShapePhantom::Members[] =
{
    { "collisionDetails", 0, 0, 22, 0, 0, 1024, offsetof(hkpCachingShapePhantom, m_collisionDetails), 0 },
    { "orderDirty", 0, 0, 1, 0, 0, 1024, offsetof(hkpCachingShapePhantom, m_orderDirty), 0 }
};

hkClass const hkpCachingShapePhantomClass(
    "hkpCachingShapePhantom", &hkpShapePhantomClass, sizeof(hkpCachingShapePhantom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCachingShapePhantom::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpCachingShapePhantom::staticClass()
{
    return hkpCachingShapePhantomClass;
}

void finishLoadedObjecthkpCachingShapePhantom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCachingShapePhantom(flag);
}

void cleanupLoadedObjecthkpCachingShapePhantom(void * object)
{
    static_cast<hkpCachingShapePhantom *>(object)->~hkpCachingShapePhantom();
}

void const * getVtablehkpCachingShapePhantom()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCachingShapePhantom)];
    } storage;
    new (storage.bytes) hkpCachingShapePhantom(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCachingShapePhantomTypeInfo("hkpCachingShapePhantom", finishLoadedObjecthkpCachingShapePhantom, cleanupLoadedObjecthkpCachingShapePhantom, getVtablehkpCachingShapePhantom());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpCachingShapePhantom::Members; // "?Members@hkpCachingShapePhantom@@2QBUhkInternalClassMember@@B"
// const hkpCachingShapePhantom::`RTTI Complete Object Locator'; // "??_R4hkpCachingShapePhantom@@6B@"
// hkpCachingShapePhantom::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCachingShapePhantom@@8"
// hkpCachingShapePhantom::`RTTI Base Class Array'; // "??_R2hkpCachingShapePhantom@@8"
// hkpCachingShapePhantom::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCachingShapePhantom@@8"
// class hkpCachingShapePhantom::`RTTI Type Descriptor'; // "??_R0?AVhkpCachingShapePhantom@@@8"
// class hkClass const hkpCachingShapePhantomClass; // "?hkpCachingShapePhantomClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCachingShapePhantomTypeInfo; // "?hkpCachingShapePhantomTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCachingShapePhantom::staticClass(void);
// void finishLoadedObjecthkpCachingShapePhantom(void *, int);
// void cleanupLoadedObjecthkpCachingShapePhantom(void *);
// void const * getVtablehkpCachingShapePhantom(void);
// public: hkpCachingShapePhantom::hkpCachingShapePhantom(class hkFinishLoadedObjectFlag);
// merged_84012DD0;
// public: hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>(void);

//public: static class hkClass const & hkpCachingShapePhantom::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCachingShapePhantom@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCachingShapePhantom(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCachingShapePhantom@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCachingShapePhantom(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCachingShapePhantom@@YAXPAX@Z");
//};

//void const * getVtablehkpCachingShapePhantom(void)
//{
//    mangled_ppc("?getVtablehkpCachingShapePhantom@@YAPBXXZ");
//};

//public: hkpCachingShapePhantom::hkpCachingShapePhantom(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCachingShapePhantom@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84012DD0
//{
//    mangled_ppc("merged_84012DD0");
//};

//public: hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkpCollisionDetail@hkpCachingShapePhantom@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAA@XZ");
//};

