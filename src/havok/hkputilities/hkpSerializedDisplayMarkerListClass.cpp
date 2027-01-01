#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkputilities\hkpSerializedDisplayMarkerListClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSerializedDisplayMarkerListClass_Members[] =
{
    { "markers", &hkpSerializedDisplayMarkerClass, 0, 22, 20, 0, 0, offsetof(hkpSerializedDisplayMarkerList, m_markers), 0 }
};

hkClass const hkpSerializedDisplayMarkerListClass(
    "hkpSerializedDisplayMarkerList", &hkReferencedObjectClass, sizeof(hkpSerializedDisplayMarkerList), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedDisplayMarkerListClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpSerializedDisplayMarkerList::staticClass()
{
    return hkpSerializedDisplayMarkerListClass;
}

void finishLoadedObjecthkpSerializedDisplayMarkerList(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSerializedDisplayMarkerList(flag);
}

void cleanupLoadedObjecthkpSerializedDisplayMarkerList(void * object)
{
    static_cast<hkpSerializedDisplayMarkerList *>(object)->~hkpSerializedDisplayMarkerList();
}

void const * getVtablehkpSerializedDisplayMarkerList()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSerializedDisplayMarkerList)];
    } storage;
    new (storage.bytes) hkpSerializedDisplayMarkerList(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSerializedDisplayMarkerListTypeInfo(
    "hkpSerializedDisplayMarkerList", finishLoadedObjecthkpSerializedDisplayMarkerList,
    cleanupLoadedObjecthkpSerializedDisplayMarkerList, getVtablehkpSerializedDisplayMarkerList());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSerializedDisplayMarkerList::`RTTI Complete Object Locator'; // "??_R4hkpSerializedDisplayMarkerList@@6B@"
// hkpSerializedDisplayMarkerList::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSerializedDisplayMarkerList@@8"
// hkpSerializedDisplayMarkerList::`RTTI Base Class Array'; // "??_R2hkpSerializedDisplayMarkerList@@8"
// hkpSerializedDisplayMarkerList::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSerializedDisplayMarkerList@@8"
// class hkpSerializedDisplayMarkerList::`RTTI Type Descriptor'; // "??_R0?AVhkpSerializedDisplayMarkerList@@@8"
// class hkTypeInfo const hkpSerializedDisplayMarkerListTypeInfo; // "?hkpSerializedDisplayMarkerListTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpSerializedDisplayMarkerListClass; // "?hkpSerializedDisplayMarkerListClass@@3VhkClass@@B"

// public: static class hkClass const & hkpSerializedDisplayMarkerList::staticClass(void);
// void finishLoadedObjecthkpSerializedDisplayMarkerList(void *, int);
// void cleanupLoadedObjecthkpSerializedDisplayMarkerList(void *);
// void const * getVtablehkpSerializedDisplayMarkerList(void);
// public: static void * hkpSerializedDisplayMarkerList::operator new(unsigned int, void *);
// public: hkpSerializedDisplayMarkerList::hkpSerializedDisplayMarkerList(class hkFinishLoadedObjectFlag);
// merged_83F14988;
// public: static void hkpSerializedDisplayMarkerList::operator delete(void *);
// public: virtual hkpSerializedDisplayMarkerList::~hkpSerializedDisplayMarkerList(void);
// public: hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpSerializedDisplayMarker *>::hkArrayBase<class hkpSerializedDisplayMarker *>(class hkFinishLoadedObjectFlag);
// public: class hkpSerializedDisplayMarker *& hkArrayBase<class hkpSerializedDisplayMarker *>::operator[](int);
// public: int hkArrayBase<class hkpSerializedDisplayMarker *>::getSize(void) const;
// public: hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::~hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpSerializedDisplayMarker *>::~hkArrayBase<class hkpSerializedDisplayMarker *>(void);
// public: void hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkpSerializedDisplayMarker *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkpSerializedDisplayMarker *>::getCapacity(void) const;
// public: void hkArrayBase<class hkpSerializedDisplayMarker *>::clear(void);
// public: static void hkArrayUtil::destruct<class hkpSerializedDisplayMarker *>(class hkpSerializedDisplayMarker **, int, struct hkTraitBool<1>);

//public: static class hkClass const & hkpSerializedDisplayMarkerList::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSerializedDisplayMarkerList@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSerializedDisplayMarkerList(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSerializedDisplayMarkerList@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSerializedDisplayMarkerList(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSerializedDisplayMarkerList@@YAXPAX@Z");
//};

//void const * getVtablehkpSerializedDisplayMarkerList(void)
//{
//    mangled_ppc("?getVtablehkpSerializedDisplayMarkerList@@YAPBXXZ");
//};

//public: static void * hkpSerializedDisplayMarkerList::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpSerializedDisplayMarkerList@@SAPAXIPAX@Z");
//};

//public: hkpSerializedDisplayMarkerList::hkpSerializedDisplayMarkerList(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSerializedDisplayMarkerList@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F14988
//{
//    mangled_ppc("merged_83F14988");
//};

//public: static void hkpSerializedDisplayMarkerList::operator delete(void *)
//{
//    mangled_ppc("??3hkpSerializedDisplayMarkerList@@SAXPAX@Z");
//};

//public: virtual hkpSerializedDisplayMarkerList::~hkpSerializedDisplayMarkerList(void)
//{
//    mangled_ppc("??1hkpSerializedDisplayMarkerList@@UAA@XZ");
//};

//public: hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpSerializedDisplayMarker@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpSerializedDisplayMarker *>::hkArrayBase<class hkpSerializedDisplayMarker *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: class hkpSerializedDisplayMarker *& hkArrayBase<class hkpSerializedDisplayMarker *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QAAAAPAVhkpSerializedDisplayMarker@@H@Z");
//};

//public: int hkArrayBase<class hkpSerializedDisplayMarker *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QBAHXZ");
//};

//public: hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::~hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkpSerializedDisplayMarker@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpSerializedDisplayMarker *>::~hkArrayBase<class hkpSerializedDisplayMarker *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QAA@XZ");
//};

//public: void hkArray<class hkpSerializedDisplayMarker *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkpSerializedDisplayMarker@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkpSerializedDisplayMarker *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkpSerializedDisplayMarker *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpSerializedDisplayMarker *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkpSerializedDisplayMarker@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkpSerializedDisplayMarker *>(class hkpSerializedDisplayMarker **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkpSerializedDisplayMarker@@@hkArrayUtil@@SAXPAPAVhkpSerializedDisplayMarker@@HU?$hkTraitBool@$00@@@Z");
//};

