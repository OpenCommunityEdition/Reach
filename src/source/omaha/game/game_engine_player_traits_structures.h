#pragma once
#ifndef __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__
#define __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__

/* ---------- headers */

/* ---------- constants */

enum e_damage_resistance_percentage_setting
{
};

enum e_shield_recharge_rate_percentage_setting
{
};

enum e_vampirism_percentage_setting
{
};

enum e_boolean_trait
{
};

enum e_shield_multiplier_setting
{
};

enum e_active_camo_setting
{
};

enum e_waypoint_setting
{
};

enum e_aura_setting
{
};

enum e_forced_change_color_setting
{
};

enum e_motion_tracker_setting
{
};

enum e_motion_tracker_range_setting
{
};

/* ---------- definitions */

class c_bitstream;
struct s_game_engine_player_traits;

class c_player_trait_shield_vitality
{
public:
    e_damage_resistance_percentage_setting get_damage_resistance_percentage_setting(void) const;
    e_shield_recharge_rate_percentage_setting get_body_recharge_rate_percentage_setting(void) const;
    e_shield_recharge_rate_percentage_setting get_shield_recharge_rate_percentage_setting(void) const;
    e_shield_recharge_rate_percentage_setting get_overshield_recharge_rate_percentage_setting(void) const;
    e_vampirism_percentage_setting get_vampirism_percentage_setting(void) const;
    e_boolean_trait get_headshot_immunity_setting(void) const;
    e_shield_multiplier_setting get_body_multiplier_setting(void) const;
    e_shield_multiplier_setting get_shield_multiplier_setting(void) const;
    e_boolean_trait get_assassination_immunity_setting(void) const;
    e_boolean_trait get_deathless_setting(void) const;
    bool equivalent(c_player_trait_shield_vitality const * other) const;

private:
    unsigned char m_data[0x0C];
};

class c_player_trait_weapons
{
public:
    bool equivalent(c_player_trait_weapons const * other) const;

private:
    unsigned char m_data[0x0C];
};

class c_player_trait_movement
{
public:
    bool equivalent(c_player_trait_movement const * other) const;

private:
    unsigned char m_data[0x08];
};

class c_player_trait_appearance
{
public:
    e_active_camo_setting get_active_camo_setting(void) const;
    e_waypoint_setting get_waypoint_setting(void) const;
    e_waypoint_setting get_gamertag_setting(void) const;
    e_aura_setting get_aura_setting(void) const;
    e_forced_change_color_setting get_forced_change_color_setting(void) const;
    bool equivalent(c_player_trait_appearance const * other) const;

private:
    unsigned char m_data[0x08];
};

class c_player_trait_sensors
{
public:
    e_motion_tracker_setting get_motion_tracker_setting(void) const;
    e_motion_tracker_range_setting get_motion_tracker_range_setting(void) const;
    e_boolean_trait get_directional_damage_setting(void) const;
    bool equivalent(c_player_trait_sensors const * other) const;

private:
    unsigned char m_data[0x04];
};

class c_player_traits
{
public:
    c_player_traits(void);
    void clear(void);
    void set(c_player_traits const * traits, bool force);
    void set(s_game_engine_player_traits const * traits, bool force);
    bool equivalent(c_player_traits const * other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    c_player_trait_shield_vitality const * get_shield_vitality_traits(void) const;
    c_player_trait_weapons const * get_weapons_traits(void) const;
    c_player_trait_movement const * get_movement_traits(void) const;
    c_player_trait_appearance const * get_appearance_traits(void) const;
    c_player_trait_sensors const * get_sensor_traits(void) const;

private:
    c_player_trait_shield_vitality m_shield_vitality_traits;
    c_player_trait_weapons m_weapons_traits;
    c_player_trait_movement m_movement_traits;
    c_player_trait_appearance m_appearance_traits;
    c_player_trait_sensors m_sensor_traits;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_PLAYER_TRAITS_STRUCTURES_H__
