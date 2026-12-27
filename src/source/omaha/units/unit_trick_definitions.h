#pragma once
#ifndef __UNIT_TRICK_DEFINITIONS_H__
#define __UNIT_TRICK_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_unit_trick_flags
{
    _unit_trick_flag_0 = 0,
    k_unit_trick_flag_count = 2
};

/* ---------- definitions */

struct s_unit_trick_definition
{
    long animation_name;                              // 0x00
    signed char activation_type;                      // 0x04
    signed char velocity_preservation;                // 0x05
    union
    {
    unsigned char flags;                              // 0x06
        c_flags_no_init<e_unit_trick_flags, unsigned char, k_unit_trick_flag_count> trick_flags; // 0x06
    };
    unsigned char pad_07;                             // 0x07
    float camera_interpolation_time;                  // 0x08
    float trick_exit_time;                            // 0x0C
    float trick_exit_camera_interpolation_time_min;   // 0x10
    float trick_exit_camera_interpolation_time_max;   // 0x14
    float trick_exit_displacement_reference;          // 0x18
    float cooldown_time;                              // 0x1C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __UNIT_TRICK_DEFINITIONS_H__

