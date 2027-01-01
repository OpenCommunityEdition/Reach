/* ---------- headers */

#include "havok\hkputilities\hkpReorientActionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpReorientActionClass_Members[] =
{
    { "rotationAxis", 0, 0, 12, 0, 0, 0, offsetof(hkpReorientAction, m_rotationAxis), 0 },
    { "upAxis", 0, 0, 12, 0, 0, 0, offsetof(hkpReorientAction, m_upAxis), 0 },
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpReorientAction, m_strength), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpReorientAction, m_damping), 0 }
};

hkClass const hkpReorientActionClass(
    "hkpReorientAction", &hkpUnaryActionClass, sizeof(hkpReorientAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpReorientActionClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpReorientAction::staticClass()
{
    return hkpReorientActionClass;
}

void finishLoadedObjecthkpReorientAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpReorientAction(flag);
}

void cleanupLoadedObjecthkpReorientAction(void * object)
{
    static_cast<hkpReorientAction *>(object)->~hkpReorientAction();
}

void const * getVtablehkpReorientAction()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpReorientAction)];
    } storage;
    new (storage.bytes) hkpReorientAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpReorientActionTypeInfo("hkpReorientAction", finishLoadedObjecthkpReorientAction, cleanupLoadedObjecthkpReorientAction, getVtablehkpReorientAction());

/* ---------- reverse engineering */

// const hkpReorientAction::`RTTI Complete Object Locator'; // "??_R4hkpReorientAction@@6B@"
// hkpReorientAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpReorientAction@@8"
// hkpReorientAction::`RTTI Base Class Array'; // "??_R2hkpReorientAction@@8"
// hkpReorientAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpReorientAction@@8"
// hkpUnaryAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpUnaryAction@@8"
// hkpUnaryAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpUnaryAction@@8"
// hkpUnaryAction::`RTTI Base Class Array'; // "??_R2hkpUnaryAction@@8"
// const hkpUnaryAction::`RTTI Complete Object Locator'; // "??_R4hkpUnaryAction@@6B@"
// class hkpReorientAction::`RTTI Type Descriptor'; // "??_R0?AVhkpReorientAction@@@8"
// class hkpUnaryAction::`RTTI Type Descriptor'; // "??_R0?AVhkpUnaryAction@@@8"
// class hkTypeInfo const hkpReorientActionTypeInfo; // "?hkpReorientActionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpReorientActionClass; // "?hkpReorientActionClass@@3VhkClass@@B"

// public: static class hkClass const & hkpReorientAction::staticClass(void);
// void finishLoadedObjecthkpReorientAction(void *, int);
// void cleanupLoadedObjecthkpReorientAction(void *);
// void const * getVtablehkpReorientAction(void);
// public: hkpReorientAction::hkpReorientAction(class hkFinishLoadedObjectFlag);
// public: virtual class hkClass const * hkpUnaryAction::getClassType(void) const;
// public: hkpUnaryAction::hkpUnaryAction(class hkFinishLoadedObjectFlag);
// merged_83F152D0;
// merged_83F15318;
// public: virtual hkpReorientAction::~hkpReorientAction(void);

//public: static class hkClass const & hkpReorientAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpReorientAction@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpReorientAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpReorientAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpReorientAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpReorientAction@@YAXPAX@Z");
//};

//void const * getVtablehkpReorientAction(void)
//{
//    mangled_ppc("?getVtablehkpReorientAction@@YAPBXXZ");
//};

//public: hkpReorientAction::hkpReorientAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpReorientAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual class hkClass const * hkpUnaryAction::getClassType(void) const
//{
//    mangled_ppc("?getClassType@hkpUnaryAction@@UBAPBVhkClass@@XZ");
//};

//public: hkpUnaryAction::hkpUnaryAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpUnaryAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F152D0
//{
//    mangled_ppc("merged_83F152D0");
//};

//merged_83F15318
//{
//    mangled_ppc("merged_83F15318");
//};

//public: virtual hkpReorientAction::~hkpReorientAction(void)
//{
//    mangled_ppc("??1hkpReorientAction@@UAA@XZ");
//};

