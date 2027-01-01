#pragma once
#ifndef __HKGEOMETRYUTILS_H__
#define __HKGEOMETRYUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkTransform;
struct hkGeometry;

class hkGeometryUtils
{
public:
    static void createCapsuleGeometry(hkVector4 const & a, hkVector4 const & b, float radius, int sides, int heightSegments,
                                      hkTransform const & transform, hkGeometry * & geometry);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYUTILS_H__

