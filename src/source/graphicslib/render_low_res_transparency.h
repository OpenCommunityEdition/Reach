#pragma once
#ifndef __RENDER_LOW_RES_TRANSPARENCY_H__
#define __RENDER_LOW_RES_TRANSPARENCY_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_states.h"

/* ---------- constants */

/* ---------- definitions */

class c_low_res_transparency
{
public:
    static void initialize(void);
    static bool g_enabled;
    static bool g_edram_overdraw_initialized;

    static void pre_render_finalize_pending_incompatible_renders(e_alpha_blend_mode alpha_blend_mode, bool use_smoke_lighting);
    static bool pre_render_setup(e_alpha_blend_mode alpha_blend_mode, bool use_hi_z, bool use_smoke_lighting, long particle_definition_index, long lightprobe_index);
    static void finalize_pending_renders(void);

private:
    static void setup_smoke_lighting_constants(void);
    static void finalize_render_internal(void);

    static e_alpha_blend_mode g_current_alpha_blend_mode;
    static long g_current_particle_definition_index;
    static long g_current_lightprobe_index;
    static bool g_current_smoke_lighting;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_LOW_RES_TRANSPARENCY_H__

