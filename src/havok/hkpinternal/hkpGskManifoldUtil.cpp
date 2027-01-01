/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpinternal/hkpGskCache.h"

#include "havok/hkpinternal/hkpGskManifoldUtil.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Gjk\\GskManifold\\hkpGskManifoldUtil.cpp"
#ifndef hkSizeOf
#define hkSizeOf(A) static_cast<int>(sizeof(A))
#endif

/* ---------- constants */

/* ---------- definitions */

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T temp = a;
    a = b;
    b = temp;
}

/* ---------- prototypes */

int hkGskManifold_convertFeature(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertPointPoint(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertPointEdge(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertEdgePoint(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertPointFace(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertFacePoint(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_convertEdgeEdge(hkpGskManifoldWork const & work, hkpGskManifold::ContactPoint const & feature, hkGskManifoldConvertOut & out);
int hkGskManifold_findRedundant5thPoint(hkpProcessCdPoint * points);

/* ---------- globals */

static int s_numRedundant5thPointFallback = 0;
static int s_numRedundant5thPointKept4th = 0;
static int s_numRedundant5thPointAngle = 0;

/* ---------- public code */

extern "C" void hkGskManifold_removePoint(hkpGskManifold & manifold, int index)
{
    int oldCount = manifold.m_numContactPoints;
    int newCount = oldCount - 1;
    manifold.m_numContactPoints = static_cast<unsigned char>(newCount);
    manifold.m_contactPoints[index] = manifold.m_contactPoints[newCount];
    hkGskManifold_downshiftVertices(manifold, oldCount, newCount);
    hkGskManifold_garbageCollect(manifold);
    hkGskManifold_verify(manifold);
}

void hkGskManifold_verify(hkpGskManifold const & manifold)
{
#line 44
    HK_ASSERT(0xf0200404, manifold.getTotalSizeInBytes() <= hkSizeOf(hkpGskManifold));
    unsigned char vertUsed[16];
    reinterpret_cast<unsigned int *>(vertUsed)[0] = 0;
    reinterpret_cast<unsigned int *>(vertUsed)[1] = 0;
    reinterpret_cast<unsigned int *>(vertUsed)[2] = 0;
    reinterpret_cast<unsigned int *>(vertUsed)[3] = 0;
    int numVerts = manifold.m_numVertsA + manifold.m_numVertsB;
    for (int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        hkpGskManifold::ContactPoint const & feature = manifold.m_contactPoints[i];
        int featureNumVerts = feature.m_dimA + feature.m_dimB;
        if (featureNumVerts == 0)
        {
            return;
        }
        for (int j = 0; j < featureNumVerts; ++j)
        {
#line 66
            HK_ASSERT(0xf0200404, (feature.m_vert[0] & 0xf) == 0);
            int id = feature.m_vert[j] >> 4;
#line 68
            HK_ASSERT(0xf0200404, id >=0 && id < numVerts);
            vertUsed[id] = 1;
        }
    }
    for (int i = 0; i < numVerts; ++i)
    {
        if (!vertUsed[i])
        {
#line 79
            HK_ASSERT(0xf0200404, 0);
        }
    }
}

void hkGskManifold_garbageCollect(hkpGskManifold & manifold)
{
    __declspec(align(16)) unsigned char picked[16];
    reinterpret_cast<hkVector4 *>(picked)->setZero4();
    for (unsigned int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        hkpGskManifold::ContactPoint const & feature = manifold.m_contactPoints[i];
        int featureNumVerts = feature.m_dimA + feature.m_dimB;
        picked[feature.m_vert[0] >> 4] = 1;
        picked[feature.m_vert[1] >> 4] = 1;
        if (featureNumVerts >= 3)
        {
            picked[feature.m_vert[2] >> 4] = 1;
        }
        if (featureNumVerts == 4)
        {
            picked[feature.m_vert[3] >> 4] = 1;
        }
    }

    hkPadSpu<unsigned int> vertexMap[16];
    {
        unsigned short * ids = manifold.getVertexIds();
        int pointCount = manifold.m_numVertsA + manifold.m_numVertsB;
        int i = 0;
        int dstIdx = 0;
        unsigned int offSimd = 0;
        for (; i < pointCount; ++i)
        {
            vertexMap[i] = offSimd;
            if (picked[i])
            {
                ids[dstIdx] = ids[i];
                ++dstIdx;
                offSimd += 16;
                continue;
            }
        }

        manifold.m_numVertsA = static_cast<unsigned char>(static_cast<unsigned int>(vertexMap[manifold.m_numVertsA]) / 16);
        manifold.m_numVertsB = static_cast<unsigned char>(dstIdx - manifold.m_numVertsA);

        for (unsigned int j = 0; j < manifold.m_numContactPoints; ++j)
        {
            hkpGskManifold::ContactPoint & feature = manifold.m_contactPoints[j];
            feature.m_vert[0] = static_cast<unsigned char>(vertexMap[feature.m_vert[0] >> 4]);
            feature.m_vert[1] = static_cast<unsigned char>(vertexMap[feature.m_vert[1] >> 4]);
            feature.m_vert[2] = static_cast<unsigned char>(vertexMap[feature.m_vert[2] >> 4]);
            feature.m_vert[3] = static_cast<unsigned char>(vertexMap[feature.m_vert[3] >> 4]);
        }
    }
}

extern "C" void hkGskManifold_verifyAndGetPoints(
    hkpGskManifold & manifold,
    hkpGskManifoldWork const & work,
    int startIndex,
    hkpProcessCollisionOutput & output,
    hkpContactMgr * contactMgr)
{
    hkGskManifold_verify(manifold);
    int origCount = manifold.m_numContactPoints;
    int newCount = origCount;
    for (int i = startIndex; static_cast<unsigned int>(i) < static_cast<unsigned int>(newCount); ++i)
    {
        hkpProcessCdPoint * cp = output.reserveContactPoints(1);
        hkpGskManifold::ContactPoint & newFeature = manifold.m_contactPoints[i];
        hkGskManifoldConvertOut outPoint;
        outPoint.m_pointA.setZero4();
        outPoint.m_difference.setZero4();
        outPoint.m_normal.setZero4();
        int failed = hkGskManifold_convertFeature(work, newFeature, outPoint);
        if (failed == 0)
        {
            hkVector4 const & planeNormal = outPoint.m_normal;
            float distance = planeNormal.dot3(outPoint.m_difference);
            float totalRadius = static_cast<float>(work.m_radiusA) + static_cast<float>(work.m_radiusB);
            float sepDist = static_cast<float>(work.m_radiusB) - distance;
            hkSimdReal simdOff(sepDist);
            distance -= totalRadius;
            if (distance < static_cast<float>(work.m_tolerance))
            {
                cp->m_contact.getPosition().setAddMul4(outPoint.m_pointA, planeNormal, simdOff);
                cp->m_contact.getSeparatingNormal() = planeNormal;
                cp->m_contact.setDistance(distance);
                cp->m_contactPointId = newFeature.m_id;
                output.commitContactPoints(1);
                continue;
            }
        }
        output.abortContactPoints(1);
        if (newFeature.m_id != 0xffff)
        {
            contactMgr->removeContactPoint(newFeature.m_id, *output.m_constraintOwner.val());
        }
        --newCount;
        newFeature = manifold.m_contactPoints[newCount];
        --i;
    }
    if (static_cast<unsigned int>(origCount) > static_cast<unsigned int>(newCount))
    {
        manifold.m_numContactPoints = static_cast<unsigned char>(newCount);
        hkGskManifold_downshiftVertices(manifold, origCount, newCount);
        hkGskManifold_garbageCollect(manifold);
    }
    hkGskManifold_verify(manifold);
}

int hkGskManifold_convertFeature(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    switch ((feature.m_dimA << 2) + feature.m_dimB)
    {
    case 0:
        return 1;
    case 5:
        return hkGskManifold_convertPointPoint(work, feature, out);
    case 6:
        return hkGskManifold_convertPointEdge(work, feature, out);
    case 7:
        return hkGskManifold_convertPointFace(work, feature, out);
    case 9:
        return hkGskManifold_convertEdgePoint(work, feature, out);
    case 10:
        return hkGskManifold_convertEdgeEdge(work, feature, out);
    case 13:
        return hkGskManifold_convertFacePoint(work, feature, out);
    default:
        return 1;
    }
}

int hkGskManifold_convertPointPoint(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & vertA = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & vertB = work.getVertexB(feature.m_vert[1]);
    hkVector4 diff;
    diff.setSub4(vertA, vertB);
    float distSq = diff.lengthSquared3();
    if (distSq > work.m_maxDistanceSquared)
    {
        return 1;
    }
    out.m_difference = diff;
    out.m_normal = work.m_separatingNormal;
    out.m_pointA = vertA;
    return 0;
}

int hkGskManifold_convertPointEdge(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & vertA = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & vB = work.getVertexB(feature.m_vert[1]);
    hkVector4 const & b2 = work.getVertexB(feature.m_vert[2]);
    out.m_pointA = vertA;
    out.m_normal = work.m_separatingNormal;
    hkVector4 dirB;
    dirB.setSub4(b2, vB);
    hkVector4 toA0;
    toA0.setSub4(b2, vertA);
    hkVector4 p0;
    p0.setSub4(vertA, vB);
    hkVector4 crossA;
    crossA.setCross(dirB, toA0);
    hkVector4 dots;
    hkVector4Util::dot3_3vs3(toA0, dirB, p0, dirB, crossA, crossA, dots);
    float dirLenSq = dirB.lengthSquared3();
    int flags = dots.compareLessThanZero4().anyIsSet(static_cast<hkVector4Comparison::Mask>(12));
    if (dots(3) > static_cast<float>(work.m_maxDistanceSquared) * dirLenSq || flags)
    {
        return 1;
    }
    hkSimdReal d0 = dots.getSimdAt(0) / (dots.getSimdAt(0) + dots.getSimdAt(1));
    hkVector4 vertexB;
    vertexB.setInterpolate4(vB, b2, d0);
    out.m_difference.setSub4(vertA, vertexB);
    return 0;
}

int hkGskManifold_convertEdgePoint(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & b0 = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & vertA = work.getVertexB(feature.m_vert[1]);
    hkVector4 const & va = work.getVertexB(feature.m_vert[2]);
    out.m_normal = work.m_separatingNormal;
    hkVector4 edge0;
    edge0.setSub4(vertA, b0);
    hkVector4 toA0;
    toA0.setSub4(vertA, va);
    hkVector4 toB2;
    toB2.setSub4(va, b0);
    hkVector4 crossB;
    crossB.setCross(edge0, toA0);
    hkVector4 dots;
    hkVector4Util::dot3_3vs3(toA0, edge0, toB2, edge0, crossB, crossB, dots);
    float edgeLengthSq = edge0.lengthSquared3();
    int flags = dots.compareLessThanZero4().anyIsSet(static_cast<hkVector4Comparison::Mask>(12));
    if (dots(3) > static_cast<float>(work.m_maxDistanceSquared) * edgeLengthSq || flags)
    {
        return 1;
    }
    hkSimdReal t2 = dots.getSimdAt(0) / (dots.getSimdAt(0) + dots.getSimdAt(1));
    out.m_pointA.setInterpolate4(vertA, b0, t2);
    out.m_difference.setSub4(out.m_pointA, va);
    return 0;
}

int hkGskManifold_convertPointFace(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & vertA = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & vB = work.getVertexB(feature.m_vert[1]);
    hkVector4 const & vb2 = work.getVertexB(feature.m_vert[2]);
    hkVector4 const & b0 = work.getVertexB(feature.m_vert[3]);
    out.m_pointA = vertA;
    out.m_difference.setSub4(vertA, vB);
    hkVector4 e2;
    e2.setSub4(b0, vb2);
    hkVector4 dirB;
    dirB.setSub4(vB, b0);
    hkVector4 edgeB;
    edgeB.setSub4(vb2, vB);
    hkVector4 nrm;
    nrm.setCross(e2, dirB);
    nrm.normalize3();
    hkVector4 p1;
    p1.setSub4(vertA, vb2);
    hkVector4 rel1;
    rel1.setSub4(vertA, b0);
    hkVector4 pa1;
    pa1.setSub4(vertA, vB);
    hkVector4 perp;
    perp.setCross(p1, e2);
    hkVector4 cB;
    cB.setCross(rel1, dirB);
    hkVector4 triC0;
    triC0.setCross(pa1, edgeB);
    hkVector4 dot;
    hkVector4Util::dot3_1vs4(nrm, perp, cB, triC0, work.m_separatingNormal, dot);
    out.m_normal = nrm;
    int flags = dot.compareLessThanZero4().getMask();
    if (flags & 1)
    {
        out.m_normal.setNeg4(nrm);
    }
    return (flags & 0xe) ^ 0xe;
}

int hkGskManifold_convertFacePoint(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & pA = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & a = work.getVertexB(feature.m_vert[1]);
    hkVector4 const & vertA = work.getVertexB(feature.m_vert[2]);
    hkVector4 const & b0 = work.getVertexB(feature.m_vert[3]);
    out.m_pointA = b0;
    out.m_difference.setSub4(pA, b0);
    hkVector4 e2;
    e2.setSub4(vertA, a);
    hkVector4 edge2;
    edge2.setSub4(pA, vertA);
    hkVector4 edgeB;
    edgeB.setSub4(a, pA);
    hkVector4 nrm;
    nrm.setCross(e2, edge2);
    nrm.normalize3();
    hkVector4 toB0;
    toB0.setSub4(b0, a);
    hkVector4 pb0;
    pb0.setSub4(b0, vertA);
    hkVector4 pb2;
    pb2.setSub4(b0, pA);
    hkVector4 cA;
    cA.setCross(toB0, e2);
    hkVector4 cross0;
    cross0.setCross(pb0, edge2);
    hkVector4 ca0;
    ca0.setCross(pb2, edgeB);
    hkVector4 dot;
    hkVector4Util::dot3_1vs4(nrm, cA, cross0, ca0, work.m_separatingNormal, dot);
    hkSimdReal s0 = out.m_difference.dot3(nrm);
    out.m_pointA.setAddMul4(b0, nrm, s0);
    out.m_normal = nrm;
    int flags = dot.compareLessThanZero4().getMask();
    if (flags & 1)
    {
        out.m_normal.setNeg4(nrm);
    }
    return (flags & 0xe) ^ 0xe;
}

int hkGskManifold_convertEdgeEdge(
    hkpGskManifoldWork const & work,
    hkpGskManifold::ContactPoint const & feature,
    hkGskManifoldConvertOut & out)
{
    hkVector4 const & vA = work.getVertexA(feature.m_vert[0]);
    hkVector4 const & vertA = work.getVertexA(feature.m_vert[1]);
    hkVector4 const & ptB = work.getVertexB(feature.m_vert[2]);
    hkVector4 const & pB = work.getVertexB(feature.m_vert[3]);
    hkVector4 edge0;
    edge0.setSub4(vertA, vA);
    hkVector4 dirB;
    dirB.setSub4(pB, ptB);
    hkVector4 pb1;
    pb1.setSub4(vA, ptB);
    hkVector4 pa1;
    pa1.setSub4(vertA, pB);
    hkVector4 normal;
    normal.setCross(edge0, dirB);
    hkVector4 crossB;
    crossB.setCross(edge0, normal);
    hkVector4 cb0;
    cb0.setCross(dirB, normal);
    out.m_normal = work.m_separatingNormal;
    hkVector4 dots;
    hkVector4Util::dot3_2vs2(pb1, pa1, cb0, crossB, dots);
    int mask = dots.compareLessThanZero4().getMask();
    if (mask != 12 && mask != 3)
    {
        return 1;
    }
    hkSimdReal s1 = dots.getSimdAt(0);
    hkSimdReal u2 = s1 / (s1 - dots.getSimdAt(2));
    out.m_pointA.setInterpolate4(vA, vertA, u2);
    hkSimdReal t0 = dots.getSimdAt(1);
    hkSimdReal s0 = t0 / (t0 - dots.getSimdAt(3));
    hkVector4 b2;
    b2.setInterpolate4(ptB, pB, s0);
    out.m_difference.setSub4(out.m_pointA, b2);
    return 0;
}

extern "C" int hkGskManifold_doesPointExistAndResort(hkpGskManifold & manifold, hkpGskCache const & cache)
{
    unsigned int i;
    for (i = 0; i < manifold.m_numContactPoints; ++i)
    {
        hkpGskManifold::ContactPoint & feature = manifold.m_contactPoints[i];
        if (static_cast<unsigned char>(cache.m_dimA) != feature.m_dimA || static_cast<unsigned char>(cache.m_dimB) != feature.m_dimB)
        {
            continue;
        }
        int totalVerts = static_cast<unsigned char>(cache.m_dimA) + static_cast<unsigned char>(cache.m_dimB);
        if (cache.m_vertices[0] != manifold.getVertexId(feature, 0))
        {
            continue;
        }
        if (cache.m_vertices[1] != manifold.getVertexId(feature, 1))
        {
            continue;
        }
        if (totalVerts > 2 && cache.m_vertices[2] != manifold.getVertexId(feature, 2))
        {
            continue;
        }
        if (totalVerts > 3 && cache.m_vertices[3] != manifold.getVertexId(feature, 3))
        {
            continue;
        }
        goto found;
    }
    if (static_cast<unsigned char>(cache.m_dimA) == 1 || static_cast<unsigned char>(cache.m_dimB) == 1)
    {
        for (i = 0; i < manifold.m_numContactPoints; ++i)
        {
            hkpGskManifold::ContactPoint & feature = manifold.m_contactPoints[i];
            if (static_cast<unsigned char>(cache.m_dimA) == 1 && feature.m_dimA == 1 && manifold.getVertexId(feature, 0) == cache.m_vertices[0])
            {
                feature.m_dimA = 0;
                feature.m_dimB = 0;
                break;
            }
            if (static_cast<unsigned char>(cache.m_dimB) == 1 && feature.m_dimB == 1 && manifold.getVertexId(feature, feature.m_dimA) == cache.m_vertices[static_cast<unsigned char>(cache.m_dimA)])
            {
                feature.m_dimA = 0;
                feature.m_dimB = 0;
                break;
            }
        }
    }
    return 0;

found:
    if (i > 0)
    {
        hkAlgorithm::swap(manifold.m_contactPoints[i], manifold.m_contactPoints[0]);
    }
    hkGskManifold_verify(manifold);
    return 1;
}

extern "C" int hkGskManifold_addPoint(
    hkpGskManifold & manifold,
    hkpCdBody const & bodyA,
    hkpCdBody const & bodyB,
    hkpProcessCollisionInput const & input,
    hkpProcessCollisionOutput & output,
    hkpGskCache const * cache,
    hkpProcessCdPoint * newCdPointInResultArray,
    hkpProcessCdPoint * resultPointArray,
    hkpContactMgr * contactMgr,
    int forceKeepNewPoint)
{
    hkGskManifold_verify(manifold);
    int insertIdx = 4;
#line 778
    HK_ASSERT2(0xf0010456, newCdPointInResultArray == resultPointArray + manifold.m_numContactPoints, "Your newCdPointInResultArray must be the last point in resultPointArray");
    unsigned short id;
    if (manifold.m_numContactPoints == 4)
    {
#line 785
        HK_ASSERT(0xf0050356, resultPointArray->m_contactPointId == manifold.m_contactPoints[0].m_id);
#line 791
        HK_ASSERT2(0xad65bd55, resultPointArray + 4 == newCdPointInResultArray, "Internal error. ProcessCdPoints not ordered properly.");
        int removeIdx = hkGskManifold_findRedundant5thPoint(resultPointArray);
        if (removeIdx == 4)
        {
            return 5;
        }
        {
            hkpGskManifold::ContactPoint & dropFeature = manifold.m_contactPoints[removeIdx];
            contactMgr->removeContactPoint(dropFeature.m_id, *output.m_constraintOwner.val());
            if (removeIdx != 0)
            {
                dropFeature = manifold.m_contactPoints[0];
            }
            else
            {
                dropFeature = manifold.m_contactPoints[1];
            }
            hkGskManifold_garbageCollect(manifold);
            id = contactMgr->addContactPoint(bodyA, bodyB, input, output, cache, newCdPointInResultArray->m_contact);
            if (id == 0xffff)
            {
                manifold.m_contactPoints[0] = manifold.m_contactPoints[3];
                int oldCount = manifold.m_numContactPoints;
                int newCount = oldCount - 1;
                manifold.m_numContactPoints = static_cast<unsigned char>(newCount);
                hkGskManifold_downshiftVertices(manifold, oldCount, newCount);
                resultPointArray[removeIdx] = resultPointArray[3];
                return 6;
            }
            newCdPointInResultArray->m_contactPointId = id;
            resultPointArray[removeIdx] = *newCdPointInResultArray;
            insertIdx = removeIdx;
        }
    }
    else
    {
        if (!forceKeepNewPoint || static_cast<unsigned char>(cache->m_dimB) == 3)
        {
            id = contactMgr->addContactPoint(bodyA, bodyB, input, output, cache, newCdPointInResultArray->m_contact);
            if (id == 0xffff)
            {
                return 5;
            }
        }
        else
        {
            id = 0xffff;
        }
        newCdPointInResultArray->m_contactPointId = id;
        int oldCount = manifold.m_numContactPoints;
        int newCount = oldCount + 1;
        hkGskManifold_upShiftVertices(manifold, oldCount, newCount);
        manifold.m_contactPoints[oldCount] = manifold.m_contactPoints[0];
        manifold.m_numContactPoints = static_cast<unsigned char>(newCount);
        if (static_cast<unsigned int>(newCount) > 1)
        {
            hkGskManifold_verify(manifold);
        }
    }

    hkpGskManifold::ContactPoint * cur = &manifold.m_contactPoints[0];
    cur->m_dimA = static_cast<unsigned char>(cache->m_dimA);
    cur->m_dimB = static_cast<unsigned char>(cache->m_dimB);
    cur->zeroVerts();
    cur->m_id = id;

    unsigned short * ids = manifold.getVertexIds();
    int shiftA = 0;
    for (int i = 0; i < static_cast<unsigned char>(cache->m_dimA); ++i)
    {
        unsigned short key = cache->m_vertices[i];
        unsigned int index;
        for (index = 0; index < manifold.m_numVertsA; ++index)
        {
            if (ids[index] == key)
            {
                goto foundA;
            }
        }
        for (unsigned int k = manifold.m_numVertsA + manifold.m_numVertsB; k > index; --k)
        {
            ids[k] = ids[k - 1];
        }
        ids[index] = key;
        manifold.m_numVertsA = static_cast<unsigned char>(manifold.m_numVertsA + 1);
        shiftA += 16;
foundA:
        cur->m_vert[i] = static_cast<unsigned char>(index * 16);
    }

    if (shiftA != 0)
    {
        hkpGskManifold::ContactPoint * f = &manifold.m_contactPoints[1];
        for (unsigned int idx = 1; idx < manifold.m_numContactPoints; ++f, ++idx)
        {
            for (unsigned int j = f->m_dimA; j < static_cast<unsigned int>(f->m_dimA + f->m_dimB); ++j)
            {
                f->m_vert[j] = static_cast<unsigned char>(f->m_vert[j] + shiftA);
            }
        }
    }

    for (int i = 0; i < static_cast<unsigned char>(cache->m_dimB); ++i)
    {
        unsigned short vertId = cache->m_vertices[i + static_cast<unsigned char>(cache->m_dimA)];
        int total = manifold.m_numVertsA + manifold.m_numVertsB;
        int index;
        for (index = manifold.m_numVertsA; index < total; ++index)
        {
            if (ids[index] == vertId)
            {
                goto foundB;
            }
        }
        ids[index] = vertId;
        manifold.m_numVertsB = static_cast<unsigned char>(manifold.m_numVertsB + 1);
foundB:
        cur->m_vert[i + static_cast<unsigned char>(cache->m_dimA)] = static_cast<unsigned char>(index * 16);
    }

    hkGskManifold_verify(manifold);
    return insertIdx;
}

int hkGskManifold_findRedundant5thPoint(hkpProcessCdPoint * points)
{
    int const origCount = 5;
    hkPadSpu<int> taken[5];
    taken[0] = 0;
    taken[1] = 0;
    taken[2] = 0;
    taken[3] = 0;
    taken[4] = 0;

    float lenSq = 0.0f;
    float dist2 = 3.40282002e+38f;
    float distSq = 0.0f;
    int k = 0;
    hkVector4 const & pos = points[4].m_contact.getPosition();
    int outIdx = 0;
    float d2[4];
    for (int i = 0; i < 4; ++i)
    {
        hkVector4 const & curPos = points[i].m_contact.getPosition();
        hkVector4 diff;
        diff.setSub4(pos, curPos);
        d2[i] = diff.lengthSquared3();
        if (d2[i] > lenSq)
        {
            lenSq = d2[i];
            k = i;
        }
        if (d2[i] < dist2)
        {
            dist2 = d2[i];
            outIdx = i;
        }
    }
    taken[k] = 1;
    distSq = points[4].m_contact.getDistance() - points[outIdx].m_contact.getDistance();

    int dstIdx = 4;
    {
        float bestDistSq = lenSq * 1.04999995f;
        hkVector4 const & pt0 = points[k].m_contact.getPosition();
        for (int i = 0; i < origCount; ++i)
        {
            if (taken[i])
            {
                continue;
            }
            hkVector4 const & pi = points[i].m_contact.getPosition();
            hkVector4 diff;
            diff.setSub4(pt0, pi);
            float dSq = diff.lengthSquared3();
            if (dSq > bestDistSq)
            {
                bestDistSq = dSq;
                dstIdx = i;
            }
        }
    }
    taken[dstIdx] = 1;

    int dropIdx = 0;
    {
        hkVector4 const & posA = points[k].m_contact.getPosition();
        hkVector4 const & posB = points[dstIdx].m_contact.getPosition();
        hkVector4 eB;
        eB.setSub4(posA, posB);
        float maxAreaSq = 0.0f;
        for (int i = 0; i < origCount; ++i)
        {
            if (taken[i])
            {
                continue;
            }
            hkVector4 const & pi = points[i].m_contact.getPosition();
            hkVector4 diff;
            diff.setSub4(pi, posA);
            hkVector4 cross;
            cross.setCross(diff, eB);
            float dist = cross.dot3(cross);
            if (dist > maxAreaSq)
            {
                maxAreaSq = dist;
                dropIdx = i;
            }
        }
    }
    taken[dropIdx] = 1;

    int j = 0;
    {
        float areaSq = 0.0f;
        hkVector4 const & basePos = points[dropIdx].m_contact.getPosition();
        for (int i = 0; i < origCount; ++i)
        {
            if (taken[i])
            {
                continue;
            }
            hkVector4 const & pi = points[i].m_contact.getPosition();
            hkVector4 diff;
            diff.setSub4(basePos, pi);
            float d = diff.dot3(diff);
            if (d > areaSq)
            {
                areaSq = d;
                j = i;
            }
        }
    }
    taken[j] = 1;

    if (taken[4] || distSq >= 0.0f || dist2 >= 526.0f * distSq * distSq)
    {
        ++s_numRedundant5thPointFallback;
        for (int i = 0; i < origCount; ++i)
        {
            if (!taken[i])
            {
                return i;
            }
        }
        return 0;
    }
    else
    {
        float d0 = 9.99999972e-10f;
        float bestSinSq = 0.0304617435f;
        float proj = points[4].m_contact.getDistance();
        int bestDrop = 4;
        for (int i = 0; i < 4; ++i)
        {
            float dd = points[i].m_contact.getDistance() - proj;
            dd = dd * dd;
            dd = dd + d0;
            if (dd > bestSinSq * d2[i])
            {
                bestSinSq = dd / (d2[i] + 9.99999972e-10f);
                bestDrop = i;
            }
        }
        s_numRedundant5thPointKept4th += bestDrop / 4;
        ++s_numRedundant5thPointAngle;
        return bestDrop;
    }
}

extern "C" void hkGskManifold_cleanup(hkpGskManifold & manifold, hkpContactMgr * manager, hkpConstraintOwner & owner)
{
    for (unsigned int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        if (manifold.m_contactPoints[i].m_id != 0xffff)
        {
            manager->removeContactPoint(manifold.m_contactPoints[i].m_id, owner);
        }
    }
    manifold.m_numContactPoints = 0;
    manifold.m_numVertsA = 0;
    manifold.m_numVertsB = 0;
}

void hkGskManifold_downshiftVertices(hkpGskManifold & manifold, int oldCount, int newCount)
{
    unsigned int * outPtr = reinterpret_cast<unsigned int *>(manifold.m_contactPoints + newCount);
    unsigned int * readPtr = reinterpret_cast<unsigned int *>(manifold.m_contactPoints + oldCount);
    int numVerts = manifold.m_numVertsA + manifold.m_numVertsB;
    int i = (numVerts - 1) >> 1;
    for (; i >= 0; --i)
    {
        *outPtr++ = *readPtr++;
    }
}

void hkGskManifold_upShiftVertices(hkpGskManifold & manifold, int oldCount, int newCount)
{
    unsigned int * outPtr = reinterpret_cast<unsigned int *>(manifold.m_contactPoints + newCount);
    unsigned int * readPtr = reinterpret_cast<unsigned int *>(manifold.m_contactPoints + oldCount);
    int numVerts = manifold.m_numVertsA + manifold.m_numVertsB;
    int i = (numVerts - 1) >> 1;
    outPtr += i;
    readPtr += i;
    for (; i >= 0; --i)
    {
        *outPtr-- = *readPtr--;
    }
}

hkVector4 const & hkpGskManifoldWork::getVertexA(unsigned int offset) const
{
    return *hkAddByteOffsetConst(m_vertices, offset);
}

hkVector4 const & hkpGskManifoldWork::getVertexB(unsigned int offset) const
{
    return *hkAddByteOffsetConst(m_vertices, offset);
}

unsigned short hkpGskManifold::getVertexId(ContactPoint const & point, int index) const
{
    return *hkAddByteOffsetConst(getVertexIds(), static_cast<unsigned char>(point.m_vert[index] >> 3));
}

void hkpGskManifold::ContactPoint::zeroVerts()
{
    m_allVerts = 0;
}

void hkVector4Util::dot3_1vs4(hkVector4 const & a, hkVector4 const & b0, hkVector4 const & b1, hkVector4 const & b2, hkVector4 const & b3, hkVector4 & out)
{
    out(0) = b0.dot3(a);
    out(1) = b1.dot3(a);
    out(2) = b2.dot3(a);
    out(3) = b3.dot3(a);
}

void hkVector4Util::dot3_2vs2(hkVector4 const & a0, hkVector4 const & a1, hkVector4 const & b0, hkVector4 const & b1, hkVector4 & out)
{
    out(0) = a0.dot3(b0);
    out(1) = a0.dot3(b1);
    out(2) = a1.dot3(b0);
    out(3) = a1.dot3(b1);
}

/* ---------- private code */

/* ---------- reverse engineering */
