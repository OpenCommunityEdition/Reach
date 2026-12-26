#pragma once
#ifndef __TARGET_TRACKING_H__
#define __TARGET_TRACKING_H__

/* ---------- headers */

#include "omaha\game\aim_target.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_new_target_behavior
{
    _new_target_acquire,
    _new_target_ignore,
    _new_target_replace
};

/* ---------- definitions */

class c_aim_target_object;

struct s_target_tracking_parameters
{
    s_tag_block tracking_types;
    float acquire_time;
    float grace_time;
    float decay_time;
    s_tag_reference tracking_sound;
    s_tag_reference locked_sound;
};

class c_tracked_target
{
public:
    void initialize(void);
    bool update(c_aim_target_object const * target, s_target_tracking_parameters const * parameters, e_new_target_behavior behavior);
    bool set_from_weapon_fire_event(c_aim_target_simulation_entity const * target, s_target_tracking_parameters const * parameters);
    bool is_locked(void) const;
    float get_locking_theta(void) const;
    c_aim_target_object const * get_target(void) const;
    void render_debug(void) const;
    bool target_matches(c_aim_target_object const * target) const;

private:
    void update_internal(c_aim_target_object const * target, s_target_tracking_parameters const * parameters, e_new_target_behavior behavior);

    enum e_state
    {
        _state_none,
        _state_acquiring,
        _state_locked,
        _state_decaying
    };

    c_aim_target_object m_target;
    e_state m_state;
    float m_total_ticks;
    short m_ticks_remaining;
    short m_grace_ticks;
    bool m_locked;
};

class c_target_tracking_system
{
public:
    void initialize(void);
    void update(c_aim_target_object const * target, s_target_tracking_parameters const * parameters);
    bool set_from_weapon_fire_event(c_aim_target_simulation_entity const * target, s_target_tracking_parameters const * parameters);
    bool is_tracking(void) const;
    float get_locking_theta(void) const;
    void render_debug(void) const;
    bool is_locked(void) const;
    c_aim_target_object const * get_target(void) const;

private:
    void verify_targets(void) const;
    long get_best_target_index(float * theta) const;

    enum { k_tracked_targets = 2 };

    union
    {
    unsigned long m_data[60 / 4];
        struct
        {
            c_tracked_target tracked_targets[k_tracked_targets];
            long locked_target_index;
        };
    };
};

/* ---------- prototypes */

extern bool target_tracking_system_has_tracking_type(s_target_tracking_parameters const * parameters, long tracking_type);

/* ---------- globals */

/* ---------- public code */

#endif // __TARGET_TRACKING_H__

