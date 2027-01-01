/* ---------- headers */

#include "havok\hkpcollide\hkpBvShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpBvShapeClass_Members[] =
{
    { "boundingVolumeShape", &hkpShapeClass, 0, 20, 25, 0, 0, offsetof(hkpBvShape, m_boundingVolumeShape), 0 },
    { "childShape", &hkpSingleShapeContainerClass, 0, 25, 0, 0, 0, offsetof(hkpBvShape, m_childShape), 0 },
};

hkClass const hkpBvShapeClass(
    "hkpBvShape", &hkpShapeClass, sizeof(hkpBvShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBvShapeClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpBvShape::staticClass()
{
    return hkpBvShapeClass;
}

void finishLoadedObjecthkpBvShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBvShape(flag);
}

void cleanupLoadedObjecthkpBvShape(void * object)
{
    static_cast<hkpBvShape *>(object)->~hkpBvShape();
}

void const * getVtablehkpBvShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpBvShape)];
    } storage;
    new (storage.bytes) hkpBvShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBvShapeTypeInfo(
    "hkpBvShape", finishLoadedObjecthkpBvShape, cleanupLoadedObjecthkpBvShape, getVtablehkpBvShape());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpBvShape::`RTTI Complete Object Locator'; // "??_R4hkpBvShape@@6B@"
// hkpBvShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpBvShape@@8"
// hkpBvShape::`RTTI Base Class Array'; // "??_R2hkpBvShape@@8"
// hkpBvShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpBvShape@@8"
// class hkpBvShape::`RTTI Type Descriptor'; // "??_R0?AVhkpBvShape@@@8"
// class hkClass const hkpBvShapeClass; // "?hkpBvShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBvShapeTypeInfo; // "?hkpBvShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBvShape::staticClass(void);
// void finishLoadedObjecthkpBvShape(void *, int);
// void cleanupLoadedObjecthkpBvShape(void *);
// void const * getVtablehkpBvShape(void);

//public: static class hkClass const & hkpBvShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBvShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBvShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBvShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBvShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBvShape@@YAXPAX@Z");
//};

//void const * getVtablehkpBvShape(void)
//{
//    mangled_ppc("?getVtablehkpBvShape@@YAPBXXZ");
//};

