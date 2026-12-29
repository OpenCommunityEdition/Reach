#pragma once
#ifndef __RASTERIZER_STREAM_CONSTANT_H__
#define __RASTERIZER_STREAM_CONSTANT_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#include <xtl.h>

class c_rasterizer_stream_constant
{
public:
    void set_d3d_stream(
        void * buffer,
        unsigned long size,
        GPUSURFACESWAP swap,
        GPUSURFACENUMBER number,
        GPUCOLORFORMAT format,
        GPUENDIAN128 endian);
    vector4d m_data;
};

#endif // __RASTERIZER_STREAM_CONSTANT_H__

