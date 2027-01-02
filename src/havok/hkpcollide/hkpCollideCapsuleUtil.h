#pragma once
#ifndef __HKPCOLLIDECAPSULEUTIL_H__
#define __HKPCOLLIDECAPSULEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

class hkVector4;
class hkContactPoint;

extern "C" hkResult hkCollideCapsuleUtilClostestPointCapsVsCaps(hkVector4 const * a, float radiusA, hkVector4 const * b, float radiusB,
                                                               float tolerance, hkContactPoint & point);
extern "C" int hkCollideCapsuleUtilManifoldCapsVsCaps(hkVector4 const * a, float radiusA, hkVector4 const * b, float radiusB,
                                                     hkContactPoint * points);
extern "C" void hkCollideCapsuleUtilCapsVsTri(hkVector4 const * capsAPoints, float capsARadius, hkVector4 const * triVertices, float triBRadius,
                                              hkpCollideTriangleUtil::PointTriangleDistanceCache const & cache, float collisionTolerance,
                                              int searchManifold, hkContactPoint * points, hkpFeatureOutput * featuresOut = 0);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDECAPSULEUTIL_H__

