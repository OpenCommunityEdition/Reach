#pragma once
#ifndef __HKMATH_H__
#define __HKMATH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

namespace hkMath
{
    int hkFloatToInt(float x);

    int hkToIntFast(float value);
    float floor(float x);
    void prefetch128(void const * address);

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
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATH_H__

