/* ---------- headers */

#include "havok\hkputilities\hkpAngularDashpotActionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpAngularDashpotAction::Members[] =
{
    { "rotation", 0, 0, 13, 0, 0, 0, offsetof(hkpAngularDashpotAction, m_rotation), 0 },
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpAngularDashpotAction, m_strength), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpAngularDashpotAction, m_damping), 0 },
};

hkClass const hkpAngularDashpotActionClass(
    "hkpAngularDashpotAction", &hkpBinaryActionClass, sizeof(hkpAngularDashpotAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAngularDashpotAction::Members), 3,
    0, 0, 0, 0);

hkClass const & hkpAngularDashpotAction::staticClass()
{
    return hkpAngularDashpotActionClass;
}

void finishLoadedObjecthkpAngularDashpotAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAngularDashpotAction(flag);
}

void cleanupLoadedObjecthkpAngularDashpotAction(void * object)
{
    static_cast<hkpAngularDashpotAction *>(object)->~hkpAngularDashpotAction();
}

void const * getVtablehkpAngularDashpotAction()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpAngularDashpotAction)];
    } storage;
    new (storage.bytes) hkpAngularDashpotAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpAngularDashpotActionTypeInfo(
    "hkpAngularDashpotAction", finishLoadedObjecthkpAngularDashpotAction,
    cleanupLoadedObjecthkpAngularDashpotAction, getVtablehkpAngularDashpotAction());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpAngularDashpotAction::`RTTI Complete Object Locator'; // "??_R4hkpAngularDashpotAction@@6B@"
// hkpAngularDashpotAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpAngularDashpotAction@@8"
// hkpAngularDashpotAction::`RTTI Base Class Array'; // "??_R2hkpAngularDashpotAction@@8"
// hkpAngularDashpotAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpAngularDashpotAction@@8"
// class hkpAngularDashpotAction::`RTTI Type Descriptor'; // "??_R0?AVhkpAngularDashpotAction@@@8"
// class hkTypeInfo const hkpAngularDashpotActionTypeInfo; // "?hkpAngularDashpotActionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpAngularDashpotActionClass; // "?hkpAngularDashpotActionClass@@3VhkClass@@B"

// public: static class hkClass const & hkpAngularDashpotAction::staticClass(void);
// void finishLoadedObjecthkpAngularDashpotAction(void *, int);
// void cleanupLoadedObjecthkpAngularDashpotAction(void *);
// void const * getVtablehkpAngularDashpotAction(void);
// public: hkpAngularDashpotAction::hkpAngularDashpotAction(class hkFinishLoadedObjectFlag);
// merged_83F187D0;
// public: virtual hkpAngularDashpotAction::~hkpAngularDashpotAction(void);

//public: static class hkClass const & hkpAngularDashpotAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpAngularDashpotAction@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpAngularDashpotAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpAngularDashpotAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpAngularDashpotAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpAngularDashpotAction@@YAXPAX@Z");
//};

//void const * getVtablehkpAngularDashpotAction(void)
//{
//    mangled_ppc("?getVtablehkpAngularDashpotAction@@YAPBXXZ");
//};

//public: hkpAngularDashpotAction::hkpAngularDashpotAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpAngularDashpotAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F187D0
//{
//    mangled_ppc("merged_83F187D0");
//};

//public: virtual hkpAngularDashpotAction::~hkpAngularDashpotAction(void)
//{
//    mangled_ppc("??1hkpAngularDashpotAction@@UAA@XZ");
//};

