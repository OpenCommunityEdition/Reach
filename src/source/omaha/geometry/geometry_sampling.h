#pragma once
#ifndef __GEOMETRY_SAMPLING_H__
#define __GEOMETRY_SAMPLING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_geometry_sample
{
    unsigned char data[0xD4];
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

