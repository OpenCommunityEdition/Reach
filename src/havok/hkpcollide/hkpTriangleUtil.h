#pragma once
#ifndef __HKPTRIANGLEUTIL_H__
#define __HKPTRIANGLEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

class hkpTriangleUtil
{
public:
    static hkBool rayIntersect(float & t, float & u, float & v, hkVector4 const & origin, hkVector4 const & direction,
                               hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkBool cull);
    static hkBool isDegenerate(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, float tolerance);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRIANGLEUTIL_H__

