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

#ifndef __ORIENTEDBOX_DEFINED__
#define __ORIENTEDBOX_DEFINED__
struct OrientedBox
{
    XMFLOAT3 Center;
    XMFLOAT3 Extents;
    XMFLOAT4 Orientation;
};
#endif

struct Frustum
{
    XMFLOAT3 Origin;
    XMFLOAT4 Orientation;

    FLOAT RightSlope;
    FLOAT LeftSlope;
    FLOAT TopSlope;
    FLOAT BottomSlope;
    FLOAT Near, Far;
};

/* ---------- prototypes */

extern int IntersectOrientedBox6Planes(struct OrientedBox const * box, XMVECTOR plane0, XMVECTOR plane1, XMVECTOR plane2, XMVECTOR plane3, XMVECTOR plane4, XMVECTOR plane5);

extern int IntersectSphereAxisAlignedBox(Sphere const * volume_a, AxisAlignedBox const * volume_b);
extern int IntersectAxisAlignedBox6Planes(AxisAlignedBox const * volume, FXMVECTOR plane0, FXMVECTOR plane1, FXMVECTOR plane2, CXMVECTOR plane3, CXMVECTOR plane4, CXMVECTOR plane5);
extern void FastIntersectSpherePlane(FXMVECTOR center, FXMVECTOR radius, FXMVECTOR plane, XMVECTOR & outside, XMVECTOR & inside);

extern void ComputeBoundingSphereFromPoints(Sphere * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride);
extern void ComputeBoundingAxisAlignedBoxFromPoints(AxisAlignedBox * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride);
extern void ComputeBoundingOrientedBoxFromPoints(OrientedBox * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride);
extern void ComputeFrustumFromProjection(Frustum * pOut, XMMATRIX * pProjection);
extern void ComputePlanesFromFrustum(Frustum const * pVolume, XMVECTOR * pPlane0, XMVECTOR * pPlane1, XMVECTOR * pPlane2, XMVECTOR * pPlane3, XMVECTOR * pPlane4, XMVECTOR * pPlane5);

extern void TransformSphere(Sphere * pOut, Sphere const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation);
extern void TransformAxisAlignedBox(AxisAlignedBox * pOut, AxisAlignedBox const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation);
extern void TransformOrientedBox(OrientedBox * pOut, OrientedBox const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation);
extern void TransformFrustum(Frustum * pOut, Frustum const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation);

extern INT IntersectPointSphere(FXMVECTOR Point, Sphere const * pVolume);
extern INT IntersectPointAxisAlignedBox(FXMVECTOR Point, AxisAlignedBox const * pVolume);
extern INT IntersectPointOrientedBox(FXMVECTOR Point, OrientedBox const * pVolume);
extern INT IntersectPointFrustum(FXMVECTOR Point, Frustum const * pVolume);

extern INT IntersectRayTriangle(FXMVECTOR Origin, FXMVECTOR Direction, FXMVECTOR V0, CXMVECTOR V1, CXMVECTOR V2, FLOAT * pDist);
extern INT IntersectRaySphere(FXMVECTOR Origin, FXMVECTOR Direction, Sphere const * pVolume, FLOAT * pDist);
extern INT IntersectRayAxisAlignedBox(FXMVECTOR Origin, FXMVECTOR Direction, AxisAlignedBox const * pVolume, FLOAT * pDist);
extern INT IntersectRayOrientedBox(FXMVECTOR Origin, FXMVECTOR Direction, OrientedBox const * pVolume, FLOAT * pDist);

extern INT IntersectTriangleTriangle(FXMVECTOR A0, FXMVECTOR A1, FXMVECTOR A2, CXMVECTOR B0, CXMVECTOR B1, CXMVECTOR B2);
extern INT IntersectTriangleSphere(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, Sphere const * pVolume);
extern INT IntersectTriangleAxisAlignedBox(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, AxisAlignedBox const * pVolume);
extern INT IntersectTriangleOrientedBox(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, OrientedBox const * pVolume);

extern INT IntersectSphereSphere(Sphere const * pVolumeA, Sphere const * pVolumeB);
extern INT IntersectSphereOrientedBox(Sphere const * pVolumeA, OrientedBox const * pVolumeB);
extern INT IntersectAxisAlignedBoxAxisAlignedBox(AxisAlignedBox const * pVolumeA, AxisAlignedBox const * pVolumeB);
extern INT IntersectAxisAlignedBoxOrientedBox(AxisAlignedBox const * pVolumeA, OrientedBox const * pVolumeB);
extern INT IntersectOrientedBoxOrientedBox(OrientedBox const * pVolumeA, OrientedBox const * pVolumeB);

extern INT IntersectTriangleFrustum(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, Frustum const * pVolume);
extern INT IntersectSphereFrustum(Sphere const * pVolumeA, Frustum const * pVolumeB);
extern INT IntersectAxisAlignedBoxFrustum(AxisAlignedBox const * pVolumeA, Frustum const * pVolumeB);
extern INT IntersectOrientedBoxFrustum(OrientedBox const * pVolumeA, Frustum const * pVolumeB);
extern INT IntersectFrustumFrustum(Frustum const * pVolumeA, Frustum const * pVolumeB);

extern INT IntersectTriangle6Planes(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, CXMVECTOR Plane0, CXMVECTOR Plane1, CXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5);
extern INT IntersectSphere6Planes(Sphere const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5);
extern INT IntersectFrustum6Planes(Frustum const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5);

extern INT IntersectTrianglePlane(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, CXMVECTOR Plane);
extern INT IntersectSpherePlane(Sphere const * pVolume, FXMVECTOR Plane);
extern INT IntersectAxisAlignedBoxPlane(AxisAlignedBox const * pVolume, FXMVECTOR Plane);
extern INT IntersectOrientedBoxPlane(OrientedBox const * pVolume, FXMVECTOR Plane);
extern INT IntersectFrustumPlane(Frustum const * pVolume, FXMVECTOR Plane);

/* ---------- globals */

/* ---------- public code */

#endif // __XBOXMATH_COLLISION_H__

