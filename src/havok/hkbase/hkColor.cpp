/* ---------- headers */

#include "havok\hkbase\hkColor.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"
#include <math.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Types\\Color\\hkColor.cpp"

/* ---------- globals */

int hkColor::s_colorTable[32] =
{
    0xffe0e0e0, 0xffff0000, 0xff00ff00, 0xff0000ff,
    0xffffff00, 0xff00ffff, 0xffff00ff, 0xffffffff,
    0xffa0a0a0, 0xffc00000, 0xff00c000, 0xff0000c0,
    0xffc0c000, 0xff00c0c0, 0xffc000c0, 0xffc0c0c0,
    0xff606060, 0xff800000, 0xff008000, 0xff000080,
    0xff808000, 0xff008080, 0xff800080, 0xff808080,
    0xff202020, 0xff400000, 0xff004000, 0xff000040,
    0xff404000, 0xff004040, 0xff400040, 0xff404040
};

/* ---------- public code */

int hkColor::rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    int color = alpha * 0x1000000u + red * 0x10000u + green * 0x100u + blue;
    return color;
}

int hkColor::rgbFromFloats(float red, float green, float blue, float alpha)
{
#line 63
    HK_ASSERT2(0x5d228af1, (alpha >= 0.0f) && (alpha <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x293c6824, (red >= 0.0f) && (red <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x3df5f1a3, (green >= 0.0f) && (green <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x293ff0fe, (blue >= 0.0f) && (blue <= 1.0f), "Color component is out of range!");

    unsigned char aChar = static_cast<unsigned char>(hkMath::hkFloatToInt(alpha * 255.0f));
    unsigned char rChar = static_cast<unsigned char>(hkMath::hkFloatToInt(red * 255.0f));
    unsigned char gChar = static_cast<unsigned char>(hkMath::hkFloatToInt(green * 255.0f));
    unsigned char bChar = static_cast<unsigned char>(hkMath::hkFloatToInt(blue * 255.0f));
    return rgbFromChars(rChar, gChar, bChar, aChar);
}

int hkColor::rgbFromHSV(float h, float s, float v, float alpha)
{
#line 115
    HK_ASSERT2(0x5d228af2, (alpha >= 0.0f) && (alpha <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x293c6825, (h >= 0.0f) && (h <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x3df5f1a7, (s >= 0.0f) && (s <= 1.0f), "Color component is out of range!");
    HK_ASSERT2(0x293ff0fb, (v >= 0.0f) && (v <= 1.0f), "Color component is out of range!");

    float r, g, b;
    _HSVtoRGB(&r, &g, &b, h, s, v);
    return rgbFromFloats(r, g, b, alpha);
}

void _HSVtoRGB(float * r, float * g, float * b, float h, float s, float v)
{
    if (s == 0.0f)
    {
        *r = *g = *b = v;
        return;
    }

    int i;
    if (h == 1.0f)
    {
        i = 5;
        h = 6.0f;
    }
    else
    {
        h *= 6.0f;
        i = static_cast<int>(hkMath::floor(h));
    }

    float f = h - i;
    float p = v * (1.0f - s);
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));
    switch (i)
    {
    case 0: *r = v; *g = t; *b = p; break;
    case 1: *r = q; *g = v; *b = p; break;
    case 2: *r = p; *g = v; *b = t; break;
    case 3: *r = p; *g = q; *b = v; break;
    case 4: *r = t; *g = p; *b = v; break;
    default: *r = v; *g = p; *b = q; break;
    }
}

int hkColor::getRandomColor()
{
    static hkPseudoRandomGenerator generator(0);
    return getRandomColor(generator);
}

int hkColor::getRandomColor(hkPseudoRandomGenerator & generator)
{
    float r = generator.getRandRange(0.0f, 1.0f);
    float g = generator.getRandRange(0.0f, 1.0f);
    float b = generator.getRandRange(0.0f, 1.0f);
    float a = 1.0f;
    return rgbFromFloats(r, g, b, a);
}

int hkColor::getPaletteColor(int index, int alpha)
{
    return (s_colorTable[index % 32u] & 0x00ffffff) | (static_cast<unsigned int>(alpha) << 24);
}

float hkPseudoRandomGenerator::getRandRange(float min, float max)
{
    return getRandReal01() * (max - min) + min;
}

float hkMath::floor(float x)
{
    return ::floorf(x);
}
