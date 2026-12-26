#pragma once
#ifndef __ACTION_SYSTEM_INTERNAL_H__
#define __ACTION_SYSTEM_INTERNAL_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\motor\action_system.h"

#include "omaha\motor\motor_system.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_action_usage_flags
{
    _action_usage_interrupts_same_priority_bit = 0,
    _action_usage_same_priority_only_interrupts_before_damage_keyframe_bit = 1,
    _action_usage_any_priority_interrupts_after_keyframe_bit = 2,
    _action_usage_busy_bit = 3,
    _action_usage_weapon_interrupts_bit = 4,
    _action_usage_interrupts_self_bit = 5,
    k_action_usage_flag_count
};

enum e_action_interruption_context
{
    _action_interruption_context_animation_damage_keyframe_past_bit = 0,
    _action_interruption_context_animation_allow_interruption_keyframe_past_bit = 1,
    k_action_interruption_context_count = 2
};

enum e_unit_messages
{
    _unit_message_weapon_primary_fire = 1,
    _unit_message_weapon_secondary_fire = 2,
    _unit_message_weapon_primary_misfire = 3,
    _unit_message_weapon_secondary_misfire = 4,
    _unit_message_weapon_overheating = 15,
    _unit_message_weapon_overheated_exit = 16
};

/* ---------- definitions */

typedef c_flags<e_action_interruption_context, unsigned short, k_action_interruption_context_count> c_action_interruption_context_flags;

struct s_action_usage
{
    char const * name;
    short priority;
    short flags;
};

// Action-specific fields overlaid on the common object and unit storage.
struct s_action_object_data
{
    unsigned char unknown_00[0x14];
    long parent_object_index;
    unsigned char unknown_18[0x50 - 0x18];
    vector3d forward;
    vector3d up;
};

struct s_action_unit_data
{
    unsigned char unknown_00[0x1CC];
    long player_index;
    unsigned char unknown_1D0[0x214 - 0x1D0];
    vector3d aiming_vector;
    unsigned char unknown_220[0x32C - 0x220];
    unsigned char primary_fire_timer;
    unsigned char secondary_fire_timer;
};

union action_unit_datum
{
    s_action_object_data object;
    s_mover_datum_layout mover;
    s_action_unit_data unit;
};

/* ---------- globals */

extern s_action_usage g_action_usage_definitions[];

extern s_action_definition g_new_unit_action_ping;
extern s_action_definition g_new_unit_custom_animation;
extern s_action_definition g_unit_stop_custom_animation;
extern s_action_definition g_unit_action_sync;
extern s_action_definition g_new_unit_action_assassinate;
extern s_action_definition g_get_infected;
extern s_action_definition g_new_unit_action_resurrect;
extern s_action_definition g_creature_infect;
extern s_action_definition g_action_posture;
extern s_action_definition g_action_posture_exit;
extern s_action_definition g_new_unit_action_vehicle_exit;
extern s_action_definition g_new_unit_action_vehicle_exit_and_detach;
extern s_action_definition g_new_unit_action_vehicle_ejection;
extern s_action_definition g_new_unit_action_vehicle_board;
extern s_action_definition g_new_unit_action_vehicle_entry;
extern s_action_definition g_new_unit_action_vehicle_animated_trick;
extern s_action_definition g_action_equipment;
extern s_action_definition g_unit_action_equipment_animation;
extern s_action_definition g_new_unit_action_player_dodge;
extern s_action_definition g_new_unit_action_vehicle_exit_immediate;
extern s_action_definition g_new_unit_action_vehicle_flip;
extern s_action_definition g_new_unit_action_climb_attach;
extern s_action_definition g_new_unit_action_climb_detach;
extern s_action_definition g_new_unit_action_bunker_close;
extern s_action_definition g_new_unit_action_bunker_open;
extern s_action_definition g_new_unit_action_takeoff;
extern s_action_definition g_new_unit_action_perch;
extern s_action_definition g_unit_action_perch_jump;
extern s_action_definition g_new_unit_action_land;
extern s_action_definition g_new_unit_action_jump;
extern s_action_definition g_unit_action_animated_jump;
extern s_action_definition g_new_unit_action_leap_anticipation;
extern s_action_definition g_new_unit_action_leap;
extern s_action_definition g_new_unit_action_leap_recovery;
extern s_action_definition g_new_unit_action_emit_ai;
extern s_action_definition g_new_unit_action_berserk;
extern s_action_definition g_new_unit_action_flurry;
extern s_action_definition g_new_unit_action_deploy_turret;
extern s_action_definition g_new_unit_action_smash;
extern s_action_definition g_new_unit_action_vault;
extern s_action_definition g_new_unit_action_hoist;
extern s_action_definition g_new_unit_action_ai_impulse;
extern s_action_definition g_new_unit_action_melee_ai;
extern s_action_definition g_new_unit_action_weapon_pickup;
extern s_action_definition g_new_unit_action_weapon_trade;
extern s_action_definition g_new_unit_action_weapon_drop;
extern s_action_definition g_action_surge;
extern s_action_definition g_action_phase;
extern s_action_definition g_action_stow;
extern s_action_definition g_action_draw;
extern s_action_definition g_new_unit_action_juke;
extern s_action_definition g_new_unit_action_kamikaze;
extern s_action_definition g_new_unit_action_weapon_switch;
extern s_action_definition g_new_unit_action_grenade;
extern s_action_definition g_unit_action_grenade_pickup;
extern s_action_definition g_unit_action_equipment_pickup;
extern s_action_definition g_unit_action_equipment_drop;
extern s_action_definition g_new_unit_action_melee_player;
extern s_action_definition g_new_unit_action_weapon_reload;
extern s_action_definition g_new_unit_action_weapon_vent;
extern s_action_definition g_unit_action_use_health_station;
extern s_action_definition g_new_unit_action_weapon_reaction;

/* ---------- prototypes */

extern bool action_update(long mover_index);
extern void action_finished(long mover_index, e_action action_type);
extern void action_interrupt(long mover_index, e_action action_type);
extern s_action_definition const * action_get_definition(e_action action_type);
extern void unit_action_handle_deleted_object(long unit_index, long deleted_object_index);
extern bool action_executing(long mover_index, e_action action_type);
extern long unit_action_get_grenade_throw_state(long unit_index);
extern bool action_allow_interruption(e_action new_action, e_action old_action, c_action_interruption_context_flags const * context);
extern void unit_align_facing(long unit_index, vector3d const * alignment_vector);
extern void unit_align_facing2d(long unit_index, vector2d const * alignment_vector);
extern void unit_align_facing_to_aiming(long unit_index);
extern void unit_handle_message_from_weapon(long unit_index, long weapon_index, e_unit_messages unit_message, long weapon_slot);

extern void player_training_unit_submitted_action(long player_index, long unit_index, long action_type, bool succeeded);
extern void first_person_weapon_handle_message(long unit_index, long weapon_index, e_unit_messages unit_message, long weapon_slot);
extern bool valid_real_vector3d_axes2(vector3d const * forward, vector3d const * up);

/* ---------- public code */

#endif // __ACTION_SYSTEM_INTERNAL_H__
