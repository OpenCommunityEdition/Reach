/* ---------- headers */

#include "havok\hkputilities\hkpGroupCollisionFilterClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpGroupCollisionFilterClass_Members[] =
{
    { "noGroupCollisionEnabled", 0, 0, 1, 0, 0, 0, offsetof(hkpGroupCollisionFilter, m_noGroupCollisionEnabled), 0 },
    { "collisionGroups", 0, 0, 8, 0, 32, 0, offsetof(hkpGroupCollisionFilter, m_collisionGroups), 0 }
};

hkClass const hkpGroupCollisionFilterClass(
    "hkpGroupCollisionFilter", &hkpCollisionFilterClass, sizeof(hkpGroupCollisionFilter), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGroupCollisionFilterClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpGroupCollisionFilter::staticClass()
{
    return hkpGroupCollisionFilterClass;
}

void finishLoadedObjecthkpGroupCollisionFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpGroupCollisionFilter(flag);
}

void cleanupLoadedObjecthkpGroupCollisionFilter(void * object)
{
    static_cast<hkpGroupCollisionFilter *>(object)->~hkpGroupCollisionFilter();
}

void const * getVtablehkpGroupCollisionFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpGroupCollisionFilter)];
    } storage;
    new (storage.bytes) hkpGroupCollisionFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpGroupCollisionFilterTypeInfo("hkpGroupCollisionFilter", finishLoadedObjecthkpGroupCollisionFilter, cleanupLoadedObjecthkpGroupCollisionFilter, getVtablehkpGroupCollisionFilter());

/* ---------- reverse engineering */

// const hkpGroupCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpGroupCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpGroupCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpGroupCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpGroupCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpGroupCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpGroupCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpGroupCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpGroupCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpGroupCollisionFilter@@6BhkReferencedObject@@@"
// const hkpCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpCollisionFilter@@6BhkReferencedObject@@@"
// const hkpGroupCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpGroupCollisionFilter@@6BhkReferencedObject@@@"
// hkpGroupCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpGroupCollisionFilter@@8"
// hkpGroupCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpGroupCollisionFilter@@8"
// hkpGroupCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpGroupCollisionFilter@@8"
// hkpCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCollisionFilter@@8"
// hkpCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCollisionFilter@@8"
// hkpCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpCollisionFilter@@8"
// hkpCollidableCollidableFilter::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@hkpCollidableCollidableFilter@@8"
// hkpCollidableCollidableFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCollidableCollidableFilter@@8"
// hkpCollidableCollidableFilter::`RTTI Base Class Array'; // "??_R2hkpCollidableCollidableFilter@@8"
// hkpCollidableCollidableFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCollidableCollidableFilter@@8"
// hkpShapeCollectionFilter::`RTTI Base Class Descriptor at (12, -1, 0, 64)'; // "??_R1M@?0A@EA@hkpShapeCollectionFilter@@8"
// hkpShapeCollectionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpShapeCollectionFilter@@8"
// hkpShapeCollectionFilter::`RTTI Base Class Array'; // "??_R2hkpShapeCollectionFilter@@8"
// hkpShapeCollectionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpShapeCollectionFilter@@8"
// hkpRayShapeCollectionFilter::`RTTI Base Class Descriptor at (16, -1, 0, 64)'; // "??_R1BA@?0A@EA@hkpRayShapeCollectionFilter@@8"
// hkpRayShapeCollectionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRayShapeCollectionFilter@@8"
// hkpRayShapeCollectionFilter::`RTTI Base Class Array'; // "??_R2hkpRayShapeCollectionFilter@@8"
// hkpRayShapeCollectionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRayShapeCollectionFilter@@8"
// hkpRayCollidableFilter::`RTTI Base Class Descriptor at (20, -1, 0, 64)'; // "??_R1BE@?0A@EA@hkpRayCollidableFilter@@8"
// hkpRayCollidableFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRayCollidableFilter@@8"
// hkpRayCollidableFilter::`RTTI Base Class Array'; // "??_R2hkpRayCollidableFilter@@8"
// hkpRayCollidableFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRayCollidableFilter@@8"
// const hkpGroupCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpGroupCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpGroupCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpGroupCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpGroupCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpGroupCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpGroupCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpGroupCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpCollisionFilter@@6BhkReferencedObject@@@"
// const hkpCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpCollidableCollidableFilter::`RTTI Complete Object Locator'; // "??_R4hkpCollidableCollidableFilter@@6B@"
// const hkpShapeCollectionFilter::`RTTI Complete Object Locator'; // "??_R4hkpShapeCollectionFilter@@6B@"
// const hkpRayShapeCollectionFilter::`RTTI Complete Object Locator'; // "??_R4hkpRayShapeCollectionFilter@@6B@"
// const hkpRayCollidableFilter::`RTTI Complete Object Locator'; // "??_R4hkpRayCollidableFilter@@6B@"
// class hkpGroupCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpGroupCollisionFilter@@@8"
// class hkpCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpCollisionFilter@@@8"
// class hkpCollidableCollidableFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpCollidableCollidableFilter@@@8"
// class hkpShapeCollectionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpShapeCollectionFilter@@@8"
// class hkpRayShapeCollectionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpRayShapeCollectionFilter@@@8"
// class hkpRayCollidableFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpRayCollidableFilter@@@8"
// class hkTypeInfo const hkpGroupCollisionFilterTypeInfo; // "?hkpGroupCollisionFilterTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpGroupCollisionFilterClass; // "?hkpGroupCollisionFilterClass@@3VhkClass@@B"

// public: static class hkClass const & hkpGroupCollisionFilter::staticClass(void);
// void finishLoadedObjecthkpGroupCollisionFilter(void *, int);
// void cleanupLoadedObjecthkpGroupCollisionFilter(void *);
// void const * getVtablehkpGroupCollisionFilter(void);
// public: hkpGroupCollisionFilter::hkpGroupCollisionFilter(class hkFinishLoadedObjectFlag);
// merged_83F16918;
// public: virtual hkpGroupCollisionFilter::~hkpGroupCollisionFilter(void);
// [thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpGroupCollisionFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpGroupCollisionFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpGroupCollisionFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpGroupCollisionFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpGroupCollisionFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpGroupCollisionFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpGroupCollisionFilter(void)
//{
//    mangled_ppc("?getVtablehkpGroupCollisionFilter@@YAPBXXZ");
//};

//public: hkpGroupCollisionFilter::hkpGroupCollisionFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpGroupCollisionFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F16918
//{
//    mangled_ppc("merged_83F16918");
//};

//public: virtual hkpGroupCollisionFilter::~hkpGroupCollisionFilter(void)
//{
//    mangled_ppc("??1hkpGroupCollisionFilter@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpGroupCollisionFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpGroupCollisionFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpGroupCollisionFilter@@WBA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpGroupCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpGroupCollisionFilter@@WBE@AAPAXI@Z");
//};

