#pragma once
#ifndef __ANIMATION_H__
#define __ANIMATION_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_animation_name_string_ids
{
    _string_id_idle = 0xC,
    _string_id_first_person = 0x100,
};

enum e_animation_types
{
    _animation_type_base = 0,
    _animation_type_overlay,
    _animation_type_replacement,
    _animation_type_world_relative,
    k_animation_type_count,
};

enum e_animation_compression_settings
{
    _animation_compression_medium = 0,
    _animation_compression_rough,
    _animation_compression_uncompressed,
    _animation_compression_old_codec,
    k_animation_compression_setting_count,
};

enum e_animation_frame_event_types
{
    _animation_frame_event_none = 0,
    _animation_frame_event_primary_keyframe,
    _animation_frame_event_secondary_keyframe,
    _animation_frame_event_tertiary_keyframe,
    _animation_frame_event_left_foot,
    _animation_frame_event_right_foot,
    _animation_frame_event_allow_interruption,
    _animation_frame_event_do_not_allow_interruption,
    _animation_frame_event_both_feet_shuffle,
    _animation_frame_event_body_impact,
    _animation_frame_event_left_foot_lock,
    _animation_frame_event_left_foot_unlock,
    _animation_frame_event_right_foot_lock,
    _animation_frame_event_right_foot_unlock,
    _animation_frame_event_blend_range_marker,
    _animation_frame_event_stride_expansion,
    _animation_frame_event_stride_contraction,
    _animation_frame_event_ragdoll_keyframe,
    _animation_frame_event_drop_weapon_keyframe,
    _animation_frame_event_match_a,
    _animation_frame_event_match_b,
    _animation_frame_event_match_c,
    _animation_frame_event_match_d,
    k_animation_frame_event_type_count,
};

enum e_animation_user_flags
{
    _disable_interpolation_in = 0,
    _disable_interpolation_out,
    _disable_mode_ik,
    _disable_weapon_ik,
    _disable_weapon_aiming_screen,
    _disable_look_aiming_screen,
    _disable_transition_adjustments,
    k_animation_user_flag_count = 15,
};

enum e_animation_production_flags
{
    k_animation_production_flag_count = 3,
};

enum e_animation_internal_flags
{
    k_animation_internal_flag_count = 10,
};

/* ---------- definitions */

typedef c_enum<e_animation_types, char, _animation_type_base, k_animation_type_count> c_animation_type;
typedef c_enum<e_animation_frame_info_types, char, _animation_frame_info_type_none, k_animation_frame_info_type_count> c_animation_frame_info_type;
typedef c_enum<e_animation_compression_settings, char, _animation_compression_medium, k_animation_compression_setting_count> c_animation_compression_setting;
typedef c_enum<e_animation_frame_event_types, short, _animation_frame_event_none, k_animation_frame_event_type_count> c_animation_frame_event_type;
typedef c_flags_no_init<e_animation_user_flags, unsigned short, k_animation_user_flag_count> c_animation_user_flags;
typedef c_flags_no_init<e_animation_production_flags, unsigned short, k_animation_production_flag_count> c_animation_production_flags;
typedef c_flags_no_init<e_animation_internal_flags, unsigned short, k_animation_internal_flag_count> c_animation_internal_flags;

struct s_frame_event
{
    c_animation_frame_event_type type; // 0x0
    short frame_index; // 0x2
};

struct s_sound_event
{
    short sound_index; // 0x0
    short frame_index; // 0x2
    long marker_name; // 0x4
};

struct s_effect_event
{
    short effect_index; // 0x0
    short frame_index; // 0x2
    long marker_name; // 0x4
    long damage_effect_reporting_type; // 0x8
};

struct s_dialogue_event
{
    short dialogue_type; // 0x0
    short frame_index; // 0x2
};

struct s_animation_object_function
{
    long name; // 0x0
    long function_type; // 0x4
    short start_frame; // 0x8
    short frame_count; // 0xA
    c_function_definition function; // 0xC
};

struct s_shared_animation_reference
{
    s_tag_reference graph_reference; // 0x0
    short animation_index; // 0x10
};

class c_shared_model_animation
{
public:
    void clear(void);

    unsigned char m_node_count; // 0x0
    short m_frame_count; // 0x2
    c_animation_type m_animation_type; // 0x4
    c_animation_frame_info_type m_frame_info_type; // 0x5
    c_animation_compression_setting m_desired_compression; // 0x6
    c_animation_compression_setting m_current_compression; // 0x7
    short m_blend_screen_index; // 0x8
    c_animation_internal_flags m_internal_flags; // 0xA
    long m_node_list_checksum; // 0xC
    long m_production_checksum; // 0x10
    long m_previous_variant_sibling; // 0x14
    long m_next_variant_sibling; // 0x18
    short m_compressor_version; // 0x1C
    short m_importer_version; // 0x1E
    short m_resource_group; // 0x20
    short m_resource_group_member; // 0x22
    vector3d m_heading; // 0x24
    real m_heading_angle; // 0x30
    real m_total_angular_offset; // 0x34
    s_tag_block m_frame_events; // 0x38
    s_tag_block m_sound_events; // 0x44
    s_tag_block m_effect_events; // 0x50
    s_tag_block m_dialogue_events; // 0x5C
    s_tag_block m_script_events; // 0x68
    s_tag_block m_object_space_parent_nodes; // 0x74
    s_tag_block m_foot_tracking; // 0x80
    s_tag_block m_object_space_offset_nodes; // 0x8C
    s_tag_block m_forward_inverse_kinematic_anchors; // 0x98
    s_tag_block m_object_functions; // 0xA4
    s_tag_block m_velocity_boundaries; // 0xB0
    s_tag_block m_fik_anchor_nodes; // 0xBC
    s_tag_block m_animation_data; // 0xC8
};

class c_model_animation
{
public:
    void clear(void);
    void reset_to_default_compression_settings(void);
    c_animation_compression_setting get_default_compression_settings(void) const;
    bool create_shared_animation(void);
    c_shared_model_animation * get_writable_shared_animation(void);
    void clear_shared_animation(void);
    void remove_shared_animation(void);
    void clear_shared_animation_reference(void);
    void set_shared_animation_reference(long graph_index, long animation_index);
    bool is_shared(void) const;
    long get_name(void) const;
    char const * get_name_string(void) const;
    c_animation_user_flags const get_user_flags(void) const;
    c_animation_type get_animation_type(void) const;
    c_animation_frame_info_type get_frame_info_type(void) const;
    char get_blend_screen_index(void) const;
    short get_frame_count(void) const;
    short get_loop_frame_index(void) const;
    unsigned char get_node_count(void) const;
    c_animation_compression_setting get_current_compression_setting(void) const;
    real get_total_angular_offset(void) const;
    void set_desired_compression_setting(c_animation_compression_setting compression_setting);
    real get_frame_position_from_blend_marker_and_fraction(long marker_index, real fraction) const;
    real get_blend_range_frame_count(real frame_position, real * out_range_start, real * out_range_end, long * out_marker_count) const;
    bool get_blend_range_marker_and_playback_fraction(real frame_position, long * elapsed_marker_count, real * elapsed_playback_fraction) const;
    s_tag_block const & get_frame_events(void) const;
    s_tag_block const & get_sound_events(void) const;
    s_tag_block const & get_effect_events(void) const;
    s_tag_block const & get_dialogue_events(void) const;
    s_tag_block const & get_object_functions(void) const;
    s_tag_block const & get_object_space_nodes(void) const;
    long get_total_keyframe_events(void) const;
    s_frame_event const * get_keyframe_event(long index) const;
    long get_total_sound_events(void) const;
    s_sound_event const * get_sound_event(long index) const;
    long get_total_effect_events(void) const;
    s_effect_event const * get_effect_event(long index) const;
    long get_total_dialogue_events(void) const;
    s_dialogue_event const * get_dialogue_event(long index) const;
    short find_first_key_of_type(c_animation_frame_event_type type) const;
    short find_next_key_of_type(c_animation_frame_event_type type, short frame_index, bool wrap) const;
    short find_most_recent_key_of_type(c_animation_frame_event_type type, real playback_ratio, bool wrap, real * out_frame_delta) const;
    short find_first_sound_event(long * out_sound_index) const;
    short find_first_match_key(c_animation_frame_event_type * out_type) const;
    real get_last_frame_index(void) const;
    real get_frame_position_from_playback_ratio(real playback_ratio) const;
    real get_playback_ratio_from_frame_position(real frame_position) const;
    real get_authored_duration(void) const;
    real get_average_angular_rate(void) const;

private:
    long m_name; // 0x0
    real m_weight; // 0x4
    short m_loop_frame_index; // 0x8
    c_animation_user_flags m_user_flags; // 0xA
    real m_override_blend_in_time; // 0xC
    real m_override_blend_out_time; // 0x10
    short m_parent_animation; // 0x14
    short m_next_animation; // 0x16
    c_animation_production_flags m_production_flags; // 0x18
    char m_composite_index; // 0x1A
    s_shared_animation_reference m_shared_animation_reference; // 0x1C
    s_tag_block m_shared_model_animation; // 0x30
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_H__

