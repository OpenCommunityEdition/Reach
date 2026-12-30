#pragma once
#ifndef __RASTERIZER_SAMPLERS_H__
#define __RASTERIZER_SAMPLERS_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

enum e_sampler_address_mode
{

    _sampler_address_wrap = 0,
    _sampler_address_clamp = 1,
    _sampler_address_border = 3,
};

enum e_sampler_filter_mode
{
    _sampler_filter_point = 1,
    _sampler_filter_bilinear = 2,
    _sampler_filter_trilinear = 0,
};

/* ---------- definitions */

class c_rasterizer_samplers
{
public:
    static void set_sampler_address_mode(long sampler_index, e_sampler_address_mode mode);
    static void set_sampler_address_mode(long sampler_index, e_sampler_address_mode address_u, e_sampler_address_mode address_v, e_sampler_address_mode address_w);
    static void set_sampler_filter_mode(long sampler_index, e_sampler_filter_mode mode);
    static void set_sampler_texture(long sampler_index, c_rasterizer_texture_ref texture);
    static void clear_sampler_textures(unsigned long mask);
    static void set_sampler_texture_direct(long sampler_index, struct D3DTexture * texture);
    static void force_clear_sampler_textures(unsigned long mask);
    static void set_vertex_sampler_address_mode(long sampler_index, e_sampler_address_mode mode);
    static void set_vertex_sampler_filter_mode(long sampler_index, e_sampler_filter_mode mode);
    static void set_vertex_sampler_texture(long sampler_index, c_rasterizer_texture_ref texture);

    static int g_alpha_test_reference;
    static long x_last_sampler_textures[26];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SAMPLERS_H__

