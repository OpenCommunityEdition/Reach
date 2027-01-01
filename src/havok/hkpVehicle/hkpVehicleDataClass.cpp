/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDataWheelComponentParamsClass_Members[] =
{
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_radius), 0 },
    { "mass", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_mass), 0 },
    { "width", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_width), 0 },
    { "friction", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_friction), 0 },
    { "viscosityFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_viscosityFriction), 0 },
    { "maxFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_maxFriction), 0 },
    { "slipAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_slipAngle), 0 },
    { "forceFeedbackMultiplier", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_forceFeedbackMultiplier), 0 },
    { "maxContactBodyAcceleration", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_maxContactBodyAcceleration), 0 },
    { "axle", 0, 0, 3, 0, 0, 0, offsetof(hkpVehicleData::WheelComponentParams, m_axle), 0 },
};

hkClass const hkpVehicleDataWheelComponentParamsClass(
    "hkpVehicleDataWheelComponentParams", 0, sizeof(hkpVehicleData::WheelComponentParams), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDataWheelComponentParamsClass_Members), 10, 0, 0, 0, 0);

hkClass const & hkpVehicleData::WheelComponentParams::staticClass()
{
    return hkpVehicleDataWheelComponentParamsClass;
}

void cleanupLoadedObjecthkpVehicleDataWheelComponentParams(void * object)
{
    static_cast<hkpVehicleData::WheelComponentParams *>(object)->~WheelComponentParams();
}

hkTypeInfo const hkpVehicleDataWheelComponentParamsTypeInfo("hkpVehicleDataWheelComponentParams", 0, cleanupLoadedObjecthkpVehicleDataWheelComponentParams, 0);

static hkpVehicleDataDefaults const vehicleDataDefaults =
{
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        offsetof(hkpVehicleDataDefaults, maxFrictionSolverMassRatio), -1, -1, -1, -1, -1 },
    30.0f
};

static hkInternalClassMember hkpVehicleDataClass_Members[] =
{
    { "gravity", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleData, m_gravity), 0 },
    { "numWheels", 0, 0, 3, 0, 0, 0, offsetof(hkpVehicleData, m_numWheels), 0 },
    { "chassisOrientation", 0, 0, 15, 0, 0, 0, offsetof(hkpVehicleData, m_chassisOrientation), 0 },
    { "torqueRollFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_torqueRollFactor), 0 },
    { "torquePitchFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_torquePitchFactor), 0 },
    { "torqueYawFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_torqueYawFactor), 0 },
    { "extraTorqueFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_extraTorqueFactor), 0 },
    { "maxVelocityForPositionalFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_maxVelocityForPositionalFriction), 0 },
    { "chassisUnitInertiaYaw", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_chassisUnitInertiaYaw), 0 },
    { "chassisUnitInertiaRoll", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_chassisUnitInertiaRoll), 0 },
    { "chassisUnitInertiaPitch", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_chassisUnitInertiaPitch), 0 },
    { "frictionEqualizer", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_frictionEqualizer), 0 },
    { "normalClippingAngleCos", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_normalClippingAngleCos), 0 },
    { "maxFrictionSolverMassRatio", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleData, m_maxFrictionSolverMassRatio), 0 },
    { "wheelParams", &hkpVehicleDataWheelComponentParamsClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleData, m_wheelParams), 0 },
    { "numWheelsPerAxle", 0, 0, 22, 3, 0, 0, offsetof(hkpVehicleData, m_numWheelsPerAxle), 0 },
    { "frictionDescription", &hkpVehicleFrictionDescriptionClass, 0, 25, 0, 0, 0, offsetof(hkpVehicleData, m_frictionDescription), 0 },
    { "chassisFrictionInertiaInvDiag", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleData, m_chassisFrictionInertiaInvDiag), 0 },
    { "alreadyInitialised", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleData, m_alreadyInitialised), 0 },
};

hkClass const hkpVehicleDataClass(
    "hkpVehicleData", &hkReferencedObjectClass, sizeof(hkpVehicleData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDataClass_Members), 19, &vehicleDataDefaults, 0, 0, 1);

hkClass const & hkpVehicleData::staticClass()
{
    return hkpVehicleDataClass;
}

void finishLoadedObjecthkpVehicleData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleData(flag);
}

void cleanupLoadedObjecthkpVehicleData(void * object)
{
    static_cast<hkpVehicleData *>(object)->~hkpVehicleData();
}

void const * getVtablehkpVehicleData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleData)];
    } storage;
    new (storage.bytes) hkpVehicleData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDataTypeInfo("hkpVehicleData", finishLoadedObjecthkpVehicleData, cleanupLoadedObjecthkpVehicleData, getVtablehkpVehicleData());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleData::`RTTI Complete Object Locator'; // "??_R4hkpVehicleData@@6B@"
// hkpVehicleData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleData@@8"
// hkpVehicleData::`RTTI Base Class Array'; // "??_R2hkpVehicleData@@8"
// hkpVehicleData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleData@@8"
// class hkpVehicleData::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleData@@@8"
// class hkClass const hkpVehicleDataWheelComponentParamsClass; // "?hkpVehicleDataWheelComponentParamsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDataWheelComponentParamsTypeInfo; // "?hkpVehicleDataWheelComponentParamsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleDataClass; // "?hkpVehicleDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDataTypeInfo; // "?hkpVehicleDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleData::WheelComponentParams::staticClass(void);
// public: static class hkClass const & hkpVehicleData::staticClass(void);
// void cleanupLoadedObjecthkpVehicleDataWheelComponentParams(void *);
// void finishLoadedObjecthkpVehicleData(void *, int);
// void cleanupLoadedObjecthkpVehicleData(void *);
// void const * getVtablehkpVehicleData(void);
// public: static void * hkpVehicleData::operator new(unsigned int, void *);
// public: hkpVehicleData::hkpVehicleData(class hkFinishLoadedObjectFlag);
// merged_8482EEB8;
// public: static void hkpVehicleData::operator delete(void *);
// public: virtual hkpVehicleData::~hkpVehicleData(void);
// public: hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<signed char, struct hkContainerHeapAllocator>::hkArray<signed char, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpVehicleData::WheelComponentParams>::hkArrayBase<struct hkpVehicleData::WheelComponentParams>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<signed char>::hkArrayBase<signed char>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpVehicleData::WheelComponentParams>::~hkArrayBase<struct hkpVehicleData::WheelComponentParams>(void);
// public: hkArray<signed char, struct hkContainerHeapAllocator>::~hkArray<signed char, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<signed char>::~hkArrayBase<signed char>(void);
// public: void hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<signed char, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpVehicleData::WheelComponentParams>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<signed char>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpVehicleData::WheelComponentParams>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpVehicleData::WheelComponentParams>::clear(void);
// public: int hkArrayBase<signed char>::getCapacity(void) const;
// public: void hkArrayBase<signed char>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpVehicleData::WheelComponentParams>(struct hkpVehicleData::WheelComponentParams *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<signed char>(signed char *, int, struct hkTraitBool<1>);

//public: static class hkClass const & hkpVehicleData::WheelComponentParams::staticClass(void)
//{
//    mangled_ppc("?staticClass@WheelComponentParams@hkpVehicleData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleData@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleDataWheelComponentParams(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDataWheelComponentParams@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpVehicleData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleData@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleData(void)
//{
//    mangled_ppc("?getVtablehkpVehicleData@@YAPBXXZ");
//};

//public: static void * hkpVehicleData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleData@@SAPAXIPAX@Z");
//};

//public: hkpVehicleData::hkpVehicleData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482EEB8
//{
//    mangled_ppc("merged_8482EEB8");
//};

//public: static void hkpVehicleData::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleData@@SAXPAX@Z");
//};

//public: virtual hkpVehicleData::~hkpVehicleData(void)
//{
//    mangled_ppc("??1hkpVehicleData@@UAA@XZ");
//};

//public: hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UWheelComponentParams@hkpVehicleData@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<signed char, struct hkContainerHeapAllocator>::hkArray<signed char, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@CUhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpVehicleData::WheelComponentParams>::hkArrayBase<struct hkpVehicleData::WheelComponentParams>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UWheelComponentParams@hkpVehicleData@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<signed char>::hkArrayBase<signed char>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@C@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::~hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UWheelComponentParams@hkpVehicleData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpVehicleData::WheelComponentParams>::~hkArrayBase<struct hkpVehicleData::WheelComponentParams>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UWheelComponentParams@hkpVehicleData@@@@QAA@XZ");
//};

//public: hkArray<signed char, struct hkContainerHeapAllocator>::~hkArray<signed char, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@CUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<signed char>::~hkArrayBase<signed char>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@C@@QAA@XZ");
//};

//public: void hkArray<struct hkpVehicleData::WheelComponentParams, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UWheelComponentParams@hkpVehicleData@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<signed char, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@CUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpVehicleData::WheelComponentParams>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UWheelComponentParams@hkpVehicleData@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<signed char>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@C@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpVehicleData::WheelComponentParams>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UWheelComponentParams@hkpVehicleData@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpVehicleData::WheelComponentParams>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UWheelComponentParams@hkpVehicleData@@@@QAAXXZ");
//};

//public: int hkArrayBase<signed char>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@C@@QBAHXZ");
//};

//public: void hkArrayBase<signed char>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@C@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpVehicleData::WheelComponentParams>(struct hkpVehicleData::WheelComponentParams *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UWheelComponentParams@hkpVehicleData@@@hkArrayUtil@@SAXPAUWheelComponentParams@hkpVehicleData@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<signed char>(signed char *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@C@hkArrayUtil@@SAXPACHU?$hkTraitBool@$00@@@Z");
//};

