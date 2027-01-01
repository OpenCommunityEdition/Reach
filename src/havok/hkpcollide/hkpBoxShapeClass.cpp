/* ---------- headers */

#include "havok\hkpcollide\hkpBoxShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpBoxShape::Members[] =
{
    { "halfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpBoxShape, m_halfExtents), 0 },
};

hkClass const hkpBoxShapeClass(
    "hkpBoxShape", &hkpConvexShapeClass, sizeof(hkpBoxShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBoxShape::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpBoxShape::staticClass()
{
    return hkpBoxShapeClass;
}

void finishLoadedObjecthkpBoxShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBoxShape(flag);
}

void cleanupLoadedObjecthkpBoxShape(void * object)
{
    static_cast<hkpBoxShape *>(object)->~hkpBoxShape();
}

void const * getVtablehkpBoxShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpBoxShape)];
    } storage;
    new (storage.bytes) hkpBoxShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBoxShapeTypeInfo(
    "hkpBoxShape", finishLoadedObjecthkpBoxShape, cleanupLoadedObjecthkpBoxShape, getVtablehkpBoxShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpBoxShape::Members; // "?Members@hkpBoxShape@@2QBUhkInternalClassMember@@B"
// const hkpBoxShape::`RTTI Complete Object Locator'; // "??_R4hkpBoxShape@@6B@"
// hkpBoxShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpBoxShape@@8"
// hkpBoxShape::`RTTI Base Class Array'; // "??_R2hkpBoxShape@@8"
// hkpBoxShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpBoxShape@@8"
// class hkpBoxShape::`RTTI Type Descriptor'; // "??_R0?AVhkpBoxShape@@@8"
// class hkClass const hkpBoxShapeClass; // "?hkpBoxShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBoxShapeTypeInfo; // "?hkpBoxShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBoxShape::staticClass(void);
// void finishLoadedObjecthkpBoxShape(void *, int);
// void cleanupLoadedObjecthkpBoxShape(void *);
// void const * getVtablehkpBoxShape(void);

//public: static class hkClass const & hkpBoxShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBoxShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBoxShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBoxShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBoxShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBoxShape@@YAXPAX@Z");
//};

//void const * getVtablehkpBoxShape(void)
//{
//    mangled_ppc("?getVtablehkpBoxShape@@YAPBXXZ");
//};

