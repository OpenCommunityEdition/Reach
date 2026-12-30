#pragma once
#ifndef __CREATURE_GROUND_MOTOR_PROGRAM_H__
#define __CREATURE_GROUND_MOTOR_PROGRAM_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\creatures\creatures.h"
#include "omaha\motor\action_system.h"
#include "omaha\motor\motor_programs.h"
#include "omaha\physics\character_physics_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_animation_control_data;
class c_motor_task;
enum e_motor_resource;

struct s_creature_ground_motor_state
{
    unsigned char pad_00[0x08];
    bool allow_movement_animation;
    unsigned char airborne_ticks;
    unsigned char off_ground_ticks;
};

struct s_creature_ground_datum
{
    s_object_data object;
    object_header_block_reference motor_tasks;
    object_header_block_reference motor_state;
    object_header_block_reference action_state_storage;
    c_flags_no_init<e_creature_flags, unsigned short, k_creature_datum_flags_count, s_default_enum_string_resolver> flags;
    unsigned char reserved_1BA[0x1BC - 0x1BA];
    long ai_type;
    unsigned char reserved_1C0[0x1C4 - 0x1C0];
    long desired_animation_mode;
    long desired_animation_state;
    unsigned short animation_flags;
    unsigned char turning_speed;
    unsigned char reserved_1CF[0x1D0 - 0x1CF];
    vector3d throttle;
    vector3d facing;
    vector3d up;
    vector3d turning_velocity;
    float bank;
    c_character_physics_component physics;
};

struct s_creature_ground_definition
{
    unsigned char pad_000[0x180];
    float turning_velocity_maximum;
    float turning_acceleration_maximum;
    float casual_turning_modifier;
    unsigned char pad_18C[0x190 - 0x18C];
    s_character_physics_definition physics;
};

struct s_mover_infect_datum
{
    unsigned char pad_00[0x14];
    long parent_object_index;
};

struct s_biped_infect_datum
{
    long definition_index;
    unsigned char pad_04[0x50 - 0x04];
    vector3d forward;
};

struct s_motor_task_generic
{
    unsigned char pad_00[0x10];
    long m_data;
    unsigned short m_timer;
};

/* ---------- prototypes */

extern void creature_verify_vectors(long creature_index, char const * stage);
extern void creature_get_facing_vector(long creature_index, vector3d * facing);
extern bool motor_animation_resource_busy(long object_index, e_motor_resource resource);
extern void motor_task_interrupt(long object_index, short resource_mask, short flags);
extern c_motor_task * motor_task_set_mode_and_state(
    long object_index,
    e_motor_task task_type,
    e_action action_type,
    long mode,
    long state,
    float blend_time,
    short resource_mask,
    c_animation_state_change_flags state_change_flags,
    c_animation_playback_flags playback_flags,
    bool urgent);
extern float angle_between_vectors3d(vector3d const * a, vector3d const * b);
extern void angular_accelerate_to_position(
    vector3d * current,
    vector3d const * target,
    float dt,
    vector3d * angular_velocity,
    float angular_velocity_limit,
    float angular_acceleration_limit,
    bool out_reached);
extern void object_type_fix_transform(long object_index, real_point3d * position, vector3d * forward, vector3d * up);
extern void object_set_requires_motion(long object_index);
extern bool valid_real_vector3d_axes2(vector3d const * forward, vector3d const * up);

/* ---------- globals */

extern c_animation_state_change_flags const k_animation_state_change_zero_flags;
extern c_animation_playback_flags const k_animation_playback_default_flags;
extern c_animation_playback_flags const k_animation_playback_default_looping_flags;
extern s_motor_task_definition g_creature_default_task;

/* ---------- public code */

#endif // __CREATURE_GROUND_MOTOR_PROGRAM_H__

