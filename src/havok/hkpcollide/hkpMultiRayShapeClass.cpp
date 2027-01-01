/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpMultiRayShapeClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpMultiRayShapeRayClass_Members[] =
{
    { "start", 0, 0, 12, 0, 0, 0, offsetof(hkpMultiRayShape::Ray, m_start), 0 },
    { "end", 0, 0, 12, 0, 0, 0, offsetof(hkpMultiRayShape::Ray, m_end), 0 },
};

hkClass const hkpMultiRayShapeRayClass(
    "hkpMultiRayShapeRay", 0, sizeof(hkpMultiRayShape::Ray), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMultiRayShapeRayClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpMultiRayShape::Ray::staticClass()
{
    return hkpMultiRayShapeRayClass;
}

void cleanupLoadedObjecthkpMultiRayShapeRay(void * object)
{
    static_cast<hkpMultiRayShape::Ray *>(object)->~Ray();
}

hkTypeInfo const hkpMultiRayShapeRayTypeInfo(
    "hkpMultiRayShapeRay", 0, cleanupLoadedObjecthkpMultiRayShapeRay, 0);

hkInternalClassMember const hkpMultiRayShape::Members[] =
{
    { "rays", &hkpMultiRayShapeRayClass, 0, 22, 25, 0, 0, offsetof(hkpMultiRayShape, m_rays), 0 },
    { "rayPenetrationDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpMultiRayShape, m_rayPenetrationDistance), 0 },
};

hkClass const hkpMultiRayShapeClass(
    "hkpMultiRayShape", &hkpShapeClass, sizeof(hkpMultiRayShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMultiRayShape::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpMultiRayShape::staticClass()
{
    return hkpMultiRayShapeClass;
}

void finishLoadedObjecthkpMultiRayShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMultiRayShape(flag);
}

void cleanupLoadedObjecthkpMultiRayShape(void * object)
{
    static_cast<hkpMultiRayShape *>(object)->~hkpMultiRayShape();
}

void const * getVtablehkpMultiRayShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMultiRayShape)];
    } storage;
    new (storage.bytes) hkpMultiRayShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMultiRayShapeTypeInfo(
    "hkpMultiRayShape", finishLoadedObjecthkpMultiRayShape, cleanupLoadedObjecthkpMultiRayShape, getVtablehkpMultiRayShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpMultiRayShape::Members; // "?Members@hkpMultiRayShape@@2QBUhkInternalClassMember@@B"
// const hkpMultiRayShape::`RTTI Complete Object Locator'; // "??_R4hkpMultiRayShape@@6B@"
// hkpMultiRayShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMultiRayShape@@8"
// hkpMultiRayShape::`RTTI Base Class Array'; // "??_R2hkpMultiRayShape@@8"
// hkpMultiRayShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMultiRayShape@@8"
// class hkpMultiRayShape::`RTTI Type Descriptor'; // "??_R0?AVhkpMultiRayShape@@@8"
// class hkClass const hkpMultiRayShapeRayClass; // "?hkpMultiRayShapeRayClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMultiRayShapeRayTypeInfo; // "?hkpMultiRayShapeRayTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpMultiRayShapeClass; // "?hkpMultiRayShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMultiRayShapeTypeInfo; // "?hkpMultiRayShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMultiRayShape::Ray::staticClass(void);
// public: static class hkClass const & hkpMultiRayShape::staticClass(void);
// void cleanupLoadedObjecthkpMultiRayShapeRay(void *);
// void finishLoadedObjecthkpMultiRayShape(void *, int);
// void cleanupLoadedObjecthkpMultiRayShape(void *);
// void const * getVtablehkpMultiRayShape(void);
// public: hkpMultiRayShape::hkpMultiRayShape(class hkFinishLoadedObjectFlag);
// merged_83F73298;
// public: virtual hkpMultiRayShape::~hkpMultiRayShape(void);
// public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::~hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpMultiRayShape::Ray>::~hkArrayBase<struct hkpMultiRayShape::Ray>(void);
// public: void hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpMultiRayShape::Ray>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpMultiRayShape::Ray>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, struct hkTraitBool<0>);

//public: static class hkClass const & hkpMultiRayShape::Ray::staticClass(void)
//{
//    mangled_ppc("?staticClass@Ray@hkpMultiRayShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpMultiRayShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMultiRayShape@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpMultiRayShapeRay(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMultiRayShapeRay@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpMultiRayShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMultiRayShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMultiRayShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMultiRayShape@@YAXPAX@Z");
//};

//void const * getVtablehkpMultiRayShape(void)
//{
//    mangled_ppc("?getVtablehkpMultiRayShape@@YAPBXXZ");
//};

//public: hkpMultiRayShape::hkpMultiRayShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMultiRayShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F73298
//{
//    mangled_ppc("merged_83F73298");
//};

//public: virtual hkpMultiRayShape::~hkpMultiRayShape(void)
//{
//    mangled_ppc("??1hkpMultiRayShape@@UAA@XZ");
//};

//public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@URay@hkpMultiRayShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::~hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpMultiRayShape::Ray>::~hkArrayBase<struct hkpMultiRayShape::Ray>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@URay@hkpMultiRayShape@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpMultiRayShape::Ray>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@URay@hkpMultiRayShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpMultiRayShape::Ray>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@URay@hkpMultiRayShape@@@hkArrayUtil@@SAXPAURay@hkpMultiRayShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

