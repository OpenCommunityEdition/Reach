#pragma once
#ifndef __LIGHTING_INTERFACE_H__
#define __LIGHTING_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

enum e_pass;

/* ---------- definitions */

struct render_lighting;
struct s_lightmap_sample;
union vector3d;
union vector4d;

class c_lighting_interface
{
public:
    static void clear_cached_states(void);
    static void clear_cache_per_frame(void);
    static bool set_imposter_capturing_light(
        vector3d const * key_light_direction,
        vector3d const * fill_light_direction,
        float key_light_intensity,
        float fill_light_intensity,
        vector4d const * ambient_color);
    static void set_lightmap_sample_constants(s_lightmap_sample const * sample, float scale, bool flag);
    static bool setup_object_lighting_for_pass(render_lighting const * lighting, float alpha, e_pass pass);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHTING_INTERFACE_H__

