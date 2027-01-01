/* ---------- headers */

#include "havok\hkpdynamics\hkpFixedRigidMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpFixedRigidMotionClass(
    "hkpFixedRigidMotion", &hkpKeyframedRigidMotionClass, sizeof(hkpFixedRigidMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpFixedRigidMotion::staticClass()
{
    return hkpFixedRigidMotionClass;
}

void finishLoadedObjecthkpFixedRigidMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpFixedRigidMotion(flag);
}

void cleanupLoadedObjecthkpFixedRigidMotion(void * object)
{
    static_cast<hkpFixedRigidMotion *>(object)->~hkpFixedRigidMotion();
}

void const * getVtablehkpFixedRigidMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpFixedRigidMotion)];
    } storage;
    new (storage.bytes) hkpFixedRigidMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpFixedRigidMotionTypeInfo(
    "hkpFixedRigidMotion", finishLoadedObjecthkpFixedRigidMotion,
    cleanupLoadedObjecthkpFixedRigidMotion, getVtablehkpFixedRigidMotion());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpFixedRigidMotion::`RTTI Complete Object Locator'; // "??_R4hkpFixedRigidMotion@@6B@"
// hkpFixedRigidMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpFixedRigidMotion@@8"
// hkpFixedRigidMotion::`RTTI Base Class Array'; // "??_R2hkpFixedRigidMotion@@8"
// hkpFixedRigidMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpFixedRigidMotion@@8"
// class hkpFixedRigidMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpFixedRigidMotion@@@8"
// class hkClass const hkpFixedRigidMotionClass; // "?hkpFixedRigidMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpFixedRigidMotionTypeInfo; // "?hkpFixedRigidMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpFixedRigidMotion::staticClass(void);
// void finishLoadedObjecthkpFixedRigidMotion(void *, int);
// void cleanupLoadedObjecthkpFixedRigidMotion(void *);
// void const * getVtablehkpFixedRigidMotion(void);
// public: hkpFixedRigidMotion::hkpFixedRigidMotion(class hkFinishLoadedObjectFlag);
// merged_840121C8;
// public: virtual hkpFixedRigidMotion::~hkpFixedRigidMotion(void);

//public: static class hkClass const & hkpFixedRigidMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpFixedRigidMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpFixedRigidMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpFixedRigidMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpFixedRigidMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpFixedRigidMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpFixedRigidMotion(void)
//{
//    mangled_ppc("?getVtablehkpFixedRigidMotion@@YAPBXXZ");
//};

//public: hkpFixedRigidMotion::hkpFixedRigidMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpFixedRigidMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840121C8
//{
//    mangled_ppc("merged_840121C8");
//};

//public: virtual hkpFixedRigidMotion::~hkpFixedRigidMotion(void)
//{
//    mangled_ppc("??1hkpFixedRigidMotion@@UAA@XZ");
//};

