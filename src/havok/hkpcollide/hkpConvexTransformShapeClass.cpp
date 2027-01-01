/* ---------- headers */

#include "havok\hkpcollide\hkpConvexTransformShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpConvexTransformShape::Members[] =
{
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkpConvexTransformShape, m_transform), 0 },
};

hkClass const hkpConvexTransformShapeClass(
    "hkpConvexTransformShape", &hkpConvexTransformShapeBaseClass, sizeof(hkpConvexTransformShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexTransformShape::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpConvexTransformShape::staticClass()
{
    return hkpConvexTransformShapeClass;
}

void finishLoadedObjecthkpConvexTransformShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexTransformShape(flag);
}

void cleanupLoadedObjecthkpConvexTransformShape(void * object)
{
    static_cast<hkpConvexTransformShape *>(object)->~hkpConvexTransformShape();
}

void const * getVtablehkpConvexTransformShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConvexTransformShape)];
    } storage;
    new (storage.bytes) hkpConvexTransformShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexTransformShapeTypeInfo(
    "hkpConvexTransformShape", finishLoadedObjecthkpConvexTransformShape, cleanupLoadedObjecthkpConvexTransformShape, getVtablehkpConvexTransformShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConvexTransformShape::Members; // "?Members@hkpConvexTransformShape@@2QBUhkInternalClassMember@@B"
// const hkpConvexTransformShape::`RTTI Complete Object Locator'; // "??_R4hkpConvexTransformShape@@6B@"
// hkpConvexTransformShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexTransformShape@@8"
// hkpConvexTransformShape::`RTTI Base Class Array'; // "??_R2hkpConvexTransformShape@@8"
// hkpConvexTransformShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexTransformShape@@8"
// class hkpConvexTransformShape::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexTransformShape@@@8"
// class hkClass const hkpConvexTransformShapeClass; // "?hkpConvexTransformShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexTransformShapeTypeInfo; // "?hkpConvexTransformShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexTransformShape::staticClass(void);
// void finishLoadedObjecthkpConvexTransformShape(void *, int);
// void cleanupLoadedObjecthkpConvexTransformShape(void *);
// void const * getVtablehkpConvexTransformShape(void);

//public: static class hkClass const & hkpConvexTransformShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexTransformShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConvexTransformShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexTransformShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexTransformShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexTransformShape@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexTransformShape(void)
//{
//    mangled_ppc("?getVtablehkpConvexTransformShape@@YAPBXXZ");
//};

