#pragma once
#ifndef __SCREEN_POSTPROCESS_XENON_H__
#define __SCREEN_POSTPROCESS_XENON_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

/* ---------- definitions */

union real_rectangle2d;
struct D3DSurface;
class c_rasterizer_texture_ref;

class c_screen_postprocess
{
public:
    struct s_settings
    {
        unsigned char m_data[0x38];
    };

    static void accept_edited_settings(void);
    static s_settings x_editable_settings;
    static void setup_rasterizer_for_postprocess(bool use_z_buffer);
    static void copy(
        long explicit_shader_index,
        e_surface source_surface,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * bounds);
    static void paint(long explicit_shader, e_surface target, long color, real_rectangle2d const * bounds);
    static void blit(
        long explicit_shader_index,
        e_surface source_surface,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * source_bounds,
        real_rectangle2d const * destination_bounds);
    static void blur_surface_explicit(
        float horizontal_blur_size,
        float vertical_blur_size,
        c_rasterizer_texture_ref source_texture,
        D3DSurface * temp_surface_0,
        c_rasterizer_texture_ref temp_texture_0,
        D3DSurface * temp_surface_1,
        c_rasterizer_texture_ref temp_texture_1);

private:
    static s_settings x_settings_internal;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCREEN_POSTPROCESS_XENON_H__

