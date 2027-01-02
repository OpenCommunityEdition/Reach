#pragma once
#ifndef __HKAABBUTIL_H__
#define __HKAABBUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkMotionState;
class hkAabb;
class hkTransform;

class hkAabbUtil
{
public:
    struct OffsetAabbInput;
    static void calcAabb(float const * vertices, int numVertices, int stride, hkAabb & bounds);
    static void calcAabb(hkVector4 const * vertices, int numVertices, hkAabb & bounds);
    static void calcAabb(hkVector4 const * const * vertices, int numVertices, hkAabb & bounds);
    static void initOffsetAabbInput(hkMotionState const * motionState, OffsetAabbInput & input);
    static void sweepOffsetAabb(OffsetAabbInput const & input, hkAabb const & aabbIn, hkAabb & aabbOut);
    static void sweepAabb(hkMotionState const * motionState, float tolerance, hkAabb const & aabbIn, hkAabb & aabbOut);
    static void calcAabb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkAabb & bounds);
    static void calcAabb(hkTransform const & transform, hkVector4 const & halfExtents,
        hkVector4 const & center, float tolerance, hkAabb & bounds);
    static float distanceSquared(hkAabb const & aabb, hkVector4 const & point);
    static void calcAabb(hkVector4 const & center, float radius, hkAabb & bounds);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBUTIL_H__

