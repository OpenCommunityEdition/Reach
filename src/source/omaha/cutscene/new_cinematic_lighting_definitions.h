#pragma once
#ifndef __NEW_CINEMATIC_LIGHTING_DEFINITIONS_H__
#define __NEW_CINEMATIC_LIGHTING_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"


/* ---------- constants */

enum { NEW_CINEMATIC_LIGHTING_TAG = 'nclt' };

/* ---------- definitions */

struct s_cinematic_light_direction
{
    real direction;
    real front_back;

    void get_direction(real_matrix4x3 const * transform, vector3d * forward, vector3d * up) const;
};

struct s_cinematic_vmf_light
{
    rgb_color color;
    float intensity;
    s_cinematic_light_direction direction;
    float normalized_bandwidth;
    rgb_color analytical_color;
    float analytical_intensity;
    s_cinematic_light_direction analytical_direction;
    rgb_color ambient_color;
    float ambient_intensity;
};

struct s_cinematic_dynamic_light
{
    enum
    {
        _debug_this_light_bit = 0,
        _follow_object_bit = 1,
        _position_at_marker_bit = 2
    };

    unsigned long flags;
    s_cinematic_light_direction direction;
    real distance;
    s_tag_reference light;

    long create(real_point3d const * target, real_matrix4x3 const * transform, long object_index, long marker_name);
};

struct s_cinematic_lighting
{
    union
    {
        s_cinematic_vmf_light vmf;
        struct
        {
    rgb_color directional_color;
    real directional_scale;
    s_cinematic_light_direction directional_direction;
    real bandwidth;
    rgb_color analytical_color;
    real analytical_scale;
    s_cinematic_light_direction analytical_direction;
    rgb_color ambient_color;
    real ambient_scale;
        };
    };
    real sampled_vmf_light_weight;
    real sampled_analytical_light_weight;
    real vmf_light_scale;
    real analytical_light_scale;
    s_tag_block dynamic_lights;

    static s_cinematic_lighting const * get(long tag_index);
    static s_cinematic_lighting * get_modifiable(long tag_index);
    s_cinematic_dynamic_light * get_dynamic_light(long light_index) const;
    static bool initialize_on_new(void * element);
    static bool postprocess(long tag_index, bool for_editor);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NEW_CINEMATIC_LIGHTING_DEFINITIONS_H__

