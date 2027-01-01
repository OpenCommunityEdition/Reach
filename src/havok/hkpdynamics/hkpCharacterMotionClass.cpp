/* ---------- headers */

#include "havok\hkpdynamics\hkpCharacterMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpCharacterMotionClass(
    "hkpCharacterMotion", &hkpMotionClass, sizeof(hkpCharacterMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpCharacterMotion::staticClass()
{
    return hkpCharacterMotionClass;
}

void finishLoadedObjecthkpCharacterMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCharacterMotion(flag);
}

void cleanupLoadedObjecthkpCharacterMotion(void * object)
{
    static_cast<hkpCharacterMotion *>(object)->~hkpCharacterMotion();
}

void const * getVtablehkpCharacterMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpCharacterMotion)];
    } storage;
    new (storage.bytes) hkpCharacterMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCharacterMotionTypeInfo(
    "hkpCharacterMotion", finishLoadedObjecthkpCharacterMotion,
    cleanupLoadedObjecthkpCharacterMotion, getVtablehkpCharacterMotion());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpCharacterMotion::`RTTI Complete Object Locator'; // "??_R4hkpCharacterMotion@@6B@"
// hkpCharacterMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCharacterMotion@@8"
// hkpCharacterMotion::`RTTI Base Class Array'; // "??_R2hkpCharacterMotion@@8"
// hkpCharacterMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCharacterMotion@@8"
// class hkpCharacterMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpCharacterMotion@@@8"
// class hkClass const hkpCharacterMotionClass; // "?hkpCharacterMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCharacterMotionTypeInfo; // "?hkpCharacterMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCharacterMotion::staticClass(void);
// void finishLoadedObjecthkpCharacterMotion(void *, int);
// void cleanupLoadedObjecthkpCharacterMotion(void *);
// void const * getVtablehkpCharacterMotion(void);
// public: hkpCharacterMotion::hkpCharacterMotion(class hkFinishLoadedObjectFlag);
// merged_840129F0;
// public: virtual hkpCharacterMotion::~hkpCharacterMotion(void);

//public: static class hkClass const & hkpCharacterMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCharacterMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCharacterMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCharacterMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCharacterMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCharacterMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpCharacterMotion(void)
//{
//    mangled_ppc("?getVtablehkpCharacterMotion@@YAPBXXZ");
//};

//public: hkpCharacterMotion::hkpCharacterMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCharacterMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840129F0
//{
//    mangled_ppc("merged_840129F0");
//};

//public: virtual hkpCharacterMotion::~hkpCharacterMotion(void)
//{
//    mangled_ppc("??1hkpCharacterMotion@@UAA@XZ");
//};

