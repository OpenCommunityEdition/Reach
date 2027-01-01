/* ---------- headers */

#include "havok\hkpcollide\hkpConvexTranslateShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpConvexTranslateShape::Members[] =
{
    { "translation", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexTranslateShape, m_translation), 0 },
};

hkClass const hkpConvexTranslateShapeClass(
    "hkpConvexTranslateShape", &hkpConvexTransformShapeBaseClass, sizeof(hkpConvexTranslateShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexTranslateShape::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpConvexTranslateShape::staticClass()
{
    return hkpConvexTranslateShapeClass;
}

void finishLoadedObjecthkpConvexTranslateShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexTranslateShape(flag);
}

void cleanupLoadedObjecthkpConvexTranslateShape(void * object)
{
    static_cast<hkpConvexTranslateShape *>(object)->~hkpConvexTranslateShape();
}

void const * getVtablehkpConvexTranslateShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConvexTranslateShape)];
    } storage;
    new (storage.bytes) hkpConvexTranslateShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexTranslateShapeTypeInfo(
    "hkpConvexTranslateShape", finishLoadedObjecthkpConvexTranslateShape, cleanupLoadedObjecthkpConvexTranslateShape, getVtablehkpConvexTranslateShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConvexTranslateShape::Members; // "?Members@hkpConvexTranslateShape@@2QBUhkInternalClassMember@@B"
// const hkpConvexTranslateShape::`RTTI Complete Object Locator'; // "??_R4hkpConvexTranslateShape@@6B@"
// hkpConvexTranslateShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexTranslateShape@@8"
// hkpConvexTranslateShape::`RTTI Base Class Array'; // "??_R2hkpConvexTranslateShape@@8"
// hkpConvexTranslateShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexTranslateShape@@8"
// class hkpConvexTranslateShape::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexTranslateShape@@@8"
// class hkClass const hkpConvexTranslateShapeClass; // "?hkpConvexTranslateShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexTranslateShapeTypeInfo; // "?hkpConvexTranslateShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexTranslateShape::staticClass(void);
// void finishLoadedObjecthkpConvexTranslateShape(void *, int);
// void cleanupLoadedObjecthkpConvexTranslateShape(void *);
// void const * getVtablehkpConvexTranslateShape(void);

//public: static class hkClass const & hkpConvexTranslateShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexTranslateShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConvexTranslateShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexTranslateShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexTranslateShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexTranslateShape@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexTranslateShape(void)
//{
//    mangled_ppc("?getVtablehkpConvexTranslateShape@@YAPBXXZ");
//};

