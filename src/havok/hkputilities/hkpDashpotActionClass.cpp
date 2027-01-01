/* ---------- headers */

#include "havok\hkputilities\hkpDashpotActionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpDashpotAction::Members[] =
{
    { "point", 0, 0, 12, 0, 2, 0, offsetof(hkpDashpotAction, m_point), 0 },
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpDashpotAction, m_strength), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpDashpotAction, m_damping), 0 },
    { "impulse", 0, 0, 12, 0, 0, 0, offsetof(hkpDashpotAction, m_impulse), 0 },
};

hkClass const hkpDashpotActionClass(
    "hkpDashpotAction", &hkpBinaryActionClass, sizeof(hkpDashpotAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDashpotAction::Members), 4,
    0, 0, 0, 0);

hkClass const & hkpDashpotAction::staticClass()
{
    return hkpDashpotActionClass;
}

void finishLoadedObjecthkpDashpotAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDashpotAction(flag);
}

void cleanupLoadedObjecthkpDashpotAction(void * object)
{
    static_cast<hkpDashpotAction *>(object)->~hkpDashpotAction();
}

void const * getVtablehkpDashpotAction()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpDashpotAction)];
    } storage;
    new (storage.bytes) hkpDashpotAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDashpotActionTypeInfo(
    "hkpDashpotAction", finishLoadedObjecthkpDashpotAction,
    cleanupLoadedObjecthkpDashpotAction, getVtablehkpDashpotAction());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpDashpotAction::Members; // "?Members@hkpDashpotAction@@2QBUhkInternalClassMember@@B"
// const hkpDashpotAction::`RTTI Complete Object Locator'; // "??_R4hkpDashpotAction@@6B@"
// hkpDashpotAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDashpotAction@@8"
// hkpDashpotAction::`RTTI Base Class Array'; // "??_R2hkpDashpotAction@@8"
// hkpDashpotAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDashpotAction@@8"
// class hkpDashpotAction::`RTTI Type Descriptor'; // "??_R0?AVhkpDashpotAction@@@8"
// class hkTypeInfo const hkpDashpotActionTypeInfo; // "?hkpDashpotActionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpDashpotActionClass; // "?hkpDashpotActionClass@@3VhkClass@@B"

// public: static class hkClass const & hkpDashpotAction::staticClass(void);
// void finishLoadedObjecthkpDashpotAction(void *, int);
// void cleanupLoadedObjecthkpDashpotAction(void *);
// void const * getVtablehkpDashpotAction(void);
// public: hkpDashpotAction::hkpDashpotAction(class hkFinishLoadedObjectFlag);
// merged_83F181B0;
// public: virtual hkpDashpotAction::~hkpDashpotAction(void);

//public: static class hkClass const & hkpDashpotAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpDashpotAction@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpDashpotAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDashpotAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDashpotAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDashpotAction@@YAXPAX@Z");
//};

//void const * getVtablehkpDashpotAction(void)
//{
//    mangled_ppc("?getVtablehkpDashpotAction@@YAPBXXZ");
//};

//public: hkpDashpotAction::hkpDashpotAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpDashpotAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F181B0
//{
//    mangled_ppc("merged_83F181B0");
//};

//public: virtual hkpDashpotAction::~hkpDashpotAction(void)
//{
//    mangled_ppc("??1hkpDashpotAction@@UAA@XZ");
//};

