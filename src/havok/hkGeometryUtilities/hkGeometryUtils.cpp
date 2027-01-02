#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkGeometryUtilities/hkGeometryUtils.h"
#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hk1AxisSweep.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkIntVector.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkError.h"

#include <ppcintrinsics.h>

inline void hkVector4::setDiv4(hkVector4 const & a, hkVector4 const & b)
{
    hkVector4 t;
    t.setReciprocal4(b);
    reinterpret_cast<__vector4 &>(*this) = __vmulfp(reinterpret_cast<__vector4 const &>(a), reinterpret_cast<__vector4 const &>(t));
}

static const float HK_GEOM_PI = 3.1415927410125732f;

namespace
{
    void hkWeldVertices(hkArray<hkVector4> const & vertsIn, hkArray<hkVector4> & vertsOut, hkArray<int> & vertexRemapOut, float threshold)
    {
        int count = vertsIn.getSize();
        vertexRemapOut.setSize(count);
        hkArray<hk1AxisSweep::AabbInt> allAabbs(count + 4);
        hkVector4 thresh;
        thresh.setAll(threshold / 2.0f);
        allAabbs.setSizeUnchecked(count + 4);
        for (int i = 0; i < count; i++)
        {
            hkAabb aabb;
            aabb.m_min.setSub4(vertsIn[i], thresh);
            aabb.m_max.setAdd4(vertsIn[i], thresh);
            allAabbs[i].set(aabb, i);
        }
        hk1AxisSweep::AabbInt endBox;
        endBox.setEndMarker();
        hk1AxisSweep::AabbInt * end = allAabbs.begin() + count;
        end[0] = endBox;
        end[1] = endBox;
        end[2] = endBox;
        end[3] = endBox;
        hk1AxisSweep::sortAabbs(allAabbs.begin(), count);
        hkSimdReal thresholdSq = threshold * threshold;
        for (int i = 0; i < count; i++)
        {
            int srcKey = allAabbs[i].getKey();
            if (srcKey == -1)
            {
                continue;
            }
            hkVector4 vi;
            reinterpret_cast<__vector4 &>(vi) = reinterpret_cast<__vector4 const &>(vertsIn[srcKey]);
            vertexRemapOut[srcKey] = vertsOut.getSize();
            vertsOut.pushBack(vi);
            for (int j = i + 1; j < count && allAabbs[j].m_min[0] <= allAabbs[i].m_max[0]; j++)
            {
                int secondKey = allAabbs[j].getKey();
                if (secondKey == -1)
                {
                    continue;
                }
                hkVector4 vj;
                reinterpret_cast<__vector4 &>(vj) = reinterpret_cast<__vector4 const &>(vertsIn[secondKey]);
                if (vi.distanceToSquared3(vj) <= thresholdSq)
                {
                    vertexRemapOut[secondKey] = vertexRemapOut[srcKey];
                    allAabbs[j].getKey() = static_cast<hkUint32>(-1);
                }
            }
        }
    }

    hkBool hkTriangle_isDegenerate(hkGeometry::Triangle const & tri)
    {
        return (tri.m_a == tri.m_b || tri.m_a == tri.m_c || tri.m_b == tri.m_c);
    }
}

float _determinant3x3(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c)
{
    hkVector4 cross;
    cross.setCross(b, c);
    float result = a.dot3(cross);
    return result;
}

void hkGeometryUtils::weldVertices(hkGeometry & meshGeometry, float threshold)
{
    hkArray<int> vertexRemap;
    hkArray<int> triangleRemap;
    weldVertices(meshGeometry, threshold, false, vertexRemap, triangleRemap);
}

void hkGeometryUtils::weldVertices(hkGeometry & meshGeometry, float threshold, hkBool keepVertexOrder,
                                   hkArray<int> & vertexRemapOut, hkArray<int> & triangleRemapOut)
{
    int origNumVertices = meshGeometry.m_vertices.getSize();
    int origNumTris = meshGeometry.m_triangles.getSize();
    vertexRemapOut.setSize(origNumVertices);
    {
        hkArray<hkVector4> vertsUnique;
        hkWeldVertices(meshGeometry.m_vertices, vertsUnique, vertexRemapOut, threshold);
        if (keepVertexOrder)
        {
            hkArray<hkVector4> orderedVerts;
            hkArray<int> orderMap;
            orderMap.setSize(vertsUnique.getSize(), -1);
            for (int i = 0; i < vertexRemapOut.getSize(); i++)
            {
                int origIdx = i;
                int uniqueIdx = vertexRemapOut[i];
                int dstIdx = orderMap[uniqueIdx];
                if (dstIdx == -1)
                {
                    dstIdx = orderedVerts.getSize();
                    orderMap[uniqueIdx] = dstIdx;
                    orderedVerts.pushBack(vertsUnique[uniqueIdx]);
                }
                vertexRemapOut[origIdx] = dstIdx;
            }
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Misc\\hkGeometryUtils.cpp"
#line 135
            if (!(orderedVerts.getSize() == vertsUnique.getSize()) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x36b08746, "orderedVerts.getSize() == uniqueVerts.getSize()", __FILE_HAVOK__, __LINE__)) { __debugbreak(); }
#pragma pop_macro("__FILE_HAVOK__")
            meshGeometry.m_vertices = orderedVerts;
        }
        else
        {
            meshGeometry.m_vertices = vertsUnique;
        }
    }
    for (int t = 0; t < origNumTris; t++)
    {
        hkGeometry::Triangle & tri = meshGeometry.m_triangles[t];
        tri.m_a = vertexRemapOut[tri.m_a];
        tri.m_b = vertexRemapOut[tri.m_b];
        tri.m_c = vertexRemapOut[tri.m_c];
    }
    triangleRemapOut.setSize(origNumTris);
    {
        hkGeometry::Triangle * outTri = meshGeometry.m_triangles.begin();
        for (int t = 0; t < origNumTris; t++)
        {
            hkGeometry::Triangle & curTri = meshGeometry.m_triangles[t];
            int outIdx = -1;
            if (!hkTriangle_isDegenerate(curTri))
            {
                outIdx = static_cast<int>(outTri - meshGeometry.m_triangles.begin());
                *outTri = curTri;
                outTri++;
            }
            triangleRemapOut[t] = outIdx;
        }
        meshGeometry.m_triangles.setSize(static_cast<int>(outTri - meshGeometry.m_triangles.begin()));
    }
}

void hkGeometryUtils::createCapsuleGeometry(hkVector4 const & top, hkVector4 const & bottom, float radius,
                                            int numHeightSegments, int numSides, hkTransform const & transform,
                                            hkGeometry * & geometryOut)
{
    int halfCount = numSides >> 1;
    hkArray<hkVector4> verts;
    hkTransform localTransform;
    hkVector4 axis;
    axis.setSub4(bottom, top);
    float height = axis.length3();
    if (height > 0.0f)
    {
        axis.normalize3();
        static __vector4 const zVec = { 0.0f, 0.0f, 1.0f, 0.0f };
        hkVector4 zAxis;
        zAxis = zVec;
        if (hkMath::fabs(axis.dot3(zAxis)) < 0.99999f)
        {
            hkRotation rot;
            hkVector4 & col0 = rot.getColumn(0);
            hkVector4 & yCol = rot.getColumn(1);
            hkVector4 & col2 = rot.getColumn(2);
            col2 = axis;
            yCol.setCross(col2, zAxis);
            yCol.normalize3();
            col0.setCross(yCol, col2);
            localTransform.setRotation(rot);
        }
        else
        {
            localTransform.setIdentity();
        }
    }
    else
    {
        localTransform.setIdentity();
    }
    {
        hkVector4 midpoint;
        midpoint.setAdd4(top, bottom);
        midpoint.mul4(0.5f);
        localTransform.setTranslation(midpoint);
    }

    hkVector4 capTop;
    capTop.set(0.0f, 0.0f, -height / 2.0f, 0.0f);
    hkVector4 topPos;
    topPos.set(0.0f, 0.0f, height / 2.0f, 0.0f);
    hkVector4 botPos;
    botPos.setSub4(topPos, capTop);

    hkVector4 dirZ;
    dirZ.set(0.0f, 0.0f, 1.0f, 0.0f);
    hkVector4 seg;
    seg.set(1.0f, 0.0f, 0.0f, 0.0f);
    hkVector4 unitY;
    unitY.set(0.0f, -1.0f, 0.0f, 0.0f);

    verts.reserveExactly(2 * halfCount * numSides + 2 + (numHeightSegments - 1) * numSides);

    hkVector4 v;
    v.set(0.0f, 0.0f, height * 0.5f + radius, 0.0f);
    v.setTransformedPos(localTransform, v);
    verts.pushBack(v);

    int s;
    int j;
    for (s = halfCount - 1; s >= 0; s--)
    {
        hkQuaternion quat1(unitY, (static_cast<float>(s) / static_cast<float>(halfCount)) * HK_GEOM_PI * 0.5f);
        hkVector4 pt1;
        pt1.setRotatedDir(quat1, seg);
        for (j = 0; j < numSides; j++)
        {
            hkQuaternion q2(dirZ, (static_cast<float>(j) / static_cast<float>(numSides)) * HK_GEOM_PI * 2.0f);
            hkVector4 sideDir;
            sideDir.setRotatedDir(q2, pt1);
            float r = radius;
            v.setAddMul4(topPos, sideDir, r);
            v.setTransformedPos(localTransform, v);
            verts.pushBack(v);
        }
    }

    for (j = numHeightSegments - 1; j > 0; j--)
    {
        for (s = 0; s < numSides; s++)
        {
            hkQuaternion q(dirZ, (static_cast<float>(s) / static_cast<float>(numSides)) * HK_GEOM_PI * 2.0f);
            hkVector4 p;
            p.setRotatedDir(q, seg);
            hkVector4 base;
            base.setAddMul4(capTop, botPos, static_cast<float>(j) / static_cast<float>(numHeightSegments));
            float r = radius;
            v.setAddMul4(base, p, r);
            v.setTransformedPos(localTransform, v);
            verts.pushBack(v);
        }
    }

    for (s = 0; s < halfCount; s++)
    {
        hkQuaternion quat1(unitY, (-static_cast<float>(s) / static_cast<float>(halfCount)) * HK_GEOM_PI * 0.5f);
        hkVector4 pt1;
        pt1.setRotatedDir(quat1, seg);
        for (j = 0; j < numSides; j++)
        {
            hkQuaternion rot2(dirZ, (static_cast<float>(j) / static_cast<float>(numSides)) * HK_GEOM_PI * 2.0f);
            hkVector4 v2;
            v2.setRotatedDir(rot2, pt1);
            float rad = radius;
            v.setAddMul4(capTop, v2, rad);
            v.setTransformedPos(localTransform, v);
            verts.pushBack(v);
        }
    }

    v.set(0.0f, 0.0f, -(height * 0.5f + radius), 0.0f);
    v.setTransformedPos(localTransform, v);
    verts.pushBack(v);

    hkGeometry * geom = new hkGeometry;
    geom->m_vertices = verts;
    for (int k = 0; k < geom->m_vertices.getSize(); k++)
    {
        geom->m_vertices[k].setTransformedPos(transform, geom->m_vertices[k]);
    }

    hkGeometry::Triangle zAxisVec;
    zAxisVec.m_material = -1;
    int ringBase = 1;
    for (s = 0; s < numSides; s++)
    {
        zAxisVec.m_a = 0;
        zAxisVec.m_b = ringBase + s;
        zAxisVec.m_c = ringBase + (s + 1) % numSides;
        geom->m_triangles.pushBack(zAxisVec);
    }

    for (j = 0; j < (halfCount - 1) * 2 + numHeightSegments; j++)
    {
        for (s = 0; s < numSides; s++)
        {
            zAxisVec.m_a = ringBase + s;
            zAxisVec.m_b = ringBase + numSides + s;
            zAxisVec.m_c = ringBase + numSides + (s + 1) % numSides;
            geom->m_triangles.pushBack(zAxisVec);

            zAxisVec.m_b = ringBase + s;
            zAxisVec.m_a = ringBase + (s + 1) % numSides;
            zAxisVec.m_c = ringBase + numSides + (s + 1) % numSides;
            geom->m_triangles.pushBack(zAxisVec);
        }
        ringBase += numSides;
    }

    for (s = 0; s < numSides; s++)
    {
        zAxisVec.m_b = ringBase + s;
        zAxisVec.m_a = ringBase + (s + 1) % numSides;
        zAxisVec.m_c = ringBase + numSides;
        geom->m_triangles.pushBack(zAxisVec);
    }

    geometryOut = geom;
}

float hkGeometryUtils::computeVolume(hkGeometry const & geometry)
{
    float vol = 0.0f;
    hkArray<hkVector4> const & verts = geometry.m_vertices;
    hkArray<hkGeometry::Triangle> const & tris = geometry.m_triangles;
    for (int i = 0; i < geometry.m_triangles.getSize(); i++)
    {
        vol += _determinant3x3(verts[tris[i].m_a], verts[tris[i].m_b], verts[tris[i].m_c]);
    }
    vol /= 6.0f;
    return vol;
}

void hkGeometryUtils::transformGeometry(hkMatrix4 const & transform, hkGeometry & geometryInOut)
{
    for (int i = 0; i < geometryInOut.m_vertices.getSize(); i++)
    {
        transform.transformPosition(geometryInOut.m_vertices[i], geometryInOut.m_vertices[i]);
    }
}

void hkGeometryUtils::quantize(hkGeometry & geomInOut, int resolution)
{
    hkAabb aabb;
    aabb.setEmpty();
    for (int i = 0; i < geomInOut.m_vertices.getSize(); i++)
    {
        aabb.includePoint(geomInOut.m_vertices[i]);
    }
    hkVector4 eps;
    eps.setAll(0.01f);
    aabb.m_min.sub4(eps);
    aabb.m_max.add4(eps);
    hkVector4 size;
    size.setSub4(aabb.m_max, aabb.m_min);
    hkVector4 dim;
    dim.setAll(static_cast<float>(resolution) - 1.0f);
    hkVector4 scale;
    scale.setDiv4(size, dim);
    hkVector4 invScale;
    invScale.setDiv4(dim, size);
    for (int i = 0; i < geomInOut.m_vertices.getSize(); i++)
    {
        hkVector4 v;
        v.setSub4(geomInOut.m_vertices[i], aabb.m_min);
        v.mul4(invScale);
        hkIntVector iv;
        iv.convertFromF32toU32(v);
        iv.convertToF32fromU32(v);
        v.setMax4(hkVector4::getZero(), v);
        v.setMin4(dim, v);
        v.mul4(scale);
        geomInOut.m_vertices[i].setAdd4(v, aabb.m_min);
    }
}
