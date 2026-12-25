#pragma once
#ifndef __PERLIN_H__
#define __PERLIN_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_perlin_state
{
    short random_offset_total_ticks;
    short random_offset_ticks;
    real_point3d random_offset;
    real_point3d previous_random_offset;
};

struct s_compressed_perlin_state
{
    unsigned char random_offset_total_ticks;
    unsigned char random_offset_ticks;
    unsigned long random_offset;
    unsigned long previous_random_offset;
};

/* ---------- prototypes */

extern long int_max(short a, int b);
extern long int_min(long a, int b);

template<typename t_type>
t_type int_max(t_type const & a, t_type const & b)
{
    return a > b ? a : b;
}

extern void perlin_state_reset(s_perlin_state * perlin);
extern void perlin_state_update(s_perlin_state * perlin, long delta_ticks, float offset_scale, float offset_period_min, float offset_period_max, bool ground_based, real_point3d * offset_ref);
extern void perlin_state_compress(s_perlin_state const * perlin, float scale, s_compressed_perlin_state * out_compressed_perlin);
extern void perlin_state_decompress(s_compressed_perlin_state const * compressed_perlin, float scale, s_perlin_state * out_perlin);

/* ---------- globals */

/* ---------- public code */

#endif // __PERLIN_H__
