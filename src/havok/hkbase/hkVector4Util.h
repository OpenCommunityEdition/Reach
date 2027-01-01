#pragma once
#ifndef __HKVECTOR4UTIL_H__
#define __HKVECTOR4UTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMatrix3;
class hkTransform;
class hkRotation;
class hkVector4;

__declspec(align(16)) union hkIntUnion64
{
    unsigned __int64 m_uint64;
    unsigned short m_uint16[4];
};

namespace hkVector4Util
{
    void buildOrthonormal(hkVector4 const & normal, hkMatrix3 & basis);
    void convertToUint16(hkVector4 const & position, hkVector4 const & offset, hkVector4 const & scale, hkIntUnion64 & result);
    void mulSigns4(hkVector4 & value, hkVector4 const & signs);
    void transformPoints(hkTransform const & transform, hkVector4 const * points, int count, hkVector4 * result);
    void rotateInversePoints(hkRotation const & rotation, hkVector4 const * points, int count, hkVector4 * result);
    void calculatePerpendicularVector(hkVector4 const & direction, hkVector4 & perpendicular);
}


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4UTIL_H__

