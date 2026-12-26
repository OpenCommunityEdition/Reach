#pragma once
#ifndef __WEATHER_DEFINITION_H__
#define __WEATHER_DEFINITION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_rain_definition_flags
{
    _rain_definition_screen_effect_enabled_bit = 0,
    _rain_definition_occlusion_enabled_bit = 1,

    k_rain_definition_flags_count
};

/* ---------- definitions */

struct s_rain_definition
{
    long version;
    real weight;
    s_tag_reference particle_system;
    s_tag_reference screen_effect;
    s_tag_reference splash_effect;
    unsigned long flags;
    s_tag_reference sheet_shader;
    s_tag_reference ripple_texture;
    real occlusion_intensity;
    vector3d wind_velocity;
    real drop_size;
    real drop_speed;
    real drop_density;
    real drop_length;
    real drop_width;
    real_rgb_color drop_color;
    real drop_color_intensity;
    real sheet_speed;
    real sheet_density;
    real sheet_opacity;
    real sheet_depth;
    real sheet_fade_distance;
    real sheet_width;
    real sheet_length;
    real_rgb_color sheet_color;
    real sheet_color_intensity;
    real splash_density;
    real splash_size;
    real splash_lifetime;
    real splash_speed;
    real splash_scale;
    s_tag_reference light_volume_shader;
    real light_volume_intensity;
    real light_volume_depth;
    real light_volume_fade_distance;
    real light_volume_scroll_speed;
    real light_volume_tiling;
    real light_volume_brightness;
    real light_volume_falloff;
    real light_volume_opacity;
    long ripple_count;
    s_tag_reference ambient_sound;
    real ripple_intensity;
    real ripple_size;
    real ripple_speed;
    real ripple_density;
    real ripple_lifetime;
    real wetness_intensity;
    real wetness_speed;
    real wetness_sharpness;
    real wetness_darkness;
    real wetness_reflectivity;
    real wetness_puddle_coverage;

    static bool on_new(void * element);
    static bool postprocess(long tag_index, void * element, bool verify);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WEATHER_DEFINITION_H__
