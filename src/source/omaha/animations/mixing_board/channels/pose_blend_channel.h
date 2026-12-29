#ifndef __POSE_BLEND_CHANNEL_H__
#define __POSE_BLEND_CHANNEL_H__
#pragma once

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\channel_base.h"
#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\pose_blend_channel.h"

/* ---------- constants */

enum e_pose_overlay_interpolation_types
{
    _pose_overlay_interpolation_across_sphere = 0,
    _pose_overlay_interpolation_through_sphere,
    k_pose_overlay_interpolation_type_count,
};
typedef c_enum_no_init<e_pose_overlay_interpolation_types, char, _pose_overlay_interpolation_across_sphere, k_pose_overlay_interpolation_type_count> c_pose_overlay_interpolation_type;

enum e_pose_blend_channel_flags
{
    _pose_blend_channel_flag_reserved_0 = 0,
    _pose_blend_channel_flag_disable_interpolation,
    _pose_blend_channel_flag_angles_valid,
    _pose_blend_channel_flag_weight_valid,
    _pose_blend_channel_flag_sample_sphere,
    _pose_blend_channel_flag_large_yaw_delta,
    k_pose_blend_channel_flag_count,
};
typedef c_flags_no_init<e_pose_blend_channel_flags, char, k_pose_blend_channel_flag_count> c_pose_blend_channel_flags;

/* ---------- definitions */

struct animation_aiming_screen_bounds;

class c_pose_blend_channel_settings :
    public c_base_channel_settings
{
public:
    euler_angles2d angles;
    float weight;
    float interpolation_rate;
    short blend_screen_index;
    short node_mask_index;
    bool angles_are_valid;
    bool weight_is_valid;
    bool disable_interpolation;
};

class c_pose_blend_channel :
    public c_channel_base
{
public:
    void initialize(void);
    long get_blend_screen_index(void) const;
    c_pose_blend_channel(void);
    ~c_pose_blend_channel(void);
    void reset(void);
    void append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const;
    bool get_object_space_parent_orientation_is_valid(short node_index);
    void get_object_space_parent_orientation(short node_index, real_orientation * out_base_object_space_parent_orientation);
    void apply_node_orientations(long object_index, render_model_definition const * model, float weight, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation const * base_orientations, long output_node_orientations_count, real_orientation * out_node_orientations, void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data);
    bool is_currently_interpolating(void) const;
    void set_euler_angles(euler_angles2d const & angles);
    void set_weight(float weight);
    void set_euler_angles_and_weight(euler_angles2d const & angles, float weight);
    animation_aiming_screen_bounds const * get_aiming_screen_bounds(void) const;
    void get_channel_settings(c_pose_blend_channel_settings * settings) const;
    void set_bounds_override(real_rectangle2d const * bounds);
    bool update(void);
    c_pose_overlay_interpolation_type get_interpolation_type(void) const;

private:
    void internal_compute_aim_target(euler_angles2d const * angles, float weight, vector3d * out_target);
    void internal_set_target_yaw(float yaw);
    void internal_set_target_pitch(float pitch);
    void internal_set_target_weight(float weight);
    bool setup_channel(c_pose_blend_channel_settings const * settings);
    void internal_compute_ultimate_parent_node_index(void);
    bool internal_interpolate_across_sphere(void);
    bool internal_interpolate_through_sphere(void);

    euler_angles2d m_angles;
    euler_angles2d m_target_angles;
    vector3d m_aim_vector;
    vector3d m_target_aim_vector;
    float m_target_weight;
    float m_weight;
    real_rectangle2d m_bounds;
    short m_blend_screen_index;
    short m_node_mask_index;
    float m_interpolation_rate;
    c_pose_overlay_interpolation_type m_interpolation_type;
    c_pose_blend_channel_flags m_flags;
    short m_ultimate_parent_node_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_pose_blend_channel::internal_compute_aim_target(euler_angles2d const * angles, float weight, vector3d * out_target)
{
    assert_tag_debug_untracked_jul_11_2011(218, weight >= 0.f);
    vector3d_from_euler_angles2d(out_target, angles);
    scale_vector3d(out_target, weight, out_target);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __POSE_BLEND_CHANNEL_H__

