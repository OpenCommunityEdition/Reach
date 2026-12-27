#pragma once
#ifndef __SKY_ATM_DEFINITIONS_H__
#define __SKY_ATM_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

#define SKY_ATM_PARAMETERS_TAG 'skya'

enum e_atmosphere_setting_flags
{
    _atmosphere_setting_override_sky_fog_bit = 0,
    _atmosphere_setting_override_ground_fog_bit,
    _atmosphere_setting_fog_light_enabled_bit,

    k_number_of_atmosphere_setting_flags
};

/* ---------- definitions */

struct s_old_solo_fog_parameters
{
    real base_height;
    real height;
    real thickness;
    real max_density;
    real_linear_rgb_color color;
    real color_intensity;

    s_old_solo_fog_parameters(void);

    void clear(void);
    real get_actual_fog_thickness(void) const;
    bool is_fog_visible(void) const;
    void additive_blend(s_old_solo_fog_parameters const * rhs, real weight);
    void unify(real total_weight);
    void pack_constants(vector4d * constants) const;
    void validate_parameters(void);
};

struct s_old_fog_light_parameters
{
    real pitch;
    real yaw;
    real angular_extent;
    real_linear_rgb_color color;
    real intensity;
    vector3d direction;

    s_old_fog_light_parameters(void);

    void clear(void);
    void additive_blend(s_old_fog_light_parameters const * rhs, real weight);
    void unify(real total_weight);
    void validate_parameters(void);
    void precompute_runtime_data(void);
    void pack_constants(vector4d * constants) const;
};

struct s_old_patchy_fog_parameters
{
    real thickness;
    real height;
    real density;
    vector3d wind_direction;
    real wind_speed;

    void clear(void);
    void additive_blend(s_old_patchy_fog_parameters const * rhs, real weight);
    void unify(real total_weight);
};

class c_atmosphere_setting
{
public:
    c_atmosphere_setting(void);

    void validate_parameters(void);
    void precompute_runtime_data(void);

    long name;
    unsigned short flags;
    short pad_06;
    real distance_bias;
    real sun_intensity;
    s_old_solo_fog_parameters sky_fog;
    s_old_solo_fog_parameters ground_fog;
    s_old_fog_light_parameters fog_light;
    s_old_patchy_fog_parameters patchy_fog;
    unsigned char unknown_94[0xA4 - 0x94];
    real runtime_sky_fog_weight;
    real runtime_ground_fog_weight;
};

class c_sky_atm_parameters
{
public:
    static bool postprocess(long tag_index, bool for_editor);

    unsigned char unknown_00[0x10];
    real texture_repeat_rate;
    real distance_between_sheets;
    real depth_fade_factor;
    real cluster_search_radius;
    real falloff_start_distance;
    real distance_falloff;
    long unknown_28;
    s_tag_block atmosphere_settings;
    s_tag_block underwater_settings;
};

/* ---------- prototypes */

extern vector3d * scale_and_add_vector3d(vector3d const * v, real scale, vector3d const * a, vector3d * result);
extern void check_parameter(real * value, real minimum_value, real maximum_value);

/* ---------- globals */

/* ---------- public code */

#endif // __SKY_ATM_DEFINITIONS_H__

