#ifndef __SIMULATION_GAME_PROJECTILES_H__
#define __SIMULATION_GAME_PROJECTILES_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\simulation_encoding.h"

/* ---------- constants */

enum e_simulation_projectile_update_flag
{
    _simulation_projectile_update_first_bit = 17,
};

enum e_simulation_projectile_effect_flag
{
    _simulation_projectile_effect_detonation_bit = 0,
    _simulation_projectile_effect_super_detonation_bit,
    _simulation_projectile_effect_material_response_bit,
    _simulation_projectile_effect_detonation_sound_bit,
    _simulation_projectile_effect_detonation_airborne_bit,
    k_simulation_projectile_effect_flag_count = 6
};

/* ---------- definitions */

struct s_simulation_projectile_attached_event_data
{
    bool attached_to_object; // 0x0
    long parent_node_index; // 0x4
    e_simulation_node_space_encoding_type position_encoding_type; // 0x8
    real_point3d position; // 0xC
    s_location location; // 0x18
};

struct s_projectile_attached_event_sending_data
{
    s_simulation_projectile_attached_event_data * event_data; // 0x0
    long reference_object_indices[2]; // 0x4
};

struct s_simulation_projectile_detonate_event_data
{
    long projectile_definition_index; // 0x0
    real_point3d position; // 0x4
    vector3d forward; // 0x10
    float damage_scale; // 0x1C
    c_flags<e_simulation_projectile_effect_flag, unsigned char, k_simulation_projectile_effect_flag_count> projectile_effect_flags; // 0x20
    bool collided_with_invalid_material; // 0x21
    long material_index; // 0x24
    bool location_valid; // 0x28
    s_location location; // 0x2A
    vector3d hit_normal; // 0x2C
    long projectile_absolute_index; // 0x38
    long owner_player_absolute_index; // 0x3C
};

struct s_simulation_projectile_impact_effect_event_data
{
    long projectile_definition_index; // 0x0
    float material_effect_scale; // 0x4
    float material_effect_error; // 0x8
    vector3d impact_direction_normal; // 0xC
    real_point3d collision_point; // 0x18
    vector3d collision_plane_normal; // 0x24
    long material_index; // 0x30
    bool generated_from_impact; // 0x34
};

struct s_simulation_projectile_object_impact_effect_event_data
{
    s_simulation_projectile_impact_effect_event_data impact_effect_event_data; // 0x0
    bool detonation_timer_started; // 0x38
    long collision_node_index; // 0x3C
    e_simulation_node_space_encoding_type position_encoding_type; // 0x40
};

struct s_simulation_request_projectile_attach_event_data
{
    s_simulation_projectile_attached_event_data attached_event_data; // 0x0
    s_simulation_projectile_object_impact_effect_event_data object_impact_effect_event_data; // 0x1C
};

struct s_simulation_projectile_supercombine_request_event_data
{
    long projectile_definition_index; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_PROJECTILES_H__

