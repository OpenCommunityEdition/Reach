/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_CVXCVXDISTBYHEURISTICSAMPLING_INTERNAL

#include "havok\hkpinternal\hkpCvxCvxDistByHeuristicSampling.h"
#include "havok/hkpinternal/hkpCvxCvxDistByHeuristicSamplingInternal.h"

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpinternal/hkpConvexPenetrationUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" void hkCvxCvxDistByHeuristicSampling(
    hkpConvexShape const * shapeA,
    hkpConvexShape const * shapeB,
    hkTransform const & aTb,
    hkpCdVertex * simplexA,
    hkpCdVertex * simplexB,
    hkpGskOut & out)
{
    hkCvxCvxDistByHeuristicSamplingSample best;
    best.getDistance() = -3.40282e38f;
    hkVector4 const * axes = &hkTransform::getIdentity().getColumn(0);
    for (int i = 0; i < 3; ++i)
    {
        hkVector4 direction;
        reinterpret_cast<__vector4 &>(direction) = reinterpret_cast<__vector4 const &>(*axes);
        ++axes;
        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, direction, best);
        direction.setNeg4(direction);
        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, direction, best);
    }

    float step = 1.0f;
    while (step > 0.001f)
    {
        step *= 0.99f;
        hkVector4 uDir, bitangent;
        hkVector4Util::calculatePerpendicularVector(best.m_normal, uDir);
        uDir.normalize3();
        bitangent.setCross(best.m_normal, uDir);
        uDir.mul4(step);
        bitangent.mul4(step);

        hkVector4 test0, s, s2, next3;
        test0.setAdd4(best.m_normal, uDir);
        s.setSub4(best.m_normal, uDir);
        s2.setAdd4(best.m_normal, bitangent);
        next3.setSub4(best.m_normal, bitangent);
        hkSimdReal invLen = test0.lengthInverse3();
        test0.mul4(invLen);
        s.mul4(invLen);
        s2.mul4(invLen);
        next3.mul4(invLen);

        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, test0, best);
        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, s, best);
        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, s2, best);
        hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, next3, best);
        step *= 0.5f;
    }

    *simplexA = best.m_vertexA;
    *simplexB = best.m_vertexB;
    out.m_distance = best.getDistance();
    out.m_normal = best.m_normal;
    out.m_pointA = best.m_vertexA;
}

void hkCvxCvxDistByHeuristicSamplingPerformSample(
    hkpConvexShape const * shapeA,
    hkpConvexShape const * shapeB,
    hkTransform const & aTb,
    hkVector4 const & direction,
    hkCvxCvxDistByHeuristicSamplingSample & best)
{
    hkVector4 directionA;
    hkpCdVertex vertA;
    directionA.setNeg4(direction);
    shapeA->getSupportingVertex(directionA, vertA);
    hkVector4 dB;
    dB._setRotatedInverseDir(aTb.getRotation(), direction);
    hkpCdVertex ptB;
    shapeB->getSupportingVertex(dB, ptB);

    hkVector4 bInLocalA;
    bInLocalA._setTransformedPos(aTb, ptB);
    hkVector4 ab;
    ab.setSub4(vertA, bInLocalA);
    float sep = ab.dot3(direction);
    if (sep > best.m_normal(3))
    {
        best.m_normal = direction;
        best.m_vertexA = vertA;
        best.m_vertexB = ptB;
        best.m_normal(3) = sep;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkCvxCvxDistByHeuristicSampling;
// void hkCvxCvxDistByHeuristicSamplingPerformSample(class hkpConvexShape const *, class hkpConvexShape const *, class hkTransform const &, class hkVector4const &, struct hkCvxCvxDistByHeuristicSamplingSample &);
// public: float & hkCvxCvxDistByHeuristicSamplingSample::getDistance(void);

//hkCvxCvxDistByHeuristicSampling
//{
//    mangled_ppc("hkCvxCvxDistByHeuristicSampling");
//};

//void hkCvxCvxDistByHeuristicSamplingPerformSample(class hkpConvexShape const *, class hkpConvexShape const *, class hkTransform const &, class hkVector4const &, struct hkCvxCvxDistByHeuristicSamplingSample &)
//{
//    mangled_ppc("?hkCvxCvxDistByHeuristicSamplingPerformSample@@YAXPBVhkpConvexShape@@0ABVhkTransform@@ABVhkVector4@@AAUhkCvxCvxDistByHeuristicSamplingSample@@@Z");
//};

//public: float & hkCvxCvxDistByHeuristicSamplingSample::getDistance(void)
//{
//    mangled_ppc("?getDistance@hkCvxCvxDistByHeuristicSamplingSample@@QAAAAMXZ");
//};
