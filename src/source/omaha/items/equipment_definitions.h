#pragma once
#ifndef __EQUIPMENT_DEFINITIONS_H__
#define __EQUIPMENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

#include "omaha\tag_files\tag_groups.h"

#include "omaha\objects\damage_reporting.h"
#include "omaha\math\function_definitions.h"


/* ---------- constants */

enum e_multiplayer_powerup_flavor
{
    _powerup_flavor_red = 0,
    _powerup_flavor_blue = 1,
    _powerup_flavor_yellow = 2,
    k_multiplayer_powerup_flavor_count = 3,
    _powerup_flavor_none = -1,
};

/* ---------- definitions */

struct s_equipment_type_spawner
{
    s_tag_reference spawned_object;
    unsigned char pad10[0x20 - 0x10];
    float spawn_radius;
    float spawn_offset;
    float spawn_height;
    unsigned char pad2C[0x30 - 0x2C];
    short spawn_type;
};

struct s_equipment_type_invincibility_mode
{
    unsigned char pad0[8];
    float shield_recharge_rate;
    float maximum_shield_vitality;
    unsigned char pad10[0x40 - 0x10];
    long damage_section_name;
    long post_lock_damage_section_name;
    c_function_definition post_lock_duration;
    float maximum_vertical_velocity;
    c_function_definition velocity_damping;
    s_tag_block threshold_effects;
};

struct s_equipment_type_engineer_shields
{
    enum e_flag
    {
        _include_owner_bit,
        k_flag_count
    };

    float radius;
    long damage_section_name;
    c_flags_no_init<e_flag, unsigned long, k_flag_count> flags;
};

struct s_equipment_type_shapeshifter
{
    long region_name;
    long inactive_permutation;
    long active_permutation;
};

struct s_equipment_type_treeoflife
{
    enum e_flag
    {
        _damage_flag_22_bit,
        _damage_flag_21_bit,
        k_flag_count
    };
    c_flags_no_init<e_flag, unsigned long, k_flag_count> flags;
    long marker_name;
    float radius;
};

struct s_equipment_type_daddy
{
    s_tag_reference child_object;
    bool child_should_be_visible(bool active, bool stowed) const;
};

struct s_equipment_type_proximity_mine
{
    s_tag_reference detonation_effect;
    s_tag_reference detonation_damage;
    float arming_time;
    float lifetime;
    float trigger_delay;
    float velocity_threshold;
};

struct s_equipment_type_motion_tracker_noise
{
    unsigned char pad0[4];
    float radius;
    long count;
    float duration;
};

struct s_invincibility_mode_threshold_effect
{
    float energy_threshold;
    float energy_adjustment;
    s_tag_reference effect;
};

struct s_equipment_type_repulsor_field
{
    unsigned long flags;
    float radius;
    float strength;

    long affected_object_type_mask() const;
};

struct s_equipment_type_super_jump
{
    c_function_definition acceleration;
};

struct s_equipment_type_health_pack
{
    c_function_definition health;
};

struct s_equipment_type_jet_pack
{
    c_function_definition acceleration;
    float ramp_up_time;
    float ramp_down_time;
    float falling_acceleration_scale;
    unsigned char pad20[4];
    float initial_acceleration;
};

struct s_equipment_type_hologram
{
    unsigned char pad_00[0x08];
    s_tag_reference creation_effect;
};

struct s_equipment_type_special_move
{
    long animation_names[4];
};

struct s_equipment_type_special_weapon
{
    s_tag_reference weapon;
};

struct s_equipment_type_ammo_pack
{
    float energy_change_per_magazine;
};

struct equipment_definition
{
    unsigned char pad0[0x234];
    float warmup_time;
    unsigned char pad238[0x24C - 0x238];
    float energy_change_on_activation;
    unsigned char pad250[0x254 - 0x250];
    float energy_change_per_second;
    unsigned char pad258[0x3D0 - 0x258];
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count, s_default_enum_string_resolver> damage_reporting_type;
};

/* ---------- prototypes */

extern s_equipment_type_spawner const * equipment_get_spawner_definition(long definition_index);
extern s_equipment_type_invincibility_mode const * equipment_get_invincibility_mode_definition(long definition_index);
extern s_equipment_type_hologram const * equipment_get_hologram_definition(long definition_index);
extern s_equipment_type_daddy const * equipment_get_daddy_definition(long definition_index);
extern s_equipment_type_motion_tracker_noise const * equipment_get_motion_tracker_noise_definition(long definition_index);
extern s_equipment_type_proximity_mine const * equipment_get_proximity_mine_definition(long definition_index);
extern s_equipment_type_treeoflife const * equipment_get_treeoflife_definition(long definition_index);

extern s_equipment_type_engineer_shields const * equipment_get_engineer_shields_definition(long definition_index);
extern s_equipment_type_shapeshifter const * equipment_get_shapeshifter_definition(long definition_index);

extern s_equipment_type_repulsor_field const * equipment_get_repulsor_field_definition(long definition_index);
extern s_equipment_type_super_jump const * equipment_get_super_jump_definition(long definition_index);
extern s_equipment_type_health_pack const * equipment_get_health_pack_definition(long definition_index);
extern s_equipment_type_jet_pack const * equipment_get_jet_pack_definition(long definition_index);
extern s_equipment_type_special_move const * equipment_get_special_move_definition(long definition_index);
extern s_equipment_type_special_weapon const * equipment_get_special_weapon_definition(long definition_index);

extern s_equipment_type_ammo_pack const * equipment_get_ammo_pack_definition(long definition_index);

/* ---------- globals */

/* ---------- public code */

inline e_multiplayer_powerup_flavor operator++(e_multiplayer_powerup_flavor & powerup_flavor, int)
{
    e_multiplayer_powerup_flavor previous_powerup_flavor = powerup_flavor;
    powerup_flavor = static_cast<e_multiplayer_powerup_flavor>(powerup_flavor + 1);
    return previous_powerup_flavor;
}

#endif // __EQUIPMENT_DEFINITIONS_H__
