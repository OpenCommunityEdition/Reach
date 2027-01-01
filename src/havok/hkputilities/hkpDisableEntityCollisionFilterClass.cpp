/* ---------- headers */

#include "havok\hkputilities\hkpDisableEntityCollisionFilterClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpDisableEntityCollisionFilterClass_Members[] =
{
    { "disabledEntities", &hkpEntityClass, 0, 22, 20, 0, 0, offsetof(hkpDisableEntityCollisionFilter, m_disabledEntities), 0 }
};

hkClass const hkpDisableEntityCollisionFilterClass(
    "hkpDisableEntityCollisionFilter", &hkpCollisionFilterClass, sizeof(hkpDisableEntityCollisionFilter), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDisableEntityCollisionFilterClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpDisableEntityCollisionFilter::staticClass()
{
    return hkpDisableEntityCollisionFilterClass;
}

void finishLoadedObjecthkpDisableEntityCollisionFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDisableEntityCollisionFilter(flag);
}

void cleanupLoadedObjecthkpDisableEntityCollisionFilter(void * object)
{
    static_cast<hkpDisableEntityCollisionFilter *>(object)->~hkpDisableEntityCollisionFilter();
}

void const * getVtablehkpDisableEntityCollisionFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDisableEntityCollisionFilter)];
    } storage;
    new (storage.bytes) hkpDisableEntityCollisionFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDisableEntityCollisionFilterTypeInfo("hkpDisableEntityCollisionFilter", finishLoadedObjecthkpDisableEntityCollisionFilter, cleanupLoadedObjecthkpDisableEntityCollisionFilter, getVtablehkpDisableEntityCollisionFilter());

/* ---------- reverse engineering */

// const hkpDisableEntityCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpDisableEntityCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpDisableEntityCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpDisableEntityCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpDisableEntityCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpDisableEntityCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpDisableEntityCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpDisableEntityCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpDisableEntityCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpDisableEntityCollisionFilter@@6BhkReferencedObject@@@"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpDisableEntityCollisionFilter@@6BhkReferencedObject@@@"
// hkpDisableEntityCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDisableEntityCollisionFilter@@8"
// hkpDisableEntityCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpDisableEntityCollisionFilter@@8"
// hkpDisableEntityCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDisableEntityCollisionFilter@@8"
// hkpEntityListener::`RTTI Base Class Descriptor at (48, -1, 0, 77)'; // "??_R1DA@?0A@EN@hkpEntityListener@@8"
// hkpEntityListener::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpEntityListener@@8"
// hkpEntityListener::`RTTI Base Class Array'; // "??_R2hkpEntityListener@@8"
// hkpEntityListener::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpEntityListener@@8"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpDisableEntityCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpDisableEntityCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpDisableEntityCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpDisableEntityCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpDisableEntityCollisionFilter::`RTTI Complete Object Locator'; // "??_R4hkpDisableEntityCollisionFilter@@6B@"
// const hkpEntityListener::`RTTI Complete Object Locator'; // "??_R4hkpEntityListener@@6B@"
// class hkpDisableEntityCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpDisableEntityCollisionFilter@@@8"
// class hkpEntityListener::`RTTI Type Descriptor'; // "??_R0?AVhkpEntityListener@@@8"
// class hkTypeInfo const hkpDisableEntityCollisionFilterTypeInfo; // "?hkpDisableEntityCollisionFilterTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpDisableEntityCollisionFilterClass; // "?hkpDisableEntityCollisionFilterClass@@3VhkClass@@B"

// public: static class hkClass const & hkpDisableEntityCollisionFilter::staticClass(void);
// void finishLoadedObjecthkpDisableEntityCollisionFilter(void *, int);
// void cleanupLoadedObjecthkpDisableEntityCollisionFilter(void *);
// void const * getVtablehkpDisableEntityCollisionFilter(void);
// public: hkpDisableEntityCollisionFilter::hkpDisableEntityCollisionFilter(class hkFinishLoadedObjectFlag);
// public: virtual void hkpEntityListener::entityAddedCallback(class hkpEntity *);
// public: virtual void hkpEntityListener::entityShapeSetCallback(class hkpEntity *);
// public: class hkpWorld * hkpWorldObject::getWorld(void) const;
// public: virtual void hkpEntityListener::entitySetMotionTypeCallback(class hkpEntity *);
// merged_83F17EC8;
// public: hkpEntityListener::hkpEntityListener(void);
// public: virtual void hkpEntityListener::entityRemovedCallback(class hkpEntity *);
// public: virtual void hkpEntityListener::entityDeletedCallback(class hkpEntity *);
// merged_83F17F50;
// public: virtual hkpEntityListener::~hkpEntityListener(void);
// public: hkArray<class hkpEntity *, struct hkContainerHeapAllocator>::hkArray<class hkpEntity *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpEntity *>::hkArrayBase<class hkpEntity *>(class hkFinishLoadedObjectFlag);
// [thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpDisableEntityCollisionFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpDisableEntityCollisionFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpDisableEntityCollisionFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDisableEntityCollisionFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDisableEntityCollisionFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDisableEntityCollisionFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpDisableEntityCollisionFilter(void)
//{
//    mangled_ppc("?getVtablehkpDisableEntityCollisionFilter@@YAPBXXZ");
//};

//public: hkpDisableEntityCollisionFilter::hkpDisableEntityCollisionFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpDisableEntityCollisionFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual void hkpEntityListener::entityAddedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityAddedCallback@hkpEntityListener@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpEntityListener::entityShapeSetCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityShapeSetCallback@hkpEntityListener@@UAAXPAVhkpEntity@@@Z");
//};

//public: class hkpWorld * hkpWorldObject::getWorld(void) const
//{
//    mangled_ppc("?getWorld@hkpWorldObject@@QBAPAVhkpWorld@@XZ");
//};

//public: virtual void hkpEntityListener::entitySetMotionTypeCallback(class hkpEntity *)
//{
//    mangled_ppc("?entitySetMotionTypeCallback@hkpEntityListener@@UAAXPAVhkpEntity@@@Z");
//};

//merged_83F17EC8
//{
//    mangled_ppc("merged_83F17EC8");
//};

//public: hkpEntityListener::hkpEntityListener(void)
//{
//    mangled_ppc("??0hkpEntityListener@@QAA@XZ");
//};

//public: virtual void hkpEntityListener::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpEntityListener@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpEntityListener::entityDeletedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityDeletedCallback@hkpEntityListener@@UAAXPAVhkpEntity@@@Z");
//};

//merged_83F17F50
//{
//    mangled_ppc("merged_83F17F50");
//};

//public: virtual hkpEntityListener::~hkpEntityListener(void)
//{
//    mangled_ppc("??1hkpEntityListener@@UAA@XZ");
//};

//public: hkArray<class hkpEntity *, struct hkContainerHeapAllocator>::hkArray<class hkpEntity *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpEntity *>::hkArrayBase<class hkpEntity *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpEntity@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//[thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpDisableEntityCollisionFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpDisableEntityCollisionFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpDisableEntityCollisionFilter@@WBA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpDisableEntityCollisionFilter@@WDA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpDisableEntityCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpDisableEntityCollisionFilter@@WBE@AAPAXI@Z");
//};

