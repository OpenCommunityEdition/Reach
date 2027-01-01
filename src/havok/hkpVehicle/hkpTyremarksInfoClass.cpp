/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpTyremarksInfoClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpTyremarkPointClass_Members[] =
{
    { "pointLeft", 0, 0, 12, 0, 0, 0, offsetof(hkpTyremarkPoint, m_pointLeft), 0 },
    { "pointRight", 0, 0, 12, 0, 0, 0, offsetof(hkpTyremarkPoint, m_pointRight), 0 },
};

hkClass const hkpTyremarkPointClass(
    "hkpTyremarkPoint", 0, sizeof(hkpTyremarkPoint), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTyremarkPointClass_Members), 2, 0, 0, 0, 0);

hkClass const & hkpTyremarkPoint::staticClass()
{
    return hkpTyremarkPointClass;
}

void finishLoadedObjecthkpTyremarkPoint(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTyremarkPoint(flag);
}

void cleanupLoadedObjecthkpTyremarkPoint(void * object)
{
    static_cast<hkpTyremarkPoint *>(object)->~hkpTyremarkPoint();
}

hkTypeInfo const hkpTyremarkPointTypeInfo("hkpTyremarkPoint", finishLoadedObjecthkpTyremarkPoint, cleanupLoadedObjecthkpTyremarkPoint, 0);

static hkInternalClassMember hkpTyremarksWheelClass_Members[] =
{
    { "currentPosition", 0, 0, 7, 0, 0, 0, offsetof(hkpTyremarksWheel, m_currentPosition), 0 },
    { "numPoints", 0, 0, 7, 0, 0, 0, offsetof(hkpTyremarksWheel, m_numPoints), 0 },
    { "tyremarkPoints", &hkpTyremarkPointClass, 0, 22, 25, 0, 0, offsetof(hkpTyremarksWheel, m_tyremarkPoints), 0 },
};

hkClass const hkpTyremarksWheelClass(
    "hkpTyremarksWheel", &hkReferencedObjectClass, sizeof(hkpTyremarksWheel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTyremarksWheelClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpTyremarksWheel::staticClass()
{
    return hkpTyremarksWheelClass;
}

void finishLoadedObjecthkpTyremarksWheel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTyremarksWheel(flag);
}

void cleanupLoadedObjecthkpTyremarksWheel(void * object)
{
    static_cast<hkpTyremarksWheel *>(object)->~hkpTyremarksWheel();
}

void const * getVtablehkpTyremarksWheel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpTyremarksWheel)];
    } storage;
    new (storage.bytes) hkpTyremarksWheel(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTyremarksWheelTypeInfo("hkpTyremarksWheel", finishLoadedObjecthkpTyremarksWheel, cleanupLoadedObjecthkpTyremarksWheel, getVtablehkpTyremarksWheel());

static hkInternalClassMember hkpTyremarksInfoClass_Members[] =
{
    { "minTyremarkEnergy", 0, 0, 11, 0, 0, 0, offsetof(hkpTyremarksInfo, m_minTyremarkEnergy), 0 },
    { "maxTyremarkEnergy", 0, 0, 11, 0, 0, 0, offsetof(hkpTyremarksInfo, m_maxTyremarkEnergy), 0 },
    { "tyremarksWheel", &hkpTyremarksWheelClass, 0, 22, 20, 0, 0, offsetof(hkpTyremarksInfo, m_tyremarksWheel), 0 },
};

hkClass const hkpTyremarksInfoClass(
    "hkpTyremarksInfo", &hkReferencedObjectClass, sizeof(hkpTyremarksInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTyremarksInfoClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpTyremarksInfo::staticClass()
{
    return hkpTyremarksInfoClass;
}

void finishLoadedObjecthkpTyremarksInfo(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTyremarksInfo(flag);
}

void cleanupLoadedObjecthkpTyremarksInfo(void * object)
{
    static_cast<hkpTyremarksInfo *>(object)->~hkpTyremarksInfo();
}

void const * getVtablehkpTyremarksInfo()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpTyremarksInfo)];
    } storage;
    new (storage.bytes) hkpTyremarksInfo(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTyremarksInfoTypeInfo("hkpTyremarksInfo", finishLoadedObjecthkpTyremarksInfo, cleanupLoadedObjecthkpTyremarksInfo, getVtablehkpTyremarksInfo());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpTyremarksWheel::`RTTI Complete Object Locator'; // "??_R4hkpTyremarksWheel@@6B@"
// hkpTyremarksWheel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpTyremarksWheel@@8"
// hkpTyremarksWheel::`RTTI Base Class Array'; // "??_R2hkpTyremarksWheel@@8"
// hkpTyremarksWheel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpTyremarksWheel@@8"
// const hkpTyremarksInfo::`RTTI Complete Object Locator'; // "??_R4hkpTyremarksInfo@@6B@"
// hkpTyremarksInfo::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpTyremarksInfo@@8"
// hkpTyremarksInfo::`RTTI Base Class Array'; // "??_R2hkpTyremarksInfo@@8"
// hkpTyremarksInfo::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpTyremarksInfo@@8"
// class hkpTyremarksWheel::`RTTI Type Descriptor'; // "??_R0?AVhkpTyremarksWheel@@@8"
// class hkpTyremarksInfo::`RTTI Type Descriptor'; // "??_R0?AVhkpTyremarksInfo@@@8"
// class hkClass const hkpTyremarkPointClass; // "?hkpTyremarkPointClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTyremarkPointTypeInfo; // "?hkpTyremarkPointTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpTyremarksWheelClass; // "?hkpTyremarksWheelClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTyremarksWheelTypeInfo; // "?hkpTyremarksWheelTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpTyremarksInfoClass; // "?hkpTyremarksInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTyremarksInfoTypeInfo; // "?hkpTyremarksInfoTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpTyremarkPoint::staticClass(void);
// public: static class hkClass const & hkpTyremarksWheel::staticClass(void);
// public: static class hkClass const & hkpTyremarksInfo::staticClass(void);
// void finishLoadedObjecthkpTyremarkPoint(void *, int);
// void cleanupLoadedObjecthkpTyremarkPoint(void *);
// void finishLoadedObjecthkpTyremarksWheel(void *, int);
// void cleanupLoadedObjecthkpTyremarksWheel(void *);
// void const * getVtablehkpTyremarksWheel(void);
// void finishLoadedObjecthkpTyremarksInfo(void *, int);
// void cleanupLoadedObjecthkpTyremarksInfo(void *);
// void const * getVtablehkpTyremarksInfo(void);
// public: static void * hkpTyremarkPoint::operator new(unsigned int, void *);
// public: hkpTyremarkPoint::hkpTyremarkPoint(class hkFinishLoadedObjectFlag);
// public: static void * hkpTyremarksWheel::operator new(unsigned int, void *);
// public: hkpTyremarksWheel::hkpTyremarksWheel(class hkFinishLoadedObjectFlag);
// merged_8482FA08;
// public: static void hkpTyremarksWheel::operator delete(void *);
// public: virtual hkpTyremarksWheel::~hkpTyremarksWheel(void);
// public: hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpTyremarkPoint>::hkArrayBase<struct hkpTyremarkPoint>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::~hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpTyremarkPoint>::~hkArrayBase<struct hkpTyremarkPoint>(void);
// public: void hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpTyremarkPoint>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpTyremarkPoint>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpTyremarkPoint>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpTyremarkPoint>(struct hkpTyremarkPoint *, int, struct hkTraitBool<0>);
// public: static void * hkpTyremarksInfo::operator new(unsigned int, void *);
// public: hkpTyremarksInfo::hkpTyremarksInfo(class hkFinishLoadedObjectFlag);
// merged_8482FEC8;
// public: static void hkpTyremarksInfo::operator delete(void *);
// public: hkArray<class hkpTyremarksWheel *, struct hkContainerHeapAllocator>::hkArray<class hkpTyremarksWheel *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpTyremarksWheel *>::hkArrayBase<class hkpTyremarksWheel *>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpTyremarkPoint::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTyremarkPoint@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpTyremarksWheel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTyremarksWheel@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpTyremarksInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTyremarksInfo@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpTyremarkPoint(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTyremarkPoint@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTyremarkPoint(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTyremarkPoint@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpTyremarksWheel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTyremarksWheel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTyremarksWheel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTyremarksWheel@@YAXPAX@Z");
//};

//void const * getVtablehkpTyremarksWheel(void)
//{
//    mangled_ppc("?getVtablehkpTyremarksWheel@@YAPBXXZ");
//};

//void finishLoadedObjecthkpTyremarksInfo(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTyremarksInfo@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTyremarksInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTyremarksInfo@@YAXPAX@Z");
//};

//void const * getVtablehkpTyremarksInfo(void)
//{
//    mangled_ppc("?getVtablehkpTyremarksInfo@@YAPBXXZ");
//};

//public: static void * hkpTyremarkPoint::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpTyremarkPoint@@SAPAXIPAX@Z");
//};

//public: hkpTyremarkPoint::hkpTyremarkPoint(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTyremarkPoint@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: static void * hkpTyremarksWheel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpTyremarksWheel@@SAPAXIPAX@Z");
//};

//public: hkpTyremarksWheel::hkpTyremarksWheel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTyremarksWheel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482FA08
//{
//    mangled_ppc("merged_8482FA08");
//};

//public: static void hkpTyremarksWheel::operator delete(void *)
//{
//    mangled_ppc("??3hkpTyremarksWheel@@SAXPAX@Z");
//};

//public: virtual hkpTyremarksWheel::~hkpTyremarksWheel(void)
//{
//    mangled_ppc("??1hkpTyremarksWheel@@UAA@XZ");
//};

//public: hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UhkpTyremarkPoint@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpTyremarkPoint>::hkArrayBase<struct hkpTyremarkPoint>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkpTyremarkPoint@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::~hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkpTyremarkPoint@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpTyremarkPoint>::~hkArrayBase<struct hkpTyremarkPoint>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkpTyremarkPoint@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpTyremarkPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkpTyremarkPoint@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpTyremarkPoint>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkpTyremarkPoint@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpTyremarkPoint>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkpTyremarkPoint@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpTyremarkPoint>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkpTyremarkPoint@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpTyremarkPoint>(struct hkpTyremarkPoint *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkpTyremarkPoint@@@hkArrayUtil@@SAXPAUhkpTyremarkPoint@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void * hkpTyremarksInfo::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpTyremarksInfo@@SAPAXIPAX@Z");
//};

//public: hkpTyremarksInfo::hkpTyremarksInfo(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTyremarksInfo@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482FEC8
//{
//    mangled_ppc("merged_8482FEC8");
//};

//public: static void hkpTyremarksInfo::operator delete(void *)
//{
//    mangled_ppc("??3hkpTyremarksInfo@@SAXPAX@Z");
//};

//public: hkArray<class hkpTyremarksWheel *, struct hkContainerHeapAllocator>::hkArray<class hkpTyremarksWheel *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpTyremarksWheel@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpTyremarksWheel *>::hkArrayBase<class hkpTyremarksWheel *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpTyremarksWheel@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

