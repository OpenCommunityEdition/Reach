#pragma once
#ifndef __HKPCOLLIDECAPSULEUTIL_H__
#define __HKPCOLLIDECAPSULEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"

class hkVector4;
class hkContactPoint;

extern "C" hkResult hkCollideCapsuleUtilClostestPointCapsVsCaps(hkVector4 const * a, float radiusA, hkVector4 const * b, float radiusB,
                                                               float tolerance, hkContactPoint & point);
extern "C" void hkCollideCapsuleUtilManifoldCapsVsCaps(hkVector4 const * a, float radiusA, hkVector4 const * b, float radiusB,
                                                      hkContactPoint * points);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDECAPSULEUTIL_H__

