#pragma once
#ifndef __HKPBOXBOXCOLLISIONDETECTIONINTERNAL_H__
#define __HKPBOXBOXCOLLISIONDETECTIONINTERNAL_H__

#ifdef HK_BOXBOXCOLLISIONDETECTION_INTERNAL

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMath.h"

#ifndef HK_REAL_EPSILON
#define HK_REAL_EPSILON 1.192092896e-07f
#endif

class hkBoxBoxUtils
{
public:
    static void rsqrtAll3(hkVector4 & v);
    static void selectIfGT3(hkVector4 & v, hkSimdReal const & a, hkVector4 const & b, hkSimdReal const & c);
};

#endif // HK_BOXBOXCOLLISIONDETECTION_INTERNAL

#endif // __HKPBOXBOXCOLLISIONDETECTIONINTERNAL_H__
