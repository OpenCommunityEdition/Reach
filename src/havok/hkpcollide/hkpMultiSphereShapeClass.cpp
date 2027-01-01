/* ---------- headers */

#include "havok\hkpcollide\hkpMultiSphereShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpMultiSphereShape::Members[] =
{
    { "numSpheres", 0, 0, 7, 0, 0, 0, offsetof(hkpMultiSphereShape, m_numSpheres), 0 },
    { "spheres", 0, 0, 12, 0, 8, 0, offsetof(hkpMultiSphereShape, m_spheres), 0 },
};

hkClass const hkpMultiSphereShapeClass(
    "hkpMultiSphereShape", &hkpSphereRepShapeClass, sizeof(hkpMultiSphereShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMultiSphereShape::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpMultiSphereShape::staticClass()
{
    return hkpMultiSphereShapeClass;
}

void finishLoadedObjecthkpMultiSphereShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMultiSphereShape(flag);
}

void cleanupLoadedObjecthkpMultiSphereShape(void * object)
{
    static_cast<hkpMultiSphereShape *>(object)->~hkpMultiSphereShape();
}

void const * getVtablehkpMultiSphereShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMultiSphereShape)];
    } storage;
    new (storage.bytes) hkpMultiSphereShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMultiSphereShapeTypeInfo(
    "hkpMultiSphereShape", finishLoadedObjecthkpMultiSphereShape, cleanupLoadedObjecthkpMultiSphereShape, getVtablehkpMultiSphereShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpMultiSphereShape::Members; // "?Members@hkpMultiSphereShape@@2QBUhkInternalClassMember@@B"
// const hkpMultiSphereShape::`RTTI Complete Object Locator'; // "??_R4hkpMultiSphereShape@@6B@"
// hkpMultiSphereShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMultiSphereShape@@8"
// hkpMultiSphereShape::`RTTI Base Class Array'; // "??_R2hkpMultiSphereShape@@8"
// hkpMultiSphereShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMultiSphereShape@@8"
// class hkpMultiSphereShape::`RTTI Type Descriptor'; // "??_R0?AVhkpMultiSphereShape@@@8"
// class hkClass const hkpMultiSphereShapeClass; // "?hkpMultiSphereShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMultiSphereShapeTypeInfo; // "?hkpMultiSphereShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMultiSphereShape::staticClass(void);
// void finishLoadedObjecthkpMultiSphereShape(void *, int);
// void cleanupLoadedObjecthkpMultiSphereShape(void *);
// void const * getVtablehkpMultiSphereShape(void);

//public: static class hkClass const & hkpMultiSphereShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMultiSphereShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMultiSphereShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMultiSphereShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMultiSphereShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMultiSphereShape@@YAXPAX@Z");
//};

//void const * getVtablehkpMultiSphereShape(void)
//{
//    mangled_ppc("?getVtablehkpMultiSphereShape@@YAPBXXZ");
//};

