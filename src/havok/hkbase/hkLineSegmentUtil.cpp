/* ---------- headers */

#include "havok\hkbase\hkLineSegmentUtil.h"
#include "havok\hkbase\hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

int hkLineSegmentUtil::closestLineSegLineSeg(hkVector4 const & a, hkVector4 const & dA, hkVector4 const & b, hkVector4 const & dB, ClosestLineSegLineSegResult & result)
{
    hkVector4 relStart;
    relStart.setSub4(b, a);
    float aDotB = dA.dot3(dB);
    float dotADiff = dA.dot3(relStart);
    float bDotR = dB.dot3(relStart);
    float dirALenSq = dA.lengthSquared3();
    float bLengthSquared = dB.lengthSquared3();
    float den = hkMath::fabs(dirALenSq * bLengthSquared - aDotB * aDotB);
    float tA = dotADiff * bLengthSquared - bDotR * aDotB;
    int ret;
    if (tA * den >= den * den)
    {
        tA = 1.0f;
        ret = CLOSEST_POINT_IS_A_END;
    }
    else if (tA <= 0.0f)
    {
        tA = 0.0f;
        ret = CLOSEST_POINT_IS_A_START;
    }
    else
    {
        float tolerance = (dirALenSq * bLengthSquared + aDotB * aDotB) * 9.53674316e-7f;
        if (den > tolerance)
        {
            tA /= den;
            ret = 0;
        }
        else
        {
            tA = 1.0f;
            ret = CLOSEST_POINT_IS_A_END;
        }
    }

    float paramOnB = tA * aDotB - bDotR;
    if (paramOnB >= bLengthSquared)
    {
        paramOnB = 1.0f;
        ret = CLOSEST_POINT_IS_B_END;
    }
    else if (paramOnB <= 0.0f)
    {
        paramOnB = 0.0f;
        ret = CLOSEST_POINT_IS_B_START;
    }
    else
    {
        paramOnB /= bLengthSquared;
        goto done;
    }

    tA = paramOnB * aDotB + dotADiff;
    if (tA <= 0.0f)
    {
        tA = 0.0f;
        ret |= CLOSEST_POINT_IS_A_START;
    }
    else if (tA >= dirALenSq)
    {
        tA = 1.0f;
        ret |= CLOSEST_POINT_IS_A_END;
    }
    else
    {
        tA /= dirALenSq;
    }

done:
    hkVector4 & posA = result.m_closestPointA;
    posA.setAddMul4(a, dA, tA);
    hkVector4 outPointB;
    outPointB.setAddMul4(b, dB, paramOnB);
    result.m_aMinusB.setSub4(posA, outPointB);
    result.m_distanceSquared = result.m_aMinusB.lengthSquared3();
    return ret;
}

int hkLineSegmentUtil::closestPointLineSeg(hkVector4 const & point, hkVector4 const & start, hkVector4 const & end, ClosestPointLineSegResult & result)
{
    hkVector4 relPos;
    relPos.setSub4(point, start);
    hkVector4 line;
    line.setSub4(end, start);
    float projection = line.dot3(relPos);
    float edgeLengthSq = line.dot3(line);
    if (projection <= 0.0f)
    {
        result.m_point = start;
        return CLOSEST_POINT_IS_B_START;
    }
    else if (projection >= edgeLengthSq)
    {
        result.m_point = end;
        return CLOSEST_POINT_IS_B_END;
    }
    else
    {
        projection /= edgeLengthSq;
        result.m_point.setAddMul4(start, line, projection);
        return 0;
    }
}

hkResult hkLineSegmentUtil::closestPointInfLineInfLine(hkVector4 const & a, hkVector4 const & dA, hkVector4 const & b, hkVector4 const & dB, ClosestPointInfLineInfLineResult & result)
{
    hkVector4 relStart;
    relStart.setSub4(b, a);
    float aDotB = dA.dot3(dB);
    float dotADiff = dA.dot3(relStart);
    float bDotR = dB.dot3(relStart);
    float dirALenSq = dA.dot3(dA);
    float bNormSq = dB.dot3(dB);
    float den = dirALenSq * bNormSq - aDotB * aDotB;
    float tol = (hkMath::fabs(dirALenSq * bNormSq) + aDotB * aDotB) * 9.53674316e-7f;
    float tA;
    hkResult statusCode;
    if (hkMath::fabs(den) > tol)
    {
        tA = (dotADiff * bNormSq - bDotR * aDotB) / den;
        statusCode = HK_SUCCESS;
    }
    else
    {
        tA = 0.0f;
        statusCode = HK_FAILURE;
    }
    float paramOnB = (tA * aDotB - bDotR) / bNormSq;
    hkVector4 posA;
    posA = a;
    posA.addMul4(tA, dA);
    hkVector4 outPointB;
    outPointB = b;
    outPointB.addMul4(paramOnB, dB);
    hkVector4 aToBClosest;
    aToBClosest.setSub4(posA, outPointB);
    result.m_distanceSquared = aToBClosest.lengthSquared3();
    result.m_closestPointA = posA;
    result.m_closestPointB = outPointB;
    result.m_t = tA;
    result.m_u = paramOnB;
    return statusCode;
}

/* ---------- private code */

/* ---------- reverse engineering */
