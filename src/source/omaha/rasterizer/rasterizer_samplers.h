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
    _sampler_address_mirror = 2,
    _sampler_address_border = 3,
    _sampler_address_mirror_once = 4,
    _sampler_address_mirror_once_border = 5,
};

enum e_sampler_filter_mode
{
    _sampler_filter_point = 1,
    _sampler_filter_bilinear = 2,
    _sampler_filter_trilinear = 0,
    _sampler_filter_anisotropic_2x = 3,
    _sampler_filter_anisotropic_4x,
    _sampler_filter_anisotropic_8x,
    _sampler_filter_anisotropic_16x,
    _sampler_filter_bilinear_point_z,
    _sampler_filter_trilinear_linear_z,
    _sampler_filter_anisotropic_linear_z,
};

enum e_sampler_mip_bias_mode;
struct D3DDevice;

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

    static void set_sampler_address_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_address_mode address_u, e_sampler_address_mode address_v, e_sampler_address_mode address_w);
    static void set_sampler_filter_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_filter_mode mode);
    static void set_sampler_mip_bias_mode(long sampler_index, e_sampler_mip_bias_mode mode);
    static void set_sampler_mip_bias_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_mip_bias_mode mode);
    static void set_sampler_texture_custom_device_no_cache(D3DDevice * device, long sampler_index, c_rasterizer_texture_ref texture);
    static void clear_sampler_texture_cache(long sampler_index);
    static void set_vertex_sampler_d3d_texture(long sampler_index, D3DTexture * texture);
    static void set_sampler_aniso_filter_custom_device_no_cache(D3DDevice * device, long sampler_index, long level);
    static long get_forced_aniso_filter(void);

    static int g_render_force_anisotropic_mode;
    static int g_render_force_anisotropic_level;
    static int g_render_force_min_mipmap_level;
    static int g_render_force_max_mipmap_level;
    static float g_render_force_mipmap_lodbias;
    static int g_alpha_test_reference;
    static long x_last_sampler_textures[26];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SAMPLERS_H__

