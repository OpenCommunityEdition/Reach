/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleDefaultSteeringClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultSteeringClass_Members[] =
{
    { "maxSteeringAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultSteering, m_maxSteeringAngle), 0 },
    { "maxSpeedFullSteeringAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultSteering, m_maxSpeedFullSteeringAngle), 0 },
    { "doesWheelSteer", 0, 0, 22, 1, 0, 0, offsetof(hkpVehicleDefaultSteering, m_doesWheelSteer), 0 },
};

hkClass const hkpVehicleDefaultSteeringClass(
    "hkpVehicleDefaultSteering", &hkpVehicleSteeringClass, sizeof(hkpVehicleDefaultSteering), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultSteeringClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultSteering::staticClass()
{
    return hkpVehicleDefaultSteeringClass;
}

void finishLoadedObjecthkpVehicleDefaultSteering(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultSteering(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultSteering(void * object)
{
    static_cast<hkpVehicleDefaultSteering *>(object)->~hkpVehicleDefaultSteering();
}

void const * getVtablehkpVehicleDefaultSteering()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultSteering)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultSteering(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultSteeringTypeInfo("hkpVehicleDefaultSteering", finishLoadedObjecthkpVehicleDefaultSteering, cleanupLoadedObjecthkpVehicleDefaultSteering, getVtablehkpVehicleDefaultSteering());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultSteering::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultSteering@@6B@"
// hkpVehicleDefaultSteering::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultSteering@@8"
// hkpVehicleDefaultSteering::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultSteering@@8"
// hkpVehicleDefaultSteering::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultSteering@@8"
// hkpVehicleSteering::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleSteering@@8"
// hkpVehicleSteering::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleSteering@@8"
// hkpVehicleSteering::`RTTI Base Class Array'; // "??_R2hkpVehicleSteering@@8"
// const hkpVehicleSteering::`RTTI Complete Object Locator'; // "??_R4hkpVehicleSteering@@6B@"
// class hkpVehicleDefaultSteering::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultSteering@@@8"
// class hkpVehicleSteering::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleSteering@@@8"
// class hkClass const hkpVehicleDefaultSteeringClass; // "?hkpVehicleDefaultSteeringClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultSteeringTypeInfo; // "?hkpVehicleDefaultSteeringTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultSteering::staticClass(void);
// void finishLoadedObjecthkpVehicleDefaultSteering(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultSteering(void *);
// void const * getVtablehkpVehicleDefaultSteering(void);
// public: hkpVehicleDefaultSteering::hkpVehicleDefaultSteering(class hkFinishLoadedObjectFlag);
// merged_848317C0;
// public: virtual hkpVehicleDefaultSteering::~hkpVehicleDefaultSteering(void);
// public: static void hkpVehicleSteering::operator delete(void *);
// public: static void * hkpVehicleSteering::operator new(unsigned int, void *);
// public: hkpVehicleSteering::hkpVehicleSteering(class hkFinishLoadedObjectFlag);
// merged_848318F0;
// public: virtual hkpVehicleSteering::~hkpVehicleSteering(void);

//public: static class hkClass const & hkpVehicleDefaultSteering::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultSteering@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDefaultSteering(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultSteering@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultSteering(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultSteering@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultSteering(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultSteering@@YAPBXXZ");
//};

//public: hkpVehicleDefaultSteering::hkpVehicleDefaultSteering(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultSteering@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848317C0
//{
//    mangled_ppc("merged_848317C0");
//};

//public: virtual hkpVehicleDefaultSteering::~hkpVehicleDefaultSteering(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultSteering@@UAA@XZ");
//};

//public: static void hkpVehicleSteering::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleSteering@@SAXPAX@Z");
//};

//public: static void * hkpVehicleSteering::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleSteering@@SAPAXIPAX@Z");
//};

//public: hkpVehicleSteering::hkpVehicleSteering(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleSteering@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848318F0
//{
//    mangled_ppc("merged_848318F0");
//};

//public: virtual hkpVehicleSteering::~hkpVehicleSteering(void)
//{
//    mangled_ppc("??1hkpVehicleSteering@@UAA@XZ");
//};

