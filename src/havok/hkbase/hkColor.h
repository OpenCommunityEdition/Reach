#pragma once
#ifndef __HKCOLOR_H__
#define __HKCOLOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkPseudoRandomGenerator
{
public:
    hkPseudoRandomGenerator(int seed);
    float getRandReal01();
    float getRandRange(float min, float max);

private:
    int m_seed;
    int m_current;
};

class hkColor
{
public:
    static int s_colorTable[32];

    static int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
    static int rgbFromFloats(float red, float green, float blue, float alpha);
    static int rgbFromHSV(float h, float s, float v, float alpha);
    static int getRandomColor();
    static int getRandomColor(hkPseudoRandomGenerator & generator);
    static int getPaletteColor(int index, int alpha);
};

/* ---------- prototypes */

void _HSVtoRGB(float * r, float * g, float * b, float h, float s, float v);

/* ---------- globals */

/* ---------- public code */

#endif // __HKCOLOR_H__

