/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SAMPLEDHEIGHTFIELDSHAPE_INTERNAL

#include "havok/hkpcollide/hkpSampledHeightFieldShape.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeInternal.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\HeightField\\SampledHeightField\\hkpSampledHeightFieldShape.cpp"

/* ---------- constants */

extern __vector4 const hkQuadRealHalf;

#define HK_HF_REAL_MAX 3.402820018375656e+38f
#define HK_HF_MIN_DIR  3.0517578125e-5f

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpSampledHeightFieldShape::hkpSampledHeightFieldShape(hkpSampledHeightFieldBaseCinfo const & ci, HeightFieldType type)
    : hkpHeightFieldShape(HK_SHAPE_SAMPLED_HEIGHT_FIELD)
    , m_useProjectionBasedHeight()
    , m_heightfieldType(type)
{
    m_xRes = ci.m_xRes;
    m_zRes = ci.m_zRes;
    m_useProjectionBasedHeight = ci.m_useProjectionBasedHeight;
    m_extents.set(float(ci.m_xRes) - 1.0f, ci.m_maxHeight - ci.m_minHeight, float(ci.m_zRes) - 1.0f, 0.0f);
    m_extents.mul4(ci.m_scale);

    if (ci.m_minHeight > ci.m_maxHeight)
    {
        m_heightCenter = -1.0f;
        m_extents(1) = -1.0f;
    }
    else
    {
        m_heightCenter = 0.5f * (ci.m_minHeight + ci.m_maxHeight) * ci.m_scale(1);
    }

    hkVector4 const & scale = ci.m_scale;
    m_intToFloatScale = ci.m_scale;
    m_floatToIntScale.set(1.0f / scale(0), 1.0f / scale(1), 1.0f / scale(2), 0.0f);

    float correction = hkVector4Util::getFloatToInt16FloorCorrection();
    hkVector4 offset;
    offset.setMul4(correction, m_intToFloatScale);
    offset(1) = 0.0f;
    m_floatToIntOffsetFloorCorrected = offset;

#line 66
    HK_ASSERT2(0x746bd538, m_xRes < 0x8000 && m_zRes < 0x8000, "The current heightfield dimension is limited to 16k * 16k cells");
}

hkpSampledHeightFieldShape::~hkpSampledHeightFieldShape()
{
}

void hkpSampledHeightFieldShape::getCinfo(hkpSampledHeightFieldBaseCinfo & cinfo) const
{
#line 79
    HK_ASSERT2(0x4b50036a, false, "getCinfo for Sampled Height Field is not implemented yet.");
}

void hkpSampledHeightFieldShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpSampledHeightFieldShape * self = const_cast<hkpSampledHeightFieldShape *>(this);
    float minHeight = getHeightAt(0, 0);
    float maxHeight = minHeight;
    if (m_extents(1) < 0.0f)
    {
        for (int x = 0; x < m_xRes; ++x)
        {
            for (int z = 0; z < m_zRes; ++z)
            {
                float h = getHeightAt(x, z);
                minHeight = hkMath::min2(minHeight, h);
                maxHeight = hkMath::max2(maxHeight, h);
            }
        }
        minHeight *= m_intToFloatScale(1);
        maxHeight *= m_intToFloatScale(1);
        float tmpMin = minHeight;
        minHeight = hkMath::min2(minHeight, maxHeight);
        maxHeight = hkMath::max2(tmpMin, maxHeight);
        hkpSampledHeightFieldShape * shape = const_cast<hkpSampledHeightFieldShape *>(this);
        shape->m_heightCenter = 0.5f * (minHeight + maxHeight);
        shape->m_extents(1) = maxHeight - minHeight;
    }

    hkVector4 aabbExtents;
    aabbExtents.setMul4(*reinterpret_cast<hkVector4 const *>(&hkQuadRealHalf), self->m_extents);
    hkVector4 boxCenter;
    reinterpret_cast<__vector4 &>(boxCenter) = reinterpret_cast<__vector4 const &>(aabbExtents);
    aabbExtents(1) = self->m_heightCenter;
    hkAabbUtil::calcAabb(localToWorld, boxCenter, aabbExtents, tolerance, out);
}

void hkpSampledHeightFieldShape::getHeightAndNormalAt(int xPos, int zPos, float subX, float subZ, hkVector4 & normalOut, float & heightOut, int & triangleIndexOut) const
{
    _getHeightAndNormalAt(xPos, zPos, subX, subZ, normalOut, heightOut, triangleIndexOut);
}

void hkpSampledHeightFieldShape::castRayInternal(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkBool reportPenetratingStartPosition, float maxExtraPenetration, hkpRayHitCollector & collector) const
{
    HK_MONITOR_TIMER("TtrcHeightFild");

    float ryPrev;
    hkIntUnion64 cellData;
    hkVector4Util::convertToUint16(input.m_from, m_floatToIntOffsetFloorCorrected, m_floatToIntScale, cellData);

    int currentCell[3];
    currentCell[0] = static_cast<short>(cellData.m_uint16[0]);
    currentCell[2] = static_cast<short>(cellData.m_uint16[2]);

    hkVector4 fromRay;
    fromRay.setMul4(input.m_from, m_floatToIntScale);
    hkVector4 toV;
    int curAxis;
    toV.setMul4(input.m_to, m_floatToIntScale);

    hkBool triangleFlip = getTriangleFlip();

    fromRay(3) = fromRay(1);
    toV(3) = toV(1);
    if (!triangleFlip)
    {
        fromRay(1) = fromRay(0) + fromRay(2);
        toV(1) = toV(0) + toV(2);
    }
    else
    {
        fromRay(1) = fromRay(0) - fromRay(2);
        toV(1) = toV(0) - toV(2);
    }

    int stepSign[3];
    hkVector4 absRayDir;
    hkVector4 invDelta;
    hkVector4 signedInvDirVec;
    float tStep[3];

    for (int i = 0; i < 3; ++i)
    {
        float invR;
        float d = toV(i) - fromRay(i);
        float absD = hkMath::fabs(d);
        absRayDir(i) = absD;
        if (absD < HK_HF_MIN_DIR)
        {
            invDelta(i) = 0.0f;
            stepSign[i] = -1;
            tStep[i] = HK_HF_REAL_MAX;
            continue;
        }
        invR = 1.0f / d;
        signedInvDirVec(i) = invR;
        if (d < 0.0f)
        {
            stepSign[i] = -1;
            invDelta(i) = -invR;
        }
        else
        {
            stepSign[i] = 1;
            currentCell[i] += 1;
            invDelta(i) = invR;
        }
        tStep[i] = (float(currentCell[i]) - fromRay(i)) * invR;
    }

    if (invDelta(0) + invDelta(2) == 0.0f || invDelta(0) + invDelta(1) == 0.0f || invDelta(1) + invDelta(2) == 0.0f)
    {
        int hfH = currentCell[0];
        int z = currentCell[2];
        if (static_cast<unsigned int>(hfH) >= static_cast<unsigned int>(m_xRes - 1) ||
            static_cast<unsigned int>(z) >= static_cast<unsigned int>(m_zRes - 1))
        {
            HK_MONITOR_TIMER("Et");
            return;
        }

        hkpShapeRayCastOutput output;
        float hHit;
        int triIndex;
        _getHeightAndNormalAt(hfH, z, fromRay(0) - float(hfH), fromRay(2) - float(z), output.m_normal, hHit, triIndex);

        float dFrom = fromRay(3) - hHit;
        float dEnd = toV(3) - hHit;
        if (dEnd > dFrom)
        {
            HK_MONITOR_TIMER("Et");
            return;
        }

        float hitFraction;
        if (reportPenetratingStartPosition && dFrom < 0.0f)
        {
            if (dEnd > dFrom - maxExtraPenetration)
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            hitFraction = 0.0f;
        }
        else
        {
            if (!(dFrom >= 0.0f && dEnd < 0.0f))
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            hitFraction = dFrom / (dFrom - dEnd);
        }

        if (hitFraction < collector.m_earlyOutHitFraction)
        {
            output.m_normal.mul4(m_floatToIntScale);
            output.m_normal.normalize3();
            output.m_hitFraction = hitFraction;
            output.m_extraInfo = (hfH << 1) + (z << 16) + triIndex;
            collector.addRayHit(cdBody, output);
        }
        HK_MONITOR_TIMER("Et");
        return;
    }

    hkVector4 entryPt;
    reinterpret_cast<__vector4 &>(entryPt) = reinterpret_cast<__vector4 const &>(fromRay);
    {
        int origX = currentCell[0];
        int oldZ = currentCell[2];

    while (true)
    {
        float t;
        if (stepSign[0] > 0)
        {
            if (currentCell[0] > 0)
            {
                break;
            }
            if (toV(0) < 0.0f)
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            t = -fromRay(0) * invDelta(0);
            currentCell[0] = 1;
        }
        else
        {
            if (currentCell[0] <= m_xRes - 2)
            {
                break;
            }
            float maxX = float(m_xRes - 1);
            if (toV(0) > maxX)
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            t = (fromRay(0) - maxX) * invDelta(0);
            currentCell[0] = m_xRes - 2;
        }

        tStep[0] = t + invDelta(0);
        entryPt.setInterpolate4(fromRay, toV, t);
        currentCell[2] = oldZ + hkMath::hkToIntFast(t * absRayDir(2)) * stepSign[2] - 2;
        while (entryPt(2) >= float(currentCell[2]))
        {
            currentCell[2] += 1;
        }
        currentCell[2] += stepSign[2] >> 1;
        if (invDelta(2) != 0.0f)
        {
            tStep[2] = (float(currentCell[2]) - fromRay(2)) * signedInvDirVec(2);
        }
        break;
    }

    while (true)
    {
        float t;
        if (stepSign[2] > 0)
        {
            if (currentCell[2] > 0)
            {
                break;
            }
            if (toV(2) < 0.0f)
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            t = -fromRay(2) * invDelta(2);
            currentCell[2] = 1;
        }
        else
        {
            if (currentCell[2] <= m_zRes - 2)
            {
                break;
            }
            float maxZ = float(m_zRes - 1);
            if (toV(2) > maxZ)
            {
                HK_MONITOR_TIMER("Et");
                return;
            }
            t = (fromRay(2) - maxZ) * invDelta(2);
            currentCell[2] = m_zRes - 2;
        }

        tStep[2] = t + invDelta(2);
        entryPt.setInterpolate4(fromRay, toV, t);
        currentCell[0] = origX + hkMath::hkToIntFast(t * absRayDir(0)) * stepSign[0] - 2;
        while (entryPt(0) >= float(currentCell[0]))
        {
            currentCell[0] += 1;
        }
        currentCell[0] += stepSign[0] >> 1;
        if (invDelta(0) != 0.0f)
        {
            tStep[0] = (float(currentCell[0]) - fromRay(0)) * signedInvDirVec(0);
        }
        break;
    }

    }
    {
        if (static_cast<unsigned int>(currentCell[0]) >= static_cast<unsigned int>(m_xRes))
        {
            HK_MONITOR_TIMER("Et");
            return;
        }

        int prevX = currentCell[0] - stepSign[0];
        if (static_cast<unsigned int>(prevX) >= static_cast<unsigned int>(m_xRes))
        {
            HK_MONITOR_TIMER("Et");
            return;
        }
    }

    hkBool diagonalStepping(((stepSign[0] ^ stepSign[2]) >= 0) ^ static_cast<bool>(triangleFlip));
    if (invDelta(1) == 0.0f)
    {
        diagonalStepping = false;
    }

    int edgeType = 2;
    currentCell[1] = !triangleFlip ? (currentCell[0] + currentCell[2]) : (currentCell[0] - currentCell[2]);
    int selAxisIdx;
    {
        float dSub = entryPt(1) - float(currentCell[1]);
        if (diagonalStepping)
        {
            if (hkMath::fabs(dSub) > 1.0f)
            {
                currentCell[1] -= stepSign[1];
            }
            else
            {
                edgeType ^= 2;
            }
        }
        else
        {
            dSub *= float(stepSign[1]);
            if (dSub > 0.0f)
            {
                edgeType ^= 2;
                currentCell[1] += stepSign[1];
            }
        }

        if (invDelta(1) != 0.0f)
        {
            tStep[1] = (float(currentCell[1]) - fromRay(1)) * invDelta(1) * float(stepSign[1]);
        }
        else
        {
            tStep[1] = HK_HF_REAL_MAX;
        }

        float lastT[3];
        for (int i = 0; i < 3; ++i)
        {
            if (invDelta(i) == 0.0f)
            {
                lastT[i] = -HK_HF_REAL_MAX;
                continue;
            }
            float t = tStep[i] - invDelta(i);
            lastT[i] = t;
        }

        if (diagonalStepping)
        {
            selAxisIdx = edgeType == 0 ? 1 : (lastT[0] > lastT[2] ? 0 : 2);
        }
        else if (absRayDir(0) < absRayDir(2))
        {
            selAxisIdx = edgeType != 0 ? 2 : (lastT[0] > lastT[1] ? 0 : 1);
        }
        else
        {
            selAxisIdx = edgeType != 0 ? 0 : (lastT[1] > lastT[2] ? 1 : 2);
        }
    }

    currentCell[selAxisIdx] -= stepSign[selAxisIdx];
    tStep[selAxisIdx] -= invDelta(selAxisIdx);

    float lastTerrainH = HK_HF_REAL_MAX;
    ryPrev = 0.0f;
    float tLast = -1.0f;
    curAxis = selAxisIdx;

    goto first_iter;

    while (true)
    {
        if (diagonalStepping)
        {
            curAxis = edgeType == 0 ? 1 : (tStep[0] < tStep[2] ? 0 : 2);
        }
        else if (absRayDir(0) < absRayDir(2))
        {
            curAxis = edgeType != 0 ? 2 : (tStep[0] < tStep[1] ? 0 : 1);
        }
        else
        {
            curAxis = edgeType != 0 ? 0 : (tStep[1] < tStep[2] ? 1 : 2);
        }

    first_iter:
        if (static_cast<unsigned int>(currentCell[0]) >= static_cast<unsigned int>(m_xRes) ||
            static_cast<unsigned int>(currentCell[2]) >= static_cast<unsigned int>(m_zRes))
        {
            HK_MONITOR_TIMER("Et");
            return;
        }

        if (tLast > collector.m_earlyOutHitFraction)
        {
            break;
        }

        float surfH;
        int triIndex;
        float newY;
        float tHit;
        float t1 = tStep[curAxis];
        {
        hkVector4 xCurr;
        xCurr.setInterpolate4(fromRay, toV, t1);

        {
            int nZ0 = currentCell[0];
            int qX1 = currentCell[0] - stepSign[0];
            int nX1 = currentCell[2];

            if (curAxis == 0)
            {
                int z1 = currentCell[2] - stepSign[2];
                float ha = getHeightAt(nZ0, z1);
                float hb = getHeightAt(nZ0, nX1);
                float tLerp = hkMath::fabs(xCurr(2) - float(currentCell[2]));
                surfH = hb + (ha - hb) * tLerp;
            }
            else if (curAxis == 2)
            {
                float ha = getHeightAt(qX1, nX1);
                float hb = getHeightAt(nZ0, nX1);
                float tLerp = hkMath::fabs(xCurr(0) - float(currentCell[0]));
                surfH = hb + (ha - hb) * tLerp;
            }
            else
            {
                int z1 = nX1;
                float tLerp = hkMath::fabs(xCurr(0) - float(currentCell[0]));
                if (diagonalStepping)
                {
                    z1 -= stepSign[2];
                }
                else
                {
                    nX1 -= stepSign[2];
                }
                float ha = getHeightAt(qX1, nX1);
                float hb = getHeightAt(nZ0, z1);
                surfH = hb + (ha - hb) * tLerp;
            }
        }

        newY = xCurr(3);

        {
        float dCurr;
        if (reportPenetratingStartPosition)
        {
            if (newY >= surfH)
            {
                goto skip_step;
            }
            float dPrev = newY - surfH;
            float stepDt = ryPrev - lastTerrainH;
            float d1 = t1 - tLast;
            if (dPrev >= stepDt - d1 * maxExtraPenetration)
            {
                goto skip_step;
            }
            if (stepDt <= 0.0f)
            {
                tHit = hkMath::max2(0.0f, tLast);
                goto report_hit;
            }
        }
        else if (newY >= surfH || ryPrev < lastTerrainH)
        {
        skip_step:
            lastTerrainH = surfH;
            ryPrev = newY;
            tLast = t1;
            goto next_step;
        }

        {
            dCurr = newY - surfH;
            if (tLast >= 0.0f)
            {
                float d0 = ryPrev - lastTerrainH;
                float frac = d0 / (d0 - dCurr);
                tHit = tLast + (t1 - tLast) * frac;
            }
            else
            {
                float frac = t1 / (t1 - tLast);
                float hAtZero = lastTerrainH * frac + surfH * (1.0f - frac);
                float dAtZero = fromRay(3) - hAtZero;
                if (dAtZero < 0.0f)
                {
                    if (!reportPenetratingStartPosition)
                    {
                        goto skip_step;
                    }
                    dAtZero = 0.0f;
                }
                float frac0 = dAtZero / (dAtZero - dCurr);
                tHit = t1 * frac0;
            }
        }
        }

    report_hit:
        lastTerrainH = surfH;
        ryPrev = newY;
        tLast = t1;

        if (tHit > collector.m_earlyOutHitFraction)
        {
            HK_MONITOR_TIMER("Et");
            return;
        }

        {
            hkpShapeRayCastOutput output;
            output.m_normal(3) = 0.0f;
            output.m_normal(1) = 1.0f;

            int x1 = currentCell[0];
            int qZ0 = currentCell[0] - stepSign[0];
            int hX0 = currentCell[2];
            int z1 = currentCell[2] - stepSign[2];

            if (diagonalStepping)
            {
                float h11 = getHeightAt(x1, z1);
                float h00 = getHeightAt(qZ0, hX0);
                if (curAxis == 1)
                {
                    float h01 = getHeightAt(qZ0, z1);
                    output.m_normal(0) = h01 - h11;
                    output.m_normal(2) = h01 - h00;
                    triIndex = (z1 > hX0) ^ static_cast<bool>(triangleFlip);
                }
                else
                {
                    float h10 = getHeightAt(x1, hX0);
                    output.m_normal(0) = h00 - h10;
                    output.m_normal(2) = h11 - h10;
                    triIndex = (hX0 > z1) ^ static_cast<bool>(triangleFlip);
                }
            }
            else
            {
                float h01 = getHeightAt(qZ0, z1);
                float h10 = getHeightAt(x1, hX0);
                if (curAxis == 0 || (curAxis == 1 && absRayDir(0) < absRayDir(2)))
                {
                    float h11 = getHeightAt(x1, z1);
                    output.m_normal(0) = h01 - h11;
                    output.m_normal(2) = h11 - h10;
                    triIndex = (z1 > hX0) ^ static_cast<bool>(triangleFlip);
                }
                else
                {
                    float h00 = getHeightAt(qZ0, hX0);
                    output.m_normal(0) = h00 - h10;
                    output.m_normal(2) = h01 - h00;
                    triIndex = (hX0 > z1) ^ static_cast<bool>(triangleFlip);
                }
            }

            output.m_normal(0) *= float(stepSign[0]);
            output.m_normal(2) *= float(stepSign[2]);
            output.m_normal.mul4(m_floatToIntScale);
            output.m_normal.normalize3();
            output.m_hitFraction = tHit;

            {
                int gridX = currentCell[0] - (stepSign[0] >> 1) - 1;
                int zCurr = currentCell[2] - (stepSign[2] >> 1) - 1;
                output.m_extraInfo = (gridX << 1) + (zCurr << 16) + triIndex;
                collector.addRayHit(cdBody, output);
            }
        }

        if (reportPenetratingStartPosition)
        {
            reportPenetratingStartPosition = false;
        }

        }
    next_step:
        edgeType ^= 2;
        currentCell[curAxis] += stepSign[curAxis];
        tStep[curAxis] += invDelta(curAxis);
    }

    HK_MONITOR_TIMER("Et");
}

hkBool hkpSampledHeightFieldShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    hkpSampledHeightFieldShape const * thisObj = this;
    NearestHitCollector myCollector(output);
    hkpCdBody const * nullBody = 0;
    thisObj->castRayInternal(input, *nullBody, false, 0.0f, myCollector);
    return myCollector.m_hit;
}

void hkpSampledHeightFieldShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpSampledHeightFieldShape const * thisObj = this;
    RotateNormalHitCollector rotateCollector(collector);
    thisObj->castRayInternal(input, cdBody, false, 0.0f, rotateCollector);
}

void hkpSampledHeightFieldShape::castSphere(hkpSphereCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpShapeRayCastInput rayInput = input;
    float radius = input.m_radius;
    if (m_intToFloatScale(1) > 0.0f)
    {
        radius = -radius;
    }
    rayInput.m_from(1) += radius;
    rayInput.m_to(1) += radius;

    RotateNormalHitCollector rotateCollector(collector);
    castRayInternal(rayInput, cdBody, true, input.m_maxExtraRadius, collector);
}

void hkpSampledHeightFieldShape::_getHeightAndNormalAt(int xPos, int zPos, float subX, float subZ, hkVector4 & normalOut, float & heightOut, int & triangleIndexOut) const
{
    normalOut.setAll3(1.0f);
    if (getTriangleFlip())
    {
        float h00 = getHeightAt(xPos, zPos);
        float h11 = getHeightAt(xPos + 1, zPos + 1);
        if (subX > subZ)
        {
            float h10 = getHeightAt(xPos + 1, zPos);
            float dx = h10 - h00;
            float dz = h11 - h10;
            heightOut = h00 + subZ * dz + subX * dx;
            normalOut(0) = -dx;
            normalOut(2) = -dz;
            triangleIndexOut = 1;
        }
        else
        {
            float h01 = getHeightAt(xPos, zPos + 1);
            float dx = h11 - h01;
            float dz = h01 - h00;
            heightOut = h00 + subZ * dz + subX * dx;
            normalOut(0) = -dx;
            normalOut(2) = -dz;
            triangleIndexOut = 0;
        }
    }
    else
    {
        float h10 = getHeightAt(xPos + 1, zPos);
        float h01 = getHeightAt(xPos, zPos + 1);
        if (subX + subZ > 1.0f)
        {
            float h11 = getHeightAt(xPos + 1, zPos + 1);
            float dx = h11 - h01;
            float dz = h11 - h10;
            heightOut = h10 + subZ * dz + (subX - 1.0f) * dx;
            normalOut(0) = -dx;
            normalOut(2) = -dz;
            triangleIndexOut = 1;
        }
        else
        {
            float h00 = getHeightAt(xPos, zPos);
            float dx = h10 - h00;
            float dz = h01 - h00;
            heightOut = h00 + subZ * dz + subX * dx;
            normalOut(0) = -dx;
            normalOut(2) = -dz;
            triangleIndexOut = 0;
        }
    }
}

/* ---------- private code */
