/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleDefaultTransmissionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultTransmissionClass_Members[] =
{
    { "downshiftRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_downshiftRPM), 0 },
    { "upshiftRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_upshiftRPM), 0 },
    { "primaryTransmissionRatio", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_primaryTransmissionRatio), 0 },
    { "clutchDelayTime", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_clutchDelayTime), 0 },
    { "reverseGearRatio", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_reverseGearRatio), 0 },
    { "gearsRatio", 0, 0, 22, 11, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_gearsRatio), 0 },
    { "wheelsTorqueRatio", 0, 0, 22, 11, 0, 0, offsetof(hkpVehicleDefaultTransmission, m_wheelsTorqueRatio), 0 },
};

hkClass const hkpVehicleDefaultTransmissionClass(
    "hkpVehicleDefaultTransmission", &hkpVehicleTransmissionClass, sizeof(hkpVehicleDefaultTransmission), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultTransmissionClass_Members), 7, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultTransmission::staticClass()
{
    return hkpVehicleDefaultTransmissionClass;
}

void finishLoadedObjecthkpVehicleDefaultTransmission(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultTransmission(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultTransmission(void * object)
{
    static_cast<hkpVehicleDefaultTransmission *>(object)->~hkpVehicleDefaultTransmission();
}

void const * getVtablehkpVehicleDefaultTransmission()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultTransmission)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultTransmission(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultTransmissionTypeInfo("hkpVehicleDefaultTransmission", finishLoadedObjecthkpVehicleDefaultTransmission, cleanupLoadedObjecthkpVehicleDefaultTransmission, getVtablehkpVehicleDefaultTransmission());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultTransmission::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultTransmission@@6B@"
// hkpVehicleDefaultTransmission::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultTransmission@@8"
// hkpVehicleDefaultTransmission::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultTransmission@@8"
// hkpVehicleDefaultTransmission::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultTransmission@@8"
// hkpVehicleTransmission::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleTransmission@@8"
// hkpVehicleTransmission::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleTransmission@@8"
// hkpVehicleTransmission::`RTTI Base Class Array'; // "??_R2hkpVehicleTransmission@@8"
// const hkpVehicleTransmission::`RTTI Complete Object Locator'; // "??_R4hkpVehicleTransmission@@6B@"
// class hkpVehicleDefaultTransmission::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultTransmission@@@8"
// class hkpVehicleTransmission::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleTransmission@@@8"
// class hkClass const hkpVehicleDefaultTransmissionClass; // "?hkpVehicleDefaultTransmissionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultTransmissionTypeInfo; // "?hkpVehicleDefaultTransmissionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultTransmission::staticClass(void);
// void finishLoadedObjecthkpVehicleDefaultTransmission(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultTransmission(void *);
// void const * getVtablehkpVehicleDefaultTransmission(void);
// public: hkpVehicleDefaultTransmission::hkpVehicleDefaultTransmission(class hkFinishLoadedObjectFlag);
// merged_848314A0;
// public: virtual hkpVehicleDefaultTransmission::~hkpVehicleDefaultTransmission(void);
// public: static void hkpVehicleTransmission::operator delete(void *);
// public: static void * hkpVehicleTransmission::operator new(unsigned int, void *);
// public: hkpVehicleTransmission::hkpVehicleTransmission(class hkFinishLoadedObjectFlag);
// merged_848315D8;
// public: virtual hkpVehicleTransmission::~hkpVehicleTransmission(void);

//public: static class hkClass const & hkpVehicleDefaultTransmission::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultTransmission@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDefaultTransmission(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultTransmission@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultTransmission(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultTransmission@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultTransmission(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultTransmission@@YAPBXXZ");
//};

//public: hkpVehicleDefaultTransmission::hkpVehicleDefaultTransmission(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultTransmission@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848314A0
//{
//    mangled_ppc("merged_848314A0");
//};

//public: virtual hkpVehicleDefaultTransmission::~hkpVehicleDefaultTransmission(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultTransmission@@UAA@XZ");
//};

//public: static void hkpVehicleTransmission::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleTransmission@@SAXPAX@Z");
//};

//public: static void * hkpVehicleTransmission::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleTransmission@@SAPAXIPAX@Z");
//};

//public: hkpVehicleTransmission::hkpVehicleTransmission(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleTransmission@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848315D8
//{
//    mangled_ppc("merged_848315D8");
//};

//public: virtual hkpVehicleTransmission::~hkpVehicleTransmission(void)
//{
//    mangled_ppc("??1hkpVehicleTransmission@@UAA@XZ");
//};

