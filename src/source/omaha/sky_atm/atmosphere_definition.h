#pragma once
#ifndef __ATMOSPHERE_DEFINITION_H__
#define __ATMOSPHERE_DEFINITION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_solo_fog_parameters
{
    real base_height;
    real height;
    real thickness;
    real max_density;
    real_point3d color;
    real color_intensity;

    void accum(s_solo_fog_parameters const * parameters, real weight);
    void normalize(real inverse_thickness, real inverse_weight);
    real get_actual_fog_thickness(void) const;
};

struct s_fog_light_parameters
{
    vector3d direction;
    real_point3d color;
    real intensity;
    real_point3d falloff;

    void accum(s_fog_light_parameters const * parameters, real weight);
    void normalize(real inverse_intensity, real inverse_weight);
};

struct s_patchy_fog_parameters
{
    real thickness;
    unsigned char pad_04[0x38 - 0x04];

    void accum(s_patchy_fog_parameters const * parameters, real weight);
    void normalize(real inverse_thickness, real inverse_weight);
};

struct s_atmosphere_definition
{
    unsigned long flags;
    real distance_bias;
    real sun_intensity;
    s_solo_fog_parameters sky_fog;
    s_solo_fog_parameters ground_fog;
    s_fog_light_parameters fog_light;
    s_patchy_fog_parameters patchy_fog;

    static s_atmosphere_definition const * get(long tag_index);
    static s_atmosphere_definition * get_modifiable(long tag_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ATMOSPHERE_DEFINITION_H__
