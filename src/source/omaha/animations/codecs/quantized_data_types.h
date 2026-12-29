#ifndef __QUANTIZED_DATA_TYPES_H__
#define __QUANTIZED_DATA_TYPES_H__
#pragma once

/* ---------- headers */

#include <string.h>
#include <vectorintrinsics.h>
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_quantized_quaternion_8byte
{
public:
    void decompress(real32_quaternion * real_data) const;

    short i;
    short j;
    short k;
    short w;
};

#pragma pack(push, 1)

class c_quantized_orientation
{
public:
    void decompress(real_orientation * real_data) const;

    c_quantized_quaternion_8byte rotation;
    real_point3d translation;
    float scale;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_quantized_quaternion_8byte::decompress(real32_quaternion * real_data) const
{
    __vector4 v = __lvx(this, 0);
    __vector4 v2 = __lvx(this, 4);
    __stvx(__vspltw(__vperm(v, v2, __lvsl(this, 0)), 0), real_data, 0);
}

inline void c_quantized_orientation::decompress(real_orientation * real_data) const
{
    rotation.decompress(&real_data->rotation);
    real_data->translation = translation;
    real_data->scale = scale;
}

#pragma pack(pop)

#endif // __QUANTIZED_DATA_TYPES_H__

