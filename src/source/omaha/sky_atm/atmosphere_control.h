#pragma once
#ifndef __ATMOSPHERE_CONTROL_H__
#define __ATMOSPHERE_CONTROL_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\sky_atm\atmosphere_definition.h"

/* ---------- constants */

enum
{
    k_maximum_atmosphere_weights = 16,
};

enum e_atmosphere_fog_mode
{
    _atmosphere_fog_mode_none = 0,
    _atmosphere_fog_mode_fog,
    _atmosphere_fog_mode_fog_and_lights,

    k_atmosphere_fog_mode_count
};

/* ---------- definitions */

struct s_atmosphere_parameters
{
    real atmosphere_weights[k_maximum_atmosphere_weights];
    bool normalized;
    real total_sky_fog_weight;
    real total_ground_fog_weight;
    real total_fog_light_weight;
    real total_patchy_fog_weight;
    real total_weight;
    real distance_bias;
    real sun_intensity;
    s_solo_fog_parameters sky_fog;
    s_solo_fog_parameters ground_fog;
    s_fog_light_parameters fog_light;
    s_patchy_fog_parameters patchy_fog;

    // runtime constants
    bool fog_enabled;
    bool fog_lights_enabled;
    long fog_mode;
    real_point3d sky_fog_color;
    real sky_fog_thickness;
    real sky_fog_height;
    real sky_fog_base_height;
    real sky_fog_max_density;
    real sky_fog_distance_bias;
    real_point3d ground_fog_color;
    real ground_fog_thickness;
    real ground_fog_height;
    real ground_fog_base_height;
    real ground_fog_max_density;
    real ground_fog_sun_intensity;
    vector3d fog_light_direction;
    real fog_light_angle_scale;
    real_point3d fog_light_color;
    real fog_light_angle_offset;
    real fog_light_falloff_x;
    real fog_light_falloff_y;
    real fog_light_falloff_z;
    real fog_light_unused;
    vector4d screen_fog_LUT_constants[4];

    s_atmosphere_parameters(bool disabled);
    s_atmosphere_parameters(void);

    void reset(void);
    void accum(long atmosphere_index, real weight);
    void normalize(void);
    void precalculate_runtime_constants(real_point3d const * camera_position);
    bool fog_active(void) const;
    bool fog_lights_active(void) const;
    bool sky_fog_active(void) const;
    bool ground_fog_active(void) const;
    bool fog_light_1_active(void) const;
};

/* ---------- prototypes */

extern void calculate_screen_fog_LUT_constants(s_atmosphere_parameters const * parameters, real_point3d const * camera_position, vector4d * constants);

/* ---------- globals */

/* ---------- public code */

#endif // __ATMOSPHERE_CONTROL_H__
