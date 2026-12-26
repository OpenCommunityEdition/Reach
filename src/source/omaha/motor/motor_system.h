#pragma once
#ifndef __MOTOR_SYSTEM_H__
#define __MOTOR_SYSTEM_H__

/* ---------- headers */

#include "omaha\motor\action_system.h"
#include "omaha\memory\static_arrays.h"

#include "omaha\motor\motor_programs.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_request.h"

class c_animation_channel;

typedef c_flags<enum e_animation_frame_event_types, unsigned long, 23> t_animation_frame_event_flags;

/* ---------- constants */

enum e_motor_resource
{
    _motor_resource_state = 0,
    _motor_resource_overlay,
    _motor_resource_primary_impulse,
    _motor_resource_secondary_impulse,
    k_motor_resource_count,
};

enum e_motor_event
{
    _motor_event_animation_event = 0,
};

/* ---------- definitions */

class c_motor_task
{
public:
    bool set(e_motor_task task, e_action action, e_motor_program program, short resource_mask);
    void clear(void);
    bool valid(void) const;
    bool program_default(void);
    bool conflicts(short resource_mask) const;
    bool restricted_to(short resource_mask) const;
    void interrupt(void);
    bool interrupted(void) const;

    long m_task;
    e_action m_action;
    e_motor_program m_program;
    bool m_interrupted;
    bool m_allow_playback_complete;
    unsigned char pad0E[0x0A];
    short m_resource_mask;
    bool m_valid;
};

struct s_action_definition
{
    bool (*submit)(long mover_index, action_request const * request);
    bool (*update)(long mover_index, e_action action_type);
    void (*action_event)(long mover_index, e_action action, t_animation_frame_event_flags event_flags);
    void (*finished)(long mover_index, e_action action_type);
    void (*interrupt)(long mover_index, e_action action);
};

class c_biped_leap_state
{
public:
    unsigned char pad00[0x08];
    real32_quaternion world_space_starting_quaternion;
    real32_quaternion world_space_flight_start_quaternion;
    real32_quaternion world_space_flight_end_quaternion;
    real32_quaternion world_space_destination_quaternion;
    real_orientation object_space_leap_orientation;
    vector3d recent_velocity;
    real_matrix4x3 world_starting_matrix;
    real_matrix4x3 world_destination_matrix;
    float flight_path_travel_ratio;
    float departure_rotation_scale;
    float flight_rotation_scale;
    float arrival_rotation_scale;
    bool use_opposite_roll;
    bool valid_destination;
};

/* ---------- prototypes */

extern short motor_system_relaxation_state(long object_index);
extern c_motor_task * motor_task_get(long mover_index, e_motor_resource resource);
extern c_motor_task const * motor_task_get_const(long mover_index, e_motor_resource resource);
extern c_motor_task * motor_task_find_by_action(long mover_index, e_action action_type);
extern void motor_system_interrupted(long mover_index, c_motor_task * task, bool clear_animation_channel);

extern e_motor_resource operator++(e_motor_resource & value, int);
extern bool motor_task_update(long mover_index);
extern bool motor_system_object_post_update(long object_index);
extern bool motor_system_update(long mover_index);
extern e_motor_result motor_system_submit(long object_index, c_motor_request_base const * request);
extern void motor_system_animation_event(long mover_index, c_motor_task * task, t_animation_frame_event_flags event_flags);
extern void motor_system_event(long mover_index, c_motor_task * task, e_motor_event event_type);
extern void motor_system_end_all_tasks(long mover_index);
extern bool motor_system_finished(long mover_index, c_motor_task * task, c_animation_channel * channel);
extern bool motor_system_program_handles_task(e_motor_program program, e_motor_task task_type);
extern bool motor_system_in_airborne_state(long object_index);
extern bool motor_system_stunned(long object_index);
extern bool motor_system_is_super_collidable_ragdoll(long object_index);
extern bool motor_system_in_contact_with_ground(long object_index);
extern c_motor_task * motor_task_find(long mover_index, e_motor_task task);
extern c_animation_channel * motor_animation_task_get_channel(long mover_index, c_motor_task const * task);
extern c_animation_channel * motor_animation_resource_get_channel(long mover_index, e_motor_resource resource);
extern bool action_update(long mover_index);
extern s_action_definition const * action_get_definition(e_action action);
extern void action_finished(long mover_index, e_action action);

/* ---------- globals */

extern bool objects_move_multithreading_enabled;

extern char * g_motor_resource_names[];
extern bool g_debug_motor_system;
extern s_motor_task_definition g_ping_task;
extern s_motor_task_definition g_unit_die_task;
extern s_motor_task_definition g_biped_leap_recovery_task;

/* ---------- public code */

#endif // __MOTOR_SYSTEM_H__

