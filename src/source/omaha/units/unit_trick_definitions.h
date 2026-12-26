#pragma once
#ifndef __UNIT_TRICK_DEFINITIONS_H__
#define __UNIT_TRICK_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_unit_trick_definition
{
    long animation_name;                              // 0x00
    signed char activation_type;                      // 0x04
    signed char velocity_preservation;                // 0x05
    unsigned char flags;                              // 0x06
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

