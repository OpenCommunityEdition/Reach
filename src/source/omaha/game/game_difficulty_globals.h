#pragma once
#ifndef __GAME_DIFFICULTY_GLOBALS_H__
#define __GAME_DIFFICULTY_GLOBALS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"

/* ---------- constants */

enum e_game_difficulty_value
{
    _game_difficulty_enemy_damage_scale = 0,
    _game_difficulty_enemy_vitality_scale,
    _game_difficulty_enemy_shield_scale,
    _game_difficulty_enemy_recharge_scale,
    _game_difficulty_friend_damage_scale,
    _game_difficulty_friend_vitality_scale,
    _game_difficulty_friend_shield_scale,
    _game_difficulty_friend_recharge_scale,
    _game_difficulty_infection_form_toughness,
    _game_difficulty_health_unused6,
    _game_difficulty_rate_of_fire_scale,
    _game_difficulty_fire_projectile_error_scale,
    _game_difficulty_burst_error_scale,
    _game_difficulty_new_target_delay_scale,
    _game_difficulty_burst_separation_delay_scale,
    _game_difficulty_target_tracking_bonus,
    _game_difficulty_target_leading_bonus,
    _game_difficulty_overcharge_chance_scale,
    _game_difficulty_special_fire_delay_scale,
    _game_difficulty_projectile_guidance_vs_player_scale,
    _game_difficulty_melee_delay_bonus,
    _game_difficulty_melee_delay_scale,
    _game_difficulty_fire_unused6,
    _game_difficulty_grenade_chance_scale,
    _game_difficulty_grenade_timer_scale,
    _game_difficulty_grenade_unused1,
    _game_difficulty_grenade_unused2,
    _game_difficulty_grenade_unused3,
    _game_difficulty_major_normal_placement,
    _game_difficulty_major_few_placement,
    _game_difficulty_major_many_placement,
    _game_difficulty_ram_player_chance,
    _game_difficulty_unused2,
    _game_difficulty_unused3,
    _game_difficulty_unused4,
    NUMBER_OF_GAME_DIFFICULTY_VALUES,
};

enum e_game_coop_difficulty_multipliers
{
    _game_coop_difficulty_shield_recharge_delay = 0,
    _game_coop_difficulty_shield_recharge_timer,
    _game_coop_difficulty_grenade_dive_chance,
    _game_coop_difficulty_armor_lock_chance,
    _game_coop_difficulty_evasion_danger_threshold,
    _game_coop_difficulty_evasion_delay_timer,
    _game_coop_difficulty_evasion_chance,
    _game_coop_difficulty_burst_duration,
    _game_coop_difficulty_burst_separation,
    _game_coop_difficulty_damage_modifier,
    _game_coop_difficulty_projectile_speed,
    k_game_coop_difficulty_value_count,
};

enum e_game_coop_difficulty_level
{
    _game_coop_difficulty_level_two_player = 0,
    _game_coop_difficulty_level_four_player,
    _game_coop_difficulty_level_six_player,
    k_game_coop_difficulty_level_count,
};

/* ---------- definitions */

struct s_game_globals_difficulty_information
{
    float values[NUMBER_OF_GAME_DIFFICULTY_VALUES][k_campaign_difficulty_levels_count];
    unsigned char pad_230[0x54];
};

struct s_game_globals_coop_difficulty_information
{
    float values[k_game_coop_difficulty_value_count][k_game_coop_difficulty_level_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_DIFFICULTY_GLOBALS_H__
