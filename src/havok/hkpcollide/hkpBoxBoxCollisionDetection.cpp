/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_BOXBOXCOLLISIONDETECTION_INTERNAL
#include "havok/hkpcollide/hkpBoxBoxCollisionDetection.h"
#include "havok/hkpcollide/hkpBoxBoxCollisionDetectionInternal.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\BoxBox\\hkpBoxBoxCollisionDetection.cpp"

/* ---------- constants */

float const hkpBoxBoxCollisionDetection::m_manifoldConsistencyCheckAngularCosTolerance = 0.95f;
float const hkpBoxBoxCollisionDetection::m_coplanerAngularCosTolerance = 0.98f;
float const hkpBoxBoxCollisionDetection::m_contactNormalAngularCosTolerance = 0.95f;
float const hkpBoxBoxCollisionDetection::m_edgeEndpointTolerance = HK_REAL_EPSILON;
int const hkpBoxBoxCollisionDetection::m_maxFeaturesToReject = 8;

/* ---------- definitions */

/* ---------- prototypes */

void setTerminalsFromVertex(int & terminals, int vertex, int faceDim);
void setTerminalsFromEdge(int & terminals, int edge);
void setEdgeFeatureBitSetFromAxisMap(hkVector4 const & signsA, hkVector4 const & signsB, int axisDimA, int axisDimB, hkpFeatureContactPoint & fcp);
unsigned short calcFaceFeatureBitSetFromAxisMap(hkVector4 const & v, float normalSign);
hkVector4 const & getAxisMapFromFeatureBitSet(unsigned short bitSet);
int getMaxPlaneMask3(hkVector4 const & absV, hkVector4 const & v, int & maxDim);
float getNormalSignFromFeatureBitSet(unsigned short bitSet);

/* ---------- globals */

static __declspec(align(16)) float const s_axisMap[8][4] =
{
    {  1.0f,  1.0f,  1.0f, 0.0f },
    {  1.0f,  1.0f, -1.0f, 0.0f },
    {  1.0f, -1.0f,  1.0f, 0.0f },
    {  1.0f, -1.0f, -1.0f, 0.0f },
    { -1.0f,  1.0f,  1.0f, 0.0f },
    { -1.0f,  1.0f, -1.0f, 0.0f },
    { -1.0f, -1.0f,  1.0f, 0.0f },
    { -1.0f, -1.0f, -1.0f, 0.0f },
};

static unsigned short const s_faceVertexMasks[7] =
{
    0x00a0, 0x00c0, 0x0060, 0x0080, 0x0040, 0x0020, 0x0000
};

/* ---------- public code */

void hkpBoxBoxCollisionDetection::checkCompleteness(hkpBoxBoxManifold & manifold, int faceA, int faceB) const
{
    if (manifold.getNumPoints() < 3)
    {
        return;
    }

    if (manifold.m_numFaceVertexPoints >= 4)
    {
        manifold.setComplete(true);
        return;
    }

    faceA >>= 4;
    int dA;
    if (faceA & 8)
    {
        dA = 0;
    }
    else if (faceA & 4)
    {
        dA = 1;
    }
    else
    {
        dA = 2;
    }

    faceB >>= 4;
    int bDimB;
    if (faceB & 8)
    {
        bDimB = 0;
    }
    else if (faceB & 4)
    {
        bDimB = 1;
    }
    else
    {
        bDimB = 2;
    }

    int terminalsA = 0;
    int termBitsB = 0;
    for (int i = 0; i < manifold.getNumPoints(); ++i)
    {
        hkpFeatureContactPoint & fcp = manifold[i];
        if (fcp.m_featureA <= 2)
        {
            setTerminalsFromVertex(termBitsB, fcp.m_featureB, bDimB);
        }
        else if (fcp.m_featureA <= 6)
        {
            setTerminalsFromVertex(terminalsA, fcp.m_featureB, dA);
        }
        else
        {
            setTerminalsFromEdge(terminalsA, fcp.m_featureA);
            setTerminalsFromEdge(termBitsB, fcp.m_featureB);
        }
    }

    hkBool open = (terminalsA & 0x00555555) > 0 || (termBitsB & 0x00555555) > 0;
    manifold.setComplete(!open);
}

void setTerminalsFromVertex(int & terminals, int vertex, int faceDim)
{
    vertex >>= 4;
    int sx = (vertex & 8) == 0;
    int sy = (vertex & 4) == 0;
    int sz = (vertex & 2) == 0;

    if (faceDim != 0)
    {
        int bit = 1 << ((sy + sz * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
    if (faceDim != 1)
    {
        int bit = 1 << (((sx + 4) + sz * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
    if (faceDim != 2)
    {
        int bit = 1 << (((sx + 8) + sy * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
}

void setTerminalsFromEdge(int & terminals, int edge)
{
    int sz;
    int x;
    int y;
    int axis = edge & 0xf;
    edge >>= 4;
    x = (edge & 8) == 0;
    y = (edge & 4) == 0;
    sz = (edge & 2) == 0;

    if (axis == 0)
    {
        int bit = 1 << ((y + sz * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
    else if (axis == 1)
    {
        int bit = 1 << (((x + 4) + sz * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
    else
    {
        int bit = 1 << (((x + 8) + y * 2) * 2);
        if (((bit * 2) & terminals) == 0)
        {
            terminals += bit;
        }
    }
}

void hkpBoxBoxCollisionDetection::addAdditionalEdgeHelper(hkpBoxBoxManifold & manifold, hkpFeatureContactPoint & fcp, float minDistance) const
{
    if (!manifold.findInManifold(fcp))
    {
        hkpFeaturePointCache fpc;
        fpc.m_vertexA.setZero4();
        fpc.m_vertexB.setZero4();
        fpc.m_sign = 0.0f;
        edgeEdgeValidationDataFromFeatureId(fpc, fcp);
        if (isValidEdgeEdge(fpc) && fpc.m_distance >= minDistance * 0.999f)
        {
            addPoint(manifold, fpc, fcp);
        }
    }
}

void hkpBoxBoxCollisionDetection::tryToAddPointOnEdge(
    hkpBoxBoxManifold & manifold,
    int axisDimA,
    int axisDimB,
    int faceDimA,
    int faceDimB,
    hkVector4 const & signsA,
    hkVector4 const & signsB,
    float minDistance) const
{
    int bitZVal;
    int axisYFlag;
    int axisXBit;
    if (hkVector4Comparison::MASK_X == 1)
    {
        axisXBit = 0;
        axisYFlag = 1;
        bitZVal = 2;
    }
    else
    {
        axisXBit = 3;
        axisYFlag = 2;
        bitZVal = 1;
    }

    hkpFeatureContactPoint fcp;
    setEdgeFeatureBitSetFromAxisMap(signsA, signsB, axisDimA, axisDimB, fcp);
    addAdditionalEdgeHelper(manifold, fcp, minDistance);

    int shVal;
    if (faceDimA == 0)
    {
        shVal = axisXBit;
    }
    else if (faceDimA == 1)
    {
        shVal = axisYFlag;
    }
    else
    {
        shVal = bitZVal;
    }
    int mA = 1 << (shVal + 4);

    if (faceDimB == 0)
    {
        shVal = axisXBit;
    }
    else if (faceDimB == 1)
    {
        shVal = axisYFlag;
    }
    else
    {
        shVal = bitZVal;
    }
    int maskBId = 1 << (shVal + 4);

    fcp.m_featureA ^= mA;
    addAdditionalEdgeHelper(manifold, fcp, minDistance);

    fcp.m_featureB ^= maskBId;
    addAdditionalEdgeHelper(manifold, fcp, minDistance);

    fcp.m_featureA ^= mA;
    addAdditionalEdgeHelper(manifold, fcp, minDistance);
}

void setEdgeFeatureBitSetFromAxisMap(hkVector4 const & signsA, hkVector4 const & signsB, int axisDimA, int axisDimB, hkpFeatureContactPoint & fcp)
{
    int mA;
    int maskB;
    hkVector4 sB;
    hkVector4 sA;
    reinterpret_cast<__vector4 &>(sA) = reinterpret_cast<__vector4 const &>(signsA);
    reinterpret_cast<__vector4 &>(sB) = reinterpret_cast<__vector4 const &>(signsB);
    sA(axisDimA) = 1.0f;
    sB(axisDimB) = 1.0f;
    mA = sA.compareLessThanZero4().getMask(hkVector4Comparison::MASK_XYZ);
    maskB = sB.compareLessThanZero4().getMask(hkVector4Comparison::MASK_XYZ) ^ hkVector4Comparison::MASK_XYZ;
    fcp.m_featureA = static_cast<unsigned char>((axisDimA | 0x10) | (mA << 4));
    fcp.m_featureB = static_cast<unsigned char>(axisDimB + (maskB << 4));
}

hkResult hkpBoxBoxCollisionDetection::checkIntersection(hkVector4 const & tol) const
{
    hkSimdReal maxReal(999.9999389648438f);
    hkSimdReal boundMinR(-9.999999843067494e+16f);

    hkRotation mAbsRot;
    mAbsRot.getColumn(0).setAbs4(m_aTb.getRotation().getColumn(0));
    mAbsRot.getColumn(1).setAbs4(m_aTb.getRotation().getColumn(1));
    mAbsRot.getColumn(2).setAbs4(m_aTb.getRotation().getColumn(2));

    hkVector4 extentExtB;
    extentExtB._setRotatedDir(mAbsRot, m_halfExtentsB);
    hkVector4 faceSepAVal;
    faceSepAVal.setAbs4(m_translationA);
    extentExtB.add4(m_halfExtentsA);
    faceSepAVal.sub4(extentExtB);
    if (faceSepAVal.compareGreaterThan4(tol).anyIsSet(hkVector4Comparison::MASK_XYZ))
    {
        return HK_FAILURE;
    }
    m_faceSeparations[0] = faceSepAVal;

    hkVector4 extentRadA;
    extentRadA._setRotatedInverseDir(mAbsRot, m_halfExtentsA);
    hkVector4 sepBVec;
    sepBVec.setAbs4(m_translationB);
    extentRadA.add4(m_halfExtentsB);
    sepBVec.sub4(extentRadA);
    if (sepBVec.compareGreaterThan4(tol).anyIsSet(hkVector4Comparison::MASK_XYZ))
    {
        return HK_FAILURE;
    }
    m_faceSeparations[1] = sepBVec;

    hkRotation invAbsRotT;
    invAbsRotT.setTranspose(m_aTb.getRotation());
    hkVector4 sq0;
    reinterpret_cast<__vector4 &>(sq0) = reinterpret_cast<__vector4 const &>(invAbsRotT.getColumn(0));
    hkVector4 r1V;
    reinterpret_cast<__vector4 &>(r1V) = reinterpret_cast<__vector4 const &>(invAbsRotT.getColumn(1));
    hkVector4 sqC2;
    reinterpret_cast<__vector4 &>(sqC2) = reinterpret_cast<__vector4 const &>(invAbsRotT.getColumn(2));
    sq0.mul4(sq0);
    r1V.mul4(r1V);
    sqC2.mul4(sqC2);

    // Axis A = 0: axes (1, 2)
    hkVector4 ext0Sum;
    hkVector4 projD0;
    setvdProj(invAbsRotT, 1, 2, projD0);
    ext0Sum.set(
        mAbsRot(2, 0) * m_halfExtentsA(1) + mAbsRot(1, 0) * m_halfExtentsA(2) + mAbsRot(0, 2) * m_halfExtentsB(1) + mAbsRot(0, 1) * m_halfExtentsB(2),
        mAbsRot(2, 1) * m_halfExtentsA(1) + mAbsRot(1, 1) * m_halfExtentsA(2) + mAbsRot(0, 2) * m_halfExtentsB(0) + mAbsRot(0, 0) * m_halfExtentsB(2),
        mAbsRot(2, 2) * m_halfExtentsA(1) + mAbsRot(1, 2) * m_halfExtentsA(2) + mAbsRot(0, 1) * m_halfExtentsB(0) + mAbsRot(0, 0) * m_halfExtentsB(1),
        0.0f);
    hkVector4 sumL0;
    sumL0.setAdd4(sqC2, r1V);
    projD0.sub4(ext0Sum);
    hkBoxBoxUtils::rsqrtAll3(sumL0);
    projD0.setMul4(sumL0, projD0);
    if (projD0.compareGreaterThan4(m_tolerance).anyIsSet(hkVector4Comparison::MASK_XYZ))
    {
        return HK_FAILURE;
    }
    hkBoxBoxUtils::selectIfGT3(projD0, boundMinR, sumL0, maxReal);
    m_edgeSeparations[0] = projD0;

    // Axis A = 1: axes (2, 0)
    hkVector4 projDist;
    setvdProj(invAbsRotT, 2, 0, projDist);
    hkVector4 e1Val;
    e1Val.set(
        mAbsRot(2, 0) * m_halfExtentsA(0) + mAbsRot(0, 0) * m_halfExtentsA(2) + mAbsRot(1, 2) * m_halfExtentsB(1) + mAbsRot(1, 1) * m_halfExtentsB(2),
        mAbsRot(2, 1) * m_halfExtentsA(0) + mAbsRot(0, 1) * m_halfExtentsA(2) + mAbsRot(1, 2) * m_halfExtentsB(0) + mAbsRot(1, 0) * m_halfExtentsB(2),
        mAbsRot(2, 2) * m_halfExtentsA(0) + mAbsRot(0, 2) * m_halfExtentsA(2) + mAbsRot(1, 1) * m_halfExtentsB(0) + mAbsRot(1, 0) * m_halfExtentsB(1),
        0.0f);
    hkVector4 rInv1;
    rInv1.setAdd4(sqC2, sq0);
    projDist.sub4(e1Val);
    hkBoxBoxUtils::rsqrtAll3(rInv1);
    projDist.setMul4(rInv1, projDist);
    if (projDist.compareGreaterThan4(m_tolerance).anyIsSet(hkVector4Comparison::MASK_XYZ))
    {
        return HK_FAILURE;
    }
    hkBoxBoxUtils::selectIfGT3(projDist, boundMinR, rInv1, maxReal);
    m_edgeSeparations[1] = projDist;

    // Axis A = 2: axes (0, 1)
    hkVector4 aaD2;
    setvdProj(invAbsRotT, 0, 1, aaD2);
    hkVector4 radExt2;
    radExt2.set(
        mAbsRot(1, 0) * m_halfExtentsA(0) + mAbsRot(0, 0) * m_halfExtentsA(1) + mAbsRot(2, 2) * m_halfExtentsB(1) + mAbsRot(2, 1) * m_halfExtentsB(2),
        mAbsRot(1, 1) * m_halfExtentsA(0) + mAbsRot(0, 1) * m_halfExtentsA(1) + mAbsRot(2, 0) * m_halfExtentsB(2) + mAbsRot(2, 2) * m_halfExtentsB(0),
        mAbsRot(1, 2) * m_halfExtentsA(0) + mAbsRot(0, 2) * m_halfExtentsA(1) + mAbsRot(2, 1) * m_halfExtentsB(0) + mAbsRot(2, 0) * m_halfExtentsB(1),
        0.0f);
    hkVector4 edgeL2;
    edgeL2.setAdd4(r1V, sq0);
    aaD2.sub4(radExt2);
    hkBoxBoxUtils::rsqrtAll3(edgeL2);
    aaD2.setMul4(edgeL2, aaD2);
    if (aaD2.compareGreaterThan4(m_tolerance).anyIsSet(hkVector4Comparison::MASK_XYZ))
    {
        return HK_FAILURE;
    }
    hkBoxBoxUtils::selectIfGT3(aaD2, boundMinR, edgeL2, maxReal);
    m_edgeSeparations[2] = aaD2;

    return HK_SUCCESS;
}

int hkpBoxBoxCollisionDetection::findClosestPoint(
    hkpBoxBoxManifold & manifold,
    hkpFeatureContactPoint & fcp,
    hkpFeaturePointCache & cache) const
{
    for (int numTries = m_maxFeaturesToReject; numTries > 0; --numTries)
    {
        int minIdx = 0;
        float bestD = m_faceSeparations[0](0);
        for (int ci = 0; ci < 5; ++ci)
        {
            if (m_faceSeparations[ci](0) > bestD)
            {
                minIdx = ci * 4;
                bestD = m_faceSeparations[ci](0);
            }
            if (m_faceSeparations[ci](1) > bestD)
            {
                minIdx = ci * 4 + 1;
                bestD = m_faceSeparations[ci](1);
            }
            if (m_faceSeparations[ci](2) > bestD)
            {
                minIdx = ci * 4 + 2;
                bestD = m_faceSeparations[ci](2);
            }
        }

        if (static_cast<unsigned int>(minIdx) <= 2)
        {
            int fIdx = minIdx;
            fcp.m_featureA = static_cast<unsigned char>(minIdx);
            faceAVertexBValidationDataFromFeatureIndex(cache, fIdx);
            fcp.m_featureB = static_cast<unsigned char>(calcFaceFeatureBitSetFromAxisMap(cache.m_vertexB, cache.m_sign));
            if (manifold.findInManifold(fcp))
            {
                return 1;
            }
            if (isValidFaceAVertexB(cache))
            {
                return 2;
            }
        }
        else if (static_cast<unsigned int>(minIdx) <= 6)
        {
            int fIdx = minIdx - 4;
            fcp.m_featureA = static_cast<unsigned char>(minIdx);
            faceBVertexAValidationDataFromFeatureIndex(cache, fIdx);
            fcp.m_featureB = static_cast<unsigned char>(calcFaceFeatureBitSetFromAxisMap(cache.m_vertexA, cache.m_sign));
            if (manifold.findInManifold(fcp))
            {
                return 1;
            }
            if (isValidFaceBVertexA(cache))
            {
                return 2;
            }
        }
        else
        {
            int iEdge = minIdx - 8;
            cache.m_featureA = static_cast<unsigned int>(iEdge) / 4;
            cache.m_featureB = iEdge & 3;
            edgeEdgeValidationDataFromFeatureIndex(cache);
            setEdgeFeatureBitSetFromAxisMap(cache.m_vertexA, cache.m_vertexB, cache.m_featureA, cache.m_featureB, fcp);
            cache.m_featureA = fcp.m_featureA;
            cache.m_featureB = fcp.m_featureB;
            if (manifold.findInManifold(fcp))
            {
                return 1;
            }
            hkBool bValid = isValidEdgeEdge(cache);
            if (bValid)
            {
                return 2;
            }
        }

        m_faceSeparations[static_cast<unsigned int>(minIdx) >> 2](minIdx & 3) = -3.40282e+38f;
    }

    return 0;
}

unsigned short calcFaceFeatureBitSetFromAxisMap(hkVector4 const & v, float normalSign)
{
    unsigned int bits;
    int mask = v.compareLessThanZero4().getMask(hkVector4Comparison::MASK_XYZ);
    bits = mask << 4;
    unsigned int * pSign = reinterpret_cast<unsigned int *>(&normalSign);
    bits |= (*pSign & 0x80000000u) >> 28;
    return static_cast<unsigned short>(bits);
}

hkBool hkpBoxBoxCollisionDetection::isValidEdgeEdge(hkpFeaturePointCache & cache) const
{
    int axisDimA = cache.m_featureA & 0xf;
    hkVector4 const & signsA = getAxisMapFromFeatureBitSet(static_cast<unsigned short>(cache.m_featureA));
    hkVector4 paramTParam;
    paramTParam.setMul4(signsA, m_halfExtentsA);

    int axisDimB = cache.m_featureB & 0xf;
    hkVector4 const & signsB = getAxisMapFromFeatureBitSet(static_cast<unsigned short>(cache.m_featureB));
    hkVector4 newFcpB;
    newFcpB.setMul4(signsB, m_halfExtentsB);

#line 1345
    HK_ASSERT2(0x6a01329f, signsB( axisDimB ) < 0, "internal error, please report to havok");

    hkVector4 edgeB;
    edgeB.setMul4(m_halfExtentsB(axisDimB) * 2.0f, m_aTb.getRotation().getColumn(axisDimB));
    newFcpB._setTransformedPos(m_aTb, newFcpB);

    hkVector4 pBMinusPA;
    pBMinusPA.setSub4(newFcpB, paramTParam);

    hkVector4 boxSignVecA;
    {
#line 1359
        HK_ASSERT2(0x1b3ad1e9, signsA( axisDimA ) > 0, "internal error, please report to havok");

        float boxEdgeLenA = m_halfExtentsA(axisDimA) * -2.0f;
        float abAbDot = boxEdgeLenA * edgeB(axisDimA);
        float aaDot = boxEdgeLenA * boxEdgeLenA;
        float bbD3 = m_halfExtentsB(axisDimB) * m_halfExtentsB(axisDimB) * 4.0f;
        float dot4 = boxEdgeLenA * pBMinusPA(axisDimA);
        float detAbs = edgeB.dot3(pBMinusPA);

        float segBrDot = hkMath::fabs(aaDot * bbD3 - abAbDot * abAbDot);
        float paramS = dot4 * bbD3 - detAbs * abAbDot;
        if (paramS <= m_edgeEndpointTolerance * segBrDot || paramS >= (1.0f - m_edgeEndpointTolerance) * segBrDot)
        {
            return false;
        }

        paramS /= segBrDot;
        float lineTVal = paramS * abAbDot - detAbs;
        if (lineTVal <= m_edgeEndpointTolerance * bbD3 || lineTVal >= (1.0f - m_edgeEndpointTolerance) * bbD3)
        {
            return false;
        }

        paramTParam(axisDimA) += boxEdgeLenA * paramS;

        hkVector4 edgeArDot;
        edgeArDot.setZero4();
        edgeArDot(axisDimA) = boxEdgeLenA * 0.5f;

        boxSignVecA.setCross(edgeArDot, edgeB);
    }
    {
        hkSimdReal vecEdgeLenA = boxSignVecA.normalizeWithLength3();
        if (vecEdgeLenA < m_edgeTolerance)
        {
            return false;
        }

        float dirF = boxSignVecA.dot3(signsA);
        if (dirF < 0.0f)
        {
            boxSignVecA.setNeg4(boxSignVecA);
        }

        float distCpDist = boxSignVecA.dot3(pBMinusPA);
        if (distCpDist > m_contactTolerance)
        {
            return false;
        }

        cache.m_vertexA = paramTParam;
        cache.m_edgeNormal.setNeg4(boxSignVecA);
        cache.m_distance = distCpDist;
    }
    return true;
}

hkVector4 const & getAxisMapFromFeatureBitSet(unsigned short bitSet)
{
    int offset;
    if (hkVector4Comparison::MASK_X == 1)
    {
        offset = bitSet & 0x70;
        return *hkAddByteOffsetConst(reinterpret_cast<hkVector4 const *>(s_axisMap), offset);
    }
    else
    {
        offset = (bitSet & 0xe0) >> 1;
        return *hkAddByteOffsetConst(reinterpret_cast<hkVector4 const *>(s_axisMap), offset);
    }
}

void hkpBoxBoxCollisionDetection::debugCheckManifold(hkpBoxBoxManifold & manifold, hkpProcessCollisionOutput * output) const
{
    for (int i = 0; i < m_output->getNumContactPoints(); ++i)
    {
        hkContactPoint & cp = m_output->m_contactPoints[i].m_contact;
        float len = cp.getNormal().length3();
#line 1614
        HK_ASSERT(0x7ee63fe7, len > 0.99f && len < 1.01f);
    }
}

hkBool hkpBoxBoxCollisionDetection::calculateClosestPoint(hkContactPoint & cp) const
{
    hkBool ok(false);
    hkpBoxBoxManifold manifold;
    hkpFeatureContactPoint newFcp;
    hkpFeaturePointCache featCache;
    initWorkVariables();
    if (checkIntersection(m_tolerance) == HK_SUCCESS)
    {
        int status = findClosestPoint(manifold, newFcp, featCache);
        if (status == 2)
        {
            ok = true;
            hkpProcessCdPoint outPt;
            contactPointFromFeaturePointCache(outPt, newFcp, featCache);
            if (newFcp.m_featureA > 2)
            {
                outPt.m_contact.getPosition().addMul4(-outPt.m_contact.getDistance(), outPt.m_contact.getNormal());
            }
            cp.getSeparatingNormal() = outPt.m_contact.getNormal();
            cp.getPosition() = outPt.m_contact.getPosition();
            cp.setDistance(outPt.m_contact.getDistance());
        }
        else
        {
            ok = false;
        }
    }
    return ok;
}

void hkpBoxBoxCollisionDetection::calcManifold(hkpBoxBoxManifold & manifold) const
{
    initWorkVariables();
    hkpProcessCdPoint * cp = m_output->m_firstFreeContactPoint;
    refreshManifold(manifold);
    hkBool normalChanged = queryManifoldNormalConsistency(manifold);
    if (!normalChanged && manifold.isComplete())
    {
        return;
    }

    hkResult result;
    if (manifold.m_numPoints != 0)
    {
        float minDist = cp[0].m_contact.getDistance();
        for (int i = manifold.m_numPoints - 1; i > 0; --i)
        {
            minDist = hkMath::min2(minDist, cp[i].m_contact.getDistance());
        }
        minDist -= m_tolerance(0) * 0.05f;
        hkVector4 tolVec;
        tolVec.setAll3(minDist);
        result = checkIntersection(tolVec);
    }
    else
    {
        result = checkIntersection(m_tolerance);
    }

    if (result == HK_SUCCESS)
    {
        hkpFeatureContactPoint fcpCand;
        hkpFeaturePointCache cache;
        cache.m_edgeNormal.setZero4();
        int found = findClosestPoint(manifold, fcpCand, cache);
        if (normalChanged && found != 0)
        {
            calcManifoldNormal(manifold.m_normal, fcpCand, cache, found == 2);
            if (manifold.m_normalInitialized)
            {
#line 1720
                if (!(manifold.m_normal.lengthSquared4() > HK_REAL_EPSILON))
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "manifold.m_manifoldNormalA.lengthSquared4() > HK_REAL_EPSILON" << "\n";
                    ostr << "Manifold uninitialized";
                    if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x541e454e, buf, __FILE_HAVOK__, __LINE__))
                    {
                        __debugbreak();
                    }
                }
                checkManifoldNormalConsistency(manifold);
            }
        }
        if (found == 2)
        {
            hkResult addRes = addPoint(manifold, cache, fcpCand);
            if (addRes == HK_SUCCESS)
            {
                findAdditionalManifoldPoints(manifold, fcpCand);
            }
        }
    }
}

int getMaxPlaneMask3(hkVector4 const & absV, hkVector4 const & v, int & maxDim)
{
    int dim;
    int mask;
    if (absV(0) > absV(1))
    {
        dim = 0;
        mask = 0x80;
    }
    else
    {
        dim = 1;
        mask = 0x40;
    }
    if (absV(2) > absV(dim))
    {
        dim = 2;
        mask = 0x20;
    }
    maxDim = dim;
    return mask;
}

float getNormalSignFromFeatureBitSet(unsigned short bitSet)
{
    float res = 1.0f;
    unsigned int bits = bitSet;
    unsigned int * ptr = reinterpret_cast<unsigned int *>(&res);
    *ptr |= (bits & 8) << 28;
    return res;
}

void hkpBoxBoxCollisionDetection::edgeEdgeValidationDataFromFeatureId(hkpFeaturePointCache & cache, hkpFeatureContactPoint const & fcp) const
{
    cache.m_featureA = fcp.m_featureA;
    cache.m_featureB = fcp.m_featureB;
}

hkResult hkpBoxBoxCollisionDetection::addPoint(hkpBoxBoxManifold & manifold, hkpFeaturePointCache const & cache, hkpFeatureContactPoint & fcp) const
{
    if (fcp.m_featureA <= 6)
    {
        hkVector4 worldPtPos;
        if (fcp.m_featureA <= 2)
        {
            worldPtPos._setTransformedPos(m_transformB, cache.m_vertexB);
        }
        else
        {
            worldPtPos._setTransformedPos(m_transformA, cache.m_vertexA);
        }

        int baseIdx;
        for (baseIdx = 0; baseIdx < manifold.getNumPoints(); ++baseIdx)
        {
            if (manifold[baseIdx].m_featureA <= 6)
            {
                hkContactPoint const & oldCp = m_output->m_contactPoints[baseIdx].m_contact;
                hkVector4 sepDiff;
                sepDiff.setSub4(worldPtPos, oldCp.getPosition());
                float curLenSq = sepDiff.dot3(sepDiff);
                if (curLenSq <= m_contactTolerance * m_contactTolerance + HK_REAL_EPSILON)
                {
                    return HK_FAILURE;
                }
            }
        }
    }

    if (manifold.hasNoPointsLeft())
    {
        return HK_FAILURE;
    }

    int outIndex = manifold.addPoint(m_bodyA, m_bodyB, fcp);
    if (outIndex >= 0)
    {
        hkpProcessCdPoint * addedCdPoint = m_output->reserveContactPoints(1);
        contactPointFromFeaturePointCache(*addedCdPoint, fcp, cache);
        if (manifold.getNumPoints() > 1)
        {
#line 582
            if (m_output->isEmpty())
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "!m_result->isEmpty()" << "\n";
                ostr << "box-box: can't cull point with empty results manifold";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x66909703, buf, __FILE_HAVOK__, __LINE__))
                {
                    __debugbreak();
                }
            }
            hkpProcessCdPoint * lastPt = m_output->getEnd() - 1;
            if (lastPt->m_contact.getNormal().dot3(addedCdPoint->m_contact.getNormal()) <= 0.0f)
            {
                m_output->abortContactPoints(1);
                manifold.removePoint(outIndex);
                return HK_FAILURE;
            }
        }
        manifold[outIndex].m_contactPointId = m_contactMgr->addContactPoint(m_bodyA, m_bodyB, *m_input, *m_output, HK_NULL, addedCdPoint->m_contact);
        if (manifold[outIndex].m_contactPointId == 0xffff)
        {
            m_output->abortContactPoints(1);
            manifold.removePoint(outIndex);
        }
        else
        {
            m_output->commitContactPoints(1);
            fcp.m_contactPointId = manifold[outIndex].m_contactPointId;
            addedCdPoint->m_contactPointId = manifold[outIndex].m_contactPointId;
            if (fcp.m_featureA <= 6)
            {
                ++manifold.m_numFaceVertexPoints;
            }
        }
    }
    return HK_SUCCESS;
}

void hkpBoxBoxCollisionDetection::contactPointFromFeaturePointCache(
    hkpProcessCdPoint & cdPoint,
    hkpFeatureContactPoint const & fcp,
    hkpFeaturePointCache const & cache) const
{
    int feature = cache.m_featureA;
    if (feature <= 2)
    {
        faceAVertexBContactPointFromFeaturePointCache(cdPoint, fcp, cache);
    }
    else if (feature <= 6)
    {
        faceBVertexAContactPointFromFeaturePointCache(cdPoint, fcp, cache);
    }
    else
    {
        edgeEdgeContactPointFromFeaturePointCache(cdPoint, fcp, cache);
    }
}

void hkpBoxBoxCollisionDetection::faceAVertexBContactPointFromFeaturePointCache(
    hkpProcessCdPoint & cdPoint,
    hkpFeatureContactPoint const & fcp,
    hkpFeaturePointCache const & cache) const
{
    int axis = fcp.m_featureA;
    cdPoint.m_contactPointId = fcp.m_contactPointId;
    cdPoint.m_contact.getPosition()._setTransformedPos(m_transformB, cache.m_vertexB);
    cdPoint.m_contact.getSeparatingNormal().setMul4(-cache.m_sign, m_transformA.getRotation().getColumn(axis));
    cdPoint.m_contact.setDistance(cache.m_distance);
}

void hkpBoxBoxCollisionDetection::faceBVertexAContactPointFromFeaturePointCache(
    hkpProcessCdPoint & cdPoint,
    hkpFeatureContactPoint const & fcp,
    hkpFeaturePointCache const & cache) const
{
    int axis = fcp.m_featureA - 4;
    cdPoint.m_contactPointId = fcp.m_contactPointId;
    cdPoint.m_contact.getPosition()._setTransformedPos(m_transformA, cache.m_vertexA);
    cdPoint.m_contact.getSeparatingNormal().setMul4(-cache.m_sign, m_transformB.getRotation().getColumn(axis));
    cdPoint.m_contact.setDistance(cache.m_distance);
}

void hkpBoxBoxCollisionDetection::edgeEdgeContactPointFromFeaturePointCache(
    hkpProcessCdPoint & cdPoint,
    hkpFeatureContactPoint const & fcp,
    hkpFeaturePointCache const & cache) const
{
    cdPoint.m_contactPointId = fcp.m_contactPointId;
    cdPoint.m_contact.getPosition()._setTransformedPos(m_transformA, cache.m_vertexA);
    cdPoint.m_contact.getSeparatingNormal()._setRotatedDir(m_transformA.getRotation(), cache.m_edgeNormal);
    cdPoint.m_contact.setDistance(cache.m_distance);
}

void hkpBoxBoxCollisionDetection::setvdProj(hkRotation const & rot, int dim0, int dim1, hkVector4 & out) const
{
    hkVector4 a;
    a.setMul4(m_translationA.getSimdAt(dim1), rot.getColumn(dim0));
    hkVector4 b;
    b.setMul4(m_translationA.getSimdAt(dim0), rot.getColumn(dim1));
    out.setSub4(a, b);
    out.setAbs4(out);
}

void hkBoxBoxUtils::rsqrtAll3(hkVector4 & v)
{
    float eps = HK_REAL_EPSILON;
    v(0) = hkMath::sqrtInverse(v(0) + eps);
    v(1) = hkMath::sqrtInverse(v(1) + eps);
    v(2) = hkMath::sqrtInverse(v(2) + eps);
    v(3) = 0.0f;
}

void hkBoxBoxUtils::selectIfGT3(hkVector4 & v, hkSimdReal const & a, hkVector4 const & b, hkSimdReal const & c)
{
    v(0) = (b(0) > c) ? static_cast<float>(a) : v(0);
    v(1) = (b(1) > c) ? static_cast<float>(a) : v(1);
    v(2) = (b(2) > c) ? static_cast<float>(a) : v(2);
}

hkBool hkpBoxBoxCollisionDetection::isValidFaceAVertexB(hkpFeaturePointCache & cache) const
{
    hkVector4 absPos;
    reinterpret_cast<__vector4 &>(absPos) = reinterpret_cast<__vector4 const &>(cache.m_vertexA);
    absPos.setAbs4(absPos);
    if (absPos.allLessThan3(m_halfExtentsAWithTolerance))
    {
        int axis = cache.m_featureA;
        cache.m_distance = cache.m_sign * cache.m_vertexA(axis) - m_halfExtentsA(axis);
        return true;
    }
    return false;
}

hkBool hkpBoxBoxCollisionDetection::isValidFaceBVertexA(hkpFeaturePointCache & cache) const
{
    hkVector4 absPos;
    reinterpret_cast<__vector4 &>(absPos) = reinterpret_cast<__vector4 const &>(cache.m_vertexB);
    absPos.setAbs4(absPos);
    if (absPos.allLessThan3(m_halfExtentsBWithTolerance))
    {
        int axis = cache.m_featureA - 4;
        cache.m_distance = (-cache.m_sign) * cache.m_vertexB(axis) - m_halfExtentsB(axis);
        return true;
    }
    return false;
}

void hkpBoxBoxCollisionDetection::faceAVertexBValidationDataFromFeatureIndex(hkpFeaturePointCache & cache, int axis) const
{
    cache.m_featureA = axis;
    hkVector4 delta;
    hkVector4 rVec;
    m_aTb.getRotation().getRow(axis, rVec);
    if (m_translationA(axis) < 0.0f)
    {
        cache.m_sign = -1.0f;
        cache.m_vertexB = m_halfExtentsB;
    }
    else
    {
        cache.m_sign = 1.0f;
        cache.m_vertexB.setNeg4(m_halfExtentsB);
    }

    delta.setAll3(-1.0e-5f);
    hkSimdReal zeroR(0.0f);
    hkSimdReal posEps(1.0e-5f);
    hkBoxBoxUtils::selectIfGT3(delta, posEps, m_translationB, zeroR);
    hkSimdReal sign(cache.m_sign);
    delta.mul4(sign);
    rVec.add4(delta);
    hkVector4Util::mulSigns4(cache.m_vertexB, rVec);
    cache.m_vertexA._setTransformedPos(m_aTb, cache.m_vertexB);
}

void hkpBoxBoxCollisionDetection::faceBVertexAValidationDataFromFeatureIndex(hkpFeaturePointCache & cache, int axis) const
{
    cache.m_featureA = axis + 4;
    hkVector4 delta;
    hkVector4 axisCol;
    reinterpret_cast<__vector4 &>(axisCol) = reinterpret_cast<__vector4 const &>(m_aTb.getRotation().getColumn(axis));
    if (m_translationB(axis) < 0.0f)
    {
        cache.m_sign = -1.0f;
        cache.m_vertexA.setNeg4(m_halfExtentsA);
    }
    else
    {
        cache.m_sign = 1.0f;
        cache.m_vertexA = m_halfExtentsA;
    }

    delta.setAll3(1.0e-5f);
    hkSimdReal zeroR(0.0f);
    hkSimdReal negEps(-1.0e-5f);
    hkBoxBoxUtils::selectIfGT3(delta, negEps, m_translationA, zeroR);
    hkSimdReal negSign(-cache.m_sign);
    delta.mul4(negSign);
    axisCol.add4(delta);
    hkVector4Util::mulSigns4(cache.m_vertexA, axisCol);
    cache.m_vertexB._setTransformedInversePos(m_aTb, cache.m_vertexA);
}

void hkpBoxBoxCollisionDetection::edgeEdgeValidationDataFromFeatureIndex(hkpFeaturePointCache & cache) const
{
    int eaDim = cache.m_featureA;
    int dimB = cache.m_featureB;
    hkVector4 edgeDirA;
    hkVector4 crossAB;
    edgeDirA.setZero4();
    edgeDirA(eaDim) = 1.0f;
    hkVector4 edgeVecB;
    reinterpret_cast<__vector4 &>(edgeVecB) = reinterpret_cast<__vector4 const &>(m_aTb.getRotation().getColumn(dimB));
    crossAB.setCross(edgeDirA, edgeVecB);
    if (crossAB.dot3(m_translationA) < 0.0f)
    {
        crossAB.setNeg4(crossAB);
    }
    hkVector4 perpB;
    perpB._setRotatedInverseDir(m_aTb.getRotation(), crossAB);
    cache.m_vertexA = crossAB;
    cache.m_vertexB = perpB;
}

void hkpBoxBoxCollisionDetection::findAdditionalManifoldPoints(hkpBoxBoxManifold & manifold, hkpFeatureContactPoint fcp) const
{
    if (manifold.getNumPoints() < 1)
    {
        return;
    }

    int firstIdxNum = m_output->getNumContactPoints() - manifold.getNumPoints();
    hkContactPoint & curCpRef = m_output->m_contactPoints[firstIdxNum].m_contact;
    hkVector4 const & worldNormalW = curCpRef.getNormal();
    hkVector4 edgeNormalOut;
    edgeNormalOut._setRotatedInverseDir(m_transformA.getRotation(), worldNormalW);
    hkVector4 faceAbsNormalB;
    faceAbsNormalB._setRotatedInverseDir(m_transformB.getRotation(), worldNormalW);
    edgeNormalOut.setNeg4(edgeNormalOut);

    hkVector4 normAbsNA;
    normAbsNA.setAbs4(edgeNormalOut);
    hkVector4 nAbsB;
    nAbsB.setAbs4(faceAbsNormalB);

    int edgeDimA;
    int maskA = getMaxPlaneMask3(normAbsNA, edgeNormalOut, edgeDimA);
    int featAxisDimB;
    int normMB = getMaxPlaneMask3(nAbsB, faceAbsNormalB, featAxisDimB);

    if (normAbsNA(edgeDimA) < m_coplanerAngularCosTolerance || nAbsB(featAxisDimB) < m_coplanerAngularCosTolerance)
    {
        return;
    }

    hkpFeatureContactPoint fcpOtherOut;
    float tSignA = m_translationA(edgeDimA);
    float tBVal = m_translationB(featAxisDimB);
    fcp.m_featureB = static_cast<unsigned char>(calcFaceFeatureBitSetFromAxisMap(faceAbsNormalB, tSignA));
    fcpOtherOut.m_featureB = static_cast<unsigned char>(calcFaceFeatureBitSetFromAxisMap(edgeNormalOut, tBVal));
    fcp.m_featureA = static_cast<unsigned char>(edgeDimA);
    fcpOtherOut.m_featureA = static_cast<unsigned char>(featAxisDimB + 4);

    float minDistF = 1.0f;
    int ptIdx;
    for (ptIdx = 0; ptIdx < manifold.getNumPoints(); ++ptIdx)
    {
        float contactDepth = m_output->m_contactPoints[firstIdxNum + ptIdx].m_contact.getDistance();
        if (contactDepth < minDistF)
        {
            minDistF = contactDepth;
        }
    }

    tryToAddPointFaceA(manifold, fcp, static_cast<unsigned short>(normMB), minDistF);
    tryToAddPointFaceB(manifold, fcpOtherOut, static_cast<unsigned short>(maskA), minDistF);

    if (manifold.m_numFaceVertexPoints >= 4)
    {
        manifold.setComplete(true);
    }
    else
    {
        checkCompleteness(manifold, maskA, normMB);
    }
}

void hkpBoxBoxCollisionDetection::tryToAddPointFaceA(
    hkpBoxBoxManifold & manifold,
    hkpFeatureContactPoint fcp,
    unsigned short mask,
    float minDistance) const
{
    for (int ind = 0; ind < 7; ++ind)
    {
        unsigned short fm = s_faceVertexMasks[ind];
        if ((fm & mask) == 0)
        {
            unsigned short newBits = static_cast<unsigned short>(fm ^ fcp.m_featureB);
            hkpFeatureContactPoint newFcp = fcp;
            newFcp.m_featureB = static_cast<unsigned char>(newBits | (static_cast<unsigned short>(newFcp.m_featureB) & static_cast<unsigned short>(~0x00f0)));
            if (!manifold.findInManifold(newFcp))
            {
                hkpFeaturePointCache fpp;
                faceAVertexBValidationDataFromFeatureId(fpp, newFcp);
                if (isValidFaceAVertexB(fpp) && fpp.m_distance >= minDistance - HK_REAL_EPSILON)
                {
                    addPoint(manifold, fpp, newFcp);
                }
            }
        }
    }
}

void hkpBoxBoxCollisionDetection::faceAVertexBValidationDataFromFeatureId(hkpFeaturePointCache & cache, hkpFeatureContactPoint const & fcp) const
{
    cache.m_featureA = fcp.m_featureA;
    cache.m_sign = getNormalSignFromFeatureBitSet(fcp.m_featureB);
    hkVector4 const & axisMap = getAxisMapFromFeatureBitSet(fcp.m_featureB);
    cache.m_vertexB.setMul4(m_halfExtentsB, axisMap);
    cache.m_vertexA._setTransformedPos(m_aTb, cache.m_vertexB);
}

void hkpBoxBoxCollisionDetection::tryToAddPointFaceB(
    hkpBoxBoxManifold & manifold,
    hkpFeatureContactPoint fcp,
    unsigned short mask,
    float minDistance) const
{
    for (int ind = 0; ind < 7; ++ind)
    {
        unsigned short fm = s_faceVertexMasks[ind];
        if ((fm & mask) == 0)
        {
            unsigned short newBits = static_cast<unsigned short>(fm ^ fcp.m_featureB);
            hkpFeatureContactPoint newFcp = fcp;
            newFcp.m_featureB = static_cast<unsigned char>(newBits | (static_cast<unsigned short>(newFcp.m_featureB) & static_cast<unsigned short>(~0x00f0)));
            if (!manifold.findInManifold(newFcp))
            {
                hkpFeaturePointCache fpp;
                faceBVertexAValidationDataFromFeatureId(fpp, newFcp);
                if (isValidFaceBVertexA(fpp) && fpp.m_distance >= minDistance - HK_REAL_EPSILON)
                {
                    addPoint(manifold, fpp, newFcp);
                }
            }
        }
    }
}

void hkpBoxBoxCollisionDetection::faceBVertexAValidationDataFromFeatureId(hkpFeaturePointCache & cache, hkpFeatureContactPoint const & fcp) const
{
    cache.m_featureA = fcp.m_featureA;
    cache.m_sign = getNormalSignFromFeatureBitSet(fcp.m_featureB);
    hkVector4 const & axisMap = getAxisMapFromFeatureBitSet(fcp.m_featureB);
    cache.m_vertexA.setMul4(m_halfExtentsA, axisMap);
    cache.m_vertexB._setTransformedInversePos(m_aTb, cache.m_vertexA);
}

void hkpBoxBoxCollisionDetection::calcManifoldNormal(
    hkVector4 & normalOut,
    hkpFeatureContactPoint const & fcp,
    hkpFeaturePointCache & cache,
    hkBool isValid) const
{
    int feature = cache.m_featureA;
    if (feature <= 2)
    {
        int axis = fcp.m_featureA;
        normalOut.setZero4();
        normalOut(axis) = -cache.m_sign;
    }
    else if (feature <= 6)
    {
        int axis = fcp.m_featureA - 4;
        normalOut.setMul4(-cache.m_sign, m_aTb.getRotation().getColumn(axis));
    }
    else if (isValid)
    {
#line 1451
        if (!isValidEdgeEdge(cache) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x7e8be737, "isValidEdgeEdge( fpp )", __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
        normalOut = cache.m_edgeNormal;
    }
}

void hkpBoxBoxCollisionDetection::refreshManifold(hkpBoxBoxManifold & manifold) const
{
    int i = 0;
    while (i < manifold.getNumPoints())
    {
        hkpFeatureContactPoint & fcp = manifold[i];
        int feature = fcp.m_featureA;
        if (feature <= 2)
        {
            hkpFeaturePointCache cache;
            faceAVertexBValidationDataFromFeatureId(cache, fcp);
            if (isValidFaceAVertexB(cache))
            {
                hkpProcessCdPoint * cdPoint = m_output->reserveContactPoints(1);
                m_output->commitContactPoints(1);
                faceAVertexBContactPointFromFeaturePointCache(*cdPoint, fcp, cache);
                ++i;
                continue;
            }
        }
        else if (feature <= 6)
        {
            hkpFeaturePointCache cache;
            faceBVertexAValidationDataFromFeatureId(cache, fcp);
            if (isValidFaceBVertexA(cache))
            {
                hkpProcessCdPoint * cdPoint = m_output->reserveContactPoints(1);
                m_output->commitContactPoints(1);
                faceBVertexAContactPointFromFeaturePointCache(*cdPoint, fcp, cache);
                ++i;
                continue;
            }
        }
        else
        {
            hkpFeaturePointCache cache;
            edgeEdgeValidationDataFromFeatureId(cache, fcp);
            if (isValidEdgeEdge(cache))
            {
                hkpProcessCdPoint * cdPoint = m_output->reserveContactPoints(1);
                m_output->commitContactPoints(1);
                edgeEdgeContactPointFromFeaturePointCache(*cdPoint, fcp, cache);
                ++i;
                continue;
            }
        }
        removePoint(manifold, i);
    }

    debugCheckManifold(manifold, m_output);
}

void hkpBoxBoxCollisionDetection::removePoint(hkpBoxBoxManifold & manifold, int index) const
{
    if (manifold[index].m_featureA <= 6)
    {
        --manifold.m_numFaceVertexPoints;
    }
    m_contactMgr->removeContactPoint(manifold.m_contactPoints[index].m_contactPointId, *m_output->m_constraintOwner.val());
    manifold.removePoint(index);
}

hkBool hkpBoxBoxCollisionDetection::queryManifoldNormalConsistency(hkpBoxBoxManifold & manifold) const
{
    if (manifold.getNumPoints() < 2)
    {
        manifold.m_normalInitialized = false;
        return true;
    }

    if (!manifold.m_normalInitialized)
    {
        hkVector4 localNormal;
        localNormal.setRotatedInverseDir(m_aTb.getRotation(), manifold.m_normal);
        manifold.m_normalInitialized = true;
        manifold.m_packedNormal = hkVector4Util::packQuaternionIntoInt32(localNormal);
        return true;
    }

    hkVector4 unpackedQ;
    hkVector4 storedN;
    hkVector4Util::unPackInt32IntoQuaternion(manifold.m_packedNormal, unpackedQ);
    storedN._setRotatedDir(m_aTb.getRotation(), unpackedQ);
    float dot = manifold.m_normal.dot3(storedN);
    return dot < m_manifoldConsistencyCheckAngularCosTolerance;
}

void hkVector4Util::unPackInt32IntoQuaternion(unsigned int ivalue, hkVector4 & qout)
{
    int a = ivalue;
    int b = ivalue >> 8;
    int c = ivalue >> 16;
    int d = ivalue >> 24;
    a &= 0xff;
    b &= 0xff;
    c &= 0xff;
    a -= 0x80;
    b -= 0x80;
    c -= 0x80;
    d -= 0x80;
    float const f = 1.1f / 128.0f;
    qout(0) = f * a;
    qout(1) = f * b;
    qout(2) = f * c;
    qout(3) = f * d;
}

void hkpBoxBoxCollisionDetection::checkManifoldNormalConsistency(hkpBoxBoxManifold & manifold) const
{
    hkVector4 worldNormal;
    worldNormal.setRotatedDir(m_transformA.getRotation(), manifold.m_normal);
    int cpI = m_output->getNumContactPoints() - manifold.getNumPoints();
    int fi = 0;
    while (fi < manifold.getNumPoints())
    {
        hkContactPoint & contactPt = m_output->m_contactPoints[cpI].m_contact;
        float dot = contactPt.getNormal().dot3(worldNormal);
        if (dot < m_contactNormalAngularCosTolerance)
        {
            m_output->m_contactPoints[cpI] = *(m_output->getEnd() - 1);
            removePoint(manifold, fi);
            m_output->commitContactPoints(-1);
        }
        else
        {
            ++fi;
            ++cpI;
        }
    }

    if (manifold.getNumPoints() < 2)
    {
        manifold.m_normalInitialized = false;
    }
    else
    {
        hkVector4 localNormal;
        localNormal._setRotatedInverseDir(m_aTb.getRotation(), manifold.m_normal);
        manifold.m_packedNormal = hkVector4Util::packQuaternionIntoInt32(localNormal);
        manifold.m_normalInitialized = true;
    }
}

hkpProcessCdPoint * hkpProcessCollisionData::getEnd()
{
    return m_firstFreeContactPoint;
}

/* ---------- private code */
