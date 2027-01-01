/* ---------- headers */

#include "havok\hkputilities\hkpMotorActionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpMotorAction::Members[] =
{
    { "axis", 0, 0, 12, 0, 0, 0, offsetof(hkpMotorAction, m_axis), 0 },
    { "spinRate", 0, 0, 11, 0, 0, 0, offsetof(hkpMotorAction, m_spinRate), 0 },
    { "gain", 0, 0, 11, 0, 0, 0, offsetof(hkpMotorAction, m_gain), 0 },
    { "active", 0, 0, 1, 0, 0, 0, offsetof(hkpMotorAction, m_active), 0 }
};

hkClass const hkpMotorActionClass(
    "hkpMotorAction", &hkpUnaryActionClass, sizeof(hkpMotorAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMotorAction::Members), 4,
    0, 0, 0, 0);

hkClass const & hkpMotorAction::staticClass()
{
    return hkpMotorActionClass;
}

void finishLoadedObjecthkpMotorAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMotorAction(flag);
}

void cleanupLoadedObjecthkpMotorAction(void * object)
{
    static_cast<hkpMotorAction *>(object)->~hkpMotorAction();
}

void const * getVtablehkpMotorAction()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMotorAction)];
    } storage;
    new (storage.bytes) hkpMotorAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMotorActionTypeInfo("hkpMotorAction", finishLoadedObjecthkpMotorAction, cleanupLoadedObjecthkpMotorAction, getVtablehkpMotorAction());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpMotorAction::Members; // "?Members@hkpMotorAction@@2QBUhkInternalClassMember@@B"
// const hkpMotorAction::`RTTI Complete Object Locator'; // "??_R4hkpMotorAction@@6B@"
// hkpMotorAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMotorAction@@8"
// hkpMotorAction::`RTTI Base Class Array'; // "??_R2hkpMotorAction@@8"
// hkpMotorAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMotorAction@@8"
// class hkpMotorAction::`RTTI Type Descriptor'; // "??_R0?AVhkpMotorAction@@@8"
// class hkTypeInfo const hkpMotorActionTypeInfo; // "?hkpMotorActionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpMotorActionClass; // "?hkpMotorActionClass@@3VhkClass@@B"

// public: static class hkClass const & hkpMotorAction::staticClass(void);
// void finishLoadedObjecthkpMotorAction(void *, int);
// void cleanupLoadedObjecthkpMotorAction(void *);
// void const * getVtablehkpMotorAction(void);
// public: hkpMotorAction::hkpMotorAction(class hkFinishLoadedObjectFlag);
// merged_83F166F8;
// public: virtual hkpMotorAction::~hkpMotorAction(void);

//public: static class hkClass const & hkpMotorAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMotorAction@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMotorAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMotorAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMotorAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMotorAction@@YAXPAX@Z");
//};

//void const * getVtablehkpMotorAction(void)
//{
//    mangled_ppc("?getVtablehkpMotorAction@@YAPBXXZ");
//};

//public: hkpMotorAction::hkpMotorAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMotorAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F166F8
//{
//    mangled_ppc("merged_83F166F8");
//};

//public: virtual hkpMotorAction::~hkpMotorAction(void)
//{
//    mangled_ppc("??1hkpMotorAction@@UAA@XZ");
//};

