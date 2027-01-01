/* ---------- headers */

#include "havok\hkpcollide\hkpCylinderShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const VertexIdEncodingItems[] =
{
    { hkpCylinderShape::VERTEX_ID_ENCODING_IS_BASE_A_SHIFT, "VERTEX_ID_ENCODING_IS_BASE_A_SHIFT" },
    { hkpCylinderShape::VERTEX_ID_ENCODING_SIN_SIGN_SHIFT, "VERTEX_ID_ENCODING_SIN_SIGN_SHIFT" },
    { hkpCylinderShape::VERTEX_ID_ENCODING_COS_SIGN_SHIFT, "VERTEX_ID_ENCODING_COS_SIGN_SHIFT" },
    { hkpCylinderShape::VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT, "VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT" },
    { hkpCylinderShape::VERTEX_ID_ENCODING_VALUE_MASK, "VERTEX_ID_ENCODING_VALUE_MASK" },
};

static hkInternalClassEnum const hkpCylinderShapeEnums[] =
{
    { "VertexIdEncoding", VertexIdEncodingItems, 5, 0, 0 }
};

hkClassEnum const * hkpCylinderShapeVertexIdEncodingEnum = reinterpret_cast<hkClassEnum const *>(hkpCylinderShapeEnums);

static hkpCylinderShapeDefaults const hkpCylinderShapeDefaultValues =
{
    { -1, offsetof(hkpCylinderShapeDefaults, cylBaseRadiusFactorForHeightFieldCollisions), -1, -1, -1, -1 }, 0.8f
};

hkInternalClassMember const hkpCylinderShape::Members[] =
{
    { "cylRadius", 0, 0, 11, 0, 0, 0, offsetof(hkpCylinderShape, m_cylRadius), 0 },
    { "cylBaseRadiusFactorForHeightFieldCollisions", 0, 0, 11, 0, 0, 0, offsetof(hkpCylinderShape, m_cylBaseRadiusFactorForHeightFieldCollisions), 0 },
    { "vertexA", 0, 0, 12, 0, 0, 0, offsetof(hkpCylinderShape, m_vertexA), 0 },
    { "vertexB", 0, 0, 12, 0, 0, 0, offsetof(hkpCylinderShape, m_vertexB), 0 },
    { "perpendicular1", 0, 0, 12, 0, 0, 0, offsetof(hkpCylinderShape, m_perpendicular1), 0 },
    { "perpendicular2", 0, 0, 12, 0, 0, 0, offsetof(hkpCylinderShape, m_perpendicular2), 0 },
};

hkClass const hkpCylinderShapeClass(
    "hkpCylinderShape", &hkpConvexShapeClass, sizeof(hkpCylinderShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpCylinderShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCylinderShape::Members), 6,
    &hkpCylinderShapeDefaultValues, 0, 0, 0);

hkClass const & hkpCylinderShape::staticClass()
{
    return hkpCylinderShapeClass;
}

void finishLoadedObjecthkpCylinderShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCylinderShape(flag);
}

void cleanupLoadedObjecthkpCylinderShape(void * object)
{
    static_cast<hkpCylinderShape *>(object)->~hkpCylinderShape();
}

void const * getVtablehkpCylinderShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCylinderShape)];
    } storage;
    new (storage.bytes) hkpCylinderShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCylinderShapeTypeInfo(
    "hkpCylinderShape", finishLoadedObjecthkpCylinderShape, cleanupLoadedObjecthkpCylinderShape, getVtablehkpCylinderShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpCylinderShape::Members; // "?Members@hkpCylinderShape@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkpCylinderShapeVertexIdEncodingEnum; // "?hkpCylinderShapeVertexIdEncodingEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpCylinderShapeClass; // "?hkpCylinderShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCylinderShapeTypeInfo; // "?hkpCylinderShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCylinderShape::staticClass(void);
// void finishLoadedObjecthkpCylinderShape(void *, int);
// void cleanupLoadedObjecthkpCylinderShape(void *);
// void const * getVtablehkpCylinderShape(void);

//public: static class hkClass const & hkpCylinderShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCylinderShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCylinderShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCylinderShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCylinderShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCylinderShape@@YAXPAX@Z");
//};

//void const * getVtablehkpCylinderShape(void)
//{
//    mangled_ppc("?getVtablehkpCylinderShape@@YAPBXXZ");
//};

