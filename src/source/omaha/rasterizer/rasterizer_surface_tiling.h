#pragma once
#ifndef __RASTERIZER_SURFACE_TILING_H__
#define __RASTERIZER_SURFACE_TILING_H__

/* ---------- headers */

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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SURFACE_TILING_H__

