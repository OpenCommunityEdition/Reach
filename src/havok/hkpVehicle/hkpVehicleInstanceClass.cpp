/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleInstanceClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleInstanceWheelInfoClass_Members[] =
{
    { "contactPoint", &hkContactPointClass, 0, 25, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_contactPoint), 0 },
    { "contactFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_contactFriction), 0 },
    { "contactBody", 0, 0, 20, 0, 0, 1024, offsetof(hkpVehicleInstance::WheelInfo, m_contactBody), 0 },
    { "contactShapeKey", 0, 0, 8, 0, 8, 0, offsetof(hkpVehicleInstance::WheelInfo, m_contactShapeKey), 0 },
    { "hardPointWs", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_hardPointWs), 0 },
    { "rayEndPointWs", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_rayEndPointWs), 0 },
    { "currentSuspensionLength", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_currentSuspensionLength), 0 },
    { "suspensionDirectionWs", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_suspensionDirectionWs), 0 },
    { "spinAxisChassisSpace", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_spinAxisChassisSpace), 0 },
    { "spinAxisWs", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_spinAxisWs), 0 },
    { "steeringOrientationChassisSpace", 0, 0, 13, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_steeringOrientationChassisSpace), 0 },
    { "spinVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_spinVelocity), 0 },
    { "spinAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_spinAngle), 0 },
    { "skidEnergyDensity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_skidEnergyDensity), 0 },
    { "sideForce", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_sideForce), 0 },
    { "forwardSlipVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_forwardSlipVelocity), 0 },
    { "sideSlipVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance::WheelInfo, m_sideSlipVelocity), 0 },
};

hkClass const hkpVehicleInstanceWheelInfoClass(
    "hkpVehicleInstanceWheelInfo", 0, sizeof(hkpVehicleInstance::WheelInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleInstanceWheelInfoClass_Members), 17, 0, 0, 0, 1);

hkClass const & hkpVehicleInstance::WheelInfo::staticClass()
{
    return hkpVehicleInstanceWheelInfoClass;
}

void cleanupLoadedObjecthkpVehicleInstanceWheelInfo(void * object)
{
    static_cast<hkpVehicleInstance::WheelInfo *>(object)->~WheelInfo();
}

hkTypeInfo const hkpVehicleInstanceWheelInfoTypeInfo("hkpVehicleInstanceWheelInfo", 0, cleanupLoadedObjecthkpVehicleInstanceWheelInfo, 0);

static hkInternalClassMember hkpVehicleInstanceClass_Members[] =
{
    { "data", &hkpVehicleDataClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_data), 0 },
    { "driverInput", &hkpVehicleDriverInputClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_driverInput), 0 },
    { "steering", &hkpVehicleSteeringClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_steering), 0 },
    { "engine", &hkpVehicleEngineClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_engine), 0 },
    { "transmission", &hkpVehicleTransmissionClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_transmission), 0 },
    { "brake", &hkpVehicleBrakeClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_brake), 0 },
    { "suspension", &hkpVehicleSuspensionClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_suspension), 0 },
    { "aerodynamics", &hkpVehicleAerodynamicsClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_aerodynamics), 0 },
    { "wheelCollide", &hkpVehicleWheelCollideClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_wheelCollide), 0 },
    { "tyreMarks", &hkpTyremarksInfoClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_tyreMarks), 0 },
    { "velocityDamper", &hkpVehicleVelocityDamperClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_velocityDamper), 0 },
    { "wheelsInfo", &hkpVehicleInstanceWheelInfoClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleInstance, m_wheelsInfo), 0 },
    { "frictionStatus", &hkpVehicleFrictionStatusClass, 0, 25, 0, 0, 0, offsetof(hkpVehicleInstance, m_frictionStatus), 0 },
    { "deviceStatus", &hkpVehicleDriverInputStatusClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleInstance, m_deviceStatus), 0 },
    { "isFixed", 0, 0, 22, 1, 0, 0, offsetof(hkpVehicleInstance, m_isFixed), 0 },
    { "wheelsTimeSinceMaxPedalInput", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance, m_wheelsTimeSinceMaxPedalInput), 0 },
    { "tryingToReverse", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleInstance, m_tryingToReverse), 0 },
    { "torque", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance, m_torque), 0 },
    { "rpm", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance, m_rpm), 0 },
    { "mainSteeringAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance, m_mainSteeringAngle), 0 },
    { "wheelsSteeringAngle", 0, 0, 22, 11, 0, 0, offsetof(hkpVehicleInstance, m_wheelsSteeringAngle), 0 },
    { "isReversing", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleInstance, m_isReversing), 0 },
    { "currentGear", 0, 0, 3, 0, 0, 0, offsetof(hkpVehicleInstance, m_currentGear), 0 },
    { "delayed", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleInstance, m_delayed), 0 },
    { "clutchDelayCountdown", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleInstance, m_clutchDelayCountdown), 0 },
};

hkClass const hkpVehicleInstanceClass(
    "hkpVehicleInstance", &hkpUnaryActionClass, sizeof(hkpVehicleInstance), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleInstanceClass_Members), 25, 0, 0, 0, 0);

hkClass const & hkpVehicleInstance::staticClass()
{
    return hkpVehicleInstanceClass;
}

void finishLoadedObjecthkpVehicleInstance(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleInstance(flag);
}

void cleanupLoadedObjecthkpVehicleInstance(void * object)
{
    static_cast<hkpVehicleInstance *>(object)->~hkpVehicleInstance();
}

void const * getVtablehkpVehicleInstance()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleInstance)];
    } storage;
    new (storage.bytes) hkpVehicleInstance(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleInstanceTypeInfo("hkpVehicleInstance", finishLoadedObjecthkpVehicleInstance, cleanupLoadedObjecthkpVehicleInstance, getVtablehkpVehicleInstance());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleInstance::`RTTI Complete Object Locator'; // "??_R4hkpVehicleInstance@@6B@"
// hkpVehicleInstance::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleInstance@@8"
// hkpVehicleInstance::`RTTI Base Class Array'; // "??_R2hkpVehicleInstance@@8"
// hkpVehicleInstance::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleInstance@@8"
// class hkpVehicleInstance::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleInstance@@@8"
// class hkClass const hkpVehicleInstanceWheelInfoClass; // "?hkpVehicleInstanceWheelInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleInstanceWheelInfoTypeInfo; // "?hkpVehicleInstanceWheelInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleInstanceClass; // "?hkpVehicleInstanceClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleInstanceTypeInfo; // "?hkpVehicleInstanceTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleInstance::WheelInfo::staticClass(void);
// public: static class hkClass const & hkpVehicleInstance::staticClass(void);
// void cleanupLoadedObjecthkpVehicleInstanceWheelInfo(void *);
// void finishLoadedObjecthkpVehicleInstance(void *, int);
// void cleanupLoadedObjecthkpVehicleInstance(void *);
// void const * getVtablehkpVehicleInstance(void);
// public: static void * hkpVehicleInstance::operator new(unsigned int, void *);
// public: hkpVehicleInstance::hkpVehicleInstance(class hkFinishLoadedObjectFlag);
// public: hkpVehicleFrictionStatus::hkpVehicleFrictionStatus(class hkFinishLoadedObjectFlag);
// merged_8482D9A0;
// public: static void hkpVehicleInstance::operator delete(void *);
// public: hkArray<class hkBool, struct hkContainerHeapAllocator>::hkArray<class hkBool, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpVehicleInstance::WheelInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleInstance::WheelInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkBool>::hkArrayBase<class hkBool>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpVehicleInstance::WheelInfo>::hkArrayBase<struct hkpVehicleInstance::WheelInfo>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpVehicleInstance::WheelInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@WheelInfo@hkpVehicleInstance@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleInstance::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleInstance@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleInstanceWheelInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleInstanceWheelInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpVehicleInstance(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleInstance@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleInstance(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleInstance@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleInstance(void)
//{
//    mangled_ppc("?getVtablehkpVehicleInstance@@YAPBXXZ");
//};

//public: static void * hkpVehicleInstance::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleInstance@@SAPAXIPAX@Z");
//};

//public: hkpVehicleInstance::hkpVehicleInstance(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleInstance@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpVehicleFrictionStatus::hkpVehicleFrictionStatus(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleFrictionStatus@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8482D9A0
//{
//    mangled_ppc("merged_8482D9A0");
//};

//public: static void hkpVehicleInstance::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleInstance@@SAXPAX@Z");
//};

//public: hkArray<class hkBool, struct hkContainerHeapAllocator>::hkArray<class hkBool, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@VhkBool@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpVehicleInstance::WheelInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpVehicleInstance::WheelInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UWheelInfo@hkpVehicleInstance@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkBool>::hkArrayBase<class hkBool>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkBool@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpVehicleInstance::WheelInfo>::hkArrayBase<struct hkpVehicleInstance::WheelInfo>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UWheelInfo@hkpVehicleInstance@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

