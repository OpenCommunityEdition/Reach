/* ---------- headers */

#include "havok\hkpdynamics\hkpKeyframedRigidMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpKeyframedRigidMotionClass(
    "hkpKeyframedRigidMotion", &hkpMotionClass, sizeof(hkpKeyframedRigidMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpKeyframedRigidMotion::staticClass()
{
    return hkpKeyframedRigidMotionClass;
}

void finishLoadedObjecthkpKeyframedRigidMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpKeyframedRigidMotion(flag);
}

void cleanupLoadedObjecthkpKeyframedRigidMotion(void * object)
{
    static_cast<hkpKeyframedRigidMotion *>(object)->~hkpKeyframedRigidMotion();
}

void const * getVtablehkpKeyframedRigidMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpKeyframedRigidMotion)];
    } storage;
    new (storage.bytes) hkpKeyframedRigidMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpKeyframedRigidMotionTypeInfo(
    "hkpKeyframedRigidMotion", finishLoadedObjecthkpKeyframedRigidMotion,
    cleanupLoadedObjecthkpKeyframedRigidMotion, getVtablehkpKeyframedRigidMotion());

hkClass const hkpMaxSizeMotionClass(
    "hkpMaxSizeMotion", &hkpKeyframedRigidMotionClass, sizeof(hkpMaxSizeMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpMaxSizeMotion::staticClass()
{
    return hkpMaxSizeMotionClass;
}

void finishLoadedObjecthkpMaxSizeMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMaxSizeMotion(flag);
}

void cleanupLoadedObjecthkpMaxSizeMotion(void * object)
{
    static_cast<hkpMaxSizeMotion *>(object)->~hkpMaxSizeMotion();
}

void const * getVtablehkpMaxSizeMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpMaxSizeMotion)];
    } storage;
    new (storage.bytes) hkpMaxSizeMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMaxSizeMotionTypeInfo(
    "hkpMaxSizeMotion", finishLoadedObjecthkpMaxSizeMotion,
    cleanupLoadedObjecthkpMaxSizeMotion, getVtablehkpMaxSizeMotion());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpKeyframedRigidMotion::`RTTI Complete Object Locator'; // "??_R4hkpKeyframedRigidMotion@@6B@"
// hkpKeyframedRigidMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpKeyframedRigidMotion@@8"
// hkpKeyframedRigidMotion::`RTTI Base Class Array'; // "??_R2hkpKeyframedRigidMotion@@8"
// hkpKeyframedRigidMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpKeyframedRigidMotion@@8"
// const hkpMaxSizeMotion::`RTTI Complete Object Locator'; // "??_R4hkpMaxSizeMotion@@6B@"
// hkpMaxSizeMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMaxSizeMotion@@8"
// hkpMaxSizeMotion::`RTTI Base Class Array'; // "??_R2hkpMaxSizeMotion@@8"
// hkpMaxSizeMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMaxSizeMotion@@8"
// class hkpKeyframedRigidMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpKeyframedRigidMotion@@@8"
// class hkpMaxSizeMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpMaxSizeMotion@@@8"
// class hkClass const hkpKeyframedRigidMotionClass; // "?hkpKeyframedRigidMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpKeyframedRigidMotionTypeInfo; // "?hkpKeyframedRigidMotionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpMaxSizeMotionClass; // "?hkpMaxSizeMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMaxSizeMotionTypeInfo; // "?hkpMaxSizeMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpKeyframedRigidMotion::staticClass(void);
// public: static class hkClass const & hkpMaxSizeMotion::staticClass(void);
// void finishLoadedObjecthkpKeyframedRigidMotion(void *, int);
// void cleanupLoadedObjecthkpKeyframedRigidMotion(void *);
// void const * getVtablehkpKeyframedRigidMotion(void);
// void finishLoadedObjecthkpMaxSizeMotion(void *, int);
// void cleanupLoadedObjecthkpMaxSizeMotion(void *);
// void const * getVtablehkpMaxSizeMotion(void);
// public: hkpKeyframedRigidMotion::hkpKeyframedRigidMotion(class hkFinishLoadedObjectFlag);
// merged_840119E8;
// public: hkpMaxSizeMotion::hkpMaxSizeMotion(class hkFinishLoadedObjectFlag);
// merged_84011A78;
// public: virtual hkpMaxSizeMotion::~hkpMaxSizeMotion(void);

//public: static class hkClass const & hkpKeyframedRigidMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpKeyframedRigidMotion@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpMaxSizeMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMaxSizeMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpKeyframedRigidMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpKeyframedRigidMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpKeyframedRigidMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpKeyframedRigidMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpKeyframedRigidMotion(void)
//{
//    mangled_ppc("?getVtablehkpKeyframedRigidMotion@@YAPBXXZ");
//};

//void finishLoadedObjecthkpMaxSizeMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMaxSizeMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMaxSizeMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMaxSizeMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpMaxSizeMotion(void)
//{
//    mangled_ppc("?getVtablehkpMaxSizeMotion@@YAPBXXZ");
//};

//public: hkpKeyframedRigidMotion::hkpKeyframedRigidMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpKeyframedRigidMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840119E8
//{
//    mangled_ppc("merged_840119E8");
//};

//public: hkpMaxSizeMotion::hkpMaxSizeMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMaxSizeMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84011A78
//{
//    mangled_ppc("merged_84011A78");
//};

//public: virtual hkpMaxSizeMotion::~hkpMaxSizeMotion(void)
//{
//    mangled_ppc("??1hkpMaxSizeMotion@@UAA@XZ");
//};

