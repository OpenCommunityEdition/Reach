#pragma once
#ifndef __RASTERIZER_SURFACES_H__
#define __RASTERIZER_SURFACES_H__

/* ---------- headers */

#include <d3d9.h>
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

/* ---------- definitions */

enum e_splitscreen_res
{
    _splitscreen_res_default = 0,
};

enum e_screen_resolution
{
    _screen_resolution_full = 0,
    k_screen_resolution_count,
};

struct D3DTexture;

struct s_surface_description
{
    bool m_is_depth_stencil;
    long m_texture_width;
    long m_texture_height;
    D3DFORMAT m_texture_format;
    bool m_texture_srgb;
    long m_texture_exp_bias;
    long m_surface_width;
    long m_surface_height;
    D3DFORMAT m_surface_format;
    bool m_surface_srgb;
    long m_surface_exp_bias;
    long m_resolve_exp_bias;
    unsigned long m_multisample_type;
    e_surface m_texture_alias_surface;
    long m_texture_alias_byte_offset;
    unsigned long m_base_EDRAM_tile_offset;
    unsigned long m_base_hierarchical_z_EDRAM_tile_offset;
};

class c_render_surface
{
public:
    D3DSurface * get_d3d_surface(void);
    D3DTexture * get_d3d_texture(void);
    s_surface_description const & get_surface_description(void) const;
    void set_debug_state_resolved(void) const;

private:
    D3DSurface * m_d3d_surface;
    D3DTexture * m_d3d_texture;
    c_rasterizer_texture_ref m_texture_ref;
    D3DSurface * m_d3d_resolve_surface;
    D3DTexture * m_d3d_resolve_texture;
    c_rasterizer_texture_ref m_resolve_texture_ref;
    unsigned long m_last_resolve_fence;
    unsigned char m_dirty_flags;
    bool m_must_block_on_present;
    bool m_is_aliased;
    unsigned long m_memory_size;
    void * m_base_address;
    void * m_secondary_base_address;
    long m_resolved_width;
    long m_resolved_height;
    long m_mipmap_count;
    long m_format;
    long m_surface_type;
    long m_flags;
    s_surface_description m_surface_desc;
    long m_global_surface_index;

public:
    unsigned long m_minimum_memory_address;
    unsigned long m_maximum_memory_address;
};

union short_rectangle2d;
union vector4d;

class c_surface_group
{
public:
    c_render_surface * get_specialized_surface(e_surface surface);

private:
    unsigned char m_data[88];
};

class c_render_surfaces_interface
{
public:
    static c_render_surface * get_render_surface(e_surface surface);
    static c_render_surface * get_surface_default(e_surface surface);
    static long initialize_surfaces(void);
    static long release_surfaces(void);
    static bool ready(void);

private:
    static c_surface_group m_surface_groups[];
    static bool m_initialized;
};

union short_rectangle2d;

class c_surface
{
public:
    static e_splitscreen_res get_current_splitscreen_res(void);
    static void set_current_splitscreen_res(e_splitscreen_res res);
    static e_surface get(long target_index);
    static void set_all(e_surface depth_stencil, e_surface color0, e_surface color1, e_surface color2, e_surface color3);
    static long get_surface_width(e_surface surface);
    static void set(long target_index, e_surface surface);
    static long get_surface_height(e_surface surface);
    static long get_surface_format(e_surface surface);
    static void resolve(e_surface surface, long index);
    static void resolve(e_surface surface, long index, short_rectangle2d const * source_rect, long a4, long a5);
    static void resolve(c_rasterizer_texture_ref texture_ref, long index);
    static void resolve(c_rasterizer_texture_ref texture_ref, long index, short_rectangle2d const * source_rect, long a4, long a5);
    static void resolve_and_clear(e_surface surface, long index, vector4d * clear_color);
    static void set_resolve_surface(long index, e_surface surface);
    static void set_possibly_stale_surface_as_texture(long sampler, e_surface surface);
    static void set_depth_stencil(e_surface surface);
    static void set_depth_stencil(D3DSurface * surface);
    static void set(long target_index, D3DSurface * surface, bool tiling_aware);
    static float get_alpha_multiplier(long target_index);
    static e_surface get_surface_accum_LDR(bool hdr);
    static void set_surface_as_texture(long sampler_index, e_surface surface);
    static void set_surface_as_vertex_texture(long sampler_index, e_surface surface);
    static bool surface_valid(e_surface surface);

    static e_screen_resolution g_screen_resolution;
    static e_screen_resolution g_screen_resolution_debug;
    static e_splitscreen_res g_current_splitscreen_res;
    static void debug_save_surface_as_format(e_surface surface, long format, char const * path);
    static void debug_save_surface(e_surface surface, char const * path);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */



#endif // __RASTERIZER_SURFACES_H__
