#pragma once
#ifndef __ANIMATION_GRAPH_H__
#define __ANIMATION_GRAPH_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\animations\animation_id.h"
#include "omaha\math\real_math.h"

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_animation_node_usage
{
    _animation_node_usage_damage_root_gut = 11,
    _animation_node_usage_damage_root_chest,
    _animation_node_usage_damage_root_head,
    _animation_node_usage_damage_root_left_shoulder,
    _animation_node_usage_damage_root_left_arm,
    _animation_node_usage_damage_root_left_leg,
    _animation_node_usage_damage_root_left_foot,
    _animation_node_usage_damage_root_right_shoulder,
    _animation_node_usage_damage_root_right_arm,
    _animation_node_usage_damage_root_right_leg,
    _animation_node_usage_damage_root_right_foot,
};

enum e_animation_function_overlay_flags
{
    _animation_function_overlay_strict_looping_bit = 0,
    k_animation_function_overlay_flag_count
};

/* ---------- definitions */

class c_animation_data;
class c_animation_graph_search_cache;
class c_animation_set;
class c_model_animation;
struct s_animation_graph_node;
struct animation_aiming_screen_bounds;
struct s_animation_inheritance;
enum e_internal_data_type;

struct s_new_animation_blend_screen
{
    long name;
    unsigned long flags;
    float weight;
    float interpolation_rate;
    unsigned char pad_10[2];
    union
    {
    short yaw_source;
        c_enum_no_init<e_animation_blend_screen_variable_source, short, _animation_blend_screen_variable_source_none, k_animation_blend_screen_variable_source_count> blend_yaw_source;
    };
    union
    {
    short pitch_source;
        c_enum_no_init<e_animation_blend_screen_variable_source, short, _animation_blend_screen_variable_source_none, k_animation_blend_screen_variable_source_count> blend_pitch_source;
    };
    union
    {
    short weight_source;
        c_enum_no_init<e_animation_blend_screen_weight_source, short, _animation_blend_screen_weight_source_none, k_animation_blend_screen_weight_source_count> blend_weight_source;
    };
    long yaw_source_object_function;
    long pitch_source_object_function;
    long weight_source_object_function;
    short weight_function;
    unsigned char pad_26[2];
    c_animation_id animation;
};

struct s_new_animation_function_overlay
{
    long name;
    c_flags_no_init<e_animation_function_overlay_flags, unsigned long, k_animation_function_overlay_flag_count> flags;
    long frame_ratio_object_function;
    long playback_speed_object_function;
    long blend_weight_object_function;
    c_animation_id animation;
};

struct s_additional_node_data
{
    long node_name;
    real_orientation default_orientation;
    real_point3d minimum_bounds;
    real_point3d maximum_bounds;
};

class c_weapon_type
{
public:
    c_animation_set const * find_set(long set_name) const;
};

class c_weapon_class
{
public:
    c_weapon_type const * find_type(long type_name) const;
};

class c_animation_mode
{
public:
    c_weapon_class const * find_class(long class_name) const;
};
class suspension_animation_iterator;

class c_model_animation_graph
{
public:
    static c_model_animation_graph * get_writable(long graph_index);
    c_model_animation * get_local_writable_animation(long animation_index);
    long find_node_by_usage(e_animation_node_usage usage) const;
    short get_node_count(void) const;
    s_animation_graph_node * get_node(long node_index) const;
    s_additional_node_data const * get_additional_node_data(long node_index) const;
    bool get_animation_data(c_animation_id animation_id, c_animation_data * animation_data) const;
    c_model_animation const * get_animation(c_animation_id animation_id) const;
    bool animation_contains_data(c_animation_id animation_id, e_internal_data_type data_type) const;
    s_animation_inheritance const * get_node_remap_data_for_animation(long graph_index, c_animation_id animation_id) const;
    bool uses_data_driven_mixing_board(void) const;
    animation_aiming_screen_bounds const * get_blend_screen_bounds(c_animation_id animation_id) const;
    s_animation_inheritance const * get_node_remap_data_for_graph(long graph_index) const;
    s_tag_block const & get_node_masks(void) const
    {
        return *reinterpret_cast<s_tag_block const *>(definitions.pad_00 + 0x24);
    }
    bool get_local_animation_data(c_model_animation const * animation, c_animation_data * animation_data) const;
    c_animation_mode const * find_mode(long mode_name, c_animation_graph_search_cache * search_cache) const;
    static c_model_animation_graph const * get(long graph_index);
    bool find_next_vehicle_suspension(suspension_animation_iterator * iterator) const;

    // Prefix of s_animation_graph_definitions through the two data-driven blocks.
    struct
    {
        unsigned char pad_00[0xA0];
        s_tag_block dda_blend_screens;
        s_tag_block dda_function_overlays;
    } definitions;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_GRAPH_H__

