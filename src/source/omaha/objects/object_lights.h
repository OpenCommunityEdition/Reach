#pragma once
#ifndef __OBJECT_LIGHTS_H__
#define __OBJECT_LIGHTS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    _distant_lighting_raycast_sideways_bit = 0,
    _distant_lighting_block_on_textures_bit,
    _distant_lighting_use_input_vector,
    _distant_lighting_flag_3_bit,
    NUMBER_OF_STATIC_LIGHTING_FLAGS,
};

enum
{
    _distant_lighting_result_success = 0,
    _distant_lighting_result_failure,
    _distant_lighting_result_hit_but_failure,
    k_distant_lighting_result_count,
};

enum e_object_lighting_source
{
    _object_lighting_source_none = 0,
    _object_lighting_source_raycast_1,
    _object_lighting_source_raycast_2,
    _object_lighting_source_raycast_3,
    _object_lighting_source_airprobe_1,
    _object_lighting_source_airprobe_2,
    _object_lighting_source_scenery_probe,
    _object_lighting_source_device_probe,
    _object_lighting_source_sky_bsp,
    _object_lighting_source_sky_default,
    _object_lighting_source_failed,
    k_object_lighting_source_count,
};

/* ---------- definitions */

union real_point3d;
union vector3d;
struct s_geometry_sample;

struct s_object_lighting_source_info
{
    s_object_lighting_source_info(void);

    long m_source;
    char m_debug_string[256];
};

/* ---------- prototypes */

extern bool lights_prepare_for_object_static_new(
    long object_index,
    bool does_not_have_valid_sample,
    s_geometry_sample * lighting_sample,
    bool has_valid_lighting_before,
    long * out_frame_index);
extern long lights_distant_lighting_at_point_new(
    long flags,
    long object_index,
    long ignore_object_index,
    bool need_valid_sample,
    real_point3d const * position,
    s_geometry_sample * out_sample,
    vector3d const * override_direction,
    bool is_flying,
    bool unknown_flag,
    float * out_closest_distance);
extern long lights_airprobe_lighting_at_point_new(
    long flags,
    long object_index,
    real_point3d const * position,
    s_geometry_sample * lighting_sample,
    float maximum_distance);
extern long lights_sky_lighting_at_point_new(
    real_point3d const * position,
    s_geometry_sample * lighting_sample,
    s_object_lighting_source_info * source_info);

/* ---------- globals */

extern bool object_light_interpolate;

/* ---------- public code */

#endif // __OBJECT_LIGHTS_H__

