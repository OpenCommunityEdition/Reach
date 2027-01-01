/* ---------- headers */

#include "havok\hkpdynamics\hkpSimpleShapePhantomClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpSimpleShapePhantomCollisionDetailClass_Members[] =
{
    { "collidable", &hkpCollidableClass, 0, 20, 25, 0, 0, offsetof(hkpSimpleShapePhantom::CollisionDetail, m_collidable), 0 },
};

hkClass const hkpSimpleShapePhantomCollisionDetailClass(
    "hkpSimpleShapePhantomCollisionDetail", 0, sizeof(hkpSimpleShapePhantom::CollisionDetail), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleShapePhantomCollisionDetailClass_Members), 1,
    0, 0, 1, 0);

hkClass const & hkpSimpleShapePhantom::CollisionDetail::staticClass()
{
    return hkpSimpleShapePhantomCollisionDetailClass;
}

void cleanupLoadedObjecthkpSimpleShapePhantomCollisionDetail(void * object)
{
    static_cast<hkpSimpleShapePhantom::CollisionDetail *>(object)->~CollisionDetail();
}

hkTypeInfo const hkpSimpleShapePhantomCollisionDetailTypeInfo(
    "hkpSimpleShapePhantomCollisionDetail", 0, cleanupLoadedObjecthkpSimpleShapePhantomCollisionDetail, 0);

hkInternalClassMember const hkpSimpleShapePhantom::Members[] =
{
    { "collisionDetails", &hkpSimpleShapePhantomCollisionDetailClass, 0, 22, 25, 0, 1024, offsetof(hkpSimpleShapePhantom, m_collisionDetails), 0 },
    { "orderDirty", 0, 0, 1, 0, 0, 1024, offsetof(hkpSimpleShapePhantom, m_orderDirty), 0 },
};

hkClass const hkpSimpleShapePhantomClass(
    "hkpSimpleShapePhantom", &hkpShapePhantomClass, sizeof(hkpSimpleShapePhantom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleShapePhantom::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSimpleShapePhantom::staticClass()
{
    return hkpSimpleShapePhantomClass;
}

void finishLoadedObjecthkpSimpleShapePhantom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSimpleShapePhantom(flag);
}

void cleanupLoadedObjecthkpSimpleShapePhantom(void * object)
{
    static_cast<hkpSimpleShapePhantom *>(object)->~hkpSimpleShapePhantom();
}

void const * getVtablehkpSimpleShapePhantom()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSimpleShapePhantom)];
    } storage;
    new (storage.bytes) hkpSimpleShapePhantom(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSimpleShapePhantomTypeInfo(
    "hkpSimpleShapePhantom", finishLoadedObjecthkpSimpleShapePhantom, cleanupLoadedObjecthkpSimpleShapePhantom, getVtablehkpSimpleShapePhantom());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpSimpleShapePhantom::Members; // "?Members@hkpSimpleShapePhantom@@2QBUhkInternalClassMember@@B"
// const hkpSimpleShapePhantom::`RTTI Complete Object Locator'; // "??_R4hkpSimpleShapePhantom@@6B@"
// hkpSimpleShapePhantom::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSimpleShapePhantom@@8"
// hkpSimpleShapePhantom::`RTTI Base Class Array'; // "??_R2hkpSimpleShapePhantom@@8"
// hkpSimpleShapePhantom::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSimpleShapePhantom@@8"
// hkpShapePhantom::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpShapePhantom@@8"
// hkpShapePhantom::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpShapePhantom@@8"
// hkpShapePhantom::`RTTI Base Class Array'; // "??_R2hkpShapePhantom@@8"
// hkpPhantom::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhantom@@8"
// hkpPhantom::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhantom@@8"
// hkpPhantom::`RTTI Base Class Array'; // "??_R2hkpPhantom@@8"
// hkpWorldObject::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWorldObject@@8"
// hkpWorldObject::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWorldObject@@8"
// hkpWorldObject::`RTTI Base Class Array'; // "??_R2hkpWorldObject@@8"
// const hkpShapePhantom::`RTTI Complete Object Locator'; // "??_R4hkpShapePhantom@@6B@"
// const hkpPhantom::`RTTI Complete Object Locator'; // "??_R4hkpPhantom@@6B@"
// class hkpSimpleShapePhantom::`RTTI Type Descriptor'; // "??_R0?AVhkpSimpleShapePhantom@@@8"
// class hkpShapePhantom::`RTTI Type Descriptor'; // "??_R0?AVhkpShapePhantom@@@8"
// class hkpPhantom::`RTTI Type Descriptor'; // "??_R0?AVhkpPhantom@@@8"
// class hkpWorldObject::`RTTI Type Descriptor'; // "??_R0?AVhkpWorldObject@@@8"
// class hkClass const hkpSimpleShapePhantomCollisionDetailClass; // "?hkpSimpleShapePhantomCollisionDetailClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSimpleShapePhantomCollisionDetailTypeInfo; // "?hkpSimpleShapePhantomCollisionDetailTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpSimpleShapePhantomClass; // "?hkpSimpleShapePhantomClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSimpleShapePhantomTypeInfo; // "?hkpSimpleShapePhantomTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSimpleShapePhantom::CollisionDetail::staticClass(void);
// public: static class hkClass const & hkpSimpleShapePhantom::staticClass(void);
// void cleanupLoadedObjecthkpSimpleShapePhantomCollisionDetail(void *);
// void finishLoadedObjecthkpSimpleShapePhantom(void *, int);
// void cleanupLoadedObjecthkpSimpleShapePhantom(void *);
// void const * getVtablehkpSimpleShapePhantom(void);
// public: static void * hkpPhantom::operator new(unsigned int, void *);
// public: hkpSimpleShapePhantom::hkpSimpleShapePhantom(class hkFinishLoadedObjectFlag);
// public: virtual void hkpPhantom::updateShapeCollectionFilter(void);
// public: hkpShapePhantom::hkpShapePhantom(class hkFinishLoadedObjectFlag);
// public: hkpPhantom::hkpPhantom(class hkFinishLoadedObjectFlag);
// merged_8400C970;
// public: static void hkpPhantom::operator delete(void *);
// merged_8400CA10;
// public: virtual hkpShapePhantom::~hkpShapePhantom(void);
// merged_8400CA80;
// public: hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkpPhantomListener *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantomListener *, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpSimpleShapePhantom::CollisionDetail, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleShapePhantom::CollisionDetail, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpPhantomOverlapListener *>::hkArrayBase<class hkpPhantomOverlapListener *>(void);
// public: hkArrayBase<class hkpPhantomListener *>::hkArrayBase<class hkpPhantomListener *>(void);
// public: hkArrayBase<struct hkpSimpleShapePhantom::CollisionDetail>::hkArrayBase<struct hkpSimpleShapePhantom::CollisionDetail>(void);

//public: static class hkClass const & hkpSimpleShapePhantom::CollisionDetail::staticClass(void)
//{
//    mangled_ppc("?staticClass@CollisionDetail@hkpSimpleShapePhantom@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpSimpleShapePhantom::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSimpleShapePhantom@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpSimpleShapePhantomCollisionDetail(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSimpleShapePhantomCollisionDetail@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpSimpleShapePhantom(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSimpleShapePhantom@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSimpleShapePhantom(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSimpleShapePhantom@@YAXPAX@Z");
//};

//void const * getVtablehkpSimpleShapePhantom(void)
//{
//    mangled_ppc("?getVtablehkpSimpleShapePhantom@@YAPBXXZ");
//};

//public: static void * hkpPhantom::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPhantom@@SAPAXIPAX@Z");
//};

//public: hkpSimpleShapePhantom::hkpSimpleShapePhantom(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSimpleShapePhantom@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual void hkpPhantom::updateShapeCollectionFilter(void)
//{
//    mangled_ppc("?updateShapeCollectionFilter@hkpPhantom@@UAAXXZ");
//};

//public: hkpShapePhantom::hkpShapePhantom(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpShapePhantom@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpPhantom::hkpPhantom(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPhantom@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400C970
//{
//    mangled_ppc("merged_8400C970");
//};

//public: static void hkpPhantom::operator delete(void *)
//{
//    mangled_ppc("??3hkpPhantom@@SAXPAX@Z");
//};

//merged_8400CA10
//{
//    mangled_ppc("merged_8400CA10");
//};

//public: virtual hkpShapePhantom::~hkpShapePhantom(void)
//{
//    mangled_ppc("??1hkpShapePhantom@@UAA@XZ");
//};

//merged_8400CA80
//{
//    mangled_ppc("merged_8400CA80");
//};

//public: hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpPhantomOverlapListener@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkpPhantomListener *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantomListener *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpPhantomListener@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpSimpleShapePhantom::CollisionDetail, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleShapePhantom::CollisionDetail, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UCollisionDetail@hkpSimpleShapePhantom@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpPhantomOverlapListener *>::hkArrayBase<class hkpPhantomOverlapListener *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpPhantomListener *>::hkArrayBase<class hkpPhantomListener *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpPhantomListener@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSimpleShapePhantom::CollisionDetail>::hkArrayBase<struct hkpSimpleShapePhantom::CollisionDetail>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UCollisionDetail@hkpSimpleShapePhantom@@@@QAA@XZ");
//};

