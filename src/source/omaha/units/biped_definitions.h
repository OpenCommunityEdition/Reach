#pragma once
#ifndef __BIPED_DEFINITIONS_H__
#define __BIPED_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\physics\character_physics_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    BIPED_DEFINITION_TAG = 'bipd',
};

enum e_biped_definition_flags
{
    _biped_turns_without_animating_bit = 0,
    _biped_immune_to_falling_damage_bit = 2,
    _biped_random_speed_increase_bit = 6,
    k_biped_definition_flags_count = 14,
};

/* ---------- definitions */

struct _biped_definition
{
    float moving_turning_speed; // 0x000 (0x518)
    c_flags_no_init<e_biped_definition_flags, unsigned long, k_biped_definition_flags_count> flags; // 0x004 (0x51C)
    float stationary_turning_threshold; // 0x008 (0x520)
    union
    {
    unsigned char m_pad_00C[0x024 - 0x00C];
        s_tag_reference death_program_selector; // 0x00C (0x524)
    };
    float jump_velocity; // 0x024 (0x53C)
    unsigned char m_pad_028[0x034 - 0x028];
    float maximum_soft_landing_time; // 0x034 (0x54C)
    float maximum_hard_landing_time; // 0x038 (0x550)
    float minimum_soft_landing_velocity; // 0x03C (0x554)
    float minimum_hard_landing_velocity; // 0x040 (0x558)
    float maximum_hard_landing_velocity; // 0x044 (0x55C)
    unsigned char m_pad_048[0x04C - 0x048];
    union
    {
    float stun_duration; // 0x04C (0x564)
        float camera_height; // 0x04C (0x564)
    };
    unsigned char m_pad_050[0x054 - 0x050];
    float standing_camera_height; // 0x054 (0x56C)
    unsigned char m_pad_058[0x05C - 0x058];
    float crouching_camera_height; // 0x05C (0x574)
    unsigned char m_pad_060[0x080 - 0x060];
    float crouch_transition_time; // 0x080 (0x598)
    float camera_interpolation_start; // 0x084 (0x59C)
    float camera_interpolation_end; // 0x088 (0x5A0)
    float camera_forward_movement_scale; // 0x08C (0x5A4)
    float camera_side_movement_scale; // 0x090 (0x5A8)
    unsigned char m_pad_094[0x09C - 0x094];
    float autoaim_width; // 0x09C (0x5B4)
    unsigned char m_pad_0A0[0x110 - 0x0A0];
    s_character_physics_definition physics; // 0x110 (0x628), size 0xB8
    s_tag_block contact_points; // 0x1C8 (0x6E0)
    union
    {
        unsigned char m_pad_1D4[0x2B0 - 0x1D4];
        struct
        {
            unsigned char pad_1D4_to_234[0x234 - 0x1D4];
            float leap_arc_value; // 0x234 (0x74C)
        } leaping_data;
        struct
        {
            s_tag_reference reanimation_character;
        };
    };
};

struct biped_definition
{
    union
    {
        s_object_definition_fields object;
        unsigned char object_data[0x178];
    };
    unsigned char unit[0x3A0]; // 0x178, size 0x3A0
    _biped_definition biped; // 0x518, size 0x2B0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BIPED_DEFINITIONS_H__

