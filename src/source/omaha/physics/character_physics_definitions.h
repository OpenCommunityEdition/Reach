#pragma once
#ifndef __CHARACTER_PHYSICS_DEFINITIONS_H__
#define __CHARACTER_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_character_physics_ground_definition
{
    float maximum_slope_angle; // 0x0
    float downhill_falloff_angle; // 0x4
    float downhill_cutoff_angle; // 0x8
    float uphill_falloff_angle; // 0xC
    float uphill_cutoff_angle; // 0x10
    float downhill_velocity_scale; // 0x14
    float uphill_velocity_scale; // 0x18
    float runtime_minimum_normal_k; // 0x1C
    float runtime_downhill_k[2]; // 0x20
    float runtime_uphill_k[2]; // 0x28
    float climb_inflection_angle; // 0x30
    float scale_airborne_reaction_time; // 0x34
    float scale_ground_adhesion_velocity; // 0x38
    float gravity_scale; // 0x3C
    float airborne_acceleration_scale; // 0x40
};

enum e_character_physics_flying_flag
{
    _character_physics_flying_flag_use_world_up = 0,
    k_character_physics_flying_flag_count,
};

struct s_character_physics_flying_definition
{
    float bank_angle; // 0x0
    float bank_apply_time; // 0x4
    float bank_decay_time; // 0x8
    float pitch_ratio; // 0xC
    float maximum_velocity; // 0x10
    float maximum_sidestep_velocity; // 0x14
    float acceleration; // 0x18
    float deceleration; // 0x1C
    float flying_angular_velocity; // 0x20
    float flying_angular_acceleration; // 0x24
    float crouch_velocity_modifier; // 0x28
    long flying_flags; // 0x2C
};

struct s_character_physics_definition
{
    enum e_flag
    {
        _centered_at_origin_bit = 0,
        _shape_spherical_bit,
        _use_player_physics_bit,
        _climb_any_surface_bit,
        _flying_bit,
        _flag_climb_any_surface_bit = _climb_any_surface_bit,
        _flag_not_physical_bit = 5,
        k_flag_count = 9,
    };

    enum e_shape_type
    {
        _shape_type_standing = 0,
        _shape_type_crouching,
        k_shape_type_count,
    };

    union
    {
    unsigned long flags; // 0x0
        c_flags_no_init<e_flag, unsigned long, k_flag_count> physics_flags;
    };
    float height_standing; // 0x4
    float height_crouching; // 0x8
    float collision_radius; // 0xC
    float mass; // 0x10
    long living_material_name; // 0x14
    long dead_material_name; // 0x18
    short runtime_living_material_index; // 0x1C
    short runtime_dead_material_index; // 0x1E
    s_tag_block dead_spheres; // 0x20
    s_tag_block pills; // 0x2C
    s_tag_block spheres; // 0x38
    s_character_physics_ground_definition ground; // 0x44
    s_character_physics_flying_definition flying; // 0x88
};

/* ---------- prototypes */

class hkpShape;

extern void character_physics_definition_fixup(s_character_physics_definition * character_physics_definition);
extern hkpShape const * character_physics_definition_get_shape(s_character_physics_definition const * character_physics_definition, s_character_physics_definition::e_shape_type type);
extern void character_physics_definition_teardown(s_character_physics_definition * character_physics_definition);

/* ---------- globals */

/* ---------- public code */

#endif // __CHARACTER_PHYSICS_DEFINITIONS_H__

