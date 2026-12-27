#pragma once
#ifndef __ATMOSPHERE_DEFINITION_H__
#define __ATMOSPHERE_DEFINITION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_atmosphere_definition_flags
{
    _atmosphere_sky_fog_bit,
    _atmosphere_ground_fog_bit,
    _atmosphere_fog_light_bit,
    _atmosphere_patchy_fog_bit,
    _atmosphere_override_sun_intensity_bit
};

/* ---------- definitions */

struct s_solo_fog_parameters
{
    real base_height;
    real height;
    real thickness;
    real max_density;
    union
    {
    real_point3d color;
        real_rgb_color rgb;
    };
    real color_intensity;

    void postprocess(void);
    void accum(s_solo_fog_parameters const * parameters, real weight);
    void normalize(real inverse_thickness, real inverse_weight);
    real get_actual_fog_thickness(void) const;
};

struct s_fog_light_parameters
{
    vector3d direction;
    union
    {
    real_point3d color;
        real_rgb_color rgb;
    };
    real intensity;
    real_point3d falloff;

    void postprocess(void);
    void accum(s_fog_light_parameters const * parameters, real weight);
    void normalize(real inverse_intensity, real inverse_weight);
};

struct s_patchy_fog_parameters
{
    real thickness;
    union
    {
    unsigned char pad_04[0x38 - 0x04];

        struct
        {
            real_rgb_color color_lower;
            real_rgb_color color_upper;
            real color_intensity;
            real height;
            real density;
            vector3d wind_direction;
            real wind_speed;
        };
    };

    void postprocess(void);
    void accum(s_patchy_fog_parameters const * parameters, real weight);
    void normalize(real inverse_thickness, real inverse_weight);
};

struct s_atmosphere_definition
{
    union
    {
    unsigned long flags;
        struct
        {
            unsigned short fog_flags;
            unsigned char version;
        };
    };
    real distance_bias;
    real sun_intensity;
    s_solo_fog_parameters sky_fog;
    s_solo_fog_parameters ground_fog;
    s_fog_light_parameters fog_light;
    s_patchy_fog_parameters patchy_fog;
    s_tag_reference patchy_fog_texture;

    static bool on_new(void * data);
    static bool postprocess(long tag_index, void * data, bool for_editor);

    static s_atmosphere_definition const * get(long tag_index);
    static s_atmosphere_definition * get_modifiable(long tag_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_atmosphere_definition const * s_atmosphere_definition::get(long tag_index)
{
    return static_cast<s_atmosphere_definition const *>(tag_get('fogg', tag_index));
}

inline s_atmosphere_definition * s_atmosphere_definition::get_modifiable(long tag_index)
{
    return static_cast<s_atmosphere_definition *>(tag_get('fogg', tag_index));
}

#endif // __ATMOSPHERE_DEFINITION_H__
