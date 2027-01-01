/* ---------- headers */

#include "havok\hkpdynamics\hkpSphereMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpSphereMotionClass(
    "hkpSphereMotion", &hkpMotionClass, sizeof(hkpSphereMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpSphereMotion::staticClass()
{
    return hkpSphereMotionClass;
}

void finishLoadedObjecthkpSphereMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSphereMotion(flag);
}

void cleanupLoadedObjecthkpSphereMotion(void * object)
{
    static_cast<hkpSphereMotion *>(object)->~hkpSphereMotion();
}

void const * getVtablehkpSphereMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpSphereMotion)];
    } storage;
    new (storage.bytes) hkpSphereMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSphereMotionTypeInfo(
    "hkpSphereMotion", finishLoadedObjecthkpSphereMotion,
    cleanupLoadedObjecthkpSphereMotion, getVtablehkpSphereMotion());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSphereMotion::`RTTI Complete Object Locator'; // "??_R4hkpSphereMotion@@6B@"
// hkpSphereMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSphereMotion@@8"
// hkpSphereMotion::`RTTI Base Class Array'; // "??_R2hkpSphereMotion@@8"
// hkpSphereMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSphereMotion@@8"
// class hkpSphereMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpSphereMotion@@@8"
// class hkClass const hkpSphereMotionClass; // "?hkpSphereMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSphereMotionTypeInfo; // "?hkpSphereMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSphereMotion::staticClass(void);
// void finishLoadedObjecthkpSphereMotion(void *, int);
// void cleanupLoadedObjecthkpSphereMotion(void *);
// void const * getVtablehkpSphereMotion(void);
// public: hkpSphereMotion::hkpSphereMotion(class hkFinishLoadedObjectFlag);
// merged_84010DD8;
// public: virtual hkpSphereMotion::~hkpSphereMotion(void);

//public: static class hkClass const & hkpSphereMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSphereMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSphereMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSphereMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSphereMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSphereMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpSphereMotion(void)
//{
//    mangled_ppc("?getVtablehkpSphereMotion@@YAPBXXZ");
//};

//public: hkpSphereMotion::hkpSphereMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSphereMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84010DD8
//{
//    mangled_ppc("merged_84010DD8");
//};

//public: virtual hkpSphereMotion::~hkpSphereMotion(void)
//{
//    mangled_ppc("??1hkpSphereMotion@@UAA@XZ");
//};

