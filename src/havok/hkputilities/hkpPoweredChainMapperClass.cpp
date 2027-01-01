/* ---------- headers */

#include "havok\hkputilities\hkpPoweredChainMapperClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpPoweredChainMapperTargetClass_Members[] =
{
    { "chain", &hkpPoweredChainDataClass, 0, 20, 25, 0, 0, offsetof(hkpPoweredChainMapper::Target, m_chain), 0 },
    { "infoIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpPoweredChainMapper::Target, m_infoIndex), 0 }
};

hkClass const hkpPoweredChainMapperTargetClass(
    "hkpPoweredChainMapperTarget", 0, sizeof(hkpPoweredChainMapper::Target), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPoweredChainMapperTargetClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpPoweredChainMapper::Target::staticClass()
{
    return hkpPoweredChainMapperTargetClass;
}

void cleanupLoadedObjecthkpPoweredChainMapperTarget(void * object)
{
    static_cast<hkpPoweredChainMapper::Target *>(object)->~Target();
}

hkTypeInfo const hkpPoweredChainMapperTargetTypeInfo("hkpPoweredChainMapperTarget", 0, cleanupLoadedObjecthkpPoweredChainMapperTarget, 0);

static hkInternalClassMember const hkpPoweredChainMapperLinkInfoClass_Members[] =
{
    { "firstTargetIdx", 0, 0, 7, 0, 0, 0, offsetof(hkpPoweredChainMapper::LinkInfo, m_firstTargetIdx), 0 },
    { "numTargets", 0, 0, 7, 0, 0, 0, offsetof(hkpPoweredChainMapper::LinkInfo, m_numTargets), 0 },
    { "limitConstraint", &hkpConstraintInstanceClass, 0, 20, 25, 0, 0, offsetof(hkpPoweredChainMapper::LinkInfo, m_limitConstraint), 0 }
};

hkClass const hkpPoweredChainMapperLinkInfoClass(
    "hkpPoweredChainMapperLinkInfo", 0, sizeof(hkpPoweredChainMapper::LinkInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPoweredChainMapperLinkInfoClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpPoweredChainMapper::LinkInfo::staticClass()
{
    return hkpPoweredChainMapperLinkInfoClass;
}

void cleanupLoadedObjecthkpPoweredChainMapperLinkInfo(void * object)
{
    static_cast<hkpPoweredChainMapper::LinkInfo *>(object)->~LinkInfo();
}

hkTypeInfo const hkpPoweredChainMapperLinkInfoTypeInfo("hkpPoweredChainMapperLinkInfo", 0, cleanupLoadedObjecthkpPoweredChainMapperLinkInfo, 0);

static hkInternalClassMember const hkpPoweredChainMapperClass_Members[] =
{
    { "links", &hkpPoweredChainMapperLinkInfoClass, 0, 22, 25, 0, 0, offsetof(hkpPoweredChainMapper, m_links), 0 },
    { "targets", &hkpPoweredChainMapperTargetClass, 0, 22, 25, 0, 0, offsetof(hkpPoweredChainMapper, m_targets), 0 },
    { "chains", &hkpConstraintChainInstanceClass, 0, 22, 20, 0, 0, offsetof(hkpPoweredChainMapper, m_chains), 0 }
};

hkClass const hkpPoweredChainMapperClass(
    "hkpPoweredChainMapper", &hkReferencedObjectClass, sizeof(hkpPoweredChainMapper), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPoweredChainMapperClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpPoweredChainMapper::staticClass()
{
    return hkpPoweredChainMapperClass;
}

void finishLoadedObjecthkpPoweredChainMapper(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPoweredChainMapper(flag);
}

void cleanupLoadedObjecthkpPoweredChainMapper(void * object)
{
    static_cast<hkpPoweredChainMapper *>(object)->~hkpPoweredChainMapper();
}

void const * getVtablehkpPoweredChainMapper()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPoweredChainMapper)];
    } storage;
    new (storage.bytes) hkpPoweredChainMapper(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPoweredChainMapperTypeInfo("hkpPoweredChainMapper", finishLoadedObjecthkpPoweredChainMapper, cleanupLoadedObjecthkpPoweredChainMapper, getVtablehkpPoweredChainMapper());

/* ---------- reverse engineering */

// const hkpPoweredChainMapper::`RTTI Complete Object Locator'; // "??_R4hkpPoweredChainMapper@@6B@"
// hkpPoweredChainMapper::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPoweredChainMapper@@8"
// hkpPoweredChainMapper::`RTTI Base Class Array'; // "??_R2hkpPoweredChainMapper@@8"
// hkpPoweredChainMapper::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPoweredChainMapper@@8"
// class hkpPoweredChainMapper::`RTTI Type Descriptor'; // "??_R0?AVhkpPoweredChainMapper@@@8"
// class hkTypeInfo const hkpPoweredChainMapperLinkInfoTypeInfo; // "?hkpPoweredChainMapperLinkInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPoweredChainMapperClass; // "?hkpPoweredChainMapperClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPoweredChainMapperTypeInfo; // "?hkpPoweredChainMapperTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPoweredChainMapperLinkInfoClass; // "?hkpPoweredChainMapperLinkInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPoweredChainMapperTargetTypeInfo; // "?hkpPoweredChainMapperTargetTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPoweredChainMapperTargetClass; // "?hkpPoweredChainMapperTargetClass@@3VhkClass@@B"

// public: static class hkClass const & hkpPoweredChainMapper::Target::staticClass(void);
// public: static class hkClass const & hkpPoweredChainMapper::LinkInfo::staticClass(void);
// public: static class hkClass const & hkpPoweredChainMapper::staticClass(void);
// void cleanupLoadedObjecthkpPoweredChainMapperTarget(void *);
// void cleanupLoadedObjecthkpPoweredChainMapperLinkInfo(void *);
// void finishLoadedObjecthkpPoweredChainMapper(void *, int);
// void cleanupLoadedObjecthkpPoweredChainMapper(void *);
// void const * getVtablehkpPoweredChainMapper(void);
// public: static void * hkpPoweredChainMapper::operator new(unsigned int, void *);
// public: hkpPoweredChainMapper::hkpPoweredChainMapper(class hkFinishLoadedObjectFlag);
// merged_83F13E58;
// public: static void hkpPoweredChainMapper::operator delete(void *);
// public: hkArray<struct hkpPoweredChainMapper::LinkInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpPoweredChainMapper::LinkInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpPoweredChainMapper::Target, struct hkContainerHeapAllocator>::hkArray<struct hkpPoweredChainMapper::Target, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpConstraintChainInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintChainInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpPoweredChainMapper::LinkInfo>::hkArrayBase<struct hkpPoweredChainMapper::LinkInfo>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpPoweredChainMapper::Target>::hkArrayBase<struct hkpPoweredChainMapper::Target>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpConstraintChainInstance *>::hkArrayBase<class hkpConstraintChainInstance *>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpPoweredChainMapper::Target::staticClass(void)
//{
//    mangled_ppc("?staticClass@Target@hkpPoweredChainMapper@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPoweredChainMapper::LinkInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@LinkInfo@hkpPoweredChainMapper@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPoweredChainMapper::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPoweredChainMapper@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpPoweredChainMapperTarget(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPoweredChainMapperTarget@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkpPoweredChainMapperLinkInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPoweredChainMapperLinkInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpPoweredChainMapper(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPoweredChainMapper@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPoweredChainMapper(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPoweredChainMapper@@YAXPAX@Z");
//};

//void const * getVtablehkpPoweredChainMapper(void)
//{
//    mangled_ppc("?getVtablehkpPoweredChainMapper@@YAPBXXZ");
//};

//public: static void * hkpPoweredChainMapper::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPoweredChainMapper@@SAPAXIPAX@Z");
//};

//public: hkpPoweredChainMapper::hkpPoweredChainMapper(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPoweredChainMapper@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F13E58
//{
//    mangled_ppc("merged_83F13E58");
//};

//public: static void hkpPoweredChainMapper::operator delete(void *)
//{
//    mangled_ppc("??3hkpPoweredChainMapper@@SAXPAX@Z");
//};

//public: hkArray<struct hkpPoweredChainMapper::LinkInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpPoweredChainMapper::LinkInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@ULinkInfo@hkpPoweredChainMapper@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpPoweredChainMapper::Target, struct hkContainerHeapAllocator>::hkArray<struct hkpPoweredChainMapper::Target, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UTarget@hkpPoweredChainMapper@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpConstraintChainInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintChainInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpConstraintChainInstance@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpPoweredChainMapper::LinkInfo>::hkArrayBase<struct hkpPoweredChainMapper::LinkInfo>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@ULinkInfo@hkpPoweredChainMapper@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpPoweredChainMapper::Target>::hkArrayBase<struct hkpPoweredChainMapper::Target>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UTarget@hkpPoweredChainMapper@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpConstraintChainInstance *>::hkArrayBase<class hkpConstraintChainInstance *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpConstraintChainInstance@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

