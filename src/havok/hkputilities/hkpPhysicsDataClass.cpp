/* ---------- headers */

#include "havok\hkputilities\hkpPhysicsDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpPhysicsData::Members[] =
{
    { "worldCinfo", &hkpWorldCinfoClass, 0, 20, 25, 0, 0, offsetof(hkpPhysicsData, m_worldCinfo), 0 },
    { "systems", &hkpPhysicsSystemClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsData, m_systems), 0 }
};

hkClass const hkpPhysicsDataClass(
    "hkpPhysicsData", &hkReferencedObjectClass, sizeof(hkpPhysicsData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPhysicsData::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpPhysicsData::staticClass()
{
    return hkpPhysicsDataClass;
}

void finishLoadedObjecthkpPhysicsData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPhysicsData(flag);
}

void cleanupLoadedObjecthkpPhysicsData(void * object)
{
    static_cast<hkpPhysicsData *>(object)->~hkpPhysicsData();
}

void const * getVtablehkpPhysicsData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPhysicsData)];
    } storage;
    new (storage.bytes) hkpPhysicsData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPhysicsDataTypeInfo("hkpPhysicsData", finishLoadedObjecthkpPhysicsData, cleanupLoadedObjecthkpPhysicsData, getVtablehkpPhysicsData());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpPhysicsData::Members; // "?Members@hkpPhysicsData@@2QBUhkInternalClassMember@@B"
// const hkpPhysicsData::`RTTI Complete Object Locator'; // "??_R4hkpPhysicsData@@6B@"
// hkpPhysicsData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhysicsData@@8"
// hkpPhysicsData::`RTTI Base Class Array'; // "??_R2hkpPhysicsData@@8"
// hkpPhysicsData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhysicsData@@8"
// class hkpPhysicsData::`RTTI Type Descriptor'; // "??_R0?AVhkpPhysicsData@@@8"
// class hkTypeInfo const hkpPhysicsDataTypeInfo; // "?hkpPhysicsDataTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPhysicsDataClass; // "?hkpPhysicsDataClass@@3VhkClass@@B"

// public: static class hkClass const & hkpPhysicsData::staticClass(void);
// void finishLoadedObjecthkpPhysicsData(void *, int);
// void cleanupLoadedObjecthkpPhysicsData(void *);
// void const * getVtablehkpPhysicsData(void);
// public: static void * hkpPhysicsData::operator new(unsigned int, void *);
// public: hkpPhysicsData::hkpPhysicsData(class hkFinishLoadedObjectFlag);
// merged_83F15E00;
// public: static void hkpPhysicsData::operator delete(void *);
// public: hkArray<class hkpPhysicsSystem *, struct hkContainerHeapAllocator>::hkArray<class hkpPhysicsSystem *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpPhysicsSystem *>::hkArrayBase<class hkpPhysicsSystem *>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpPhysicsData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPhysicsData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPhysicsData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPhysicsData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPhysicsData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPhysicsData@@YAXPAX@Z");
//};

//void const * getVtablehkpPhysicsData(void)
//{
//    mangled_ppc("?getVtablehkpPhysicsData@@YAPBXXZ");
//};

//public: static void * hkpPhysicsData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPhysicsData@@SAPAXIPAX@Z");
//};

//public: hkpPhysicsData::hkpPhysicsData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPhysicsData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F15E00
//{
//    mangled_ppc("merged_83F15E00");
//};

//public: static void hkpPhysicsData::operator delete(void *)
//{
//    mangled_ppc("??3hkpPhysicsData@@SAXPAX@Z");
//};

//public: hkArray<class hkpPhysicsSystem *, struct hkContainerHeapAllocator>::hkArray<class hkpPhysicsSystem *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpPhysicsSystem@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpPhysicsSystem *>::hkArrayBase<class hkpPhysicsSystem *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpPhysicsSystem@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

