/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultAerodynamicsClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultAerodynamicsClass_Members[] =
{
    { "airDensity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAerodynamics, m_airDensity), 0 },
    { "frontalArea", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAerodynamics, m_frontalArea), 0 },
    { "dragCoefficient", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAerodynamics, m_dragCoefficient), 0 },
    { "liftCoefficient", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAerodynamics, m_liftCoefficient), 0 },
    { "extraGravityws", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleDefaultAerodynamics, m_extraGravityws), 0 },
};

hkClass const hkpVehicleDefaultAerodynamicsClass(
    "hkpVehicleDefaultAerodynamics", &hkpVehicleAerodynamicsClass, sizeof(hkpVehicleDefaultAerodynamics), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultAerodynamicsClass_Members), 5, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultAerodynamics::staticClass()
{
    return hkpVehicleDefaultAerodynamicsClass;
}

void finishLoadedObjecthkpVehicleDefaultAerodynamics(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultAerodynamics(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultAerodynamics(void * object)
{
    static_cast<hkpVehicleDefaultAerodynamics *>(object)->~hkpVehicleDefaultAerodynamics();
}

void const * getVtablehkpVehicleDefaultAerodynamics()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultAerodynamics)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultAerodynamics(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultAerodynamicsTypeInfo("hkpVehicleDefaultAerodynamics", finishLoadedObjecthkpVehicleDefaultAerodynamics, cleanupLoadedObjecthkpVehicleDefaultAerodynamics, getVtablehkpVehicleDefaultAerodynamics());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultAerodynamics::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultAerodynamics@@6B@"
// hkpVehicleDefaultAerodynamics::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultAerodynamics@@8"
// hkpVehicleDefaultAerodynamics::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultAerodynamics@@8"
// hkpVehicleDefaultAerodynamics::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultAerodynamics@@8"
// hkpVehicleAerodynamics::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleAerodynamics@@8"
// hkpVehicleAerodynamics::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleAerodynamics@@8"
// hkpVehicleAerodynamics::`RTTI Base Class Array'; // "??_R2hkpVehicleAerodynamics@@8"
// const hkpVehicleAerodynamics::`RTTI Complete Object Locator'; // "??_R4hkpVehicleAerodynamics@@6B@"
// class hkpVehicleDefaultAerodynamics::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultAerodynamics@@@8"
// class hkpVehicleAerodynamics::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleAerodynamics@@@8"
// class hkClass const hkpVehicleDefaultAerodynamicsClass; // "?hkpVehicleDefaultAerodynamicsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultAerodynamicsTypeInfo; // "?hkpVehicleDefaultAerodynamicsTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultAerodynamics::staticClass(void);
// void finishLoadedObjecthkpVehicleDefaultAerodynamics(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultAerodynamics(void *);
// void const * getVtablehkpVehicleDefaultAerodynamics(void);
// public: hkpVehicleDefaultAerodynamics::hkpVehicleDefaultAerodynamics(class hkFinishLoadedObjectFlag);
// merged_84831DC0;
// public: virtual hkpVehicleDefaultAerodynamics::~hkpVehicleDefaultAerodynamics(void);
// public: static void hkpVehicleAerodynamics::operator delete(void *);
// public: static void * hkpVehicleAerodynamics::operator new(unsigned int, void *);
// public: hkpVehicleAerodynamics::hkpVehicleAerodynamics(class hkFinishLoadedObjectFlag);
// merged_84831EE0;
// public: virtual hkpVehicleAerodynamics::~hkpVehicleAerodynamics(void);

//public: static class hkClass const & hkpVehicleDefaultAerodynamics::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultAerodynamics@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDefaultAerodynamics(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultAerodynamics@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultAerodynamics(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultAerodynamics@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultAerodynamics(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultAerodynamics@@YAPBXXZ");
//};

//public: hkpVehicleDefaultAerodynamics::hkpVehicleDefaultAerodynamics(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultAerodynamics@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84831DC0
//{
//    mangled_ppc("merged_84831DC0");
//};

//public: virtual hkpVehicleDefaultAerodynamics::~hkpVehicleDefaultAerodynamics(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultAerodynamics@@UAA@XZ");
//};

//public: static void hkpVehicleAerodynamics::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleAerodynamics@@SAXPAX@Z");
//};

//public: static void * hkpVehicleAerodynamics::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleAerodynamics@@SAPAXIPAX@Z");
//};

//public: hkpVehicleAerodynamics::hkpVehicleAerodynamics(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleAerodynamics@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84831EE0
//{
//    mangled_ppc("merged_84831EE0");
//};

//public: virtual hkpVehicleAerodynamics::~hkpVehicleAerodynamics(void)
//{
//    mangled_ppc("??1hkpVehicleAerodynamics@@UAA@XZ");
//};

