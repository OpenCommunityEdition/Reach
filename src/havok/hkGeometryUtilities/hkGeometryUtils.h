#pragma once
#ifndef __HKGEOMETRYUTILS_H__
#define __HKGEOMETRYUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkTransform;
struct hkGeometry;
class hkMatrix4;
class hkBool;
struct hkContainerHeapAllocator;
template<typename T, typename Allocator> class hkArray;

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry & meshGeometry, float threshold = 1e-3f);
    static void weldVertices(hkGeometry & meshGeometry, float threshold, hkBool keepVertexOrder,
                             hkArray<int, hkContainerHeapAllocator> & vertexRemapOut,
                             hkArray<int, hkContainerHeapAllocator> & triangleRemapOut);
    static void createCapsuleGeometry(hkVector4 const & a, hkVector4 const & b, float radius, int sides, int heightSegments,
                                      hkTransform const & transform, hkGeometry * & geometry);
    static float computeVolume(hkGeometry const & geometry);
    static void transformGeometry(hkMatrix4 const & transform, hkGeometry & geometryInOut);
    static void quantize(hkGeometry & geomInOut, int resolution = (1 << 16));
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYUTILS_H__

