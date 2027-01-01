#pragma once
#ifndef __HKVECTOR4UTIL_H__
#define __HKVECTOR4UTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkTransform;
class hkVector4;

namespace hkVector4Util
{
    void transformPoints(hkTransform const & transform, hkVector4 const * points, int count, hkVector4 * result);
    void calculatePerpendicularVector(hkVector4 const & direction, hkVector4 & perpendicular);
}


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4UTIL_H__

