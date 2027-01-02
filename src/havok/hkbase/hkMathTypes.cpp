/* ---------- headers */

#define HK_MATHTYPES_INTERNAL
#include "havok\hkbase\hkMathTypes.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkVector4Comparison.h"
#include "havok\hkbase\hkMathTypesInternal.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" float hkMath_atan2fApproximation(float y, float x)
{
    float abs_y = hkMath::fabs(y);
    float abs_x = hkMath::fabs(x);
    float c2 = -0.121079f;
    float c3 = -0.214601815f - c2;
    float result;
    if (abs_y <= abs_x)
    {
        abs_x += 1.1920929e-7f;
        float ratio = abs_y / abs_x;
        result = ratio;
        result += c2 * ratio * ratio;
        result += c3 * ratio * ratio * ratio;
    }
    else
    {
        abs_y += 1.1920929e-7f;
        float ratio = abs_x / abs_y;
        result = ratio;
        result += c2 * ratio * ratio;
        result += c3 * ratio * ratio * ratio;
        result = 1.57079632679f - result;
    }
    if (x < 0.0f)
        result = 3.14159265359f - result;
    if (y < 0.0f)
        result = -result;
    return result;
}

float hkMath::hkFloor(float x)
{
    hkFloatInt value;
    value.f = x;
    int fracMask = static_cast<int>(0xff800000);
    unsigned int exp = value.i & 0x7f800000;
    exp >>= 23;
    exp -= 127;
    int rshift = 23 - exp;
    int sign = ~(rshift >> 31);
    rshift &= sign;

    // Clear the sign of zero and build a mask for the integral bits.
    int isZero = value.i & 0x7fffffff;
    isZero = (isZero - 1) >> 31;
    value.i &= ~isZero;
    fracMask >>= (sign & 23) - rshift;
    fracMask |= ~sign;
    sign = value.i & 0x80000000;
    sign >>= 31;

    // Round negative values with a fractional part toward minus infinity.
    int inc = 0x00800000;
    inc >>= exp;
    inc &= sign;
    inc &= ~((value.i & ~fracMask) - 1);
    value.i += inc;
    value.i &= fracMask;
    isZero = exp;
    isZero >>= 31;
    exp = (isZero & 0xbf800000) & sign;
    value.i &= ~isZero;
    value.i |= exp;
    return value.f;
}

int hkMath::hkFloorToInt(float x)
{
    hkFloatInt value;
    value.f = x;
    int fracMask = static_cast<int>(0xff800000);
    unsigned int exp = value.i & 0x7f800000;
    exp >>= 23;
    exp -= 127;
    int lshift = exp - 23;
    int rshift = 23 - exp;
    int sign = (lshift - 1) >> 31;
    lshift &= ~sign;
    rshift &= sign;

    // Clear the sign of zero and build a mask for the integral bits.
    int isZero = value.i & 0x7fffffff;
    isZero = (isZero - 1) >> 31;
    value.i &= ~isZero;
    fracMask >>= (sign & 23) - rshift;
    fracMask |= ~sign;
    sign = value.i & 0x80000000;
    sign >>= 31;

    // Round negative values with a fractional part toward minus infinity.
    int inc = 0x00800000;
    inc >>= exp;
    inc &= sign;
    inc &= ~((value.i & ~fracMask) - 1);
    isZero = exp;
    isZero >>= 31;
    exp = (isZero & 0x00800000) & sign;
    value.i &= ~isZero;
    value.i += inc;
    value.i &= 0x007fffff;
    value.i |= ~isZero & 0x00800000;
    value.i |= exp;
    value.i &= fracMask;

    // Restore the sign before applying the exponent.
    int magnitude = 0;
    magnitude = (value.i << 1) - 1;
    magnitude |= sign;
    value.i = magnitude - value.i + 1;
    value.i >>= rshift;
    value.i <<= lshift;
    return value.i;
}

int hkMath::hkFloatToInt(float x)
{
    hkFloatInt value;
    value.f = x;
    int fracMask = static_cast<int>(0xff800000);
    unsigned int exp = value.i & 0x7f800000;
    exp >>= 23;
    exp -= 127;
    int lshift = exp - 23;
    int rshift = 23 - exp;
    int sign = (lshift - 1) >> 31;
    lshift &= ~sign;
    rshift &= sign;

    // Clear the sign of zero and build a mask for the integral bits.
    int isZero = value.i & 0x7fffffff;
    isZero = (isZero - 1) >> 31;
    value.i &= ~isZero;
    fracMask >>= (sign & 23) - rshift;
    fracMask |= ~sign;
    sign = value.i & 0x80000000;
    sign >>= 31;
    value.i &= 0x007fffff;
    value.i |= 0x00800000;
    value.i &= fracMask;

    // Restore the sign before applying the exponent.
    int magnitude = 0;
    magnitude = (value.i << 1) - 1;
    magnitude |= sign;
    value.i = magnitude - value.i + 1;
    isZero = exp;
    isZero = ~(isZero >> 31);
    value.i &= isZero;
    value.i >>= rshift;
    value.i <<= lshift;
    return value.i;
}

__vector4 QUAD(unsigned int x, unsigned int y, unsigned int z, unsigned int w)
{
    __vector4 result;
    result.vector4_u32[0] = x;
    result.vector4_u32[1] = y;
    result.vector4_u32[2] = z;
    result.vector4_u32[3] = w;
    return result;
}

__vector4 INV_QUAD(unsigned int x, unsigned int y, unsigned int z, unsigned int w)
{
    __vector4 result;
    result.vector4_u32[0] = ~x;
    result.vector4_u32[1] = ~y;
    result.vector4_u32[2] = ~z;
    result.vector4_u32[3] = ~w;
    return result;
}

hkVector4Comparison::Mask const hkVector4Comparison::s_components[4] =
{
    MASK_X, MASK_Y, MASK_Z, MASK_W
};

__vector4 const hkVector4Comparison::s_maskFromBits[16] =
{
    QUAD(0, 0, 0, 0),
    QUAD(0, 0, 0, ~0u),
    QUAD(0, 0, ~0u, 0),
    QUAD(0, 0, ~0u, ~0u),
    QUAD(0, ~0u, 0, 0),
    QUAD(0, ~0u, 0, ~0u),
    QUAD(0, ~0u, ~0u, 0),
    QUAD(0, ~0u, ~0u, ~0u),
    QUAD(~0u, 0, 0, 0),
    QUAD(~0u, 0, 0, ~0u),
    QUAD(~0u, 0, ~0u, 0),
    QUAD(~0u, 0, ~0u, ~0u),
    QUAD(~0u, ~0u, 0, 0),
    QUAD(~0u, ~0u, 0, ~0u),
    QUAD(~0u, ~0u, ~0u, 0),
    QUAD(~0u, ~0u, ~0u, ~0u)
};

__vector4 const hkVector4Comparison::s_invMaskFromBits[16] =
{
    INV_QUAD(0, 0, 0, 0),
    INV_QUAD(0, 0, 0, ~0u),
    INV_QUAD(0, 0, ~0u, 0),
    INV_QUAD(0, 0, ~0u, ~0u),
    INV_QUAD(0, ~0u, 0, 0),
    INV_QUAD(0, ~0u, 0, ~0u),
    INV_QUAD(0, ~0u, ~0u, 0),
    INV_QUAD(0, ~0u, ~0u, ~0u),
    INV_QUAD(~0u, 0, 0, 0),
    INV_QUAD(~0u, 0, 0, ~0u),
    INV_QUAD(~0u, 0, ~0u, 0),
    INV_QUAD(~0u, 0, ~0u, ~0u),
    INV_QUAD(~0u, ~0u, 0, 0),
    INV_QUAD(~0u, ~0u, 0, ~0u),
    INV_QUAD(~0u, ~0u, ~0u, 0),
    INV_QUAD(~0u, ~0u, ~0u, ~0u)
};

/* ---------- private code */

/* ---------- reverse engineering */

// public: static enum hkVector4Comparison::Mask const *const const hkVector4Comparison::s_components; // "?s_components@hkVector4Comparison@@2QBW4Mask@1@B"
// public: static struct __vector4const *const const hkVector4Comparison::s_maskFromBits; // "?s_maskFromBits@hkVector4Comparison@@2QBU__vector4@@B"
// public: static struct __vector4const *const const hkVector4Comparison::s_invMaskFromBits; // "?s_invMaskFromBits@hkVector4Comparison@@2QBU__vector4@@B"

// hkMath_atan2fApproximation;
// float hkMath::hkFloor(float);
// int hkMath::hkFloorToInt(float);
// int hkMath::hkFloatToInt(float);
// struct __vector4 QUAD(unsigned int, unsigned int, unsigned int, unsigned int);
// struct __vector4 INV_QUAD(unsigned int, unsigned int, unsigned int, unsigned int);

//hkMath_atan2fApproximation
//{
//    mangled_ppc("hkMath_atan2fApproximation");
//};

//float hkMath::hkFloor(float)
//{
//    mangled_ppc("?hkFloor@hkMath@@YAMM@Z");
//};

//int hkMath::hkFloorToInt(float)
//{
//    mangled_ppc("?hkFloorToInt@hkMath@@YAHM@Z");
//};

//int hkMath::hkFloatToInt(float)
//{
//    mangled_ppc("?hkFloatToInt@hkMath@@YAHM@Z");
//};

//struct __vector4 QUAD(unsigned int, unsigned int, unsigned int, unsigned int)
//{
//    mangled_ppc("?QUAD@@YA?AU__vector4@@IIII@Z");
//};

//struct __vector4 INV_QUAD(unsigned int, unsigned int, unsigned int, unsigned int)
//{
//    mangled_ppc("?INV_QUAD@@YA?AU__vector4@@IIII@Z");
//};

