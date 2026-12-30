#ifndef __MOTOR_REQUEST_H__
#define __MOTOR_REQUEST_H__
#pragma once

/* ---------- headers */

#include "omaha\motor\action_system.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_programs.h"

/* ---------- constants */

enum e_unit_weapon_config
{
    k_unit_animation_current_weapon_config = 0,
    k_unit_animation_secondary_weapon_only = 3,
};

/* ---------- definitions */

class c_motor_request_base
{
public:
    virtual void const * cast_to(e_motor_task task) const;
    bool valid(void) const;
    bool force(void) const;
    void set_force(bool force);
protected:
    c_motor_request_base(void);
    void setup_base(e_motor_task task, e_action action);
public:

    bool m_valid;
    bool m_force;
    e_motor_task m_task;
    e_action m_action;
};

class c_motor_request : public c_motor_request_base
{
public:
    c_motor_request(void);
    void setup(e_action action, e_motor_task task);
};

class c_motor_request_animation_base : public c_motor_request_base
{
protected:
    c_motor_request_animation_base(void);
public:
    void setup_animation_base(long mode_name, long state_name, float interpolation_time, bool loop, vector3d const * alignment, long playback_flags);

    long m_mode_name;
    long m_state_name;
    float m_interpolation_time;
    bool m_has_alignment;
    bool m_loop;
    vector3d m_alignment;
    long m_playback_flags;
};

class c_motor_request_animation : public c_motor_request_animation_base
{
public:
    c_motor_request_animation(void);
    virtual void const * cast_to(e_motor_task task) const;
    void setup(e_action action, long mode_name, long state_name, float interpolation_time, bool loop, vector3d const * alignment, long playback_flags);
};

class c_motor_request_weapon_animation : public c_motor_request_base
{
public:
    c_motor_request_weapon_animation(void);
    virtual void const * cast_to(e_motor_task task) const;
    void setup(e_action action, long state_name, e_unit_weapon_config weapon_config, float blend_time);

    long m_state_name;
    e_unit_weapon_config m_weapon_config;
    float m_blend_time;
};

class c_motor_request_leap : public c_motor_request_base
{
public:
    real_point3d destination;
    vector3d destination_normal;
};

class c_motor_request_infect : public c_motor_request_base
{
public:
    long target_mover_index;
    short ticks;
};

class c_motor_request_weapon_draw : public c_motor_request_base
{
public:
    c_motor_request_weapon_draw(void);
    virtual void const * cast_to(e_motor_task task) const;
    void setup(e_action action, bool immediate, bool unknown);

    bool m_immediate;
    bool m_silent;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_REQUEST_H__

inline c_motor_request_weapon_animation::c_motor_request_weapon_animation(void)
{
}

inline void const * c_motor_request_weapon_animation::cast_to(e_motor_task task) const
{
    if (task == _motor_task_weapon_animation)
    {
        return this;
    }
    else
    {
        return 0;
    }
}

inline void c_motor_request_weapon_animation::setup(e_action action, long state_name, e_unit_weapon_config weapon_config, float blend_time)
{
    setup_base(_motor_task_weapon_animation, action);
    m_state_name = state_name;
    m_weapon_config = weapon_config;
    m_blend_time = blend_time;
}

inline c_motor_request_weapon_draw::c_motor_request_weapon_draw(void)
{
}

inline void const * c_motor_request_weapon_draw::cast_to(e_motor_task task) const
{
    if (task == _motor_task_weapon_draw)
    {
        return this;
    }
    else
    {
        return 0;
    }
}

inline void c_motor_request_weapon_draw::setup(e_action action, bool immediate, bool silent)
{
    setup_base(_motor_task_weapon_draw, action);
    m_immediate = immediate;
    m_silent = silent;
}

