#pragma once
#ifndef __HKPCVXCVXDISTBYHEURISTICSAMPLING_H__
#define __HKPCVXCVXDISTBYHEURISTICSAMPLING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpConvexShape;
class hkTransform;
class hkpCdVertex;
struct hkpGskOut;

/* ---------- prototypes */

extern "C" void hkCvxCvxDistByHeuristicSampling(
    hkpConvexShape const * shapeA,
    hkpConvexShape const * shapeB,
    hkTransform const & aTb,
    hkpCdVertex * simplexA,
    hkpCdVertex * simplexB,
    hkpGskOut & out);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCVXCVXDISTBYHEURISTICSAMPLING_H__

