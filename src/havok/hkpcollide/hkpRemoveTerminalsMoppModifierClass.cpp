#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkpcollide\hkpRemoveTerminalsMoppModifierClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkpRemoveTerminalsMoppModifier::Members[] =
{
    { "removeInfo", 0, 0, 22, 8, 0, 0, offsetof(hkpRemoveTerminalsMoppModifier, m_removeInfo), 0 },
    { "tempShapesToRemove", 0, 0, 20, 0, 0, 1024, offsetof(hkpRemoveTerminalsMoppModifier, m_tempShapesToRemove), 0 }
};

hkClass const hkpRemoveTerminalsMoppModifierClass(
    "hkpRemoveTerminalsMoppModifier", &hkReferencedObjectClass, sizeof(hkpRemoveTerminalsMoppModifier), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRemoveTerminalsMoppModifier::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpRemoveTerminalsMoppModifier::staticClass()
{
    return hkpRemoveTerminalsMoppModifierClass;
}

void finishLoadedObjecthkpRemoveTerminalsMoppModifier(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRemoveTerminalsMoppModifier(flag);
}

void cleanupLoadedObjecthkpRemoveTerminalsMoppModifier(void * object)
{
    static_cast<hkpRemoveTerminalsMoppModifier *>(object)->~hkpRemoveTerminalsMoppModifier();
}

void const * getVtablehkpRemoveTerminalsMoppModifier()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRemoveTerminalsMoppModifier)];
    } storage;
    new (storage.bytes) hkpRemoveTerminalsMoppModifier(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRemoveTerminalsMoppModifierTypeInfo("hkpRemoveTerminalsMoppModifier", finishLoadedObjecthkpRemoveTerminalsMoppModifier, cleanupLoadedObjecthkpRemoveTerminalsMoppModifier, getVtablehkpRemoveTerminalsMoppModifier());


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpRemoveTerminalsMoppModifier::Members; // "?Members@hkpRemoveTerminalsMoppModifier@@2QBUhkInternalClassMember@@B"
// const hkpRemoveTerminalsMoppModifier::`vftable'{for `hkpMoppModifier'}; // "??_7hkpRemoveTerminalsMoppModifier@@6BhkpMoppModifier@@@"
// const hkpRemoveTerminalsMoppModifier::`vftable'{for `hkReferencedObject'}; // "??_7hkpRemoveTerminalsMoppModifier@@6BhkReferencedObject@@@"
// const hkpRemoveTerminalsMoppModifier::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpRemoveTerminalsMoppModifier@@6BhkReferencedObject@@@"
// hkpRemoveTerminalsMoppModifier::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRemoveTerminalsMoppModifier@@8"
// hkpRemoveTerminalsMoppModifier::`RTTI Base Class Array'; // "??_R2hkpRemoveTerminalsMoppModifier@@8"
// hkpRemoveTerminalsMoppModifier::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRemoveTerminalsMoppModifier@@8"
// hkpMoppModifier::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@hkpMoppModifier@@8"
// hkpMoppModifier::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMoppModifier@@8"
// hkpMoppModifier::`RTTI Base Class Array'; // "??_R2hkpMoppModifier@@8"
// hkpMoppModifier::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMoppModifier@@8"
// const hkpRemoveTerminalsMoppModifier::`RTTI Complete Object Locator'{for `hkpMoppModifier'}; // "??_R4hkpRemoveTerminalsMoppModifier@@6BhkpMoppModifier@@@"
// const hkpMoppModifier::`RTTI Complete Object Locator'; // "??_R4hkpMoppModifier@@6B@"
// class hkpRemoveTerminalsMoppModifier::`RTTI Type Descriptor'; // "??_R0?AVhkpRemoveTerminalsMoppModifier@@@8"
// class hkpMoppModifier::`RTTI Type Descriptor'; // "??_R0?AVhkpMoppModifier@@@8"
// class hkClass const hkpRemoveTerminalsMoppModifierClass; // "?hkpRemoveTerminalsMoppModifierClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRemoveTerminalsMoppModifierTypeInfo; // "?hkpRemoveTerminalsMoppModifierTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRemoveTerminalsMoppModifier::staticClass(void);
// void finishLoadedObjecthkpRemoveTerminalsMoppModifier(void *, int);
// void cleanupLoadedObjecthkpRemoveTerminalsMoppModifier(void *);
// void const * getVtablehkpRemoveTerminalsMoppModifier(void);
// public: static void * hkpRemoveTerminalsMoppModifier::operator new(unsigned int, void *);
// public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkFinishLoadedObjectFlag);
// merged_83F76C70;
// public: static void hkpRemoveTerminalsMoppModifier::operator delete(void *);
// public: hkpMoppModifier::hkpMoppModifier(void);
// merged_83F76D30;
// public: virtual hkpMoppModifier::~hkpMoppModifier(void);
// [thunk]: public: virtual void * hkpRemoveTerminalsMoppModifier::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpRemoveTerminalsMoppModifier::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRemoveTerminalsMoppModifier@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRemoveTerminalsMoppModifier(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRemoveTerminalsMoppModifier@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRemoveTerminalsMoppModifier(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRemoveTerminalsMoppModifier@@YAXPAX@Z");
//};

//void const * getVtablehkpRemoveTerminalsMoppModifier(void)
//{
//    mangled_ppc("?getVtablehkpRemoveTerminalsMoppModifier@@YAPBXXZ");
//};

//public: static void * hkpRemoveTerminalsMoppModifier::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpRemoveTerminalsMoppModifier@@SAPAXIPAX@Z");
//};

//public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpRemoveTerminalsMoppModifier@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F76C70
//{
//    mangled_ppc("merged_83F76C70");
//};

//public: static void hkpRemoveTerminalsMoppModifier::operator delete(void *)
//{
//    mangled_ppc("??3hkpRemoveTerminalsMoppModifier@@SAXPAX@Z");
//};

//public: hkpMoppModifier::hkpMoppModifier(void)
//{
//    mangled_ppc("??0hkpMoppModifier@@QAA@XZ");
//};

//merged_83F76D30
//{
//    mangled_ppc("merged_83F76D30");
//};

//public: virtual hkpMoppModifier::~hkpMoppModifier(void)
//{
//    mangled_ppc("??1hkpMoppModifier@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpRemoveTerminalsMoppModifier::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRemoveTerminalsMoppModifier@@W7AAPAXI@Z");
//};

