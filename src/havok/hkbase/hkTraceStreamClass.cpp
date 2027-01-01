/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkTraceStreamClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkTraceStreamTitleClass_Members[] =
{
    { "value", 0, 0, 2, 0, 32, 0, offsetof(hkTraceStream::Title, m_value), 0 },
};

hkClass const hkTraceStreamTitleClass(
    "hkTraceStreamTitle", 0, sizeof(hkTraceStream::Title), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkTraceStreamTitleClass_Members), 1,
    0, 0, 1, 0);

hkClass const & hkTraceStream::Title::staticClass()
{
    return hkTraceStreamTitleClass;
}

void cleanupLoadedObjecthkTraceStreamTitle(void * object)
{
    static_cast<hkTraceStream::Title *>(object)->~Title();
}

hkTypeInfo const hkTraceStreamTitleTypeInfo(
    "hkTraceStreamTitle", 0, cleanupLoadedObjecthkTraceStreamTitle, 0);

static hkInternalClassMember const hkTraceStreamClass_Members[] =
{
    { "stream", &hkOstreamClass, 0, 20, 25, 0, 0, offsetof(hkTraceStream, m_stream), 0 },
    { "counter", 0, 0, 7, 0, 0, 0, offsetof(hkTraceStream, m_counter), 0 },
    { "titles", &hkTraceStreamTitleClass, 0, 22, 25, 0, 0, offsetof(hkTraceStream, m_titles), 0 },
};

hkClass const hkTraceStreamClass(
    "hkTraceStream", &hkReferencedObjectClass, sizeof(hkTraceStream), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkTraceStreamClass_Members), 3,
    0, 0, 1, 0);

hkClass const & hkTraceStream::staticClass()
{
    return hkTraceStreamClass;
}

void finishLoadedObjecthkTraceStream(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkTraceStream(flag);
}

void cleanupLoadedObjecthkTraceStream(void * object)
{
    static_cast<hkTraceStream *>(object)->~hkTraceStream();
}

void const * getVtablehkTraceStream()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkTraceStream)];
    } storage;
    new (storage.bytes) hkTraceStream(flag);
    return storage.vtable;
}

hkTypeInfo const hkTraceStreamTypeInfo(
    "hkTraceStream", finishLoadedObjecthkTraceStream, cleanupLoadedObjecthkTraceStream, getVtablehkTraceStream());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkTraceStream::`RTTI Complete Object Locator'; // "??_R4hkTraceStream@@6B@"
// hkTraceStream::`RTTI Class Hierarchy Descriptor'; // "??_R3hkTraceStream@@8"
// hkTraceStream::`RTTI Base Class Array'; // "??_R2hkTraceStream@@8"
// hkTraceStream::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkTraceStream@@8"
// hkSingleton<class hkTraceStream>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkTraceStream@@@@8"
// hkSingleton<class hkTraceStream>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkTraceStream@@@@8"
// hkSingleton<class hkTraceStream>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkTraceStream@@@@8"
// hkSingleton<class hkTraceStream>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkTraceStream@@@@8"
// class hkTraceStream::`RTTI Type Descriptor'; // "??_R0?AVhkTraceStream@@@8"
// class hkSingleton<class hkTraceStream>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkTraceStream@@@@@8"
// class hkClass const hkTraceStreamTitleClass; // "?hkTraceStreamTitleClass@@3VhkClass@@B"
// class hkTypeInfo const hkTraceStreamTitleTypeInfo; // "?hkTraceStreamTitleTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkTraceStreamClass; // "?hkTraceStreamClass@@3VhkClass@@B"
// class hkTypeInfo const hkTraceStreamTypeInfo; // "?hkTraceStreamTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkTraceStream::Title::staticClass(void);
// public: static class hkClass const & hkTraceStream::staticClass(void);
// void cleanupLoadedObjecthkTraceStreamTitle(void *);
// void finishLoadedObjecthkTraceStream(void *, int);
// void cleanupLoadedObjecthkTraceStream(void *);
// void const * getVtablehkTraceStream(void);
// public: hkTraceStream::hkTraceStream(class hkFinishLoadedObjectFlag);
// merged_83EB4490;
// public: virtual hkTraceStream::~hkTraceStream(void);
// protected: hkSingleton<class hkTraceStream>::hkSingleton<class hkTraceStream>(void);
// public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkTraceStream::Title>::hkArrayBase<struct hkTraceStream::Title>(class hkFinishLoadedObjectFlag);
// public: static void * hkReferencedObject::operator new(unsigned int, void *);
// public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::~hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkTraceStream::Title>::~hkArrayBase<struct hkTraceStream::Title>(void);
// public: void hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkTraceStream::Title>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkTraceStream::Title>::getCapacity(void) const;
// public: void hkArrayBase<struct hkTraceStream::Title>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkTraceStream::Title>(struct hkTraceStream::Title *, int, struct hkTraitBool<0>);

//public: static class hkClass const & hkTraceStream::Title::staticClass(void)
//{
//    mangled_ppc("?staticClass@Title@hkTraceStream@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkTraceStream::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkTraceStream@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkTraceStreamTitle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkTraceStreamTitle@@YAXPAX@Z");
//};

//void finishLoadedObjecthkTraceStream(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkTraceStream@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkTraceStream(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkTraceStream@@YAXPAX@Z");
//};

//void const * getVtablehkTraceStream(void)
//{
//    mangled_ppc("?getVtablehkTraceStream@@YAPBXXZ");
//};

//public: hkTraceStream::hkTraceStream(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkTraceStream@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83EB4490
//{
//    mangled_ppc("merged_83EB4490");
//};

//public: virtual hkTraceStream::~hkTraceStream(void)
//{
//    mangled_ppc("??1hkTraceStream@@UAA@XZ");
//};

//protected: hkSingleton<class hkTraceStream>::hkSingleton<class hkTraceStream>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkTraceStream@@@@IAA@XZ");
//};

//public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UTitle@hkTraceStream@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkTraceStream::Title>::hkArrayBase<struct hkTraceStream::Title>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UTitle@hkTraceStream@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: static void * hkReferencedObject::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkReferencedObject@@SAPAXIPAX@Z");
//};

//public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::~hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UTitle@hkTraceStream@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkTraceStream::Title>::~hkArrayBase<struct hkTraceStream::Title>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UTitle@hkTraceStream@@@@QAA@XZ");
//};

//public: void hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UTitle@hkTraceStream@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkTraceStream::Title>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UTitle@hkTraceStream@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkTraceStream::Title>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UTitle@hkTraceStream@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkTraceStream::Title>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UTitle@hkTraceStream@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkTraceStream::Title>(struct hkTraceStream::Title *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UTitle@hkTraceStream@@@hkArrayUtil@@SAXPAUTitle@hkTraceStream@@HU?$hkTraitBool@$0A@@@@Z");
//};

