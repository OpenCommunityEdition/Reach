#pragma once
#ifndef __MOTOR_SYSTEM_H__
#define __MOTOR_SYSTEM_H__

/* ---------- headers */

#include "omaha\motor\action_system.h"
#include "omaha\memory\static_arrays.h"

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

/* ---------- definitions */

class c_motor_task
{
public:
    bool valid(void) const;

    long m_task;
    e_action m_action;
};

struct s_action_definition
{
    bool (*submit)(long mover_index, action_request const * request);
    bool (*update)(long mover_index, e_action action_type);
    void (*action_event)(long mover_index, e_action action, t_animation_frame_event_flags event_flags);
    void (*finished)(long mover_index, e_action action_type);
    void (*interrupt)(long mover_index, e_action action);
};

/* ---------- prototypes */

extern short motor_system_relaxation_state(long object_index);
extern c_motor_task * motor_task_get(long mover_index, e_motor_resource resource);
extern c_motor_task const * motor_task_get_const(long mover_index, e_motor_resource resource);
extern c_motor_task * motor_task_find_by_action(long mover_index, e_action action_type);
extern void motor_system_interrupted(long mover_index, c_motor_task * task, bool clear_animation_channel);

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_SYSTEM_H__

