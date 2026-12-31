#pragma once
#ifndef __SHIELD_IMPACT_DEFINITIONS_H__
#define __SHIELD_IMPACT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SHIELD_IMPACT_TAG = 'shit',
};

/* ---------- definitions */

struct s_shield_function
{
    long input_name;
    long range_name;
    c_function_definition function;
};

struct s_shield_parameters
{
    unsigned short flags;
    unsigned short version;
    float recent_damage_intensity;
    float current_damage_intensity;
    float depth_fade_range;
    float edge_outer_fade_radius;
    float edge_center_radius;
    float edge_inner_fade_radius;
    s_shield_function edge_glow_color;
    s_shield_function edge_glow_intensity;
    float plasma_depth_fade_range;
    s_tag_reference plasma_noise_texture_0;
    s_tag_reference plasma_noise_texture_1;
    float tiling_scale;
    float scroll_speed;
    float edge_sharpness;
    float center_sharpness;
    float plasma_outer_fade_radius;
    float plasma_center_radius;
    float plasma_inner_fade_radius;
    s_shield_function plasma_center_color;
    s_shield_function plasma_center_intensity;
    s_shield_function plasma_edge_color;
    s_shield_function plasma_edge_intensity;
    s_tag_reference oscillation_texture_0;
    s_tag_reference oscillation_texture_1;
    float oscillation_tiling_scale;
    float oscillation_scroll_speed;
    s_shield_function extrusion_amount;
    s_shield_function oscillation_amplitude;
    float hit_time;
    s_shield_function hit_color;
    s_shield_function hit_radius;
    real_vector4d edge_scales;
    real_vector4d edge_offsets;
    real_vector4d plasma_scales;
    real_vector4d depth_fade_params;

    static s_shield_parameters const * get(long index);
    static bool on_new(void * data);
    static bool postprocess(long tag_index, void * data, bool for_editor);
};

/* ---------- prototypes */

void init_color_function(s_shield_function * shield_function, unsigned long color);
void init_scalar_function(s_shield_function * shield_function, float clamp_min, float clamp_max);

/* ---------- globals */

/* ---------- public code */

#endif // __SHIELD_IMPACT_DEFINITIONS_H__

