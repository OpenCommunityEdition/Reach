/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpShapeInfoClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpShapeInfoClass_Members[] =
{
    { "shape", &hkpShapeClass, 0, 20, 25, 0, 0, offsetof(hkpShapeInfo, m_shape), 0 },
    { "isHierarchicalCompound", 0, 0, 1, 0, 0, 0, offsetof(hkpShapeInfo, m_isHierarchicalCompound), 0 },
    { "hkdShapesCollected", 0, 0, 1, 0, 0, 0, offsetof(hkpShapeInfo, m_hkdShapesCollected), 0 },
    { "childShapeNames", 0, 0, 22, 33, 0, 0, offsetof(hkpShapeInfo, m_childShapeNames), 0 },
    { "childTransforms", 0, 0, 22, 18, 0, 0, offsetof(hkpShapeInfo, m_childTransforms), 0 },
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkpShapeInfo, m_transform), 0 },
};

hkClass const hkpShapeInfoClass(
    "hkpShapeInfo", &hkReferencedObjectClass, sizeof(hkpShapeInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpShapeInfoClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpShapeInfo::staticClass()
{
    return hkpShapeInfoClass;
}

void finishLoadedObjecthkpShapeInfo(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpShapeInfo(flag);
}

void cleanupLoadedObjecthkpShapeInfo(void * object)
{
    static_cast<hkpShapeInfo *>(object)->~hkpShapeInfo();
}

void const * getVtablehkpShapeInfo()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpShapeInfo)];
    } storage;
    new (storage.bytes) hkpShapeInfo(flag);
    return storage.vtable;
}

hkTypeInfo const hkpShapeInfoTypeInfo(
    "hkpShapeInfo", finishLoadedObjecthkpShapeInfo, cleanupLoadedObjecthkpShapeInfo, getVtablehkpShapeInfo());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpShapeInfo::`RTTI Complete Object Locator'; // "??_R4hkpShapeInfo@@6B@"
// hkpShapeInfo::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpShapeInfo@@8"
// hkpShapeInfo::`RTTI Base Class Array'; // "??_R2hkpShapeInfo@@8"
// hkpShapeInfo::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpShapeInfo@@8"
// class hkpShapeInfo::`RTTI Type Descriptor'; // "??_R0?AVhkpShapeInfo@@@8"
// class hkClass const hkpShapeInfoClass; // "?hkpShapeInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpShapeInfoTypeInfo; // "?hkpShapeInfoTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpShapeInfo::staticClass(void);
// void finishLoadedObjecthkpShapeInfo(void *, int);
// void cleanupLoadedObjecthkpShapeInfo(void *);
// void const * getVtablehkpShapeInfo(void);
// public: static void * hkpShapeInfo::operator new(unsigned int, void *);
// public: hkpShapeInfo::hkpShapeInfo(class hkFinishLoadedObjectFlag);
// merged_83F761F8;
// public: static void hkpShapeInfo::operator delete(void *);
// public: virtual hkpShapeInfo::~hkpShapeInfo(void);
// public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkTransform, struct hkContainerHeapAllocator>::hkArray<class hkTransform, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkStringPtr>::hkArrayBase<class hkStringPtr>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkTransform>::hkArrayBase<class hkTransform>(class hkFinishLoadedObjectFlag);
// public: hkRefPtr<class hkpShape const>::hkRefPtr<class hkpShape const>(class hkFinishLoadedObjectFlag);
// public: hkRefPtr<class hkpShape const>::~hkRefPtr<class hkpShape const>(void);
// public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::~hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkStringPtr>::~hkArrayBase<class hkStringPtr>(void);
// public: hkArray<class hkTransform, struct hkContainerHeapAllocator>::~hkArray<class hkTransform, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkTransform>::~hkArrayBase<class hkTransform>(void);
// public: void hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkTransform, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkStringPtr>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkTransform>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkStringPtr>::getCapacity(void) const;
// public: void hkArrayBase<class hkStringPtr>::clear(void);
// public: int hkArrayBase<class hkTransform>::getCapacity(void) const;
// public: void hkArrayBase<class hkTransform>::clear(void);
// public: static void hkArrayUtil::destruct<class hkStringPtr>(class hkStringPtr *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkTransform>(class hkTransform *, int, struct hkTraitBool<1>);
// public: void * hkStringPtr::`scalar deleting destructor'(unsigned int);
// public: static void hkStringPtr::operator delete(void *);

//public: static class hkClass const & hkpShapeInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpShapeInfo@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpShapeInfo(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpShapeInfo@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpShapeInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpShapeInfo@@YAXPAX@Z");
//};

//void const * getVtablehkpShapeInfo(void)
//{
//    mangled_ppc("?getVtablehkpShapeInfo@@YAPBXXZ");
//};

//public: static void * hkpShapeInfo::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpShapeInfo@@SAPAXIPAX@Z");
//};

//public: hkpShapeInfo::hkpShapeInfo(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpShapeInfo@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F761F8
//{
//    mangled_ppc("merged_83F761F8");
//};

//public: static void hkpShapeInfo::operator delete(void *)
//{
//    mangled_ppc("??3hkpShapeInfo@@SAXPAX@Z");
//};

//public: virtual hkpShapeInfo::~hkpShapeInfo(void)
//{
//    mangled_ppc("??1hkpShapeInfo@@UAA@XZ");
//};

//public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@VhkStringPtr@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkTransform, struct hkContainerHeapAllocator>::hkArray<class hkTransform, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@VhkTransform@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkStringPtr>::hkArrayBase<class hkStringPtr>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkStringPtr@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkTransform>::hkArrayBase<class hkTransform>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkTransform@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkRefPtr<class hkpShape const>::hkRefPtr<class hkpShape const>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkRefPtr@$$CBVhkpShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkRefPtr<class hkpShape const>::~hkRefPtr<class hkpShape const>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@$$CBVhkpShape@@@@QAA@XZ");
//};

//public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::~hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkStringPtr@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkStringPtr>::~hkArrayBase<class hkStringPtr>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkStringPtr@@@@QAA@XZ");
//};

//public: hkArray<class hkTransform, struct hkContainerHeapAllocator>::~hkArray<class hkTransform, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkTransform@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkTransform>::~hkArrayBase<class hkTransform>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkTransform@@@@QAA@XZ");
//};

//public: void hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkStringPtr@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkTransform, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkTransform@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkStringPtr>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkStringPtr@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkTransform>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkTransform@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkStringPtr>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkStringPtr@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkStringPtr>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkStringPtr@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkTransform>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkTransform@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkTransform>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkTransform@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkStringPtr>(class hkStringPtr *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkStringPtr@@@hkArrayUtil@@SAXPAVhkStringPtr@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkTransform>(class hkTransform *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@VhkTransform@@@hkArrayUtil@@SAXPAVhkTransform@@HU?$hkTraitBool@$00@@@Z");
//};

//public: void * hkStringPtr::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkStringPtr@@QAAPAXI@Z");
//};

//public: static void hkStringPtr::operator delete(void *)
//{
//    mangled_ppc("??3hkStringPtr@@SAXPAX@Z");
//};

