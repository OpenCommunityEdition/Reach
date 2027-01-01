/* ---------- headers */

#include "havok\hkpdynamics\hkpSpringDamperConstraintMotorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSpringDamperConstraintMotorClass_Members[] =
{
    { "springConstant", 0, 0, 11, 0, 0, 0, offsetof(hkpSpringDamperConstraintMotor, m_springConstant), 0 },
    { "springDamping", 0, 0, 11, 0, 0, 0, offsetof(hkpSpringDamperConstraintMotor, m_springDamping), 0 }
};

hkClass const hkpSpringDamperConstraintMotorClass(
    "hkpSpringDamperConstraintMotor", &hkpLimitedForceConstraintMotorClass, sizeof(hkpSpringDamperConstraintMotor), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSpringDamperConstraintMotorClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSpringDamperConstraintMotor::staticClass()
{
    return hkpSpringDamperConstraintMotorClass;
}

void finishLoadedObjecthkpSpringDamperConstraintMotor(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSpringDamperConstraintMotor(flag);
}

void cleanupLoadedObjecthkpSpringDamperConstraintMotor(void * object)
{
    static_cast<hkpSpringDamperConstraintMotor *>(object)->~hkpSpringDamperConstraintMotor();
}

void const * getVtablehkpSpringDamperConstraintMotor()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSpringDamperConstraintMotor)];
    } storage;
    new (storage.bytes) hkpSpringDamperConstraintMotor(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSpringDamperConstraintMotorTypeInfo("hkpSpringDamperConstraintMotor", finishLoadedObjecthkpSpringDamperConstraintMotor, cleanupLoadedObjecthkpSpringDamperConstraintMotor, getVtablehkpSpringDamperConstraintMotor());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSpringDamperConstraintMotor::`RTTI Complete Object Locator'; // "??_R4hkpSpringDamperConstraintMotor@@6B@"
// hkpSpringDamperConstraintMotor::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSpringDamperConstraintMotor@@8"
// hkpSpringDamperConstraintMotor::`RTTI Base Class Array'; // "??_R2hkpSpringDamperConstraintMotor@@8"
// hkpSpringDamperConstraintMotor::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSpringDamperConstraintMotor@@8"
// class hkpSpringDamperConstraintMotor::`RTTI Type Descriptor'; // "??_R0?AVhkpSpringDamperConstraintMotor@@@8"
// class hkClass const hkpSpringDamperConstraintMotorClass; // "?hkpSpringDamperConstraintMotorClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSpringDamperConstraintMotorTypeInfo; // "?hkpSpringDamperConstraintMotorTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSpringDamperConstraintMotor::staticClass(void);
// void finishLoadedObjecthkpSpringDamperConstraintMotor(void *, int);
// void cleanupLoadedObjecthkpSpringDamperConstraintMotor(void *);
// void const * getVtablehkpSpringDamperConstraintMotor(void);
// public: hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor(class hkFinishLoadedObjectFlag);
// merged_84010C00;
// public: virtual hkpSpringDamperConstraintMotor::~hkpSpringDamperConstraintMotor(void);

//public: static class hkClass const & hkpSpringDamperConstraintMotor::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSpringDamperConstraintMotor@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSpringDamperConstraintMotor(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSpringDamperConstraintMotor@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSpringDamperConstraintMotor(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSpringDamperConstraintMotor@@YAXPAX@Z");
//};

//void const * getVtablehkpSpringDamperConstraintMotor(void)
//{
//    mangled_ppc("?getVtablehkpSpringDamperConstraintMotor@@YAPBXXZ");
//};

//public: hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSpringDamperConstraintMotor@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84010C00
//{
//    mangled_ppc("merged_84010C00");
//};

//public: virtual hkpSpringDamperConstraintMotor::~hkpSpringDamperConstraintMotor(void)
//{
//    mangled_ppc("??1hkpSpringDamperConstraintMotor@@UAA@XZ");
//};

