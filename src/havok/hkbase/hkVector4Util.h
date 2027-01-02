#pragma once
#ifndef __HKVECTOR4UTIL_H__
#define __HKVECTOR4UTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMatrix3;
class hkAabb;
struct hkAabbUint32;
class hkTransform;
class hkRotation;
class hkVector4;
class hkStringBuf;

__declspec(align(16)) union hkIntUnion64
{
    unsigned __int64 m_uint64;
    unsigned short m_uint16[4];
};

namespace hkVector4Util
{
    void convertAabbToUint32(hkAabb const & aabb, hkVector4 const & offsetLow, hkVector4 const & offsetHigh,
        hkVector4 const & scale, hkAabbUint32 & result);
    void convertAabbFromUint32(hkAabbUint32 const & aabbIn, hkVector4 const & offsetLow, hkVector4 const & scale, hkAabb & aabbOut);
    void compressExpandedAabbUint32(hkAabbUint32 const & expanded, hkAabbUint32 & result);
    void uncompressExpandedAabbUint32(hkAabbUint32 const & expanded, hkAabbUint32 & result);
    void convertToUint16WithClip(hkVector4 const & position, hkVector4 const & offset, hkVector4 const & scale,
        hkVector4 const & min, hkVector4 const & max, hkIntUnion64 & result);
    void buildOrthonormal(hkVector4 const & normal, hkMatrix3 & basis);
    void convertToUint16(hkVector4 const & position, hkVector4 const & offset, hkVector4 const & scale, hkIntUnion64 & result);
    void mulSigns4(hkVector4 & value, hkVector4 const & signs);
    void transformPoints(hkTransform const & transform, hkVector4 const * points, int count, hkVector4 * result);
    void rotatePoints(hkMatrix3 const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut);
    void checkRegisters(unsigned int regs);
    void rotateInversePoints(hkRotation const & rotation, hkVector4 const * points, int count, hkVector4 * result);
    void rotatePoints(hkMatrix3 const & rotation, hkVector4 const * in, int count, hkVector4 * out);
    void calculatePerpendicularVector(hkVector4 const & direction, hkVector4 & perpendicular);
    void dot3_1vs4(hkVector4 const & v, hkVector4 const & a0, hkVector4 const & a1, hkVector4 const & a2, hkVector4 const & a3, hkVector4 & dotsOut);
    void dot3_2vs2(hkVector4 const & a0, hkVector4 const & a1, hkVector4 const & b0, hkVector4 const & b1, hkVector4 & dotsOut);
    char const * toString3(hkVector4 const & v, class hkStringBuf & buf, char sep = ',');
    char const * toString4(hkVector4 const & v, class hkStringBuf & buf, char sep = ',');
    float getFloatToInt16FloorCorrection();
    float getFloatToInt32FloorCorrection();
    unsigned int packQuaternionIntoInt32(hkVector4 const & quaternion);
    void convertToUint32(hkVector4 const & v, hkVector4 const & offset, hkVector4 const & scale, unsigned int * result);
    void dot3_3vs3(hkVector4 const & a0, hkVector4 const & a1, hkVector4 const & a2, hkVector4 const & b0, hkVector4 const & b1, hkVector4 const & b2, hkVector4 & dotsOut);
    void dot4_4vs4(hkVector4 const & a0, hkVector4 const & b0, hkVector4 const & a1, hkVector4 const & b1, hkVector4 const & a2, hkVector4 const & b2, hkVector4 const & a3, hkVector4 const & b3, hkVector4 & dotsOut);
    void transformSpheres(hkTransform const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut);
    void dot3_4vs4(hkVector4 const & a0, hkVector4 const & b0, hkVector4 const & a1, hkVector4 const & b1, hkVector4 const & a2, hkVector4 const & b2, hkVector4 const & a3, hkVector4 const & b3, hkVector4 & dotsOut);
    void mul4xyz1Points(hkTransform const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut);
    void unPackInt32IntoQuaternion(unsigned int val, hkVector4 & qOut);
}


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4UTIL_H__

