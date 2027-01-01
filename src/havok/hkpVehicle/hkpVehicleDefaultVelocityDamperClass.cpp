/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultVelocityDamperClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultVelocityDamperClass_Members[] =
{
    { "normalSpinDamping", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultVelocityDamper, m_normalSpinDamping), 0 },
    { "collisionSpinDamping", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultVelocityDamper, m_collisionSpinDamping), 0 },
    { "collisionThreshold", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultVelocityDamper, m_collisionThreshold), 0 },
};

hkClass const hkpVehicleDefaultVelocityDamperClass(
    "hkpVehicleDefaultVelocityDamper", &hkpVehicleVelocityDamperClass, sizeof(hkpVehicleDefaultVelocityDamper), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultVelocityDamperClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultVelocityDamper::staticClass()
{
    return hkpVehicleDefaultVelocityDamperClass;
}

void finishLoadedObjecthkpVehicleDefaultVelocityDamper(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultVelocityDamper(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultVelocityDamper(void * object)
{
    static_cast<hkpVehicleDefaultVelocityDamper *>(object)->~hkpVehicleDefaultVelocityDamper();
}

void const * getVtablehkpVehicleDefaultVelocityDamper()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultVelocityDamper)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultVelocityDamper(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultVelocityDamperTypeInfo("hkpVehicleDefaultVelocityDamper", finishLoadedObjecthkpVehicleDefaultVelocityDamper, cleanupLoadedObjecthkpVehicleDefaultVelocityDamper, getVtablehkpVehicleDefaultVelocityDamper());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultVelocityDamper::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultVelocityDamper@@6B@"
// hkpVehicleDefaultVelocityDamper::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultVelocityDamper@@8"
// hkpVehicleDefaultVelocityDamper::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultVelocityDamper@@8"
// hkpVehicleDefaultVelocityDamper::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultVelocityDamper@@8"
// hkpVehicleVelocityDamper::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleVelocityDamper@@8"
// hkpVehicleVelocityDamper::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleVelocityDamper@@8"
// hkpVehicleVelocityDamper::`RTTI Base Class Array'; // "??_R2hkpVehicleVelocityDamper@@8"
// const hkpVehicleVelocityDamper::`RTTI Complete Object Locator'; // "??_R4hkpVehicleVelocityDamper@@6B@"
// class hkpVehicleDefaultVelocityDamper::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultVelocityDamper@@@8"
// class hkpVehicleVelocityDamper::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleVelocityDamper@@@8"
// class hkClass const hkpVehicleDefaultVelocityDamperClass; // "?hkpVehicleDefaultVelocityDamperClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultVelocityDamperTypeInfo; // "?hkpVehicleDefaultVelocityDamperTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultVelocityDamper::staticClass(void);
// void finishLoadedObjecthkpVehicleDefaultVelocityDamper(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultVelocityDamper(void *);
// void const * getVtablehkpVehicleDefaultVelocityDamper(void);
// public: hkpVehicleDefaultVelocityDamper::hkpVehicleDefaultVelocityDamper(class hkFinishLoadedObjectFlag);
// merged_84831188;
// public: virtual hkpVehicleDefaultVelocityDamper::~hkpVehicleDefaultVelocityDamper(void);
// public: static void hkpVehicleVelocityDamper::operator delete(void *);
// public: static void * hkpVehicleVelocityDamper::operator new(unsigned int, void *);
// public: hkpVehicleVelocityDamper::hkpVehicleVelocityDamper(class hkFinishLoadedObjectFlag);
// merged_848312A8;
// public: virtual hkpVehicleVelocityDamper::~hkpVehicleVelocityDamper(void);

//public: static class hkClass const & hkpVehicleDefaultVelocityDamper::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultVelocityDamper@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDefaultVelocityDamper(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultVelocityDamper@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultVelocityDamper(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultVelocityDamper@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultVelocityDamper(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultVelocityDamper@@YAPBXXZ");
//};

//public: hkpVehicleDefaultVelocityDamper::hkpVehicleDefaultVelocityDamper(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultVelocityDamper@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84831188
//{
//    mangled_ppc("merged_84831188");
//};

//public: virtual hkpVehicleDefaultVelocityDamper::~hkpVehicleDefaultVelocityDamper(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultVelocityDamper@@UAA@XZ");
//};

//public: static void hkpVehicleVelocityDamper::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleVelocityDamper@@SAXPAX@Z");
//};

//public: static void * hkpVehicleVelocityDamper::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleVelocityDamper@@SAPAXIPAX@Z");
//};

//public: hkpVehicleVelocityDamper::hkpVehicleVelocityDamper(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleVelocityDamper@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848312A8
//{
//    mangled_ppc("merged_848312A8");
//};

//public: virtual hkpVehicleVelocityDamper::~hkpVehicleVelocityDamper(void)
//{
//    mangled_ppc("??1hkpVehicleVelocityDamper@@UAA@XZ");
//};

