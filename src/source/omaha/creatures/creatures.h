#pragma once
#ifndef __CREATURES_H__
#define __CREATURES_H__

/* ---------- headers */

#include "omaha\objects\objects.h"
#include "omaha\physics\character_physics.h"

/* ---------- constants */

enum e_creature_flags
{
    _creature_use_animation_state_bit = 1,
    _creature_moving_bit = 4,
    _creature_airborne_bit = 5,
    _creature_effected_by_phantom_this_tick_bit = 6,
    _creature_slipping_bit = 8,
    _creature_contact_with_ground_bit = 10,
    k_creature_datum_flags_count = 13,
};

/* ---------- definitions */

struct s_creature_motor_control_data
{
    vector3d throttle;
};

struct s_creature_motor_data
{
    object_header_block_reference motor_tasks;
    object_header_block_reference motor_state;
    object_header_block_reference action_state_storage;
    c_flags_no_init<e_creature_flags, unsigned short, k_creature_datum_flags_count, s_default_enum_string_resolver> flags;
    unsigned char m_unknown_1BA[0x1D0 - 0x1BA];
    s_creature_motor_control_data control_data;
    unsigned char m_unknown_1DC[0x200 - 0x1DC];
    float bank;
    c_character_physics_component physics;
};

struct s_creature_motor_datum
{
    s_object_data object;
    s_creature_motor_data creature;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CREATURES_H__

