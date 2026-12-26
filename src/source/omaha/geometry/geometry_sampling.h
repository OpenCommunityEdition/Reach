#pragma once
#ifndef __GEOMETRY_SAMPLING_H__
#define __GEOMETRY_SAMPLING_H__

/* ---------- headers */

#include "omaha\render\lightmap_sample.h"

/* ---------- constants */

/* ---------- definitions */

struct s_geometry_sample
{
    union
    {
    unsigned char data[0xD4];
        struct
        {
            unsigned char unknown_00[0x0C];
            s_lightmap_sample lightmap_sample;
        };
    };
};

class c_geometry_sampler
{
public:
    static s_geometry_sample m_default_lightprobe_sample;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_SAMPLING_H__

