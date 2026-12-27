#pragma once
#ifndef __RASTERIZER_SURFACE_TILING_H__
#define __RASTERIZER_SURFACE_TILING_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"

/* ---------- constants */

/* ---------- definitions */

class c_surface_tiling
{
public:
    static void force_4x_msaa_enable(bool enable)
    {
        g_tiling_force_4x_msaa = enable;
    }

    static void update_tiling_configuration(void);

    static bool g_tiling_force_4x_msaa;

    static bool get_is_tiling_bracket_active(void);
    static void refresh_tiling_render_targets(void);
    static bool g_use_alpha_to_coverage;

    enum e_configuration
    {
        _configuration_0 = 0,
        _configuration_1,
        _configuration_2,
        _configuration_3,
        _configuration_4,
        _configuration_5,
        k_configuration_count,
    };

    struct s_settings
    {
        long screen_width;
        long screen_height;
        long tile_width;
        long tile_height;
        long rect_count;
        long msaa_level;
        int32_point4d rects[8];
    };

    static s_settings const * get_settings(e_screen_resolution resolution, e_configuration configuration);
    static bool get_is_tiling_enabled(void);
    static long get_tiling_rect_count(void);
    static int32_point4d const * get_tiling_rects(void);
    static s_settings const * get_current_settings(void);
    static void begin_tiling(void);
    static void end_tiling(void);

    static e_configuration g_configuration;
    static bool g_tiling_force_tiling;
    static e_configuration g_configuration_threadsafe;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SURFACE_TILING_H__

