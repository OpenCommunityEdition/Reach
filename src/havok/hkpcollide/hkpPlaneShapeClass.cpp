#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpcollide\hkpPlaneShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpPlaneShape::Members[] =
{
    { "plane", 0, 0, 12, 0, 0, 0, offsetof(hkpPlaneShape, m_plane), 0 },
    { "aabbCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpPlaneShape, m_aabbCenter), 0 },
    { "aabbHalfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpPlaneShape, m_aabbHalfExtents), 0 },
};

hkClass const hkpPlaneShapeClass(
    "hkpPlaneShape", &hkpHeightFieldShapeClass, sizeof(hkpPlaneShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPlaneShape::Members), 3,
    0, 0, 0, 0);

hkClass const & hkpPlaneShape::staticClass()
{
    return hkpPlaneShapeClass;
}

void finishLoadedObjecthkpPlaneShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPlaneShape(flag);
}

void cleanupLoadedObjecthkpPlaneShape(void * object)
{
    static_cast<hkpPlaneShape *>(object)->~hkpPlaneShape();
}

void const * getVtablehkpPlaneShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPlaneShape)];
    } storage;
    new (storage.bytes) hkpPlaneShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPlaneShapeTypeInfo(
    "hkpPlaneShape", finishLoadedObjecthkpPlaneShape, cleanupLoadedObjecthkpPlaneShape, getVtablehkpPlaneShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpPlaneShape::Members; // "?Members@hkpPlaneShape@@2QBUhkInternalClassMember@@B"
// const hkpPlaneShape::`RTTI Complete Object Locator'; // "??_R4hkpPlaneShape@@6B@"
// hkpPlaneShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPlaneShape@@8"
// hkpPlaneShape::`RTTI Base Class Array'; // "??_R2hkpPlaneShape@@8"
// hkpPlaneShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPlaneShape@@8"
// class hkpPlaneShape::`RTTI Type Descriptor'; // "??_R0?AVhkpPlaneShape@@@8"
// class hkClass const hkpPlaneShapeClass; // "?hkpPlaneShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPlaneShapeTypeInfo; // "?hkpPlaneShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPlaneShape::staticClass(void);
// void finishLoadedObjecthkpPlaneShape(void *, int);
// void cleanupLoadedObjecthkpPlaneShape(void *);
// void const * getVtablehkpPlaneShape(void);
// public: hkpPlaneShape::hkpPlaneShape(class hkFinishLoadedObjectFlag);
// merged_83F76F10;
// public: virtual hkpPlaneShape::~hkpPlaneShape(void);

//public: static class hkClass const & hkpPlaneShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPlaneShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPlaneShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPlaneShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPlaneShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPlaneShape@@YAXPAX@Z");
//};

//void const * getVtablehkpPlaneShape(void)
//{
//    mangled_ppc("?getVtablehkpPlaneShape@@YAPBXXZ");
//};

//public: hkpPlaneShape::hkpPlaneShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPlaneShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F76F10
//{
//    mangled_ppc("merged_83F76F10");
//};

//public: virtual hkpPlaneShape::~hkpPlaneShape(void)
//{
//    mangled_ppc("??1hkpPlaneShape@@UAA@XZ");
//};

