#pragma once
#ifndef __HKLINESEGMENTUTIL_H__
#define __HKLINESEGMENTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkLineSegmentUtil
{
public:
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLINESEGMENTUTIL_H__

