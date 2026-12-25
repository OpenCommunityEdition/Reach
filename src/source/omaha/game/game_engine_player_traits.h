#pragma once
#ifndef __GAME_ENGINE_PLAYER_TRAITS_H__
#define __GAME_ENGINE_PLAYER_TRAITS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_powerups.h"
#include "omaha\game\game_time.h"
#include "omaha\game\players.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\simulation.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum e_damage_resistance_percentage_setting
{
    k_damage_resistance_percentage_setting_count = 16
};

enum e_shield_recharge_rate_percentage_setting
{
    k_shield_recharge_rate_percentage_setting_count = 16
};

enum e_vampirism_percentage_setting
{
    k_vampirism_percentage_setting_count = 16
};

enum e_boolean_trait
{
    k_boolean_trait_count = 3
};

enum e_shield_multiplier_setting
{
    k_shield_multiplier_setting_count = 16
};

enum e_damage_modifier_percentage_setting
{
    k_damage_modifier_percentage_setting_count = 16
};

enum e_grenade_count_setting
{
    k_grenade_count_setting_count = 15
};

enum e_infinite_ammo_setting
{
    k_infinite_ammo_setting_count = 4
};

enum e_equipment_usage_setting
{
    k_equipment_usage_setting_count = 4
};

enum e_player_speed_setting
{
    k_player_speed_setting_count = 16
};

enum e_player_gravity_setting
{
    k_player_gravity_setting_count = 16
};

enum e_vehicle_usage_setting
{
    k_vehicle_usage_setting_count = 9
};

enum e_double_jump_settings
{
    k_double_jump_settings_count = 4
};

enum e_active_camo_setting
{
    k_active_camo_setting_count = 6
};

enum e_waypoint_setting
{
    k_waypoint_setting_count = 4
};

enum e_aura_setting
{
    k_aura_setting_count = 5
};

enum e_forced_change_color_setting
{
    k_forced_change_color_setting_count = 15
};

enum e_motion_tracker_setting
{
    k_motion_tracker_setting_count = 5
};

enum e_motion_tracker_range_setting
{
    k_motion_tracker_range_setting_count = 16
};

enum e_simulation_game_engine_player_update_flags
{
    _simulation_game_engine_player_update_shield_traits_bit = 2,
    _simulation_game_engine_player_update_weapon_traits_bit = 3,
    _simulation_game_engine_player_update_movement_traits_bit = 4,
    _simulation_game_engine_player_update_appearance_traits_bit = 5,
    _simulation_game_engine_player_update_sensor_traits_bit = 6
};

/* ---------- definitions */

struct s_body_recharge_rate_option_metadata
{
    typedef e_shield_recharge_rate_percentage_setting t_enum;
};

struct s_shield_recharge_rate_option_metadata
{
    typedef e_shield_recharge_rate_percentage_setting t_enum;
};

struct s_vampirism_option_metadata
{
    typedef e_vampirism_percentage_setting t_enum;
};

struct s_damage_modifier_option_metadata
{
    typedef e_damage_modifier_percentage_setting t_enum;
};

struct s_player_speed_option_metadata
{
    typedef e_player_speed_setting t_enum;
};

struct s_player_gravity_option_metadata
{
    typedef e_player_gravity_setting t_enum;
};

struct s_motion_tracker_range_option_metadata
{
    typedef e_motion_tracker_range_setting t_enum;
};

template<typename t_metadata>
class c_game_engine_option_real
{
public:
    typename t_metadata::t_enum get_value_direct(void) const
    {
        return static_cast<typename t_metadata::t_enum>(m_value);
    }

private:
    unsigned char m_value;
};

struct s_player_trait_weapons
{
    c_game_engine_option_real<s_damage_modifier_option_metadata> damage_modifier_percentage_setting;
    c_game_engine_option_real<s_damage_modifier_option_metadata> melee_damage_modifier_percentage_setting;
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> recharging_grenades_setting;
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> weapon_pickup_setting;
    c_enum_no_init<e_grenade_count_setting, unsigned char, 0, k_grenade_count_setting_count> initial_grenade_count_setting;
    c_enum_no_init<e_infinite_ammo_setting, unsigned char, 0, k_infinite_ammo_setting_count> infinite_ammo_setting;
    c_enum_no_init<e_equipment_usage_setting, unsigned char, 0, k_equipment_usage_setting_count> equipment_usage_setting;
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> equipment_drop_setting;
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> infinite_equipment_setting;
    unsigned char pad[3];
    long initial_primary_weapon;
    long initial_secondary_weapon;
    long initial_equipment;
};

struct s_game_engine_player_traits;

class c_player_trait_shield_vitality
{
public:
    e_damage_resistance_percentage_setting get_damage_resistance_percentage_setting(void) const;
    void set_damage_resistance_percentage_setting(e_damage_resistance_percentage_setting setting, bool force);
    e_shield_recharge_rate_percentage_setting get_body_recharge_rate_percentage_setting(void) const;
    void set_body_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    e_shield_recharge_rate_percentage_setting get_shield_recharge_rate_percentage_setting(void) const;
    void set_shield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    e_shield_recharge_rate_percentage_setting get_overshield_recharge_rate_percentage_setting(void) const;
    void set_overshield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force);
    e_vampirism_percentage_setting get_vampirism_percentage_setting(void) const;
    void set_vampirism_percentage_setting(e_vampirism_percentage_setting setting, bool force);
    e_boolean_trait get_headshot_immunity_setting(void) const;
    void set_headshot_immunity_setting(e_boolean_trait setting, bool force);
    e_shield_multiplier_setting get_body_multiplier_setting(void) const;
    void set_body_multiplier_setting(e_shield_multiplier_setting setting, bool force);
    e_shield_multiplier_setting get_shield_multiplier_setting(void) const;
    void set_shield_multiplier_setting(e_shield_multiplier_setting setting, bool force);
    e_boolean_trait get_assassination_immunity_setting(void) const;
    void set_assassination_immunity_setting(e_boolean_trait setting, bool force);
    e_boolean_trait get_deathless_setting(void) const;
    void set_deathless_setting(e_boolean_trait setting, bool force);

private:
    unsigned char m_pad_00[2];
    c_game_engine_option_real<s_body_recharge_rate_option_metadata> m_body_recharge_rate_percentage_setting;
    unsigned char m_pad_03;
    c_game_engine_option_real<s_shield_recharge_rate_option_metadata> m_shield_recharge_rate_percentage_setting;
    unsigned char m_pad_05[2];
    c_game_engine_option_real<s_vampirism_option_metadata> m_vampirism_percentage_setting;
    unsigned char m_pad_08[4];
};

class c_player_trait_weapons
{
public:
    void set(c_player_trait_weapons const * traits, bool force);
    void set(s_player_trait_weapons const * traits, bool force);
    bool equivalent(c_player_trait_weapons const * other) const;

    e_damage_modifier_percentage_setting get_damage_modifier_percentage_setting(void) const;
    void set_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force);
    e_damage_modifier_percentage_setting get_melee_damage_modifier_percentage_setting(void) const;
    void set_melee_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force);
    char get_initial_primary_weapon_absolute_index(void) const;
    void set_initial_primary_weapon_absolute_index(char absolute_index, bool force);
    long get_initial_primary_weapon(void) const;
    void set_initial_primary_weapon(long name, bool force);
    char get_initial_secondary_weapon_absolute_index(void) const;
    void set_initial_secondary_weapon_absolute_index(char absolute_index, bool force);
    long get_initial_secondary_weapon(void) const;
    void set_initial_secondary_weapon(long name, bool force);
    char get_initial_equipment_absolute_index(void) const;
    void set_initial_equipment_absolute_index(char absolute_index, bool force);
    long get_initial_equipment(void) const;
    void set_initial_equipment(long name, bool force);
    e_grenade_count_setting get_initial_grenade_count_setting(void) const;
    void set_initial_grenade_count_setting(e_grenade_count_setting setting, bool force);
    e_infinite_ammo_setting get_infinite_ammo_setting(void) const;
    void set_infinite_ammo_setting(e_infinite_ammo_setting setting, bool force);
    e_equipment_usage_setting get_equipment_usage_setting(void) const;
    void set_equipment_usage_setting(e_equipment_usage_setting setting, bool force);
    e_boolean_trait get_equipment_drop_setting(void) const;
    void set_equipment_drop_setting(e_boolean_trait setting, bool force);
    e_boolean_trait get_infinite_equipment_setting(void) const;
    void set_infinite_equipment_setting(e_boolean_trait setting, bool force);
    e_boolean_trait get_recharging_grenades_setting(void) const;
    void set_recharging_grenades_setting(e_boolean_trait setting, bool force);
    e_boolean_trait get_weapon_pickup_setting(void) const;
    void set_weapon_pickup_allowed_setting(e_boolean_trait setting, bool force);

private:
    unsigned char m_pad_00[7];
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> m_equipment_drop_setting;
    c_enum_no_init<e_boolean_trait, unsigned char, 0, k_boolean_trait_count> m_infinite_equipment_setting;
    unsigned char m_pad_09[3];
};

class c_player_trait_movement
{
public:
    void set(c_player_trait_movement const * traits, bool force);
    bool equivalent(c_player_trait_movement const * other) const;

    e_player_speed_setting get_speed_setting(void) const;
    e_player_gravity_setting get_gravity_setting(void) const;
    e_vehicle_usage_setting get_vehicle_usage_setting(void) const;
    e_double_jump_settings get_double_jump_setting(void) const;
    float get_jump_modifier(void) const;

private:
    c_game_engine_option_real<s_player_speed_option_metadata> m_speed_setting;
    c_game_engine_option_real<s_player_gravity_option_metadata> m_gravity_setting;
    unsigned char m_pad_02;
    c_enum_no_init<e_double_jump_settings, unsigned char, 0, k_double_jump_settings_count> m_double_jump_setting;
    unsigned char m_pad_04[4];
};

class c_player_trait_appearance
{
public:
    e_active_camo_setting get_active_camo_setting(void) const;
    void set_active_camo_setting(e_active_camo_setting setting, bool force);
    e_waypoint_setting get_waypoint_setting(void) const;
    void set_waypoint_setting(e_waypoint_setting setting, bool force);
    e_waypoint_setting get_gamertag_setting(void) const;
    void set_gamertag_setting(e_waypoint_setting setting, bool force);
    e_aura_setting get_aura_setting(void) const;
    void set_aura_setting(e_aura_setting setting, bool force);
    e_forced_change_color_setting get_forced_change_color_setting(void) const;
    void set_forced_change_color_setting(e_forced_change_color_setting setting, bool force);

private:
    unsigned char m_pad_00;
    c_enum_no_init<e_waypoint_setting, unsigned char, 0, k_waypoint_setting_count> m_waypoint_setting;
    c_enum_no_init<e_waypoint_setting, unsigned char, 0, k_waypoint_setting_count> m_gamertag_setting;
    unsigned char m_pad_03[5];
};

class c_player_trait_sensors
{
public:
    e_motion_tracker_setting get_motion_tracker_setting(void) const;
    void set_motion_tracker_setting(e_motion_tracker_setting setting, bool force);
    e_motion_tracker_range_setting get_motion_tracker_range_setting(void) const;
    void set_motion_tracker_range_setting(e_motion_tracker_range_setting setting, bool force);

private:
    unsigned char m_pad_00;
    c_game_engine_option_real<s_motion_tracker_range_option_metadata> m_motion_tracker_range_setting;
    unsigned char m_pad_02[2];
};

class c_player_traits
{
public:
    c_player_traits(void);
    void set_defaults(void);
    void set(c_player_traits const * traits, bool force);
    void set(s_game_engine_player_traits const * traits, bool force);
    c_player_trait_shield_vitality const * get_shield_vitality_traits(void) const;
    c_player_trait_shield_vitality * get_shield_vitality_traits_writeable(void);
    c_player_trait_weapons const * get_weapons_traits(void) const;
    c_player_trait_weapons * get_weapons_traits_writeable(void);
    c_player_trait_movement const * get_movement_traits(void) const;
    c_player_trait_movement * get_movement_traits_writeable(void);
    c_player_trait_appearance const * get_appearance_traits(void) const;
    c_player_trait_appearance * get_appearance_traits_writeable(void);
    c_player_trait_sensors const * get_sensor_traits(void) const;
    c_player_trait_sensors * get_sensor_traits_writeable(void);

private:
    c_player_trait_shield_vitality m_shield_vitality_traits;
    c_player_trait_weapons m_weapons_traits;
    c_player_trait_movement m_movement_traits;
    c_player_trait_appearance m_appearance_traits;
    c_player_trait_sensors m_sensor_traits;
};

class c_game_engine
{
public:
    virtual void vfunc_00(void);
    virtual void vfunc_01(void);
    virtual void vfunc_02(void);
    virtual void vfunc_03(void);
    virtual void vfunc_04(void);
    virtual void vfunc_05(void);
    virtual void vfunc_06(void);
    virtual void vfunc_07(void);
    virtual void vfunc_08(void);
    virtual void vfunc_09(void);
    virtual void vfunc_10(void);
    virtual void vfunc_11(void);
    virtual void vfunc_12(void);
    virtual void vfunc_13(void);
    virtual void vfunc_14(void);
    virtual void vfunc_15(void);
    virtual void vfunc_16(void);
    virtual void vfunc_17(void);
    virtual void vfunc_18(void);
    virtual void vfunc_19(void);
    virtual void vfunc_20(void);
    virtual void vfunc_21(void);
    virtual void vfunc_22(void);
    virtual void vfunc_23(void);
    virtual void vfunc_24(void);
    virtual void vfunc_25(void);
    virtual void vfunc_26(void);
    virtual void vfunc_27(void);
    virtual void vfunc_28(void);
    virtual void vfunc_29(void);
    virtual void vfunc_30(void);
    virtual void apply_baseline_traits_for_player(long player_index, c_player_traits * traits) const;
    virtual void apply_game_engine_traits_for_player(long player_index, c_player_traits * traits) const;
};

class c_game_engine_respawn_options
{
public:
    c_player_traits const * get_respawn_player_traits(void) const;
};

class c_game_engine_base_variant
{
public:
    virtual void vfunc_00(void);
    virtual void vfunc_01(void);
    virtual void vfunc_02(void);
    virtual void vfunc_03(void);
    virtual void vfunc_04(void);
    virtual void vfunc_05(void);
    virtual void vfunc_06(void);
    virtual void vfunc_07(void);
    virtual void vfunc_08(void);
    virtual void vfunc_09(void);
    virtual void vfunc_10(void);
    virtual void vfunc_11(void);
    virtual void vfunc_12(void);
    virtual void vfunc_13(void);
    virtual c_game_engine_respawn_options const * get_respawn_options(e_multiplayer_team team) const;
};

class c_game_variant
{
public:
    c_game_engine_base_variant const * get_active_variant(void) const;
};

struct s_game_globals
{
    unsigned char m_pad_00[0x130];
    s_tag_block player_traits;
    unsigned char m_pad_13C[0x230 - 0x13C];
    s_tag_reference multiplayer_globals;
};

/* ---------- prototypes */

extern long game_engine_get_multiplayer_weapon_selection_absolute_index(long name);
extern long game_engine_get_multiplayer_weapon_selection_name(long absolute_index);
extern long game_engine_get_multiplayer_equipment_selection_absolute_index(long name);
extern long game_engine_get_multiplayer_equipment_selection_name(long absolute_index);
extern c_game_engine const * current_game_engine(void);
extern c_game_variant const * current_game_variant(void);
extern s_game_globals * scenario_get_game_globals(void);
extern void equipment_apply_player_traits(long player_index, c_player_traits * traits);
extern long game_get_recently_spawned_grace_period_seconds(e_multiplayer_team team);
extern void game_engine_assemble_player_traits(long player_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_PLAYER_TRAITS_H__
