#pragma once
#ifndef __XBOXMATH_COLLISION_H__
#define __XBOXMATH_COLLISION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

#include <xtl.h>
#include <xboxmath.h>

/* ---------- constants */

/* ---------- definitions */

struct Sphere
{
    XMFLOAT3 Center;
    FLOAT Radius;
};

struct AxisAlignedBox
{
    XMFLOAT3 Center;
    XMFLOAT3 Extents;
};

/* ---------- prototypes */

extern int IntersectOrientedBox6Planes(struct OrientedBox const * box, XMVECTOR plane0, XMVECTOR plane1, XMVECTOR plane2, XMVECTOR plane3, XMVECTOR plane4, XMVECTOR plane5);

extern int IntersectSphereAxisAlignedBox(Sphere const * volume_a, AxisAlignedBox const * volume_b);
extern int IntersectAxisAlignedBox6Planes(AxisAlignedBox const * volume, FXMVECTOR plane0, FXMVECTOR plane1, FXMVECTOR plane2, CXMVECTOR plane3, CXMVECTOR plane4, CXMVECTOR plane5);
extern void FastIntersectSpherePlane(FXMVECTOR center, FXMVECTOR radius, FXMVECTOR plane, XMVECTOR & outside, XMVECTOR & inside);

/* ---------- globals */

/* ---------- public code */

#endif // __XBOXMATH_COLLISION_H__

