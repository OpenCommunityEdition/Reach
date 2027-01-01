/* ---------- headers */

#include "havok\hkpcollide\hkpTransformShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpTransformShape::Members[] =
{
    { "childShape", &hkpSingleShapeContainerClass, 0, 25, 0, 0, 0, offsetof(hkpTransformShape, m_childShape), 0 },
    { "childShapeSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpTransformShape, m_childShapeSize), 0 },
    { "rotation", 0, 0, 13, 0, 0, 0, offsetof(hkpTransformShape, m_rotation), 0 },
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkpTransformShape, m_transform), 0 },
};

hkClass const hkpTransformShapeClass(
    "hkpTransformShape", &hkpShapeClass, sizeof(hkpTransformShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTransformShape::Members), 4,
    0, 0, 0, 0);

hkClass const & hkpTransformShape::staticClass()
{
    return hkpTransformShapeClass;
}

void finishLoadedObjecthkpTransformShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTransformShape(flag);
}

void cleanupLoadedObjecthkpTransformShape(void * object)
{
    static_cast<hkpTransformShape *>(object)->~hkpTransformShape();
}

void const * getVtablehkpTransformShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpTransformShape)];
    } storage;
    new (storage.bytes) hkpTransformShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTransformShapeTypeInfo(
    "hkpTransformShape", finishLoadedObjecthkpTransformShape, cleanupLoadedObjecthkpTransformShape, getVtablehkpTransformShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpTransformShape::Members; // "?Members@hkpTransformShape@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpTransformShapeClass; // "?hkpTransformShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTransformShapeTypeInfo; // "?hkpTransformShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpTransformShape::staticClass(void);
// void finishLoadedObjecthkpTransformShape(void *, int);
// void cleanupLoadedObjecthkpTransformShape(void *);
// void const * getVtablehkpTransformShape(void);
// public: hkpTransformShape::hkpTransformShape(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpTransformShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTransformShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpTransformShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTransformShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTransformShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTransformShape@@YAXPAX@Z");
//};

//void const * getVtablehkpTransformShape(void)
//{
//    mangled_ppc("?getVtablehkpTransformShape@@YAPBXXZ");
//};

//public: hkpTransformShape::hkpTransformShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTransformShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

