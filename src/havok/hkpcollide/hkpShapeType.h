#pragma once
#ifndef __HKPSHAPETYPE_H__
#define __HKPSHAPETYPE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum hkpShapeType
{
    HK_SHAPE_ALL = -1,
    HK_SHAPE_INVALID = 0,
    HK_SHAPE_SPHERE = 1,
    HK_SHAPE_CYLINDER = 2,
    HK_SHAPE_TRIANGLE = 3,
    HK_SHAPE_BOX = 4,
    HK_SHAPE_CAPSULE = 5,
    HK_SHAPE_CONVEX_VERTICES = 6,
    HK_SHAPE_COLLECTION = 7,
    HK_SHAPE_BV_TREE = 8,
    HK_SHAPE_LIST = 9,
    HK_SHAPE_MOPP = 10,
    HK_SHAPE_CONVEX_TRANSLATE = 11,
    HK_SHAPE_CONVEX_TRANSFORM = 12,
    HK_SHAPE_SAMPLED_HEIGHT_FIELD = 13,
    HK_SHAPE_EXTENDED_MESH = 14,
    HK_SHAPE_TRANSFORM = 15,
    HK_SHAPE_COMPRESSED_MESH = 16,
    HK_SHAPE_MAX_ID_SPU = 17,
    HK_SHAPE_CONVEX = 18,
    HK_SHAPE_PACKED_CONVEX_VERTICES = 19,
    HK_SHAPE_MOPP_EMBEDDED = 20,
    HK_SHAPE_CONVEX_PIECE = 21,
    HK_SHAPE_MULTI_SPHERE = 22,
    HK_SHAPE_CONVEX_LIST = 23,
    HK_SHAPE_TRIANGLE_COLLECTION = 24,
    HK_SHAPE_MULTI_RAY = 25,
    HK_SHAPE_HEIGHT_FIELD = 26,
    HK_SHAPE_SPHERE_REP = 27,
    HK_SHAPE_BV = 28,
    HK_SHAPE_PLANE = 29,
    HK_SHAPE_PHANTOM_CALLBACK = 30,
    HK_SHAPE_USER0 = 31,
    HK_SHAPE_USER1 = 32,
    HK_SHAPE_USER2 = 33
};

class hkpCollisionDispatcher;
void hkRegisterAlternateShapeTypes(hkpCollisionDispatcher * dispatcher);
char const * hkGetShapeTypeName(hkpShapeType type);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPETYPE_H__

