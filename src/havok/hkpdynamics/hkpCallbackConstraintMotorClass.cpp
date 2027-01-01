/* ---------- headers */

#include "havok\hkpdynamics\hkpCallbackConstraintMotorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const CallbackTypeItems[] =
{
    { hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER, "CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER" },
    { hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_USER_0, "CALLBACK_MOTOR_TYPE_USER_0" },
    { hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_USER_1, "CALLBACK_MOTOR_TYPE_USER_1" },
    { hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_USER_2, "CALLBACK_MOTOR_TYPE_USER_2" },
    { hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_USER_3, "CALLBACK_MOTOR_TYPE_USER_3" }
};

static hkInternalClassEnum const hkpCallbackConstraintMotorEnums[] =
{
    { "CallbackType", CallbackTypeItems, 5, 0, 0 }
};

hkClassEnum const * hkpCallbackConstraintMotorCallbackTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpCallbackConstraintMotorEnums);

static hkInternalClassMember hkpCallbackConstraintMotorClass_Members[] =
{
    { "callbackFunc", 0, 0, 20, 0, 0, 1024, offsetof(hkpCallbackConstraintMotor, m_callbackFunc), 0 },
    { "callbackType", 0, hkpCallbackConstraintMotorCallbackTypeEnum, 24, 8, 0, 0, offsetof(hkpCallbackConstraintMotor, m_callbackType), 0 },
    { "userData0", 0, 0, 30, 0, 0, 0, offsetof(hkpCallbackConstraintMotor, m_userData0), 0 },
    { "userData1", 0, 0, 30, 0, 0, 0, offsetof(hkpCallbackConstraintMotor, m_userData1), 0 },
    { "userData2", 0, 0, 30, 0, 0, 0, offsetof(hkpCallbackConstraintMotor, m_userData2), 0 }
};

hkClass const hkpCallbackConstraintMotorClass(
    "hkpCallbackConstraintMotor", &hkpLimitedForceConstraintMotorClass, sizeof(hkpCallbackConstraintMotor), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpCallbackConstraintMotorEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCallbackConstraintMotorClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpCallbackConstraintMotor::staticClass()
{
    return hkpCallbackConstraintMotorClass;
}

void finishLoadedObjecthkpCallbackConstraintMotor(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCallbackConstraintMotor(flag);
}

void cleanupLoadedObjecthkpCallbackConstraintMotor(void * object)
{
    static_cast<hkpCallbackConstraintMotor *>(object)->~hkpCallbackConstraintMotor();
}

void const * getVtablehkpCallbackConstraintMotor()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCallbackConstraintMotor)];
    } storage;
    new (storage.bytes) hkpCallbackConstraintMotor(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCallbackConstraintMotorTypeInfo("hkpCallbackConstraintMotor", finishLoadedObjecthkpCallbackConstraintMotor, cleanupLoadedObjecthkpCallbackConstraintMotor, getVtablehkpCallbackConstraintMotor());

/* ---------- reverse engineering */

// const hkpCallbackConstraintMotor::`RTTI Complete Object Locator'; // "??_R4hkpCallbackConstraintMotor@@6B@"
// hkpCallbackConstraintMotor::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCallbackConstraintMotor@@8"
// hkpCallbackConstraintMotor::`RTTI Base Class Array'; // "??_R2hkpCallbackConstraintMotor@@8"
// hkpCallbackConstraintMotor::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCallbackConstraintMotor@@8"
// class hkClassEnum const *const hkpCallbackConstraintMotorCallbackTypeEnum; // "?hkpCallbackConstraintMotorCallbackTypeEnum@@3PBVhkClassEnum@@B"
// class hkpCallbackConstraintMotor::`RTTI Type Descriptor'; // "??_R0?AVhkpCallbackConstraintMotor@@@8"
// class hkClass const hkpCallbackConstraintMotorClass; // "?hkpCallbackConstraintMotorClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCallbackConstraintMotorTypeInfo; // "?hkpCallbackConstraintMotorTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCallbackConstraintMotor::staticClass(void);
// void finishLoadedObjecthkpCallbackConstraintMotor(void *, int);
// void cleanupLoadedObjecthkpCallbackConstraintMotor(void *);
// void const * getVtablehkpCallbackConstraintMotor(void);
// public: hkpCallbackConstraintMotor::hkpCallbackConstraintMotor(class hkFinishLoadedObjectFlag);
// merged_84012BD0;
// public: virtual hkpCallbackConstraintMotor::~hkpCallbackConstraintMotor(void);
// public: hkEnum<enum hkpCallbackConstraintMotor::CallbackType, unsigned int>::hkEnum<enum hkpCallbackConstraintMotor::CallbackType, unsigned int>(void);

//public: static class hkClass const & hkpCallbackConstraintMotor::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCallbackConstraintMotor@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCallbackConstraintMotor(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCallbackConstraintMotor@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCallbackConstraintMotor(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCallbackConstraintMotor@@YAXPAX@Z");
//};

//void const * getVtablehkpCallbackConstraintMotor(void)
//{
//    mangled_ppc("?getVtablehkpCallbackConstraintMotor@@YAPBXXZ");
//};

//public: hkpCallbackConstraintMotor::hkpCallbackConstraintMotor(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCallbackConstraintMotor@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84012BD0
//{
//    mangled_ppc("merged_84012BD0");
//};

//public: virtual hkpCallbackConstraintMotor::~hkpCallbackConstraintMotor(void)
//{
//    mangled_ppc("??1hkpCallbackConstraintMotor@@UAA@XZ");
//};

//public: hkEnum<enum hkpCallbackConstraintMotor::CallbackType, unsigned int>::hkEnum<enum hkpCallbackConstraintMotor::CallbackType, unsigned int>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4CallbackType@hkpCallbackConstraintMotor@@I@@QAA@XZ");
//};

