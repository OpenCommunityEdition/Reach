/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleDefaultSuspensionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_Members[] =
{
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_strength), 0 },
    { "dampingCompression", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_dampingCompression), 0 },
    { "dampingRelaxation", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_dampingRelaxation), 0 },
};

hkClass const hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass(
    "hkpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, sizeof(hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters::staticClass()
{
    return hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
}

void cleanupLoadedObjecthkpVehicleDefaultSuspensionWheelSpringSuspensionParameters(void * object)
{
    static_cast<hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters *>(object)->~WheelSpringSuspensionParameters();
}

hkTypeInfo const hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersTypeInfo("hkpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, cleanupLoadedObjecthkpVehicleDefaultSuspensionWheelSpringSuspensionParameters, 0);

static hkInternalClassMember hkpVehicleDefaultSuspensionClass_Members[] =
{
    { "wheelSpringParams", &hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleDefaultSuspension, m_wheelSpringParams), 0 },
};

hkClass const hkpVehicleDefaultSuspensionClass(
    "hkpVehicleDefaultSuspension", &hkpVehicleSuspensionClass, sizeof(hkpVehicleDefaultSuspension), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultSuspensionClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultSuspension::staticClass()
{
    return hkpVehicleDefaultSuspensionClass;
}

void finishLoadedObjecthkpVehicleDefaultSuspension(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultSuspension(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultSuspension(void * object)
{
    static_cast<hkpVehicleDefaultSuspension *>(object)->~hkpVehicleDefaultSuspension();
}

void const * getVtablehkpVehicleDefaultSuspension()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultSuspension)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultSuspension(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultSuspensionTypeInfo("hkpVehicleDefaultSuspension", finishLoadedObjecthkpVehicleDefaultSuspension, cleanupLoadedObjecthkpVehicleDefaultSuspension, getVtablehkpVehicleDefaultSuspension());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultSuspension::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultSuspension@@6B@"
// hkpVehicleDefaultSuspension::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultSuspension@@8"
// hkpVehicleDefaultSuspension::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultSuspension@@8"
// hkpVehicleDefaultSuspension::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultSuspension@@8"
// hkpVehicleSuspension::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleSuspension@@8"
// hkpVehicleSuspension::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleSuspension@@8"
// hkpVehicleSuspension::`RTTI Base Class Array'; // "??_R2hkpVehicleSuspension@@8"
// const hkpVehicleSuspension::`RTTI Complete Object Locator'; // "??_R4hkpVehicleSuspension@@6B@"
// class hkpVehicleDefaultSuspension::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultSuspension@@@8"
// class hkpVehicleSuspension::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleSuspension@@@8"
// class hkClass const hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass; // "?hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersTypeInfo; // "?hkpVehicleDefaultSuspensionWheelSpringSuspensionParametersTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleDefaultSuspensionClass; // "?hkpVehicleDefaultSuspensionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultSuspensionTypeInfo; // "?hkpVehicleDefaultSuspensionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters::staticClass(void);
// public: static class hkClass const & hkpVehicleDefaultSuspension::staticClass(void);
// void cleanupLoadedObjecthkpVehicleDefaultSuspensionWheelSpringSuspensionParameters(void *);
// void finishLoadedObjecthkpVehicleDefaultSuspension(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultSuspension(void *);
// void const * getVtablehkpVehicleDefaultSuspension(void);
// public: hkpVehicleDefaultSuspension::hkpVehicleDefaultSuspension(class hkFinishLoadedObjectFlag);
// merged_8482DDB0;
// public: virtual hkpVehicleDefaultSuspension::~hkpVehicleDefaultSuspension(void);
// public: hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::~hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(void);
// public: void hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters *, int, struct hkTraitBool<0>);
// public: static void hkpVehicleSuspension::operator delete(void *);
// public: static void * hkpVehicleSuspension::operator new(unsigned int, void *);
// public: hkpVehicleSuspension::hkpVehicleSuspension(class hkFinishLoadedObjectFlag);
// merged_8482E260;
// public: virtual hkpVehicleSuspension::~hkpVehicleSuspension(void);
// public: hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::~hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>(void);
// public: void hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpVehicleSuspension::SuspensionWheelParameters>(struct hkpVehicleSuspension::SuspensionWheelParameters *, int, struct hkTraitBool<0>);

//public: static class hkClass const & hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters::staticClass(void)
//{
//    mangled_ppc("?staticClass@WheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleDefaultSuspension::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultSuspension@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleDefaultSuspensionWheelSpringSuspensionParameters(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultSuspensionWheelSpringSuspensionParameters@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpVehicleDefaultSuspension(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultSuspension@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultSuspension(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultSuspension@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultSuspension(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultSuspension@@YAPBXXZ");
//};

//public: hkpVehicleDefaultSuspension::hkpVehicleDefaultSuspension(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultSuspension@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482DDB0
//{
//    mangled_ppc("merged_8482DDB0");
//};

//public: virtual hkpVehicleDefaultSuspension::~hkpVehicleDefaultSuspension(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultSuspension@@UAA@XZ");
//};

//public: hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::~hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@hkArrayUtil@@SAXPAUWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkpVehicleSuspension::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleSuspension@@SAXPAX@Z");
//};

//public: static void * hkpVehicleSuspension::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleSuspension@@SAPAXIPAX@Z");
//};

//public: hkpVehicleSuspension::hkpVehicleSuspension(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleSuspension@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482E260
//{
//    mangled_ppc("merged_8482E260");
//};

//public: virtual hkpVehicleSuspension::~hkpVehicleSuspension(void)
//{
//    mangled_ppc("??1hkpVehicleSuspension@@UAA@XZ");
//};

//public: hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@USuspensionWheelParameters@hkpVehicleSuspension@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@USuspensionWheelParameters@hkpVehicleSuspension@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@USuspensionWheelParameters@hkpVehicleSuspension@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::~hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@USuspensionWheelParameters@hkpVehicleSuspension@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpVehicleSuspension::SuspensionWheelParameters, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@USuspensionWheelParameters@hkpVehicleSuspension@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@USuspensionWheelParameters@hkpVehicleSuspension@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@USuspensionWheelParameters@hkpVehicleSuspension@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpVehicleSuspension::SuspensionWheelParameters>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@USuspensionWheelParameters@hkpVehicleSuspension@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpVehicleSuspension::SuspensionWheelParameters>(struct hkpVehicleSuspension::SuspensionWheelParameters *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@USuspensionWheelParameters@hkpVehicleSuspension@@@hkArrayUtil@@SAXPAUSuspensionWheelParameters@hkpVehicleSuspension@@HU?$hkTraitBool@$0A@@@@Z");
//};

