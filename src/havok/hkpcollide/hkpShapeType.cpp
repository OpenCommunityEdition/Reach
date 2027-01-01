/* ---------- headers */

#include "havok\hkpcollide\hkpShapeType.h"

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkRegisterAlternateShapeTypes(hkpCollisionDispatcher * dispatcher)
{
    dispatcher->registerAlternateShapeType(HK_SHAPE_SPHERE, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_TRIANGLE, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_BOX, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CAPSULE, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CYLINDER, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CONVEX_VERTICES, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CONVEX_TRANSLATE, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CONVEX_TRANSFORM, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CONVEX_PIECE, HK_SHAPE_CONVEX);
    dispatcher->registerAlternateShapeType(HK_SHAPE_TRIANGLE_COLLECTION, HK_SHAPE_COLLECTION);
    dispatcher->registerAlternateShapeType(HK_SHAPE_LIST, HK_SHAPE_COLLECTION);
    dispatcher->registerAlternateShapeType(HK_SHAPE_EXTENDED_MESH, HK_SHAPE_COLLECTION);
    dispatcher->registerAlternateShapeType(HK_SHAPE_COMPRESSED_MESH, HK_SHAPE_COLLECTION);
    dispatcher->registerAlternateShapeType(HK_SHAPE_MOPP, HK_SHAPE_BV_TREE);
    dispatcher->registerAlternateShapeType(HK_SHAPE_CONVEX, HK_SHAPE_SPHERE_REP);
    dispatcher->registerAlternateShapeType(HK_SHAPE_PLANE, HK_SHAPE_HEIGHT_FIELD);
    dispatcher->registerAlternateShapeType(HK_SHAPE_SAMPLED_HEIGHT_FIELD, HK_SHAPE_HEIGHT_FIELD);
}

char const * hkGetShapeTypeName(hkpShapeType type)
{
#define HK_SHAPE_NAME(name) case name: return #name; break
    switch (type)
    {
    HK_SHAPE_NAME(HK_SHAPE_INVALID);
    HK_SHAPE_NAME(HK_SHAPE_ALL);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX);
    HK_SHAPE_NAME(HK_SHAPE_COMPRESSED_MESH);
    HK_SHAPE_NAME(HK_SHAPE_COLLECTION);
    HK_SHAPE_NAME(HK_SHAPE_BV_TREE);
    HK_SHAPE_NAME(HK_SHAPE_SPHERE);
    HK_SHAPE_NAME(HK_SHAPE_TRIANGLE);
    HK_SHAPE_NAME(HK_SHAPE_BOX);
    HK_SHAPE_NAME(HK_SHAPE_CAPSULE);
    HK_SHAPE_NAME(HK_SHAPE_CYLINDER);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX_VERTICES);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX_PIECE);
    HK_SHAPE_NAME(HK_SHAPE_MULTI_SPHERE);
    HK_SHAPE_NAME(HK_SHAPE_LIST);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX_LIST);
    HK_SHAPE_NAME(HK_SHAPE_TRIANGLE_COLLECTION);
    HK_SHAPE_NAME(HK_SHAPE_MULTI_RAY);
    HK_SHAPE_NAME(HK_SHAPE_HEIGHT_FIELD);
    HK_SHAPE_NAME(HK_SHAPE_SAMPLED_HEIGHT_FIELD);
    HK_SHAPE_NAME(HK_SHAPE_SPHERE_REP);
    HK_SHAPE_NAME(HK_SHAPE_BV);
    HK_SHAPE_NAME(HK_SHAPE_PLANE);
    HK_SHAPE_NAME(HK_SHAPE_MOPP);
    HK_SHAPE_NAME(HK_SHAPE_TRANSFORM);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX_TRANSLATE);
    HK_SHAPE_NAME(HK_SHAPE_CONVEX_TRANSFORM);
    HK_SHAPE_NAME(HK_SHAPE_EXTENDED_MESH);
    HK_SHAPE_NAME(HK_SHAPE_PACKED_CONVEX_VERTICES);
    HK_SHAPE_NAME(HK_SHAPE_MOPP_EMBEDDED);
    HK_SHAPE_NAME(HK_SHAPE_MAX_ID_SPU);
    HK_SHAPE_NAME(HK_SHAPE_PHANTOM_CALLBACK);
    HK_SHAPE_NAME(HK_SHAPE_USER0);
    HK_SHAPE_NAME(HK_SHAPE_USER1);
    HK_SHAPE_NAME(HK_SHAPE_USER2);
    default: return 0;
    }
#undef HK_SHAPE_NAME
}

/* ---------- private code */

/* ---------- reverse engineering */

// void hkRegisterAlternateShapeTypes(class hkpCollisionDispatcher *);
// char const * hkGetShapeTypeName(enum hkpShapeType);

//void hkRegisterAlternateShapeTypes(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?hkRegisterAlternateShapeTypes@@YAXPAVhkpCollisionDispatcher@@@Z");
//};

//char const * hkGetShapeTypeName(enum hkpShapeType)
//{
//    mangled_ppc("?hkGetShapeTypeName@@YAPBDW4hkpShapeType@@@Z");
//};

