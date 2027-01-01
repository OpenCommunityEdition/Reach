/* ---------- headers */

#include "havok\hkpdynamics\hkpPositionConstraintMotorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpPositionConstraintMotorClass_Members[] =
{
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpPositionConstraintMotor, m_tau), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpPositionConstraintMotor, m_damping), 0 },
    { "proportionalRecoveryVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpPositionConstraintMotor, m_proportionalRecoveryVelocity), 0 },
    { "constantRecoveryVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpPositionConstraintMotor, m_constantRecoveryVelocity), 0 }
};

hkClass const hkpPositionConstraintMotorClass(
    "hkpPositionConstraintMotor", &hkpLimitedForceConstraintMotorClass, sizeof(hkpPositionConstraintMotor), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPositionConstraintMotorClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpPositionConstraintMotor::staticClass()
{
    return hkpPositionConstraintMotorClass;
}

void finishLoadedObjecthkpPositionConstraintMotor(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPositionConstraintMotor(flag);
}

void cleanupLoadedObjecthkpPositionConstraintMotor(void * object)
{
    static_cast<hkpPositionConstraintMotor *>(object)->~hkpPositionConstraintMotor();
}

void const * getVtablehkpPositionConstraintMotor()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPositionConstraintMotor)];
    } storage;
    new (storage.bytes) hkpPositionConstraintMotor(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPositionConstraintMotorTypeInfo("hkpPositionConstraintMotor", finishLoadedObjecthkpPositionConstraintMotor, cleanupLoadedObjecthkpPositionConstraintMotor, getVtablehkpPositionConstraintMotor());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpPositionConstraintMotor::`RTTI Complete Object Locator'; // "??_R4hkpPositionConstraintMotor@@6B@"
// hkpPositionConstraintMotor::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPositionConstraintMotor@@8"
// hkpPositionConstraintMotor::`RTTI Base Class Array'; // "??_R2hkpPositionConstraintMotor@@8"
// hkpPositionConstraintMotor::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPositionConstraintMotor@@8"
// class hkpPositionConstraintMotor::`RTTI Type Descriptor'; // "??_R0?AVhkpPositionConstraintMotor@@@8"
// class hkClass const hkpPositionConstraintMotorClass; // "?hkpPositionConstraintMotorClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPositionConstraintMotorTypeInfo; // "?hkpPositionConstraintMotorTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPositionConstraintMotor::staticClass(void);
// void finishLoadedObjecthkpPositionConstraintMotor(void *, int);
// void cleanupLoadedObjecthkpPositionConstraintMotor(void *);
// void const * getVtablehkpPositionConstraintMotor(void);
// public: hkpPositionConstraintMotor::hkpPositionConstraintMotor(class hkFinishLoadedObjectFlag);
// merged_840113C8;
// public: virtual hkpPositionConstraintMotor::~hkpPositionConstraintMotor(void);

//public: static class hkClass const & hkpPositionConstraintMotor::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPositionConstraintMotor@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPositionConstraintMotor(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPositionConstraintMotor@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPositionConstraintMotor(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPositionConstraintMotor@@YAXPAX@Z");
//};

//void const * getVtablehkpPositionConstraintMotor(void)
//{
//    mangled_ppc("?getVtablehkpPositionConstraintMotor@@YAPBXXZ");
//};

//public: hkpPositionConstraintMotor::hkpPositionConstraintMotor(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPositionConstraintMotor@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840113C8
//{
//    mangled_ppc("merged_840113C8");
//};

//public: virtual hkpPositionConstraintMotor::~hkpPositionConstraintMotor(void)
//{
//    mangled_ppc("??1hkpPositionConstraintMotor@@UAA@XZ");
//};

