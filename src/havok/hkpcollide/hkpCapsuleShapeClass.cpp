/* ---------- headers */

#include "havok\hkpcollide\hkpCapsuleShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const RayHitTypeItems[] =
{
    { hkpCapsuleShape::HIT_CAP0, "HIT_CAP0" },
    { hkpCapsuleShape::HIT_CAP1, "HIT_CAP1" },
    { hkpCapsuleShape::HIT_BODY, "HIT_BODY" },
};

static hkInternalClassEnum const hkpCapsuleShapeEnums[] =
{
    { "RayHitType", RayHitTypeItems, 3, 0, 0 }
};

hkClassEnum const * hkpCapsuleShapeRayHitTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpCapsuleShapeEnums);

hkInternalClassMember const hkpCapsuleShape::Members[] =
{
    { "vertexA", 0, 0, 12, 0, 0, 0, offsetof(hkpCapsuleShape, m_vertexA), 0 },
    { "vertexB", 0, 0, 12, 0, 0, 0, offsetof(hkpCapsuleShape, m_vertexB), 0 },
};

hkClass const hkpCapsuleShapeClass(
    "hkpCapsuleShape", &hkpConvexShapeClass, sizeof(hkpCapsuleShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpCapsuleShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCapsuleShape::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpCapsuleShape::staticClass()
{
    return hkpCapsuleShapeClass;
}

void finishLoadedObjecthkpCapsuleShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCapsuleShape(flag);
}

void cleanupLoadedObjecthkpCapsuleShape(void * object)
{
    static_cast<hkpCapsuleShape *>(object)->~hkpCapsuleShape();
}

void const * getVtablehkpCapsuleShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCapsuleShape)];
    } storage;
    new (storage.bytes) hkpCapsuleShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCapsuleShapeTypeInfo(
    "hkpCapsuleShape", finishLoadedObjecthkpCapsuleShape, cleanupLoadedObjecthkpCapsuleShape, getVtablehkpCapsuleShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpCapsuleShape::Members; // "?Members@hkpCapsuleShape@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkpCapsuleShapeRayHitTypeEnum; // "?hkpCapsuleShapeRayHitTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpCapsuleShapeClass; // "?hkpCapsuleShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCapsuleShapeTypeInfo; // "?hkpCapsuleShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCapsuleShape::staticClass(void);
// void finishLoadedObjecthkpCapsuleShape(void *, int);
// void cleanupLoadedObjecthkpCapsuleShape(void *);
// void const * getVtablehkpCapsuleShape(void);

//public: static class hkClass const & hkpCapsuleShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCapsuleShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCapsuleShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCapsuleShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCapsuleShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCapsuleShape@@YAXPAX@Z");
//};

//void const * getVtablehkpCapsuleShape(void)
//{
//    mangled_ppc("?getVtablehkpCapsuleShape@@YAPBXXZ");
//};

