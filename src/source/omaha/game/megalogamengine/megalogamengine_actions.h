#pragma once
#ifndef __MEGALOGAMENGINE_ACTIONS_H__
#define __MEGALOGAMENGINE_ACTIONS_H__

/* ---------- headers */

#include "blamlib\megalogamengine_navpoint_state.h"
#include "blamlib\megalogamengine_object_type_reference.h"
#include "blamlib\megalogamengine_player_filter.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\megalogamengine\megalogamengine_object_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_player_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_team_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_text.h"
#include "omaha\game\megalogamengine\megalogamengine_variant_variable.h"
#include "omaha\interface\chud\chud_navpoints.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"

/* ---------- constants */

enum
{
    k_maximum_object_filters = 16,
    k_maximum_megalo_string_ids = 255,
    k_maximum_player_traits = 16,
    k_maximum_fireteams = 8,
    k_number_of_megalo_sounds = 95,
    k_maximum_triggers = 320,
    k_maximum_hud_widgets = 4,
    k_maximum_hud_widget_icons = 64,
    k_maximum_allegiance_icons = 128,
    k_maximum_megalo_incidents = 1000
};

float const k_object_offset_scale = 0.1f;

enum e_action_type
{
    _action_type_none = 0,
    _action_type_set_score = 1,
    _action_type_create_object = 2,
    _action_type_delete_object = 3,
    _action_type_navpoint_set_visible = 4,
    _action_type_navpoint_set_icon = 5,
    _action_type_navpoint_set_priority = 6,
    _action_type_navpoint_set_timer = 7,
    _action_type_navpoint_set_visible_range = 8,
    _action_type_set = 9,
    _action_type_set_boundary = 10,
    _action_type_apply_player_traits = 11,
    _action_type_set_pickup_filter = 12,
    _action_type_set_respawn_filter = 13,
    _action_type_set_fireteam_respawn_filter = 14,
    _action_type_set_progress_bar = 15,
    _action_type_hud_post_message = 16,
    _action_type_timer_set_rate = 17,
    _action_type_print_variable = 18,
    _action_type_get_player_holding_object = 19,
    _action_type_for_each = 20,
    _action_type_end_round = 21,
    _action_type_boundary_set_visible = 22,
    _action_type_object_destroy = 23,
    _action_type_object_set_invincibility = 24,
    _action_type_random = 25,
    _action_type_break_into_debugger = 26,
    _action_type_object_get_orientation = 27,
    _action_type_object_get_velocity = 28,
    _action_type_player_death_get_killing_player = 29,
    _action_type_player_death_get_damage_type = 30,
    _action_type_player_death_get_special_type = 31,
    _action_type_debugging_enable_tracing = 32,
    _action_type_object_attach = 33,
    _action_type_object_detach = 34,
    _action_type_player_get_place = 35,
    _action_type_team_get_place = 36,
    _action_type_player_get_killing_spree_count = 37,
    _action_type_player_adjust_money = 38,
    _action_type_player_enable_purchases = 39,
    _action_type_player_get_vehicle = 40,
    _action_type_player_set_vehicle = 41,
    _action_type_player_set_unit = 42,
    _action_type_timer_reset = 43,
    _action_type_weapon_set_pickup_priority = 44,
    _action_type_object_bounce = 45,
    _action_type_hud_widget_set_text = 46,
    _action_type_hud_widget_set_value = 47,
    _action_type_hud_widget_set_meter = 48,
    _action_type_hud_widget_set_icon = 49,
    _action_type_hud_widget_set_visibility = 50,
    _action_type_play_sound = 51,
    _action_type_object_set_scale = 52,
    _action_type_navpoint_set_text = 53,
    _action_type_object_get_shield = 54,
    _action_type_object_get_health = 55,
    _action_type_player_set_objective = 56,
    _action_type_player_set_objective_allegiance = 57,
    _action_type_player_set_objective_allegiance_icon = 58,
    _action_type_team_set_coop_spawning = 59,
    _action_type_team_set_primary_respawn_object = 60,
    _action_type_player_set_primary_respawn_object = 61,
    _action_type_player_get_fireteam_index = 62,
    _action_type_player_set_fireteam_index = 63,
    _action_type_object_adjust_shield = 64,
    _action_type_object_adjust_health = 65,
    _action_type_object_get_distance = 66,
    _action_type_object_adjust_maximum_shield = 67,
    _action_type_object_adjust_maximum_health = 68,
    _action_type_player_set_requisition_palette = 69,
    _action_type_device_set_power = 70,
    _action_type_device_get_power = 71,
    _action_type_device_set_position = 72,
    _action_type_device_get_position = 73,
    _action_type_adjust_grenades = 74,
    _action_type_submit_incident = 75,
    _action_type_submit_incident_with_custom_value = 76,
    _action_type_set_loadout_palette = 77,
    _action_type_device_set_position_track = 78,
    _action_type_device_animate_position = 79,
    _action_type_device_set_position_immediate = 80,
    _action_type_saved_film_insert_marker = 81,
    _action_type_respawn_zone_enable = 82,
    _action_type_player_get_weapon = 83,
    _action_type_player_get_equipment = 84,
    _action_type_object_set_never_garbage = 85,
    _action_type_player_get_target_object = 86,
    _action_type_create_tunnel = 87,
    _action_type_debug_force_player_view_count = 88,
    _action_type_player_pick_up_weapon = 89,
    _action_type_player_set_coop_spawning = 90,
    _action_type_object_set_orientation = 91,
    _action_type_object_face_object = 92,
    _action_type_biped_give_weapon = 93,
    _action_type_biped_drop_weapon = 94,
    _action_type_set_scenario_interpolator_state = 95,
    _action_type_get_random_object = 96,
    _action_type_game_grief_record_custom_penalty = 97,
    _action_type_boundary_set_player_color = 98,
    k_number_of_action_types
};

enum e_action_team_or_player_target
{
    _action_team_or_player_target_team = 0,
    _action_team_or_player_target_player = 1,
    _action_team_or_player_target_everyone = 2,
    k_action_team_or_player_target_count
};

enum e_create_object_flags
{
    _create_object_never_garbage_bit = 0,
    _create_object_suppress_effect_bit = 1,
    _create_object_absolute_orientation_bit = 2,
    k_create_object_flag_count
};

enum e_biped_give_weapon_mode
{
    _biped_give_weapon_mode_primary = 0,
    _biped_give_weapon_mode_secondary = 1,
    _biped_give_weapon_mode_force = 2,
    k_biped_give_weapon_mode_count
};

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;
union vector3d;

struct s_team_or_player_target
{
    union
    {
        c_player_reference player;
        c_team_reference team;
    };
    c_enum<e_action_team_or_player_target, unsigned char, _action_team_or_player_target_team, k_action_team_or_player_target_count> type;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    c_flags_no_init<long, unsigned long, 16> get_player_mask(void) const;
};

struct s_object_offset
{
    char forward;
    char left;
    char up;

    void initialize(void);
    void get_offset_relative_to_forward_and_up(vector3d const * forward_axis, vector3d const * up_axis, vector3d * offset) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_action_set_score_parameters
{
    c_custom_variable_reference value;
    c_enum<e_math_operation, unsigned char, _math_operation_add, k_math_operation_count> operation;
    s_team_or_player_target target;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_create_object_parameters
{
    c_object_type_reference object_type;
    c_object_reference result;
    c_object_reference location;
    unsigned char filter_index;
    c_flags<e_create_object_flags, unsigned char, k_create_object_flag_count> flags;
    s_object_offset offset;
    unsigned char variant_name_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_delete_object_parameters
{
    c_object_reference object;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_visible_parameters
{
    c_object_reference object;
    c_player_filter_modifier visibility_filter;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_icon_parameters
{
    c_object_reference object;
    c_enum<e_chud_navpoint_icon_type, char, _chud_navpoint_icon_type_none, k_chud_navpoint_icon_type_count> icon;
    c_custom_variable_reference territory_index; // only used by the territory icon

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_priority_parameters
{
    c_object_reference object;
    c_enum<e_navpoint_priority, unsigned char, _navpoint_priority_0, k_navpoint_priority_count> priority;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_timer_parameters
{
    c_object_reference object;
    char timer_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_visible_range_parameters
{
    c_object_reference object;
    c_custom_variable_reference minimum_range;
    c_custom_variable_reference maximum_range;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_parameters
{
    s_variant_variable result;
    s_variant_variable parameter;
    c_enum<e_math_operation, unsigned char, _math_operation_add, k_math_operation_count> operation;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_boundary_parameters
{
    c_object_reference object;
    c_enum<e_multiplayer_object_boundary_shape, char, _multiplayer_object_boundary_shape_unused, k_multiplayer_object_boundary_shape_count, s_multiplayer_object_boundary_shape_string_resolver> shape;
    c_custom_variable_reference width_or_radius;
    c_custom_variable_reference box_length;
    c_custom_variable_reference positive_height;
    c_custom_variable_reference negative_height;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_apply_player_traits_parameters
{
    c_player_reference player;
    long player_trait_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_pickup_filter_parameters
{
    c_object_reference object;
    c_player_filter_modifier pickup_filter;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_respawn_filter_parameters
{
    c_object_reference object;
    c_player_filter_modifier respawn_filter;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_fireteam_respawn_filter_parameters
{
    c_object_reference object;
    c_flags_no_init<unsigned char, unsigned char, k_maximum_fireteams> fireteam_filter;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_progress_bar_parameters
{
    c_object_reference object;
    c_player_filter_modifier visibility_filter;
    char timer_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_hud_post_message_parameters
{
    c_dynamic_string message;
    unsigned char sound_index;
    s_team_or_player_target target;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_timer_set_rate_parameters
{
    c_custom_timer_reference timer;
    c_enum<e_game_engine_timer_rate, unsigned char, _game_engine_timer_rate_stopped, k_game_engine_timer_rate_count> rate;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_print_variable_parameters
{
    c_dynamic_string message;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_get_player_holding_object_parameters
{
    c_object_reference object;
    c_player_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_for_each_parameters
{
    long trigger_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_end_round_parameters
{
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_boundary_set_visible_parameters
{
    c_object_reference object;
    c_player_filter_modifier visibility_filter;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_destroy_parameters
{
    c_object_reference object;
    bool no_statistics;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_set_invincibility_parameters
{
    c_object_reference object;
    c_custom_variable_reference invincible;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_random_parameters
{
    c_custom_variable_reference range;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_break_into_debugger_parameters
{
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_get_orientation_parameters
{
    c_object_reference object;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_get_velocity_parameters
{
    c_object_reference object;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_death_get_killing_player_parameters
{
    c_player_reference dead_player;
    c_player_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_death_get_damage_type_parameters
{
    c_player_reference dead_player;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_death_get_special_type_parameters
{
    c_player_reference dead_player;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_debugging_enable_tracing_parameters
{
    bool tracing_enabled;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_attach_parameters
{
    c_object_reference object;
    c_object_reference parent_object;
    s_object_offset offset;
    bool absolute_orientation;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_detach_parameters
{
    c_object_reference object;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_place_parameters
{
    c_player_reference player;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_team_get_place_parameters
{
    c_team_reference team;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_killing_spree_count_parameters
{
    c_player_reference player;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_adjust_money_parameters
{
    c_player_reference player;
    c_enum<e_math_operation, unsigned char, _math_operation_add, k_math_operation_count> operation;
    c_custom_variable_reference value;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_enable_purchases_parameters
{
    c_player_reference player;
    c_custom_variable_reference enabled;
    c_flags<e_player_purchase_mode, unsigned char, k_player_purchase_mode_count> modes;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_vehicle_parameters
{
    c_player_reference player;
    c_object_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_vehicle_parameters
{
    c_player_reference player;
    c_object_reference vehicle;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_unit_parameters
{
    c_player_reference player;
    c_object_reference unit;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_timer_reset_parameters
{
    c_custom_timer_reference timer;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_weapon_set_pickup_priority_parameters
{
    c_object_reference weapon;
    c_enum<e_weapon_pickup_priority, unsigned char, _weapon_pickup_priority_0, k_weapon_pickup_priority_count> priority;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_bounce_parameters
{
    c_object_reference object;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_hud_widget_base
{
    long widget_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_action_hud_widget_text_base :
    public s_action_hud_widget_base
{
    c_dynamic_string text;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_action_hud_widget_set_text_parameters :
    public s_action_hud_widget_text_base
{
    void execute(void) const;
};

struct s_action_hud_widget_set_value_parameters :
    public s_action_hud_widget_text_base
{
    void execute(void) const;
};

struct s_action_hud_widget_set_meter_parameters :
    public s_action_hud_widget_base
{
    c_megalogamengine_hud_meter_input input;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_hud_widget_set_icon_parameters :
    public s_action_hud_widget_base
{
    long icon_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_hud_widget_set_visibility_parameters :
    public s_action_hud_widget_base
{
    c_player_reference player;
    bool visible;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_play_sound_parameters
{
    s_team_or_player_target target;
    char sound_index;
    bool immediate;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_set_scale_parameters
{
    c_object_reference object;
    c_custom_variable_reference scale;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_navpoint_set_text_parameters
{
    c_object_reference object;
    c_dynamic_string text;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_get_vitality_base
{
    c_object_reference object;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_action_object_get_shield_parameters :
    public s_action_object_get_vitality_base
{
    void execute(void) const;
};

struct s_action_object_get_health_parameters :
    public s_action_object_get_vitality_base
{
    void execute(void) const;
};

struct s_action_player_set_objective_parameters
{
    c_player_reference player;
    c_dynamic_string objective;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_objective_allegiance_parameters
{
    c_player_reference player;
    c_dynamic_string allegiance;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_objective_allegiance_icon_parameters
{
    c_player_reference player;
    long icon_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_team_set_coop_spawning_parameters
{
    c_team_reference team;
    bool enabled;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_team_set_primary_respawn_object_parameters
{
    c_team_reference team;
    c_object_reference respawn_object;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_primary_respawn_object_parameters
{
    c_player_reference player;
    c_object_reference respawn_object;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_fireteam_index_parameters
{
    c_player_reference player;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_fireteam_index_parameters
{
    c_player_reference player;
    c_custom_variable_reference fireteam_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_vitality_adjustment_parameters
{
    c_object_reference object;
    c_enum<e_math_operation, unsigned char, _math_operation_add, k_math_operation_count> operation;
    c_custom_variable_reference value;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_action_object_adjust_shield_parameters :
    public s_action_vitality_adjustment_parameters
{
    void execute(void) const;
};

struct s_action_object_adjust_health_parameters :
    public s_action_vitality_adjustment_parameters
{
    void execute(void) const;
};

struct s_action_object_get_distance_parameters
{
    c_object_reference from_object;
    c_object_reference to_object;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_adjust_maximum_shield_parameters :
    public s_action_vitality_adjustment_parameters
{
    void execute(void) const;
};

struct s_action_object_adjust_maximum_health_parameters :
    public s_action_vitality_adjustment_parameters
{
    void execute(void) const;
};

struct s_action_player_set_requisition_palette_parameters
{
    c_player_reference player;
    c_enum<e_requisition_palette_type, unsigned char, _requisition_palette_type_0, k_requisition_palette_type_count> palette;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_set_power_parameters
{
    c_object_reference device;
    c_custom_variable_reference power;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_get_power_parameters
{
    c_object_reference device;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_set_position_parameters
{
    c_object_reference device;
    c_custom_variable_reference position;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_get_position_parameters
{
    c_object_reference device;
    c_custom_variable_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_adjust_grenades_parameters
{
    c_player_reference player;
    c_enum<e_grenade_type, unsigned char, _grenade_type_human_fragmentation, k_number_of_grenade_types> grenade_type;
    c_enum<e_math_operation, unsigned char, _math_operation_add, k_math_operation_count> operation;
    c_custom_variable_reference value;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_submit_incident_parameters
{
    long incident_id;
    s_team_or_player_target cause;
    s_team_or_player_target effect;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_submit_incident_with_custom_value_parameters
{
    long incident_id;
    s_team_or_player_target cause;
    s_team_or_player_target effect;
    c_custom_variable_reference custom_value;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_loadout_palette_parameters
{
    s_team_or_player_target target;
    c_enum<e_loadout_palette_type, char, _loadout_palette_type_none, k_loadout_palette_type_count> palette;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_set_position_track_parameters
{
    c_object_reference device;
    long animation_name_index;
    c_custom_variable_reference position;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_animate_position_parameters
{
    c_object_reference device;
    c_custom_variable_reference position;
    c_custom_variable_reference duration;
    c_custom_variable_reference acceleration_time;
    c_custom_variable_reference deceleration_time;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_device_set_position_immediate_parameters
{
    c_object_reference device;
    c_custom_variable_reference position;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_saved_film_insert_marker_parameters
{
    c_custom_variable_reference offset_seconds;
    c_dynamic_string label;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_respawn_zone_enable_parameters
{
    c_object_reference respawn_zone;
    c_custom_variable_reference enabled;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_weapon_parameters
{
    c_player_reference player;
    bool primary;
    c_object_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_equipment_parameters
{
    c_player_reference player;
    c_object_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_set_never_garbage_parameters
{
    c_object_reference object;
    c_custom_variable_reference never_garbage;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_get_target_object_parameters
{
    c_player_reference player;
    c_object_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_create_tunnel_parameters
{
    c_object_type_reference object_type;
    c_object_reference start_object;
    c_object_reference end_object;
    c_custom_variable_reference radius;
    c_object_reference result;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_debug_force_player_view_count_parameters
{
    c_custom_variable_reference view_count;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_pick_up_weapon_parameters
{
    c_player_reference player;
    c_object_reference weapon;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_player_set_coop_spawning_parameters
{
    c_player_reference player;
    bool enabled;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_set_orientation_parameters
{
    c_object_reference object;
    c_object_reference source_object;
    bool absolute_orientation;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_object_face_object_parameters
{
    c_object_reference object;
    c_object_reference target_object;
    s_object_offset offset;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_biped_give_weapon_parameters
{
    c_object_reference biped;
    c_object_type_reference weapon_type;
    c_enum_no_init<e_biped_give_weapon_mode, unsigned char, _biped_give_weapon_mode_primary, k_biped_give_weapon_mode_count> mode;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_biped_drop_weapon_parameters
{
    c_object_reference biped;
    bool primary;
    bool delete_on_drop;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_set_scenario_interpolator_state_parameters
{
    c_custom_variable_reference interpolator_index;
    c_custom_variable_reference active;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_get_random_object_parameters
{
    c_object_reference excluded_object;
    c_object_reference result;
    unsigned char filter_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_game_grief_record_custom_penalty_parameters
{
    c_player_reference player;
    c_custom_variable_reference penalty;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

struct s_action_boundary_set_player_color_parameters
{
    c_object_reference object;
    char player_index;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;
};

class c_action
{
public:
    c_action(void);
    void initialize(void);
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    s_action_set_parameters * initialize_for_temporary_variable(void);
    bool executable_on_client(void) const;
    bool executable_pregame(void) const;
    void execute(void) const;
    void encode(c_bitstream * packet) const;
    bool is_empty(void) const;
    void decode(c_bitstream * packet);

private:
    unsigned long m_parameters[4]; // storage for the s_action_*_parameters selected by m_action_type
    c_enum<e_action_type, unsigned char, _action_type_none, k_number_of_action_types> m_action_type; // 0x10
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_debug_megalo_tracing;

/* ---------- public code */

#endif // __MEGALOGAMENGINE_ACTIONS_H__
