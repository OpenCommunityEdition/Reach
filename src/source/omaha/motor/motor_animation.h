#pragma once
#ifndef __MOTOR_ANIMATION_H__
#define __MOTOR_ANIMATION_H__

/* ---------- headers */

#include "omaha\animations\animation_manager.h"

/* ---------- constants */

enum e_unit_base_seat
{
    _unit_base_seat_crouch = 178,
    _unit_base_seat_climb = 238,
};

enum
{
    _unit_state_airborne_open = 864,
    _unit_state_airborne_closed = 865,
    _unit_state_idle = 12,
};

/* ---------- definitions */

struct s_animation_control_data
{
    long mode_desired;
    bool state_is_urgent;
    bool crouching;
    unsigned char pad06[0x08 - 0x06];
    long blend_state[2];
    unsigned char pad10[0x18 - 0x10];
    float blend_weight[2];
    unsigned char pad20[0x38 - 0x20];

    void set_defaults(void);
    void set_state_desired(long state);
    void set_state_desired(long state, e_physics_animation_state physics_state);
    void set_physics_animation_defaults(void);
    void set_physics_state_desired(e_physics_animation_state state);
    e_physics_animation_state get_physics_state_desired(void) const;
};

struct s_state_changes_requested
{
    s_state_changes_requested(void);

    unsigned char m_storage[0x0C];
};

/* ---------- prototypes */

extern bool motor_animation_build_state_change_settings_from_control_data(
    long object_index,
    s_animation_control_data const * control_data,
    s_state_changes_requested * state_changes_requested,
    s_animation_state_change_settings * state_change_settings);
extern bool motor_program_execute_state_change_settings(
    long object_index,
    s_animation_state_change_settings const * state_change_settings,
    bool state_is_urgent);

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_ANIMATION_H__

