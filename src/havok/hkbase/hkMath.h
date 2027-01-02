#pragma once
#ifndef __HKMATH_H__
#define __HKMATH_H__

/* ---------- headers */

#include <vectorintrinsics.h>

#ifndef __HAVOK_BASE_H__
#include "havok/hkbase/hkBaseTypes.h"
#endif

/* ---------- constants */

/* ---------- definitions */

namespace hkMath
{
    float acos(float value);
    int isNegative(float value);
    float fabs(float value);
    float sqrt(float value);
    float sqrtInverse(float value);
    float sin(float angle);
    float cos(float angle);
    float pow(float x, float y);
    float max2(float a, float b);
    float min2(float a, float b);
    float clamp(float value, float minVal, float maxVal);
#ifndef __HAVOK_BASE_H__
    hkBool isFinite(float value);
    hkBool equal(float a, float b, float tolerance = 1e-5f);
#endif
    int hkFloatToInt(float x);
    float hkFloor(float x);
    int hkFloorToInt(float x);

    int hkToIntFast(float value);
    float floor(float x);
    void prefetch128(void const * address);

    template<int N>
    void forcePrefetch(void const * address);

    template<typename T>
    inline T min2(T a, T b)
    {
        return a < b ? a : b;
    }

    template<typename T>
    inline T max2(T a, T b)
    {
        return a > b ? a : b;
    }
    __vector4 quadReciprocalSquareRoot(__vector4 value);

    template<typename T>
    inline T clamp(T x, T minVal, T maxVal)
    {
        if (x < minVal)
            return minVal;
        if (x > maxVal)
            return maxVal;
        return x;
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATH_H__

