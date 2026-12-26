#pragma once
#ifndef __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__
#define __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__

/* ---------- headers */

#include "omaha\game\game_engine_option.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_boolean_trait
{
    _boolean_trait_unchanged = 0,
    _boolean_trait_off,
    _boolean_trait_on,
    k_boolean_trait_count,
};

enum e_damage_resistance_percentage_setting
{
    _damage_resistance_unchanged = 0,
    _damage_resistance_10_percent,
    _damage_resistance_50_percent,
    _damage_resistance_90_percent,
    _damage_resistance_100_percent,
    _damage_resistance_110_percent,
    _damage_resistance_150_percent,
    _damage_resistance_200_percent,
    _damage_resistance_300_percent,
    _damage_resistance_500_percent,
    _damage_resistance_1000_percent,
    _damage_resistance_2000_percent,
    _damage_resistance_invulnerable,
    k_damage_resistance_percentage_setting_count,
    k_default_damage_resistance_percentage = _damage_resistance_100_percent,
};

enum e_shield_multiplier_setting
{
    _shield_multiplier_unchanged = 0,
    _shield_multiplier_0x,
    _shield_multiplier_1x,
    _shield_multiplier_1_5x,
    _shield_multiplier_2x,
    _shield_multiplier_3x,
    _shield_multiplier_4x,
    k_number_of_shield_multiplier_levels,
    k_default_shield_multiplier = _shield_multiplier_1x,
};

enum e_shield_recharge_rate_percentage_setting
{
    _shield_recharge_rate_unchanged = 0,
    _shield_recharge_rate_negative_25_percent,
    _shield_recharge_rate_negative_10_percent,
    _shield_recharge_rate_negative_5_percent,
    _shield_recharge_rate_0_percent,
    _shield_recharge_rate_10_percent,
    _shield_recharge_rate_25_percent,
    _shield_recharge_rate_50_percent,
    _shield_recharge_rate_75_percent,
    _shield_recharge_rate_90_percent,
    _shield_recharge_rate_100_percent,
    _shield_recharge_rate_110_percent,
    _shield_recharge_rate_125_percent,
    _shield_recharge_rate_150_percent,
    _shield_recharge_rate_200_percent,
    k_shield_recharge_rate_percentage_setting_count,
    k_default_shield_recharge_rate_percentage = _shield_recharge_rate_100_percent,
};

enum e_vampirism_percentage_setting
{
    _vampirism_unchanged = 0,
    _vampirism_0_percent,
    _vampirism_10_percent,
    _vampirism_25_percent,
    _vampirism_50_percent,
    _vampirism_100_percent,
    k_vampirism_setting_count,
    k_default_vampirism_percentage = _vampirism_0_percent,
};

enum e_damage_modifier_percentage_setting
{
    _damage_modifier_unchanged = 0,
    _damage_modifier_0_percent,
    _damage_modifier_25_percent,
    _damage_modifier_50_percent,
    _damage_modifier_75_percent,
    _damage_modifier_90_percent,
    _damage_modifier_100_percent,
    _damage_modifier_110_percent,
    _damage_modifier_125_percent,
    _damage_modifier_150_percent,
    _damage_modifier_200_percent,
    _damage_modifier_300_percent,
    _damage_modifier_fatality,
    k_damage_modifier_percentage_setting_count,
    k_default_damage_modifier_percentage = _damage_modifier_100_percent,
};

enum e_grenade_count_setting
{
    _grenade_count_unchanged = 0,
    _grenade_count_map_default,
    _grenade_count_0,
    _grenade_count_1_frag,
    _grenade_count_2_frag,
    _grenade_count_3_frag,
    _grenade_count_4_frag,
    _grenade_count_1_plasma,
    _grenade_count_2_plasma,
    _grenade_count_3_plasma,
    _grenade_count_4_plasma,
    _grenade_count_1_each,
    _grenade_count_2_each,
    _grenade_count_3_each,
    _grenade_count_4_each,
    k_number_of_grenade_count_settings,
    k_default_grenade_count_setting = _grenade_count_map_default,
};

enum e_infinite_ammo_setting
{
    _infinite_ammo_unchanged = 0,
    _infinite_ammo_disabled,
    _infinite_ammo_enabled,
    _infinite_ammo_bottomless_clip,
    k_number_of_infinite_ammo_settings,
    k_default_infinite_ammo_setting = _infinite_ammo_disabled,
};

enum e_equipment_usage_setting
{
    _equipment_usage_unchanged = 0,
    _equipment_usage_off,
    _equipment_usage_not_with_objectives,
    _equipment_usage_on,
    k_number_of_equipment_usage_settings,
    k_default_equipment_usage_setting = _equipment_usage_not_with_objectives,
};

enum e_player_speed_setting
{
    _player_speed_unchanged = 0,
    _player_speed_0_percent,
    _player_speed_25_percent,
    _player_speed_50_percent,
    _player_speed_75_percent,
    _player_speed_90_percent,
    _player_speed_100_percent,
    _player_speed_110_percent,
    _player_speed_120_percent,
    _player_speed_130_percent,
    _player_speed_140_percent,
    _player_speed_150_percent,
    _player_speed_160_percent,
    _player_speed_170_percent,
    _player_speed_180_percent,
    _player_speed_190_percent,
    _player_speed_200_percent,
    _player_speed_300_percent,
    k_player_speed_setting_count,
    k_default_player_speed = _player_speed_100_percent,
};

enum e_player_gravity_setting
{
    _player_gravity_unchanged = 0,
    _player_gravity_50_percent,
    _player_gravity_75_percent,
    _player_gravity_100_percent,
    _player_gravity_110_percent,
    _player_gravity_120_percent,
    _player_gravity_130_percent,
    _player_gravity_140_percent,
    _player_gravity_150_percent,
    _player_gravity_160_percent,
    _player_gravity_170_percent,
    _player_gravity_180_percent,
    _player_gravity_190_percent,
    _player_gravity_200_percent,
    k_player_gravity_setting_count,
    k_default_player_gravity = _player_gravity_100_percent,
};

enum e_vehicle_usage_setting
{
    _vehicle_usage_unchanged = 0,
    _vehicle_usage_none,
    _vehicle_usage_passenger_only,
    _vehicle_usage_driver_only,
    _vehicle_usage_gunner_only,
    _vehicle_usage_not_passenger,
    _vehicle_usage_not_driver,
    _vehicle_usage_not_gunner,
    _vehicle_usage_full,
    k_number_of_vehicle_usage_settings,
    k_default_vehicle_usage_setting = _vehicle_usage_full,
};

enum e_double_jump_settings
{
    _double_jump_unchanged = 0,
    _double_jump_off,
    _double_jump_on,
    _double_jump_on_plus_lunge,
    k_number_of_double_jump_settings,
    k_default_double_jump_setting = _double_jump_off,
};

enum e_active_camo_setting
{
    _active_camo_unchanged = 0,
    _active_camo_off,
    _active_camo_poor,
    _active_camo_good,
    _active_camo_excellent,
    _active_camo_invisible,
    k_number_of_active_camo_settings,
    k_default_active_camo_setting = _active_camo_off,
};

enum e_waypoint_setting
{
    _waypoint_unchanged = 0,
    _waypoint_off,
    _waypoint_allies,
    _waypoint_all,
    k_number_of_waypoint_settings,
    k_default_waypoint_setting = _waypoint_allies,
    k_default_gamertag_setting = _waypoint_all,
};

enum e_aura_setting
{
    _aura_unchanged = 0,
    _aura_off,
    _aura_team_color,
    _aura_black,
    _aura_white,
    k_number_of_aura_settings,
    k_default_aura_setting = _aura_off,
};

enum e_forced_change_color_setting
{
    _forced_change_color_unchanged = 0,
    _forced_change_color_off,
    _forced_change_color_multiplayer_team_red,
    _forced_change_color_multiplayer_team_blue,
    _forced_change_color_multiplayer_team_green,
    _forced_change_color_multiplayer_team_yellow,
    _forced_change_color_multiplayer_team_purple,
    _forced_change_color_multiplayer_team_orange,
    _forced_change_color_multiplayer_team_brown,
    _forced_change_color_multiplayer_team_grey,
    _forced_change_color_extra1,
    _forced_change_color_extra2,
    _forced_change_color_extra3,
    _forced_change_color_extra4,
    k_number_of_forced_change_color_settings,
    k_default_forced_change_color_setting = _forced_change_color_off,
};

enum e_motion_tracker_setting
{
    _motion_tracker_unchanged = 0,
    _motion_tracker_off,
    _motion_tracker_moving_friendly_bipeds_moving_neutral_vehicles,
    _motion_tracker_moving_bipeds_moving_vehicles,
    _motion_tracker_all_bipeds_moving_vehicles,
    k_number_of_motion_tracker_settings,
    k_default_motion_tracker_setting = _motion_tracker_moving_bipeds_moving_vehicles,
};

enum e_motion_tracker_range_setting
{
    _motion_tracker_range_unchanged = 0,
    _motion_tracker_range_10m,
    _motion_tracker_range_15m,
    _motion_tracker_range_25m,
    _motion_tracker_range_50m,
    _motion_tracker_range_75m,
    _motion_tracker_range_100m,
    _motion_tracker_range_150m,
    k_number_of_motion_tracker_range_settings,
    k_default_motion_tracker_range_setting = _motion_tracker_range_25m,
};

// absolute indices are indices into the global multiplayer object lists, or one of these
char const k_no_multiplayer_object_absolute_index = -1;
char const k_default_multiplayer_object_absolute_index = -2;
char const k_unchanged_multiplayer_object_absolute_index = -3;
char const k_random_multiplayer_object_absolute_index = -4;
long const k_maximum_multiplayer_weapon_absolute_index_count = 64;
long const k_maximum_multiplayer_equipment_absolute_index_count = 16;
long const k_multiplayer_object_absolute_index_bit_count = 8;

long const k_unchanged_jump_modifier = -1;
long const k_minimum_jump_modifier = 0;
long const k_maximum_jump_modifier = 400;
long const k_default_jump_modifier = 100;
long const k_jump_modifier_bit_count = 9;

/* ---------- definitions */

class c_bitstream;

typedef c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count, s_default_enum_string_resolver> c_boolean_trait;
typedef c_enum<e_grenade_count_setting, unsigned char, _grenade_count_unchanged, k_number_of_grenade_count_settings, s_default_enum_string_resolver> c_grenade_count_setting;
typedef c_enum<e_infinite_ammo_setting, unsigned char, _infinite_ammo_unchanged, k_number_of_infinite_ammo_settings, s_default_enum_string_resolver> c_infinite_ammo_setting;
typedef c_enum<e_equipment_usage_setting, unsigned char, _equipment_usage_unchanged, k_number_of_equipment_usage_settings, s_default_enum_string_resolver> c_equipment_usage_setting;
typedef c_enum<e_vehicle_usage_setting, unsigned char, _vehicle_usage_unchanged, k_number_of_vehicle_usage_settings, s_default_enum_string_resolver> c_vehicle_usage_setting;
typedef c_enum<e_double_jump_settings, unsigned char, _double_jump_unchanged, k_number_of_double_jump_settings, s_default_enum_string_resolver> c_double_jump_setting;
typedef c_enum<e_active_camo_setting, unsigned char, _active_camo_unchanged, k_number_of_active_camo_settings, s_default_enum_string_resolver> c_active_camo_setting;
typedef c_enum<e_waypoint_setting, unsigned char, _waypoint_unchanged, k_number_of_waypoint_settings, s_default_enum_string_resolver> c_waypoint_setting;
typedef c_enum<e_aura_setting, unsigned char, _aura_unchanged, k_number_of_aura_settings, s_default_enum_string_resolver> c_aura_setting;
typedef c_enum<e_forced_change_color_setting, unsigned char, _forced_change_color_unchanged, k_number_of_forced_change_color_settings, s_default_enum_string_resolver> c_forced_change_color_setting;
typedef c_enum<e_motion_tracker_setting, unsigned char, _motion_tracker_unchanged, k_number_of_motion_tracker_settings, s_default_enum_string_resolver> c_motion_tracker_setting;

struct s_damage_resistance_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_damage_resistance_percentage_setting t_interface_type;

    enum
    {
        k_minimum_value = _damage_resistance_unchanged,
        k_maximum_value = k_damage_resistance_percentage_setting_count - 1,
        k_default_value = k_default_damage_resistance_percentage,
    };

    static char const * get_name(void)
    {
        return "damage-resistance";
    }

    static float const values[k_damage_resistance_percentage_setting_count];
};
typedef c_game_engine_option_real<s_damage_resistance_option_metadata> c_damage_resistance_option;

struct s_body_multiplier_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_shield_multiplier_setting t_interface_type;

    enum
    {
        k_minimum_value = _shield_multiplier_unchanged,
        k_maximum_value = k_number_of_shield_multiplier_levels - 1,
        k_default_value = k_default_shield_multiplier,
    };

    static char const * get_name(void)
    {
        return "body-multiplier";
    }

    static float const values[k_number_of_shield_multiplier_levels];
};
typedef c_game_engine_option_real<s_body_multiplier_option_metadata> c_body_multiplier_option;

struct s_body_recharge_rate_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_shield_recharge_rate_percentage_setting t_interface_type;

    enum
    {
        k_minimum_value = _shield_recharge_rate_unchanged,
        k_maximum_value = k_shield_recharge_rate_percentage_setting_count - 1,
        k_default_value = k_default_shield_recharge_rate_percentage,
    };

    static char const * get_name(void)
    {
        return "body-recharge-rate";
    }

    static float const values[k_shield_recharge_rate_percentage_setting_count];
};
typedef c_game_engine_option_real<s_body_recharge_rate_option_metadata> c_body_recharge_rate_option;

struct s_shield_multiplier_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_shield_multiplier_setting t_interface_type;

    enum
    {
        k_minimum_value = _shield_multiplier_unchanged,
        k_maximum_value = k_number_of_shield_multiplier_levels - 1,
        k_default_value = k_default_shield_multiplier,
    };

    static char const * get_name(void)
    {
        return "shield-multiplier";
    }

    static float const values[k_number_of_shield_multiplier_levels];
};
typedef c_game_engine_option_real<s_shield_multiplier_option_metadata> c_shield_multiplier_option;

struct s_shield_recharge_rate_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_shield_recharge_rate_percentage_setting t_interface_type;

    enum
    {
        k_minimum_value = _shield_recharge_rate_unchanged,
        k_maximum_value = k_shield_recharge_rate_percentage_setting_count - 1,
        k_default_value = k_default_shield_recharge_rate_percentage,
    };

    static char const * get_name(void)
    {
        return "shield-recharge-rate";
    }

    static float const values[k_shield_recharge_rate_percentage_setting_count];
};
typedef c_game_engine_option_real<s_shield_recharge_rate_option_metadata> c_shield_recharge_rate_option;

struct s_vampirism_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_vampirism_percentage_setting t_interface_type;

    enum
    {
        k_minimum_value = _vampirism_unchanged,
        k_maximum_value = k_vampirism_setting_count - 1,
        k_default_value = k_default_vampirism_percentage,
    };

    static char const * get_name(void)
    {
        return "vampirism";
    }

    static float const values[k_vampirism_setting_count];
};
typedef c_game_engine_option_real<s_vampirism_option_metadata> c_vampirism_option;

struct s_damage_modifier_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_damage_modifier_percentage_setting t_interface_type;

    enum
    {
        k_minimum_value = _damage_modifier_unchanged,
        k_maximum_value = k_damage_modifier_percentage_setting_count - 1,
        k_default_value = k_default_damage_modifier_percentage,
    };

    static char const * get_name(void)
    {
        return "damage-modifier";
    }

    static float const values[k_damage_modifier_percentage_setting_count];
};
typedef c_game_engine_option_real<s_damage_modifier_option_metadata> c_damage_modifier_option;

struct s_player_speed_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_player_speed_setting t_interface_type;

    enum
    {
        k_minimum_value = _player_speed_unchanged,
        k_maximum_value = k_player_speed_setting_count - 1,
        k_default_value = k_default_player_speed,
    };

    static char const * get_name(void)
    {
        return "player-speed";
    }

    static float const values[k_player_speed_setting_count];
};
typedef c_game_engine_option_real<s_player_speed_option_metadata> c_player_speed_option;

struct s_player_gravity_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_player_gravity_setting t_interface_type;

    enum
    {
        k_minimum_value = _player_gravity_unchanged,
        k_maximum_value = k_player_gravity_setting_count - 1,
        k_default_value = k_default_player_gravity,
    };

    static char const * get_name(void)
    {
        return "player-gravity";
    }

    static float const values[k_player_gravity_setting_count];
};
typedef c_game_engine_option_real<s_player_gravity_option_metadata> c_player_gravity_option;

struct s_motion_tracker_range_option_metadata
{
    typedef unsigned char t_storage_type;
    typedef float t_return_type;
    typedef e_motion_tracker_range_setting t_interface_type;

    enum
    {
        k_minimum_value = _motion_tracker_range_unchanged,
        k_maximum_value = k_number_of_motion_tracker_range_settings - 1,
        k_default_value = k_default_motion_tracker_range_setting,
    };

    static char const * get_name(void)
    {
        return "motion-tracker-range";
    }

    static float const values[k_number_of_motion_tracker_range_settings];
};
typedef c_game_engine_option_real<s_motion_tracker_range_option_metadata> c_motion_tracker_range_option;

struct s_player_trait_shield_vitality
{
    c_damage_resistance_option m_damage_resistance; // 0x0
    c_body_multiplier_option m_body_multiplier; // 0x1
    c_body_recharge_rate_option m_body_recharge_rate; // 0x2
    c_shield_multiplier_option m_shield_multiplier; // 0x3
    c_shield_recharge_rate_option m_shield_recharge_rate; // 0x4
    c_shield_recharge_rate_option m_overshield_recharge_rate; // 0x5
    c_boolean_trait m_headshot_immunity_setting; // 0x6
    c_vampirism_option m_vampirism; // 0x7
    c_boolean_trait m_assassination_immunity_setting; // 0x8
    c_boolean_trait m_deathless_setting; // 0x9
    unsigned char m_pad[2]; // 0xA
};

class c_player_trait_shield_vitality :
    public s_player_trait_shield_vitality
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_trait_shield_vitality const * traits, bool force);
    void set(s_player_trait_shield_vitality const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    e_damage_resistance_percentage_setting get_damage_resistance_percentage_setting(void) const { return m_damage_resistance.get_value_direct(); }
    float get_damage_resistance_percentage(void) const;
    void set_damage_resistance_percentage_setting(e_damage_resistance_percentage_setting setting, bool force);
    void set_damage_resistance_percentage(float value, bool force);

    e_shield_recharge_rate_percentage_setting get_body_recharge_rate_percentage_setting(void) const { return m_body_recharge_rate.get_value_direct(); }
    float get_body_recharge_rate_percentage(void) const;
    void set_body_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    void set_body_recharge_rate_percentage(float value, bool force);

    e_shield_recharge_rate_percentage_setting get_shield_recharge_rate_percentage_setting(void) const { return m_shield_recharge_rate.get_value_direct(); }
    float get_shield_recharge_rate_percentage(void) const;
    void set_shield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    void set_shield_recharge_rate_percentage(float value, bool force);

    e_shield_recharge_rate_percentage_setting get_overshield_recharge_rate_percentage_setting(void) const { return m_overshield_recharge_rate.get_value_direct(); }
    float get_overshield_recharge_rate_percentage(void) const;
    void set_overshield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    void set_overshield_recharge_rate_percentage(float value, bool force);

    e_vampirism_percentage_setting get_vampirism_percentage_setting(void) const { return m_vampirism.get_value_direct(); }
    float get_vampirism_percentage(void) const;
    void set_vampirism_percentage_setting(e_vampirism_percentage_setting setting, bool force);
    void set_vampirism_percentage(float value, bool force);

    e_boolean_trait get_headshot_immunity_setting(void) const { return m_headshot_immunity_setting; }
    bool get_headshot_immunity(void) const;
    void set_headshot_immunity_setting(e_boolean_trait setting, bool force);
    void set_headshot_immunity(bool value, bool force);

    e_boolean_trait get_assassination_immunity_setting(void) const { return m_assassination_immunity_setting; }
    bool get_assassination_immunity(void) const;
    void set_assassination_immunity_setting(e_boolean_trait setting, bool force);
    void set_assassination_immunity(bool value, bool force);

    e_boolean_trait get_deathless_setting(void) const { return m_deathless_setting; }
    bool get_deathless(void) const;
    void set_deathless_setting(e_boolean_trait setting, bool force);
    void set_deathless(bool value, bool force);

    e_shield_multiplier_setting get_shield_multiplier_setting(void) const { return m_shield_multiplier.get_value_direct(); }
    float get_maximum_shield_vitality_multiplier(void) const;
    void set_shield_multiplier_setting(e_shield_multiplier_setting setting, bool force);
    void set_shield_multiplier(float value, bool force);

    e_shield_multiplier_setting get_body_multiplier_setting(void) const { return m_body_multiplier.get_value_direct(); }
    float get_maximum_body_vitality_multiplier(void) const;
    void set_body_multiplier_setting(e_shield_multiplier_setting setting, bool force);
    void set_body_multiplier(float value, bool force);

    bool equivalent(c_player_trait_shield_vitality const * other) const;
};

struct s_player_trait_weapons
{
    c_damage_modifier_option m_damage_modifier; // 0x0
    c_damage_modifier_option m_melee_damage_modifier; // 0x1
    c_boolean_trait m_recharging_grenades_setting; // 0x2
    c_boolean_trait m_weapon_pickup_setting; // 0x3
    c_grenade_count_setting m_initial_grenade_count_setting; // 0x4
    c_infinite_ammo_setting m_infinite_ammo_setting; // 0x5
    c_equipment_usage_setting m_equipment_usage_setting; // 0x6
    c_boolean_trait m_equipment_drop_setting; // 0x7
    c_boolean_trait m_infinite_equipment_setting; // 0x8
    unsigned char m_pad[3]; // 0x9
    long m_initial_primary_weapon; // 0xC
    long m_initial_secondary_weapon; // 0x10
    long m_initial_equipment; // 0x14
};

class c_player_trait_weapons
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_trait_weapons const * traits, bool force);
    void set(s_player_trait_weapons const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    e_damage_modifier_percentage_setting get_damage_modifier_percentage_setting(void) const { return m_damage_modifier.get_value_direct(); }
    float get_damage_modifier_percentage(void) const;
    void set_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force);
    void set_damage_modifier_percentage(float value, bool force);

    e_damage_modifier_percentage_setting get_melee_damage_modifier_percentage_setting(void) const { return m_melee_damage_modifier.get_value_direct(); }
    float get_melee_damage_modifier_percentage(void) const;
    void set_melee_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force);
    void set_melee_damage_modifier_percentage(float value, bool force);

    char get_initial_primary_weapon_absolute_index(void) const { return m_initial_primary_weapon_absolute_index; }
    long get_initial_primary_weapon(void) const;
    void set_initial_primary_weapon(long primary_weapon, bool force);
    void set_initial_primary_weapon_absolute_index(char absolute_index, bool force);

    char get_initial_secondary_weapon_absolute_index(void) const { return m_initial_secondary_weapon_absolute_index; }
    long get_initial_secondary_weapon(void) const;
    void set_initial_secondary_weapon(long secondary_weapon, bool force);
    void set_initial_secondary_weapon_absolute_index(char absolute_index, bool force);

    char get_initial_equipment_absolute_index(void) const { return m_initial_equipment_absolute_index; }
    long get_initial_equipment(void) const;
    void set_initial_equipment(long equipment, bool force);
    void set_initial_equipment_absolute_index(char absolute_index, bool force);

    e_grenade_count_setting get_initial_grenade_count_setting(void) const { return m_initial_grenade_count_setting; }
    void set_initial_grenade_count_setting(e_grenade_count_setting setting, bool force);

    e_boolean_trait get_recharging_grenades_setting(void) const { return m_recharging_grenades_setting; }
    bool get_recharging_grenades(void) const;
    void set_recharging_grenades_setting(e_boolean_trait setting, bool force);
    void set_recharging_grenades(bool value, bool force);

    e_infinite_ammo_setting get_infinite_ammo_setting(void) const { return m_infinite_ammo_setting; }
    void set_infinite_ammo_setting(e_infinite_ammo_setting setting, bool force);
    bool infinite_ammo_enabled(void) const;

    e_boolean_trait get_weapon_pickup_setting(void) const { return m_weapon_pickup_setting; }
    bool get_weapon_pickup_allowed(void) const;
    void set_weapon_pickup_allowed_setting(e_boolean_trait setting, bool force);
    void set_weapon_pickup_allowed(bool value, bool force);

    e_boolean_trait get_equipment_drop_setting(void) const { return m_equipment_drop_setting; }
    bool get_equipment_drop(void) const;
    void set_equipment_drop_setting(e_boolean_trait setting, bool force);
    void set_equipment_drop(bool value, bool force);

    e_boolean_trait get_infinite_equipment_setting(void) const { return m_infinite_equipment_setting; }
    bool get_infinite_equipment(void) const;
    void set_infinite_equipment_setting(e_boolean_trait setting, bool force);
    void set_infinite_equipment(bool value, bool force);

    e_equipment_usage_setting get_equipment_usage_setting(void) const { return m_equipment_usage_setting; }
    void set_equipment_usage_setting(e_equipment_usage_setting setting, bool force);
    bool is_equipment_available(void) const;

    bool equivalent(c_player_trait_weapons const * other) const
    {
        return get_damage_modifier_percentage_setting() == other->get_damage_modifier_percentage_setting() &&
            get_melee_damage_modifier_percentage_setting() == other->get_melee_damage_modifier_percentage_setting() &&
            get_initial_primary_weapon_absolute_index() == other->get_initial_primary_weapon_absolute_index() &&
            get_initial_secondary_weapon_absolute_index() == other->get_initial_secondary_weapon_absolute_index() &&
            get_initial_grenade_count_setting() == other->get_initial_grenade_count_setting() &&
            get_recharging_grenades_setting() == other->get_recharging_grenades_setting() &&
            get_infinite_ammo_setting() == other->get_infinite_ammo_setting() &&
            get_weapon_pickup_setting() == other->get_weapon_pickup_setting() &&
            get_equipment_drop_setting() == other->get_equipment_drop_setting() &&
            get_equipment_usage_setting() == other->get_equipment_usage_setting() &&
            get_infinite_equipment_setting() == other->get_infinite_equipment_setting();
    }

private:
    c_damage_modifier_option m_damage_modifier; // 0x0
    c_damage_modifier_option m_melee_damage_modifier; // 0x1
    c_boolean_trait m_recharging_grenades_setting; // 0x2
    c_boolean_trait m_weapon_pickup_setting; // 0x3
    c_grenade_count_setting m_initial_grenade_count_setting; // 0x4
    c_infinite_ammo_setting m_infinite_ammo_setting; // 0x5
    c_equipment_usage_setting m_equipment_usage_setting; // 0x6
    c_boolean_trait m_equipment_drop_setting; // 0x7
    c_boolean_trait m_infinite_equipment_setting; // 0x8
    char m_initial_primary_weapon_absolute_index; // 0x9
    char m_initial_secondary_weapon_absolute_index; // 0xA
    char m_initial_equipment_absolute_index; // 0xB
};

struct s_player_trait_movement
{
    c_player_speed_option m_speed; // 0x0
    c_player_gravity_option m_gravity; // 0x1
    c_vehicle_usage_setting m_vehicle_usage_setting; // 0x2
    c_double_jump_setting m_double_jump_setting; // 0x3
    long m_jump_modifier; // 0x4
};

class c_player_trait_movement :
    public s_player_trait_movement
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_trait_movement const * traits, bool force);
    void set(s_player_trait_movement const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    e_player_speed_setting get_speed_setting(void) const { return m_speed.get_value_direct(); }
    float get_speed(void) const;
    void set_speed_setting(e_player_speed_setting setting, bool force);
    void set_speed(float value, bool force);

    e_player_gravity_setting get_gravity_setting(void) const { return m_gravity.get_value_direct(); }
    float get_gravity(void) const;
    void set_gravity_setting(e_player_gravity_setting setting, bool force);
    void set_gravity(float value, bool force);

    e_vehicle_usage_setting get_vehicle_usage_setting(void) const { return m_vehicle_usage_setting; }
    void set_vehicle_usage_setting(e_vehicle_usage_setting setting, bool force);

    e_double_jump_settings get_double_jump_setting(void) const { return m_double_jump_setting; }
    bool is_double_jump_enabled(void) const { return m_double_jump_setting == _double_jump_on || m_double_jump_setting == _double_jump_on_plus_lunge; }
    bool is_triple_jump_enabled(void) const { return m_double_jump_setting == _double_jump_on_plus_lunge; }
    void set_double_jump_setting(e_double_jump_settings setting, bool force);

    long get_jump_modifier_setting(void) const { return m_jump_modifier; }
    float get_jump_modifier(void) const { return m_jump_modifier / 100.0f; }
    void set_jump_modifier(long jump_modifier, bool force);

    bool equivalent(c_player_trait_movement const * other) const
    {
        return get_speed_setting() == other->get_speed_setting() &&
            get_gravity_setting() == other->get_gravity_setting() &&
            get_vehicle_usage_setting() == other->get_vehicle_usage_setting() &&
            get_double_jump_setting() == other->get_double_jump_setting() &&
            get_jump_modifier() == other->get_jump_modifier();
    }
};

struct s_player_trait_appearance
{
    c_active_camo_setting m_active_camo_setting; // 0x0
    c_waypoint_setting m_waypoint_setting; // 0x1
    c_waypoint_setting m_gamertag_setting; // 0x2
    c_aura_setting m_aura_setting; // 0x3
    c_forced_change_color_setting m_forced_change_color_setting; // 0x4
    unsigned char m_pad[3]; // 0x5
};

class c_player_trait_appearance :
    public s_player_trait_appearance
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_trait_appearance const * traits, bool force);
    void set(s_player_trait_appearance const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    e_active_camo_setting get_active_camo_setting(void) const { return m_active_camo_setting; }
    void set_active_camo_setting(e_active_camo_setting setting, bool force);

    e_waypoint_setting get_waypoint_setting(void) const { return m_waypoint_setting; }
    void set_waypoint_setting(e_waypoint_setting setting, bool force);

    e_waypoint_setting get_gamertag_setting(void) const { return m_gamertag_setting; }
    void set_gamertag_setting(e_waypoint_setting setting, bool force);

    e_aura_setting get_aura_setting(void) const { return m_aura_setting; }
    void set_aura_setting(e_aura_setting setting, bool force);

    e_forced_change_color_setting get_forced_change_color_setting(void) const { return m_forced_change_color_setting; }
    void set_forced_change_color_setting(e_forced_change_color_setting setting, bool force);

    bool equivalent(c_player_trait_appearance const * other) const;
};

struct s_player_trait_sensors
{
    c_motion_tracker_setting m_motion_tracker_setting; // 0x0
    c_motion_tracker_range_option m_motion_tracker_range; // 0x1
    c_boolean_trait m_directional_damage_setting; // 0x2
    unsigned char m_pad[1]; // 0x3
};

class c_player_trait_sensors :
    public s_player_trait_sensors
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_trait_sensors const * traits, bool force);
    void set(s_player_trait_sensors const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    e_motion_tracker_setting get_motion_tracker_setting(void) const { return m_motion_tracker_setting; }
    void set_motion_tracker_setting(e_motion_tracker_setting setting, bool force);

    e_motion_tracker_range_setting get_motion_tracker_range_setting(void) const { return m_motion_tracker_range.get_value_direct(); }
    float get_motion_tracker_range_meters(void) const;
    void set_motion_tracker_range_setting(e_motion_tracker_range_setting setting, bool force);
    void set_motion_tracker_range(float value, bool force);

    e_boolean_trait get_directional_damage_setting(void) const { return m_directional_damage_setting; }
    void set_directional_damage_setting(e_boolean_trait setting, bool force);

    bool equivalent(c_player_trait_sensors const * other) const;
};

// each block holds at most one element
struct s_game_engine_player_traits
{
    s_tag_block shield_vitality_traits; // s_player_trait_shield_vitality
    s_tag_block weapons_traits; // s_player_trait_weapons
    s_tag_block movement_traits; // s_player_trait_movement
    s_tag_block appearance_traits; // s_player_trait_appearance
    s_tag_block sensor_traits; // s_player_trait_sensors
};

struct s_game_engine_player_traits_list
{
    long name;
    s_game_engine_player_traits traits;
};

class c_player_traits
{
public:
    void clear(void);
    void set_defaults(void);
    void set(c_player_traits const * traits, bool force);
    void set(s_game_engine_player_traits const * traits, bool force);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_player_trait_shield_vitality const * get_shield_vitality_traits(void) const { return &m_shield_vitality_traits; }
    c_player_trait_shield_vitality * get_shield_vitality_traits_writeable(void) { return &m_shield_vitality_traits; }
    void set_shield_vitality_traits(s_player_trait_shield_vitality const * traits, bool force);
    void set_shield_vitality_traits(c_player_trait_shield_vitality const * traits, bool force);

    c_player_trait_weapons const * get_weapons_traits(void) const { return &m_weapons_traits; }
    c_player_trait_weapons * get_weapons_traits_writeable(void) { return &m_weapons_traits; }
    void set_weapons_traits(s_player_trait_weapons const * traits, bool force);
    void set_weapons_traits(c_player_trait_weapons const * traits, bool force);

    c_player_trait_movement const * get_movement_traits(void) const { return &m_movement_traits; }
    c_player_trait_movement * get_movement_traits_writeable(void) { return &m_movement_traits; }
    void set_movement_traits(s_player_trait_movement const * traits, bool force);
    void set_movement_traits(c_player_trait_movement const * traits, bool force);

    c_player_trait_appearance const * get_appearance_traits(void) const { return &m_appearance_traits; }
    c_player_trait_appearance * get_appearance_traits_writeable(void) { return &m_appearance_traits; }
    void set_appearance_traits(s_player_trait_appearance const * traits, bool force);
    void set_appearance_traits(c_player_trait_appearance const * traits, bool force);

    c_player_trait_sensors const * get_sensor_traits(void) const { return &m_sensor_traits; }
    c_player_trait_sensors * get_sensor_traits_writeable(void) { return &m_sensor_traits; }
    void set_sensor_traits(s_player_trait_sensors const * traits, bool force);
    void set_sensor_traits(c_player_trait_sensors const * traits, bool force);

    bool equivalent(c_player_traits const * other) const;

private:
    c_player_trait_shield_vitality m_shield_vitality_traits; // 0x0
    c_player_trait_weapons m_weapons_traits; // 0xC
    c_player_trait_movement m_movement_traits; // 0x18
    c_player_trait_appearance m_appearance_traits; // 0x20
    c_player_trait_sensors m_sensor_traits; // 0x28
};

struct s_encoding_visitor
{
    s_encoding_visitor(c_bitstream * packet) :
        m_packet(packet)
    {
    }

    template<typename t_option>
    void visit(t_option const * option)
    {
        option->encode(m_packet);
    }

    template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
    void visit(c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> const * value)
    {
        m_packet->write_enum("enum", *value);
    }

    c_bitstream * m_packet;
};

struct s_decoding_visitor
{
    s_decoding_visitor(c_bitstream * packet) :
        m_packet(packet)
    {
    }

    template<typename t_option>
    void visit(t_option * option)
    {
        option->decode(m_packet);
    }

    template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
    void visit(c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> * value)
    {
        m_packet->read_enum("enum", value);
    }

    c_bitstream * m_packet;
};

/* ---------- prototypes */

extern bool multiplayer_weapon_index_is_valid(char absolute_index);
extern bool multiplayer_equipment_index_is_valid(char absolute_index);
extern long grenade_count_setting_get_frag_count(c_grenade_count_setting setting);
extern long grenade_count_setting_get_plasma_count(c_grenade_count_setting setting);
extern e_grenade_count_setting grenades_get_grenade_count_setting(long frag_count, long plasma_count);

/* ---------- globals */

/* ---------- public code */

template<typename t_traits, typename t_visitor>
void player_trait_shield_vitality_accept_visitor(t_traits * traits, t_visitor * visitor)
{
    visitor->visit(&traits->m_damage_resistance);
    visitor->visit(&traits->m_body_multiplier);
    visitor->visit(&traits->m_body_recharge_rate);
    visitor->visit(&traits->m_shield_multiplier);
    visitor->visit(&traits->m_shield_recharge_rate);
    visitor->visit(&traits->m_overshield_recharge_rate);
    visitor->visit(&traits->m_headshot_immunity_setting);
    visitor->visit(&traits->m_vampirism);
    visitor->visit(&traits->m_assassination_immunity_setting);
    visitor->visit(&traits->m_deathless_setting);
}

// the value of a setting, or the option's default value while the setting is still unchanged
template<typename t_option>
float get_nullable_enumerated_real(t_option const * option, typename t_option::t_interface_type unchanged_value)
{
    float result;
    if (option->get_value_direct() == unchanged_value)
    {
        t_option default_option;
        default_option.initialize();
        result = default_option.get_value();
    }
    else
    {
        result = option->get_value();
    }
    return result;
}

template<typename t_option>
void set_nullable_real_option(t_option * option, typename t_option::t_interface_type value, bool force, typename t_option::t_interface_type unchanged_value)
{
    if (value >= t_option::k_minimum_value && value <= t_option::k_maximum_value)
    {
        if (value != unchanged_value || force)
        {
            option->set_value_direct(value);
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait: value %d out of range [%d, %d] for option %s",
            value, t_option::k_minimum_value, t_option::k_maximum_value, option->get_name());
        if (force)
        {
            option->set_value_direct(unchanged_value);
        }
    }
}

#endif // __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__
