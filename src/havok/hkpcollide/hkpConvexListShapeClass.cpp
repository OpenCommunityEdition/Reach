#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpcollide\hkpConvexListShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpConvexListShape::Members[] =
{
    { "minDistanceToUseConvexHullForGetClosestPoints", 0, 0, 11, 0, 0, 0, offsetof(hkpConvexListShape, m_minDistanceToUseConvexHullForGetClosestPoints), 0 },
    { "aabbHalfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexListShape, m_aabbHalfExtents), 0 },
    { "aabbCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexListShape, m_aabbCenter), 0 },
    { "useCachedAabb", 0, 0, 1, 0, 0, 0, offsetof(hkpConvexListShape, m_useCachedAabb), 0 },
    { "childShapes", &hkpConvexShapeClass, 0, 22, 20, 0, 0, offsetof(hkpConvexListShape, m_childShapes), 0 },
};

hkClass const hkpConvexListShapeClass(
    "hkpConvexListShape", &hkpConvexShapeClass, sizeof(hkpConvexListShape), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexListShape::Members), 5,
    0, 0, 0, 0);

hkClass const & hkpConvexListShape::staticClass()
{
    return hkpConvexListShapeClass;
}

void finishLoadedObjecthkpConvexListShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexListShape(flag);
}

void cleanupLoadedObjecthkpConvexListShape(void * object)
{
    static_cast<hkpConvexListShape *>(object)->~hkpConvexListShape();
}

void const * getVtablehkpConvexListShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConvexListShape)];
    } storage;
    new (storage.bytes) hkpConvexListShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexListShapeTypeInfo(
    "hkpConvexListShape", finishLoadedObjecthkpConvexListShape, cleanupLoadedObjecthkpConvexListShape, getVtablehkpConvexListShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConvexListShape::Members; // "?Members@hkpConvexListShape@@2QBUhkInternalClassMember@@B"
// const hkpConvexListShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpConvexListShape@@6BhkpShapeContainer@@@"
// const hkpConvexListShape::`vftable'{for `hkpConvexShape'}; // "??_7hkpConvexListShape@@6BhkpConvexShape@@@"
// const hkpConvexListShape::`RTTI Complete Object Locator'{for `hkpConvexShape'}; // "??_R4hkpConvexListShape@@6BhkpConvexShape@@@"
// hkpConvexListShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexListShape@@8"
// hkpConvexListShape::`RTTI Base Class Array'; // "??_R2hkpConvexListShape@@8"
// hkpConvexListShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexListShape@@8"
// hkpShapeContainer::`RTTI Base Class Descriptor at (20, -1, 0, 64)'; // "??_R1BE@?0A@EA@hkpShapeContainer@@8"
// const hkpConvexListShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpConvexListShape@@6BhkpShapeContainer@@@"
// class hkpConvexListShape::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexListShape@@@8"
// class hkClass const hkpConvexListShapeClass; // "?hkpConvexListShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexListShapeTypeInfo; // "?hkpConvexListShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexListShape::staticClass(void);
// void finishLoadedObjecthkpConvexListShape(void *, int);
// void cleanupLoadedObjecthkpConvexListShape(void *);
// void const * getVtablehkpConvexListShape(void);
// public: hkpConvexListShape::hkpConvexListShape(class hkFinishLoadedObjectFlag);
// merged_83F787C8;
// public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpConvexShape const *>::hkArrayBase<class hkpConvexShape const *>(class hkFinishLoadedObjectFlag);
// [thunk]: public: virtual void * hkpConvexListShape::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpConvexListShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexListShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConvexListShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexListShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexListShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexListShape@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexListShape(void)
//{
//    mangled_ppc("?getVtablehkpConvexListShape@@YAPBXXZ");
//};

//public: hkpConvexListShape::hkpConvexListShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConvexListShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F787C8
//{
//    mangled_ppc("merged_83F787C8");
//};

//public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpConvexShape const *>::hkArrayBase<class hkpConvexShape const *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PBVhkpConvexShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//[thunk]: public: virtual void * hkpConvexListShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexListShape@@WBE@AAPAXI@Z");
//};

