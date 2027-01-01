/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintChainInstanceActionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpConstraintChainInstanceActionClass_Members[] =
{
    { "constraintInstance", &hkpConstraintChainInstanceClass, 0, 20, 25, 0, 0, offsetof(hkpConstraintChainInstanceAction, m_constraintInstance), 0 }
};

hkClass const hkpConstraintChainInstanceActionClass(
    "hkpConstraintChainInstanceAction", &hkpActionClass, sizeof(hkpConstraintChainInstanceAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConstraintChainInstanceActionClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpConstraintChainInstanceAction::staticClass()
{
    return hkpConstraintChainInstanceActionClass;
}

void finishLoadedObjecthkpConstraintChainInstanceAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConstraintChainInstanceAction(flag);
}

void cleanupLoadedObjecthkpConstraintChainInstanceAction(void * object)
{
    static_cast<hkpConstraintChainInstanceAction *>(object)->~hkpConstraintChainInstanceAction();
}

void const * getVtablehkpConstraintChainInstanceAction()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConstraintChainInstanceAction)];
    } storage;
    new (storage.bytes) hkpConstraintChainInstanceAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConstraintChainInstanceActionTypeInfo("hkpConstraintChainInstanceAction", finishLoadedObjecthkpConstraintChainInstanceAction, cleanupLoadedObjecthkpConstraintChainInstanceAction, getVtablehkpConstraintChainInstanceAction());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConstraintChainInstanceAction::`RTTI Complete Object Locator'; // "??_R4hkpConstraintChainInstanceAction@@6B@"
// hkpConstraintChainInstanceAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintChainInstanceAction@@8"
// hkpConstraintChainInstanceAction::`RTTI Base Class Array'; // "??_R2hkpConstraintChainInstanceAction@@8"
// hkpConstraintChainInstanceAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintChainInstanceAction@@8"
// class hkpConstraintChainInstanceAction::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintChainInstanceAction@@@8"
// class hkClass const hkpConstraintChainInstanceActionClass; // "?hkpConstraintChainInstanceActionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConstraintChainInstanceActionTypeInfo; // "?hkpConstraintChainInstanceActionTypeInfo@@3VhkTypeInfo@@B"

// protected: static class hkClass const & hkpConstraintChainInstanceAction::staticClass(void);
// void finishLoadedObjecthkpConstraintChainInstanceAction(void *, int);
// void cleanupLoadedObjecthkpConstraintChainInstanceAction(void *);
// void const * getVtablehkpConstraintChainInstanceAction(void);
// public: hkpConstraintChainInstanceAction::hkpConstraintChainInstanceAction(class hkFinishLoadedObjectFlag);
// merged_840125D0;
// public: virtual hkpConstraintChainInstanceAction::~hkpConstraintChainInstanceAction(void);

//protected: static class hkClass const & hkpConstraintChainInstanceAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConstraintChainInstanceAction@@KAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConstraintChainInstanceAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConstraintChainInstanceAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConstraintChainInstanceAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConstraintChainInstanceAction@@YAXPAX@Z");
//};

//void const * getVtablehkpConstraintChainInstanceAction(void)
//{
//    mangled_ppc("?getVtablehkpConstraintChainInstanceAction@@YAPBXXZ");
//};

//public: hkpConstraintChainInstanceAction::hkpConstraintChainInstanceAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConstraintChainInstanceAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840125D0
//{
//    mangled_ppc("merged_840125D0");
//};

//public: virtual hkpConstraintChainInstanceAction::~hkpConstraintChainInstanceAction(void)
//{
//    mangled_ppc("??1hkpConstraintChainInstanceAction@@UAA@XZ");
//};

