#pragma once
#ifndef __CREATURE_FLYING_MOTOR_PROGRAM_H__
#define __CREATURE_FLYING_MOTOR_PROGRAM_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\creatures\creatures.h"
#include "omaha\motor\action_system.h"
#include "omaha\motor\motor_programs.h"

/* ---------- constants */

/* ---------- definitions */

struct s_character_physics_flying_definition;

struct s_creature_flying_state
{
    s_object_data object;
    object_header_block_reference motor_tasks;
    object_header_block_reference motor_state;
    object_header_block_reference action_state_storage;
    c_flags_no_init<e_creature_flags, unsigned short, k_creature_datum_flags_count, s_default_enum_string_resolver> flags;
    unsigned char reserved_1BA[0x1C4 - 0x1BA];
    long desired_animation_mode;
    long desired_animation_state;
    unsigned short animation_flags;
    unsigned char reserved_1CE[0x1D0 - 0x1CE];
    vector3d throttle;
    vector3d facing;
    unsigned char reserved_1E8[0x200 - 0x1E8];
    float bank;
    c_character_physics_component physics;
};

/* ---------- prototypes */

extern bool creature_flying_activate(long creature_index);
extern void creature_flying_delete_program(long creature_index);
extern bool creature_flying_update(long creature_index);
extern bool creature_update_animation_desires(long creature_index, struct s_animation_control_data * animation_control);
extern e_motor_program creature_flying_move(long creature_index);
extern bool creature_flying_in_airborne_state(long creature_index);

extern void creature_verify_vectors(long creature_index, char const * stage);
extern long get_default_animation_state_from_physics_animation_state(e_physics_animation_state physics_state);
extern c_motor_task * motor_task_set_mode_and_state(
    long object_index,
    e_motor_task task_type,
    e_action action_type,
    long mode,
    long state,
    float blend_time,
    short animation_state,
    c_animation_state_change_flags state_change_flags,
    c_animation_playback_flags playback_flags,
    bool urgent);
extern bool character_physics_flying_update_turning(
    long object_index,
    s_character_physics_flying_definition const * flying_definition,
    float dt,
    vector3d const * desired_facing,
    vector3d const * throttle,
    float bank_scale,
    float * bank);

/* ---------- globals */

extern c_animation_playback_flags const k_animation_playback_default_looping_flags;
extern s_motor_task_definition g_creature_default_task;

/* ---------- public code */

#endif // __CREATURE_FLYING_MOTOR_PROGRAM_H__

