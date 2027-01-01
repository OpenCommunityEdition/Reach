/* ---------- headers */

#include "havok\hkpcollide\hkpCollisionFilterListClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpCollisionFilterList::Members[] =
{
    { "collisionFilters", &hkpCollisionFilterClass, 0, 22, 20, 0, 0, offsetof(hkpCollisionFilterList, m_collisionFilters), 0 }
};

hkClass const hkpCollisionFilterListClass(
    "hkpCollisionFilterList", &hkpCollisionFilterClass, sizeof(hkpCollisionFilterList), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCollisionFilterList::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpCollisionFilterList::staticClass()
{
    return hkpCollisionFilterListClass;
}

void finishLoadedObjecthkpCollisionFilterList(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCollisionFilterList(flag);
}

void cleanupLoadedObjecthkpCollisionFilterList(void * object)
{
    static_cast<hkpCollisionFilterList *>(object)->~hkpCollisionFilterList();
}

void const * getVtablehkpCollisionFilterList()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCollisionFilterList)];
    } storage;
    new (storage.bytes) hkpCollisionFilterList(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCollisionFilterListTypeInfo("hkpCollisionFilterList", finishLoadedObjecthkpCollisionFilterList, cleanupLoadedObjecthkpCollisionFilterList, getVtablehkpCollisionFilterList());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpCollisionFilterList::Members; // "?Members@hkpCollisionFilterList@@2QBUhkInternalClassMember@@B"
// const hkpCollisionFilterList::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpCollisionFilterList@@6BhkpRayCollidableFilter@@@"
// const hkpCollisionFilterList::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpCollisionFilterList@@6BhkpRayShapeCollectionFilter@@@"
// const hkpCollisionFilterList::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpCollisionFilterList@@6BhkpShapeCollectionFilter@@@"
// const hkpCollisionFilterList::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpCollisionFilterList@@6BhkpCollidableCollidableFilter@@@"
// const hkpCollisionFilterList::`vftable'{for `hkReferencedObject'}; // "??_7hkpCollisionFilterList@@6BhkReferencedObject@@@"
// const hkpCollisionFilterList::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpCollisionFilterList@@6BhkReferencedObject@@@"
// hkpCollisionFilterList::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCollisionFilterList@@8"
// hkpCollisionFilterList::`RTTI Base Class Array'; // "??_R2hkpCollisionFilterList@@8"
// hkpCollisionFilterList::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCollisionFilterList@@8"
// const hkpCollisionFilterList::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpCollisionFilterList@@6BhkpCollidableCollidableFilter@@@"
// const hkpCollisionFilterList::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpCollisionFilterList@@6BhkpShapeCollectionFilter@@@"
// const hkpCollisionFilterList::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpCollisionFilterList@@6BhkpRayShapeCollectionFilter@@@"
// const hkpCollisionFilterList::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpCollisionFilterList@@6BhkpRayCollidableFilter@@@"
// class hkpCollisionFilterList::`RTTI Type Descriptor'; // "??_R0?AVhkpCollisionFilterList@@@8"
// class hkClass const hkpCollisionFilterListClass; // "?hkpCollisionFilterListClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCollisionFilterListTypeInfo; // "?hkpCollisionFilterListTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCollisionFilterList::staticClass(void);
// void finishLoadedObjecthkpCollisionFilterList(void *, int);
// void cleanupLoadedObjecthkpCollisionFilterList(void *);
// void const * getVtablehkpCollisionFilterList(void);
// public: hkpCollisionFilterList::hkpCollisionFilterList(class hkFinishLoadedObjectFlag);
// merged_83F78D20;
// public: hkArray<class hkpCollisionFilter const *, struct hkContainerHeapAllocator>::hkArray<class hkpCollisionFilter const *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpCollisionFilter const *>::hkArrayBase<class hkpCollisionFilter const *>(class hkFinishLoadedObjectFlag);
// [thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpCollisionFilterList::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCollisionFilterList@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCollisionFilterList(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCollisionFilterList@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCollisionFilterList(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCollisionFilterList@@YAXPAX@Z");
//};

//void const * getVtablehkpCollisionFilterList(void)
//{
//    mangled_ppc("?getVtablehkpCollisionFilterList@@YAPBXXZ");
//};

//public: hkpCollisionFilterList::hkpCollisionFilterList(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCollisionFilterList@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F78D20
//{
//    mangled_ppc("merged_83F78D20");
//};

//public: hkArray<class hkpCollisionFilter const *, struct hkContainerHeapAllocator>::hkArray<class hkpCollisionFilter const *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PBVhkpCollisionFilter@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpCollisionFilter const *>::hkArrayBase<class hkpCollisionFilter const *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PBVhkpCollisionFilter@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//[thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpCollisionFilterList@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpCollisionFilterList@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpCollisionFilterList@@WBA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpCollisionFilterList::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpCollisionFilterList@@WBE@AAPAXI@Z");
//};

