#pragma once
#ifndef __BIPED_DEFINITIONS_V1_H__
#define __BIPED_DEFINITIONS_V1_H__

/* ---------- headers */

#include "omaha\objects\object_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_biped_definition_flags_v1
{
    _biped_v1_turns_without_animating_bit = 0,
    _biped_v1_uses_player_physics_bit = 1,
    _biped_v1_flying_bit = 2,
    _biped_v1_physics_pill_centered_at_origin_bit = 3,
    _biped_v1_spherical_bit = 4,
    _biped_v1_passes_through_other_bipeds_bit = 5,
    _biped_v1_climbs_any_surface_bit = 6,
    _biped_v1_immune_to_falling_damage_bit = 7,
    _biped_v1_rotate_while_airborne_bit = 8,
    _biped_v1_uses_limp_body_physics_bit = 9,
    _biped_v1_unused0_bit = 10,
    _biped_v1_random_speed_increase_bit = 11,
};

/* ---------- definitions */

struct _biped_definition_v1
{
    float moving_turning_speed; // 0x000 (0x518)
    unsigned long flags; // 0x004 (0x51C)
    float stationary_turning_threshold; // 0x008 (0x520)
    unsigned char m_pad_00C[0x034 - 0x00C];
    float bank_angle; // 0x034 (0x54C)
    float bank_apply_time; // 0x038 (0x550)
    float bank_decay_time; // 0x03C (0x554)
    float pitch_ratio; // 0x040 (0x558)
    float max_velocity; // 0x044 (0x55C)
    float max_sidestep_velocity; // 0x048 (0x560)
    float acceleration; // 0x04C (0x564)
    float deceleration; // 0x050 (0x568)
    float angular_velocity_maximum; // 0x054 (0x56C)
    float angular_acceleration_maximum; // 0x058 (0x570)
    float crouch_velocity_modifier; // 0x05C (0x574)
    unsigned char m_pad_060[0x068 - 0x060];
    float maximum_slope_angle; // 0x068 (0x580)
    float downhill_falloff_angle; // 0x06C (0x584)
    float downhill_cutoff_angle; // 0x070 (0x588)
    float downhill_velocity_scale; // 0x074 (0x58C)
    float uphill_falloff_angle; // 0x078 (0x590)
    float uphill_cutoff_angle; // 0x07C (0x594)
    float uphill_velocity_scale; // 0x080 (0x598)
    unsigned char m_pad_084[0x09C - 0x084];
    s_tag_reference material_effects; // 0x09C (0x5B4)
    unsigned char m_pad_0AC[0x0C4 - 0x0AC];
    float jump_velocity; // 0x0C4 (0x5DC)
    unsigned char m_pad_0C8[0x0E4 - 0x0C8];
    float maximum_soft_landing_time; // 0x0E4 (0x5FC)
    float maximum_hard_landing_time; // 0x0E8 (0x600)
    float minimum_soft_landing_velocity; // 0x0EC (0x604)
    float minimum_hard_landing_velocity; // 0x0F0 (0x608)
    float maximum_hard_landing_velocity; // 0x0F4 (0x60C)
    unsigned char m_pad_0F8[0x110 - 0x0F8];
    float stun_duration; // 0x110 (0x628)
    float standing_camera_height; // 0x114 (0x62C)
    float crouching_camera_height; // 0x118 (0x630)
    float crouch_transition_time; // 0x11C (0x634)
    float camera_interpolation_start; // 0x120 (0x638)
    float camera_interpolation_end; // 0x124 (0x63C)
    float camera_forward_movement_scale; // 0x128 (0x640)
    float camera_side_movement_scale; // 0x12C (0x644)
    unsigned char m_pad_130[0x134 - 0x130];
    float standing_collision_height; // 0x134 (0x64C)
    float crouching_collision_height; // 0x138 (0x650)
    float collision_radius; // 0x13C (0x654)
    float mass; // 0x140 (0x658)
    long living_material_name; // 0x144 (0x65C)
    long runtime_living_material_index; // 0x148 (0x660)
    long dead_material_name; // 0x14C (0x664)
    unsigned char m_pad_150[0x168 - 0x150];
    float autoaim_width; // 0x168 (0x680)
    unsigned char m_pad_16C[0x1F8 - 0x16C];
    s_tag_block contact_points; // 0x1F8 (0x710)
    unsigned char m_pad_204[0x210 - 0x204];
};

struct biped_definition_v1
{
    union
    {
        s_object_definition_fields object;
        unsigned char object_data[0x178];
    };
    unsigned char unit[0x3A0]; // 0x178, size 0x3A0
    _biped_definition_v1 biped; // 0x518, size 0x210
};

/* ---------- prototypes */

extern bool load_old_biped_definition_v1(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_count,
    long new_element_size,
    void * new_elements);

/* ---------- globals */

/* ---------- public code */

#endif // __BIPED_DEFINITIONS_V1_H__

