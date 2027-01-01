/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleRayCastWheelCollideClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleRayCastWheelCollideClass_Members[] =
{
    { "wheelCollisionFilterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpVehicleRayCastWheelCollide, m_wheelCollisionFilterInfo), 0 },
    { "phantom", &hkpAabbPhantomClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleRayCastWheelCollide, m_phantom), 0 },
    { "rejectRayChassisListener", &hkpRejectChassisListenerClass, 0, 25, 0, 0, 0, offsetof(hkpVehicleRayCastWheelCollide, m_rejectRayChassisListener), 0 },
};

hkClass const hkpVehicleRayCastWheelCollideClass(
    "hkpVehicleRayCastWheelCollide", &hkpVehicleWheelCollideClass, sizeof(hkpVehicleRayCastWheelCollide), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleRayCastWheelCollideClass_Members), 3, 0, 0, 0, 1);

hkClass const & hkpVehicleRayCastWheelCollide::staticClass()
{
    return hkpVehicleRayCastWheelCollideClass;
}

void finishLoadedObjecthkpVehicleRayCastWheelCollide(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleRayCastWheelCollide(flag);
}

void cleanupLoadedObjecthkpVehicleRayCastWheelCollide(void * object)
{
    static_cast<hkpVehicleRayCastWheelCollide *>(object)->~hkpVehicleRayCastWheelCollide();
}

void const * getVtablehkpVehicleRayCastWheelCollide()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleRayCastWheelCollide)];
    } storage;
    new (storage.bytes) hkpVehicleRayCastWheelCollide(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleRayCastWheelCollideTypeInfo("hkpVehicleRayCastWheelCollide", finishLoadedObjecthkpVehicleRayCastWheelCollide, cleanupLoadedObjecthkpVehicleRayCastWheelCollide, getVtablehkpVehicleRayCastWheelCollide());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleRayCastWheelCollide::`RTTI Complete Object Locator'; // "??_R4hkpVehicleRayCastWheelCollide@@6B@"
// hkpVehicleRayCastWheelCollide::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleRayCastWheelCollide@@8"
// hkpVehicleRayCastWheelCollide::`RTTI Base Class Array'; // "??_R2hkpVehicleRayCastWheelCollide@@8"
// hkpVehicleRayCastWheelCollide::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleRayCastWheelCollide@@8"
// class hkpVehicleRayCastWheelCollide::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleRayCastWheelCollide@@@8"
// class hkClass const hkpVehicleRayCastWheelCollideClass; // "?hkpVehicleRayCastWheelCollideClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleRayCastWheelCollideTypeInfo; // "?hkpVehicleRayCastWheelCollideTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleRayCastWheelCollide::staticClass(void);
// void finishLoadedObjecthkpVehicleRayCastWheelCollide(void *, int);
// void cleanupLoadedObjecthkpVehicleRayCastWheelCollide(void *);
// void const * getVtablehkpVehicleRayCastWheelCollide(void);
// public: static void * hkpVehicleRayCastWheelCollide::operator new(unsigned int, void *);
// public: hkpVehicleRayCastWheelCollide::hkpVehicleRayCastWheelCollide(class hkFinishLoadedObjectFlag);
// merged_84830150;
// public: static void hkpVehicleRayCastWheelCollide::operator delete(void *);

//public: static class hkClass const & hkpVehicleRayCastWheelCollide::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleRayCastWheelCollide@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleRayCastWheelCollide(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleRayCastWheelCollide@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleRayCastWheelCollide(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleRayCastWheelCollide@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleRayCastWheelCollide(void)
//{
//    mangled_ppc("?getVtablehkpVehicleRayCastWheelCollide@@YAPBXXZ");
//};

//public: static void * hkpVehicleRayCastWheelCollide::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleRayCastWheelCollide@@SAPAXIPAX@Z");
//};

//public: hkpVehicleRayCastWheelCollide::hkpVehicleRayCastWheelCollide(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleRayCastWheelCollide@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830150
//{
//    mangled_ppc("merged_84830150");
//};

//public: static void hkpVehicleRayCastWheelCollide::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleRayCastWheelCollide@@SAXPAX@Z");
//};

