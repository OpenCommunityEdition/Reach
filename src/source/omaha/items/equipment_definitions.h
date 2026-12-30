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

enum e_equipment_flag
{
    _equipment_desires_3rd_person_camera_bit = 4,
    _equipment_forces_3rd_person_camera_bit = 5,
    _equipment_desires_hidden_reticule_bit = 6,
    _equipment_cannot_activate_bit = 7,
    _equipment_cannot_activate_in_air_bit = 8,
    _equipment_cannot_activate_on_biped_bit = 9,
    _equipment_cannot_activate_in_vehicle_bit = 10,
    _equipment_suppresses_weapon_usage_bit = 11,
    _equipment_suppresses_melee_bit = 12,
    _equipment_suppresses_grenade_usage_bit = 13,
    _equipment_suppresses_device_interaction_bit = 14,
    _equipment_desires_sound_ducking_bit = 17,
    _equipment_blocks_tracking_bit = 18,
    _equipment_readies_weapon_on_deactivate_bit = 19,
    k_equipment_flag_count = 24,
};

enum e_equipment_spawn_type
{
    _equipment_spawn_type_camera_position = 0,
    _equipment_spawn_type_foot_position = 1,
    _equipment_spawn_type_foot_position_z_plane = 2,
};

/* ---------- definitions */

struct s_equipment_type_spawner
{
    s_tag_reference spawned_object;
    union
    {
    unsigned char pad10[0x20 - 0x10];
        s_tag_reference spawned_effect;
    };
    float spawn_radius;
    float spawn_offset;
    float spawn_height;
    union
    {
    unsigned char pad2C[0x30 - 0x2C];
        float spawn_velocity;
    };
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

struct s_melee_damage_effects;
struct s_game_engine_player_traits;
struct s_unit_camera;
class c_global_material_type;

struct s_equipment_type_power_fist
{
    unsigned char melee_damage_effects_storage[0x20];
    unsigned char melee_response_effects_storage[0x20];
};

struct s_equipment_type_player_trait_field
{
    s_game_engine_player_traits const * get_player_traits(bool active) const;
};

struct s_equipment_invincibility_mode_definition_view
{
    unsigned char pad_00[0x04];
    unsigned char override_damage_material_storage[0x02];
    unsigned char pad_06[0x1C - 0x06];
    long collision_damage_index;
    unsigned char pad_20[0x2C - 0x20];
    long melee_reflect_response_damage_index;
    unsigned char pad_30[0x3C - 0x30];
    long melee_reflect_secondary_damage_index;
};

struct s_equipment_daddy_definition_view
{
    unsigned char pad_00[0x14];
    float energy_change_per_shield_damage;
};

struct s_equipment_jet_pack_definition_view
{
    unsigned char pad_00[0x28];
    float landing_anticipation_time;
};

struct s_equipment_full_definition
{
    unsigned char pad_000[0x234];
    float warmup_time;
    float active_duration;
    float action_suppression_duration;
    float phantom_update_delay;
    float recharge_delay;
    float minimum_activation_energy;
    float energy_change_on_activation;
    float energy_change_on_deactivation;
    float energy_change_per_second;
    float energy_recharge_time;
    c_function_definition energy_drain_by_speed;
    float maximum_speed;
    c_flags_no_init<e_equipment_flag, unsigned long, k_equipment_flag_count> flags;
    short max_charges;
    unsigned char pad_27A[0x27B - 0x27A];
    char noise_volume_adjustment;
    unsigned char pad_27C[0x2B0 - 0x27C];
    s_tag_block unit_camera_overrides;
    union
    {
    unsigned char pad_2BC[0x3F0 - 0x2BC];
        struct
        {
            unsigned char pad_2BC_to_2C8[0x2C8 - 0x2BC];
            s_tag_block spawner; // 0x2C8
        };
    };
    long pickup_sound_tag_index;
    unsigned char pad_3F4[0x400 - 0x3F4];
    long disabled_sound_tag_index;
    unsigned char pad_404[0x410 - 0x404];
    long activate_effect_tag_index;
    unsigned char pad_414[0x420 - 0x414];
    long active_effect_tag_index;
    unsigned char pad_424[0x430 - 0x424];
    long deactivate_effect_tag_index;
    unsigned char pad_434[0x440 - 0x434];
    long full_energy_effect_tag_index;
    long activation_animation;
    unsigned char pad_448[0x44C - 0x448];
    long activation_flags;
};

extern s_equipment_type_power_fist const * equipment_get_power_fist_definition(long definition_index);
extern s_equipment_type_player_trait_field const * equipment_get_player_trait_field_definition(long definition_index);

/* ---------- globals */

/* ---------- public code */

inline e_multiplayer_powerup_flavor operator++(e_multiplayer_powerup_flavor & powerup_flavor, int)
{
    e_multiplayer_powerup_flavor previous_powerup_flavor = powerup_flavor;
    powerup_flavor = static_cast<e_multiplayer_powerup_flavor>(powerup_flavor + 1);
    return previous_powerup_flavor;
}

#endif // __EQUIPMENT_DEFINITIONS_H__
