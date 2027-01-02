#pragma once
#ifndef __HKPCVXCVXDISTBYHEURISTICSAMPLING_INTERNAL_H__
#define __HKPCVXCVXDISTBYHEURISTICSAMPLING_INTERNAL_H__

#ifdef HK_CVXCVXDISTBYHEURISTICSAMPLING_INTERNAL

/* ---------- headers */

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCdVertex.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexShape;

struct hkCvxCvxDistByHeuristicSamplingSample
{
    hkpCdVertex m_vertexA;
    hkpCdVertex m_vertexB;
    hkVector4 m_normal;

    float & getDistance() { return m_normal(3); }
};

/* ---------- prototypes */

void hkCvxCvxDistByHeuristicSamplingPerformSample(
    hkpConvexShape const * shapeA,
    hkpConvexShape const * shapeB,
    hkTransform const & aTb,
    hkVector4 const & direction,
    hkCvxCvxDistByHeuristicSamplingSample & best);

/* ---------- globals */

/* ---------- public code */

#endif // HK_CVXCVXDISTBYHEURISTICSAMPLING_INTERNAL

#endif // __HKPCVXCVXDISTBYHEURISTICSAMPLING_INTERNAL_H__
