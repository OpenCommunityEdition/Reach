#ifndef __WEATHER_CONTROL_H__
#define __WEATHER_CONTROL_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rain_definition;

struct s_weather_globals
{
    static s_weather_globals const * get(void);
    static bool postprocess(long tag_index, bool verify);
};

struct s_rain_effect_parameters
{
    long screen_effect;
    long screen_effect2;
    real screen_effect_weight;
    real screen_effect_weight2;
};

struct s_rain_parameters
{
    bool normalized;
    real weight;
    real total_weight;
    long particle_system_index;
    s_rain_effect_parameters effects;
    long splash_effect_index;
    long screen_effect_enabled;
    bool occlusion_enabled;
    long sheet_shader_index;
    long ripple_texture_index;
    real occlusion_intensity;
    vector3d wind_velocity;
    real drop_size;
    real drop_speed;
    real drop_density;
    real drop_length;
    real drop_width;
    real_rgb_color drop_color;
    real sheet_speed;
    real sheet_density;
    real sheet_opacity;
    real sheet_depth;
    real sheet_fade_distance;
    real sheet_width;
    real sheet_length;
    real_rgb_color sheet_color;
    real splash_density;
    real splash_lifetime;
    real splash_size;
    real splash_speed;
    real splash_scale;
    unsigned char m_pad[0x24];
    long light_volume_shader_index;
    real light_volume_intensity;
    real light_volume_depth;
    real light_volume_fade_distance;
    real light_volume_scroll_speed;
    real light_volume_tiling;
    real light_volume_brightness;
    real light_volume_falloff;
    real light_volume_opacity;
    long ripple_count;
    long ambient_sound_index;
    real ripple_intensity;
    real ripple_size;
    real ripple_speed;
    real ripple_density;
    real ripple_lifetime;
    unsigned char m_pad2[0x4];
    real wetness_intensity;
    real wetness_speed;
    real wetness_sharpness;
    real wetness_darkness;
    real wetness_reflectivity;
    real wetness_puddle_coverage;
    real maximum_weight;
    real accumulated_weight;

    void reset(void);
    void accum(s_rain_definition const * definition, real weight);
    void normalize(void);
};

struct s_rain_parameters_deterministic
{
    real weight;
    real total_weight;
    real wetness_speed;
    real wetness_sharpness;
    real maximum_weight;
    real accumulated_weight;

    void reset(void);
    void accum(s_rain_definition const * definition, real weight);
    void normalize(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WEATHER_CONTROL_H__
