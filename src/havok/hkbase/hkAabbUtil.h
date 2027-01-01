#pragma once
#ifndef __HKAABBUTIL_H__
#define __HKAABBUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkAabb;
class hkTransform;

class hkAabbUtil
{
public:
    static void calcAabb(hkTransform const & transform, hkVector4 const & halfExtents,
        hkVector4 const & center, float tolerance, hkAabb & bounds);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBUTIL_H__

