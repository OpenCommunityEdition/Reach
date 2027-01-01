/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleDefaultBrakeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultBrakeWheelBrakingPropertiesClass_Members[] =
{
    { "maxBreakingTorque", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultBrake::WheelBrakingProperties, m_maxBreakingTorque), 0 },
    { "minPedalInputToBlock", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultBrake::WheelBrakingProperties, m_minPedalInputToBlock), 0 },
    { "isConnectedToHandbrake", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleDefaultBrake::WheelBrakingProperties, m_isConnectedToHandbrake), 0 },
};

hkClass const hkpVehicleDefaultBrakeWheelBrakingPropertiesClass(
    "hkpVehicleDefaultBrakeWheelBrakingProperties", 0, sizeof(hkpVehicleDefaultBrake::WheelBrakingProperties), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultBrakeWheelBrakingPropertiesClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultBrake::WheelBrakingProperties::staticClass()
{
    return hkpVehicleDefaultBrakeWheelBrakingPropertiesClass;
}

void cleanupLoadedObjecthkpVehicleDefaultBrakeWheelBrakingProperties(void * object)
{
    static_cast<hkpVehicleDefaultBrake::WheelBrakingProperties *>(object)->~WheelBrakingProperties();
}

hkTypeInfo const hkpVehicleDefaultBrakeWheelBrakingPropertiesTypeInfo("hkpVehicleDefaultBrakeWheelBrakingProperties", 0, cleanupLoadedObjecthkpVehicleDefaultBrakeWheelBrakingProperties, 0);

static hkInternalClassMember hkpVehicleDefaultBrakeClass_Members[] =
{
    { "wheelBrakingProperties", &hkpVehicleDefaultBrakeWheelBrakingPropertiesClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleDefaultBrake, m_wheelBrakingProperties), 0 },
    { "wheelsMinTimeToBlock", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultBrake, m_wheelsMinTimeToBlock), 0 },
};

hkClass const hkpVehicleDefaultBrakeClass(
    "hkpVehicleDefaultBrake", &hkpVehicleBrakeClass, sizeof(hkpVehicleDefaultBrake), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultBrakeClass_Members), 2, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultBrake::staticClass()
{
    return hkpVehicleDefaultBrakeClass;
}

void finishLoadedObjecthkpVehicleDefaultBrake(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultBrake(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultBrake(void * object)
{
    static_cast<hkpVehicleDefaultBrake *>(object)->~hkpVehicleDefaultBrake();
}

void const * getVtablehkpVehicleDefaultBrake()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultBrake)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultBrake(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultBrakeTypeInfo("hkpVehicleDefaultBrake", finishLoadedObjecthkpVehicleDefaultBrake, cleanupLoadedObjecthkpVehicleDefaultBrake, getVtablehkpVehicleDefaultBrake());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultBrake::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultBrake@@6B@"
// hkpVehicleDefaultBrake::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultBrake@@8"
// hkpVehicleDefaultBrake::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultBrake@@8"
// hkpVehicleDefaultBrake::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultBrake@@8"
// hkpVehicleBrake::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleBrake@@8"
// hkpVehicleBrake::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleBrake@@8"
// hkpVehicleBrake::`RTTI Base Class Array'; // "??_R2hkpVehicleBrake@@8"
// const hkpVehicleBrake::`RTTI Complete Object Locator'; // "??_R4hkpVehicleBrake@@6B@"
// class hkpVehicleDefaultBrake::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultBrake@@@8"
// class hkpVehicleBrake::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleBrake@@@8"
// class hkClass const hkpVehicleDefaultBrakeWheelBrakingPropertiesClass; // "?hkpVehicleDefaultBrakeWheelBrakingPropertiesClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultBrakeWheelBrakingPropertiesTypeInfo; // "?hkpVehicleDefaultBrakeWheelBrakingPropertiesTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleDefaultBrakeClass; // "?hkpVehicleDefaultBrakeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultBrakeTypeInfo; // "?hkpVehicleDefaultBrakeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultBrake::WheelBrakingProperties::staticClass(void);
// public: static class hkClass const & hkpVehicleDefaultBrake::staticClass(void);
// void cleanupLoadedObjecthkpVehicleDefaultBrakeWheelBrakingProperties(void *);
// void finishLoadedObjecthkpVehicleDefaultBrake(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultBrake(void *);
// void const * getVtablehkpVehicleDefaultBrake(void);
// public: hkpVehicleDefaultBrake::hkpVehicleDefaultBrake(class hkFinishLoadedObjectFlag);
// merged_8482E7E0;
// public: virtual hkpVehicleDefaultBrake::~hkpVehicleDefaultBrake(void);
// public: hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::~hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(void);
// public: void hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(struct hkpVehicleDefaultBrake::WheelBrakingProperties *, int, struct hkTraitBool<0>);
// public: static void hkpVehicleBrake::operator delete(void *);
// public: static void * hkpVehicleBrake::operator new(unsigned int, void *);
// public: hkpVehicleBrake::hkpVehicleBrake(class hkFinishLoadedObjectFlag);
// merged_8482EC80;
// public: virtual hkpVehicleBrake::~hkpVehicleBrake(void);

//public: static class hkClass const & hkpVehicleDefaultBrake::WheelBrakingProperties::staticClass(void)
//{
//    mangled_ppc("?staticClass@WheelBrakingProperties@hkpVehicleDefaultBrake@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleDefaultBrake::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultBrake@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleDefaultBrakeWheelBrakingProperties(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultBrakeWheelBrakingProperties@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpVehicleDefaultBrake(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultBrake@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultBrake(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultBrake@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultBrake(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultBrake@@YAPBXXZ");
//};

//public: hkpVehicleDefaultBrake::hkpVehicleDefaultBrake(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultBrake@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482E7E0
//{
//    mangled_ppc("merged_8482E7E0");
//};

//public: virtual hkpVehicleDefaultBrake::~hkpVehicleDefaultBrake(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultBrake@@UAA@XZ");
//};

//public: hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UWheelBrakingProperties@hkpVehicleDefaultBrake@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UWheelBrakingProperties@hkpVehicleDefaultBrake@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::~hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpVehicleDefaultBrake::WheelBrakingProperties, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UWheelBrakingProperties@hkpVehicleDefaultBrake@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpVehicleDefaultBrake::WheelBrakingProperties>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpVehicleDefaultBrake::WheelBrakingProperties>(struct hkpVehicleDefaultBrake::WheelBrakingProperties *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UWheelBrakingProperties@hkpVehicleDefaultBrake@@@hkArrayUtil@@SAXPAUWheelBrakingProperties@hkpVehicleDefaultBrake@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkpVehicleBrake::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleBrake@@SAXPAX@Z");
//};

//public: static void * hkpVehicleBrake::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleBrake@@SAPAXIPAX@Z");
//};

//public: hkpVehicleBrake::hkpVehicleBrake(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleBrake@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482EC80
//{
//    mangled_ppc("merged_8482EC80");
//};

//public: virtual hkpVehicleBrake::~hkpVehicleBrake(void)
//{
//    mangled_ppc("??1hkpVehicleBrake@@UAA@XZ");
//};

