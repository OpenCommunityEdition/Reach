#pragma once
#ifndef __HKLINESEGMENTUTIL_H__
#define __HKLINESEGMENTUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkLineSegmentUtil
{
public:
    enum
    {
        CLOSEST_POINT_IS_A_END = 1,
        CLOSEST_POINT_IS_A_START = 2,
        CLOSEST_POINT_IS_B_END = 4,
        CLOSEST_POINT_IS_B_START = 8
    };

    struct ClosestPointLineSegResult
    {
        hkVector4 m_point;
    };

    static int closestPointLineSeg(hkVector4 const & point, hkVector4 const & a, hkVector4 const & b, ClosestPointLineSegResult & result);

    struct ClosestLineSegLineSegResult
    {
        ClosestLineSegLineSegResult();
        hkVector4 m_closestPointA;
        hkVector4 m_aMinusB;
        hkPadSpu<float> m_distanceSquared;
    };

    static int closestLineSegLineSeg(hkVector4 const & a, hkVector4 const & da, hkVector4 const & b, hkVector4 const & db,
                                     ClosestLineSegLineSegResult & result);

    struct ClosestPointInfLineInfLineResult
    {
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_t;
        hkPadSpu<float> m_u;
        hkVector4 m_closestPointA;
        hkVector4 m_closestPointB;
    };

    static hkResult closestPointInfLineInfLine(hkVector4 const & a, hkVector4 const & dA, hkVector4 const & b, hkVector4 const & dB,
                                               ClosestPointInfLineInfLineResult & result);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLINESEGMENTUTIL_H__

