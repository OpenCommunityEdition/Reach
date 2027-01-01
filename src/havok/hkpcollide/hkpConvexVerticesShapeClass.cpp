/* ---------- headers */

#include "havok\hkpcollide\hkpConvexVerticesShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpConvexVerticesShapeFourVectorsClass_Members[] =
{
    { "x", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexVerticesShape::FourVectors, m_x), 0 },
    { "y", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexVerticesShape::FourVectors, m_y), 0 },
    { "z", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexVerticesShape::FourVectors, m_z), 0 },
};

hkClass const hkpConvexVerticesShapeFourVectorsClass(
    "hkpConvexVerticesShapeFourVectors", 0, sizeof(hkpConvexVerticesShape::FourVectors), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexVerticesShapeFourVectorsClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpConvexVerticesShape::FourVectors::staticClass()
{
    return hkpConvexVerticesShapeFourVectorsClass;
}

void cleanupLoadedObjecthkpConvexVerticesShapeFourVectors(void * object)
{
    static_cast<hkpConvexVerticesShape::FourVectors *>(object)->~FourVectors();
}

hkTypeInfo const hkpConvexVerticesShapeFourVectorsTypeInfo(
    "hkpConvexVerticesShapeFourVectors", 0, cleanupLoadedObjecthkpConvexVerticesShapeFourVectors, 0);

static hkInternalClassMember const hkpConvexVerticesShapeClass_Members[] =
{
    { "aabbHalfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexVerticesShape, m_aabbHalfExtents), 0 },
    { "aabbCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpConvexVerticesShape, m_aabbCenter), 0 },
    { "rotatedVertices", &hkpConvexVerticesShapeFourVectorsClass, 0, 22, 25, 0, 0, offsetof(hkpConvexVerticesShape, m_rotatedVertices), 0 },
    { "numVertices", 0, 0, 7, 0, 0, 0, offsetof(hkpConvexVerticesShape, m_numVertices), 0 },
    { "convexPiece", &hkpCompressedMeshShapeConvexPieceClass, 0, 20, 25, 0, 0, offsetof(hkpConvexVerticesShape, m_convexPiece), 0 },
    { "planeEquations", 0, 0, 22, 12, 0, 0, offsetof(hkpConvexVerticesShape, m_planeEquations), 0 },
    { "connectivity", &hkpConvexVerticesConnectivityClass, 0, 20, 25, 0, 0, offsetof(hkpConvexVerticesShape, m_connectivity), 0 },
};

hkClass const hkpConvexVerticesShapeClass(
    "hkpConvexVerticesShape", &hkpConvexShapeClass, sizeof(hkpConvexVerticesShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexVerticesShapeClass_Members), 7,
    0, 0, 0, 2);

hkClass const & hkpConvexVerticesShape::staticClass()
{
    return hkpConvexVerticesShapeClass;
}

void finishLoadedObjecthkpConvexVerticesShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexVerticesShape(flag);
}

void cleanupLoadedObjecthkpConvexVerticesShape(void * object)
{
    static_cast<hkpConvexVerticesShape *>(object)->~hkpConvexVerticesShape();
}

void const * getVtablehkpConvexVerticesShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConvexVerticesShape)];
    } storage;
    new (storage.bytes) hkpConvexVerticesShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexVerticesShapeTypeInfo(
    "hkpConvexVerticesShape", finishLoadedObjecthkpConvexVerticesShape, cleanupLoadedObjecthkpConvexVerticesShape, getVtablehkpConvexVerticesShape());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpConvexVerticesShapeFourVectorsClass; // "?hkpConvexVerticesShapeFourVectorsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexVerticesShapeFourVectorsTypeInfo; // "?hkpConvexVerticesShapeFourVectorsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpConvexVerticesShapeClass; // "?hkpConvexVerticesShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexVerticesShapeTypeInfo; // "?hkpConvexVerticesShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexVerticesShape::FourVectors::staticClass(void);
// public: static class hkClass const & hkpConvexVerticesShape::staticClass(void);
// void cleanupLoadedObjecthkpConvexVerticesShapeFourVectors(void *);
// void finishLoadedObjecthkpConvexVerticesShape(void *, int);
// void cleanupLoadedObjecthkpConvexVerticesShape(void *);
// void const * getVtablehkpConvexVerticesShape(void);

//public: static class hkClass const & hkpConvexVerticesShape::FourVectors::staticClass(void)
//{
//    mangled_ppc("?staticClass@FourVectors@hkpConvexVerticesShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpConvexVerticesShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexVerticesShape@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpConvexVerticesShapeFourVectors(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexVerticesShapeFourVectors@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpConvexVerticesShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexVerticesShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexVerticesShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexVerticesShape@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexVerticesShape(void)
//{
//    mangled_ppc("?getVtablehkpConvexVerticesShape@@YAPBXXZ");
//};

