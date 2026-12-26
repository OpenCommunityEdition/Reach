#pragma once
#ifndef __GAME_VARIANT_MACRO_HELL_H__
#define __GAME_VARIANT_MACRO_HELL_H__

/* ---------- headers */

/* ---------- constants */

/* the equipment usage parameter has one value past e_equipment_usage_setting: enabled, and never used up */
enum
{
    k_equipment_usage_parameter_infinite = 4
};

enum
{
    k_survival_waves_per_round = 5,
    k_survival_bonus_wave_index = 15
};

/* the parameters each group of settings adds to e_game_variant_parameter */

#define GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_shld_dmg_resistance, \
    _game_variant_parameter_##name##_body_multiplier, \
    _game_variant_parameter_##name##_body_recharge_rate, \
    _game_variant_parameter_##name##_shld_multiplier, \
    _game_variant_parameter_##name##_shld_recharge_rate, \
    _game_variant_parameter_##name##_overshld_recharge_rate, \
    _game_variant_parameter_##name##_headshot_immunity, \
    _game_variant_parameter_##name##_assassination_immunity, \
    _game_variant_parameter_##name##_deathless, \
    _game_variant_parameter_##name##_vampirism, \
    _game_variant_parameter_##name##_dmg_modifier_percentage, \
    _game_variant_parameter_##name##_melee_dmg_modifier_percentage, \
    _game_variant_parameter_##name##_initial_primary_weapon, \
    _game_variant_parameter_##name##_initial_secondary_weapon, \
    _game_variant_parameter_##name##_initial_equipment, \
    _game_variant_parameter_##name##_initial_grenade_count, \
    _game_variant_parameter_##name##_recharging_grenades, \
    _game_variant_parameter_##name##_infinite_ammo, \
    _game_variant_parameter_##name##_infinite_equipment, \
    _game_variant_parameter_##name##_weapon_pickup, \
    _game_variant_parameter_##name##_equipment_usage, \
    _game_variant_parameter_##name##_equipment_drops, \
    _game_variant_parameter_##name##_walking_speed, \
    _game_variant_parameter_##name##_personal_gravity, \
    _game_variant_parameter_##name##_vehicle_use, \
    _game_variant_parameter_##name##_jump_modifier, \
    _game_variant_parameter_##name##_double_jump, \
    _game_variant_parameter_##name##_motion_tracker, \
    _game_variant_parameter_##name##_motion_tracker_range, \
    _game_variant_parameter_##name##_directional_damage, \
    _game_variant_parameter_##name##_waypoint, \
    _game_variant_parameter_##name##_active_camo, \
    _game_variant_parameter_##name##_visual, \
    _game_variant_parameter_##name##_forced_change_colors, \
    _game_variant_parameter_##name##_gamertag_visibility

#define GAME_VARIANT_RESPAWN_OPTIONS_PARAMETER_NAMES(name) \
    _game_variant_parameter_game_##name##_inherit_timer, \
    _game_variant_parameter_game_##name##_with_teammate, \
    _game_variant_parameter_game_##name##_at_location, \
    _game_variant_parameter_game_##name##_on_kill, \
    _game_variant_parameter_game_##name##_lives_per_round, \
    _game_variant_parameter_game_##name##_team_lives_per_round, \
    _game_variant_parameter_game_##name##_respawn_time, \
    _game_variant_parameter_game_##name##_suicide_penalty, \
    _game_variant_parameter_game_##name##_betrayal_penalty, \
    _game_variant_parameter_game_##name##_growth, \
    _game_variant_parameter_game_##name##_initial_loadout_selection_time, \
    _game_variant_parameter_game_##name##_traits_duration, \
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(name)

#define GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_vision, \
    _game_variant_parameter_##name##_hearing, \
    _game_variant_parameter_##name##_luck, \
    _game_variant_parameter_##name##_weapon, \
    _game_variant_parameter_##name##_grenades, \
    _game_variant_parameter_##name##_equipment_drop, \
    _game_variant_parameter_##name##_ai_assassination_immunity, \
    _game_variant_parameter_##name##_ai_headshot_immunity, \
    _game_variant_parameter_##name##_ai_damage_resistance, \
    _game_variant_parameter_##name##_ai_damage_modifier

#define GAME_VARIANT_SKULLS_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_skull0, \
    _game_variant_parameter_##name##_skull1, \
    _game_variant_parameter_##name##_skull2, \
    _game_variant_parameter_##name##_skull3, \
    _game_variant_parameter_##name##_skull4, \
    _game_variant_parameter_##name##_skull5, \
    _game_variant_parameter_##name##_skull6, \
    _game_variant_parameter_##name##_skull7, \
    _game_variant_parameter_##name##_skull8, \
    _game_variant_parameter_##name##_skull9, \
    _game_variant_parameter_##name##_skull10, \
    _game_variant_parameter_##name##_skull11, \
    _game_variant_parameter_##name##_skull12, \
    _game_variant_parameter_##name##_skull13, \
    _game_variant_parameter_##name##_skull14, \
    _game_variant_parameter_##name##_skull15, \
    _game_variant_parameter_##name##_skull16, \
    _game_variant_parameter_##name##_skull17

#define GAME_VARIANT_WAVE_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_delivered_via_dropship, \
    _game_variant_parameter_##name##_wave_squad_advance_type, \
    _game_variant_parameter_##name##_squad_type0, \
    _game_variant_parameter_##name##_squad_type1, \
    _game_variant_parameter_##name##_squad_type2, \
    _game_variant_parameter_##name##_squad_type3, \
    _game_variant_parameter_##name##_squad_type4, \
    _game_variant_parameter_##name##_squad_type5, \
    _game_variant_parameter_##name##_squad_type6, \
    _game_variant_parameter_##name##_squad_type7, \
    _game_variant_parameter_##name##_squad_type8, \
    _game_variant_parameter_##name##_squad_type9, \
    _game_variant_parameter_##name##_squad_type10, \
    _game_variant_parameter_##name##_squad_type11

#define GAME_VARIANT_ROUND_PARAMETER_NAMES(name) \
    GAME_VARIANT_SKULLS_PARAMETER_NAMES(name), \
    GAME_VARIANT_WAVE_PARAMETER_NAMES(name##_initial_wave), \
    GAME_VARIANT_WAVE_PARAMETER_NAMES(name##_primary_wave), \
    GAME_VARIANT_WAVE_PARAMETER_NAMES(name##_boss_wave)

#define GAME_VARIANT_BONUS_ROUND_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_duration, \
    GAME_VARIANT_SKULLS_PARAMETER_NAMES(name), \
    GAME_VARIANT_WAVE_PARAMETER_NAMES(name)

#define GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name) \
    _game_variant_parameter_##name##_enabled, \
    _game_variant_parameter_##name##_name, \
    _game_variant_parameter_##name##_primary, \
    _game_variant_parameter_##name##_secondary, \
    _game_variant_parameter_##name##_equipment, \
    _game_variant_parameter_##name##_grenades

#define GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(name) \
    GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name##_loadout0), \
    GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name##_loadout1), \
    GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name##_loadout2), \
    GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name##_loadout3), \
    GAME_VARIANT_LOADOUT_PARAMETER_NAMES(name##_loadout4)

enum e_game_variant_parameter
{
    _game_variant_parameter_game_misc_score_to_win_round = 0,
    _game_variant_parameter_game_misc_teams,
    _game_variant_parameter_game_misc_round_reset_map,
    _game_variant_parameter_game_misc_round_time_limit,
    _game_variant_parameter_game_misc_sudden_death_time_limit,
    _game_variant_parameter_game_misc_perfection_enabled,
    _game_variant_parameter_game_misc_round_limit,
    _game_variant_parameter_game_misc_early_win_count,
    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETER_NAMES(respawn),
    _game_variant_parameter_game_social_observers,
    _game_variant_parameter_game_social_team_changing,
    _game_variant_parameter_game_social_friendly_fire,
    _game_variant_parameter_game_social_betrayal_booting,
    _game_variant_parameter_game_social_enemy_voice,
    _game_variant_parameter_game_social_open_channel_voice,
    _game_variant_parameter_game_social_dead_player_voice,
    _game_variant_parameter_game_map_grenades,
    _game_variant_parameter_game_map_equipment,
    _game_variant_parameter_game_map_turrets,
    _game_variant_parameter_game_map_shortcuts,
    _game_variant_parameter_game_map_powerups,
    _game_variant_parameter_game_map_indestructible_vehicles,
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(player),
    _game_variant_parameter_game_map_weapon_set,
    _game_variant_parameter_game_map_vehicle_set,
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(red_powerup),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(blue_powerup),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(yellow_powerup),
    _game_variant_parameter_game_map_red_powerup_duration,
    _game_variant_parameter_game_map_blue_powerup_duration,
    _game_variant_parameter_game_map_yellow_powerup_duration,
    _game_variant_parameter_sandbox_open_voice_channel,
    _game_variant_parameter_sandbox_enter_editor_mode,
    _game_variant_parameter_sandbox_respawn_time,
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(sandbox_editor),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(megalo_custom_1),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(megalo_custom_2),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(megalo_custom_3),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(megalo_custom_4),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(template),
    GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(template),
    _game_variant_parameter_survival_enable_scenario_hazards,
    _game_variant_parameter_survival_enable_weapon_drops,
    _game_variant_parameter_survival_enable_ammo_crates,
    _game_variant_parameter_survival_generator_defend_all,
    _game_variant_parameter_survival_generator_random_spawn,
    _game_variant_parameter_survival_game_difficulty,
    _game_variant_parameter_survival_set_count,
    _game_variant_parameter_survival_bonus_lives_awarded,
    _game_variant_parameter_survival_bonus_target,
    _game_variant_parameter_survival_spartan_lives_on_elite_death,
    _game_variant_parameter_survival_extra_life_score_target,
    _game_variant_parameter_survival_shared_team_life_count,
    _game_variant_parameter_survival_elite_life_count,
    _game_variant_parameter_survival_maximum_lives,
    _game_variant_parameter_survival_generator_count,
    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETER_NAMES(elite_respawn),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(spartan_player_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(elite_player_traits),
    GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(survival_ai_traits),
    GAME_VARIANT_ROUND_PARAMETER_NAMES(survival_round_0),
    GAME_VARIANT_ROUND_PARAMETER_NAMES(survival_round_1),
    GAME_VARIANT_ROUND_PARAMETER_NAMES(survival_round_2),
    GAME_VARIANT_BONUS_ROUND_PARAMETER_NAMES(survival_bonus_wave),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(red_skull_spartan_player_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(red_skull_elite_player_traits),
    GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(red_skull_ai_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(yellow_skull_spartan_player_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(yellow_skull_elite_player_traits),
    GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(yellow_skull_ai_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(blue_skull_spartan_player_traits),
    GAME_VARIANT_PLAYER_TRAITS_PARAMETER_NAMES(blue_skull_elite_player_traits),
    GAME_VARIANT_AI_TRAITS_PARAMETER_NAMES(blue_skull_ai_traits),
    GAME_VARIANT_ROUND_PARAMETER_NAMES(survival_round_template),
    _game_variant_parameter_spartan_loadouts_enabled,
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(spartan_loadouts_tier1),
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(spartan_loadouts_tier2),
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(spartan_loadouts_tier3),
    _game_variant_parameter_elite_loadouts_enabled,
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(elite_loadouts_tier1),
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(elite_loadouts_tier2),
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETER_NAMES(elite_loadouts_tier3),

    k_number_of_game_variant_parameters
};

/* The switch cases of each group of settings. The .cpp that expands these defines what one
   parameter does:
     GAME_VARIANT_BOOLEAN_PARAMETER(type, parameter, object, getter, setter)
     GAME_VARIANT_INTEGER_PARAMETER(type, parameter, object, getter, setter, setting_type)
     GAME_VARIANT_STRING_ID_PARAMETER(type, parameter, object, getter, setter)
     GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER(type, parameter, player_traits, trait_group, getter, setter, setting_type)
     GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER(type, parameter, player_traits, trait_group, getter, setter)
     GAME_VARIANT_EQUIPMENT_USAGE_PARAMETER(type, parameter, player_traits)
     GAME_VARIANT_ROUND_SKULL_PARAMETER(type, parameter, survival_variant, round_index, skull)
     GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER(type, parameter, survival_variant, round_index, skull)
     GAME_VARIANT_WAVE_DROPSHIP_PARAMETER(type, parameter, survival_variant, wave_index)
     GAME_VARIANT_WAVE_SQUAD_ADVANCE_TYPE_PARAMETER(type, parameter, survival_variant, wave_index)
     GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER(type, parameter, survival_variant, wave_index, squad_index)
     GAME_VARIANT_LOADOUT(loadout_palette, loadout_index) */

#define GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, name, player_traits) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_shld_dmg_resistance, player_traits, shield_vitality, get_damage_resistance_percentage_setting, set_damage_resistance_percentage_setting, e_damage_resistance_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_body_multiplier, player_traits, shield_vitality, get_body_multiplier_setting, set_body_multiplier_setting, e_shield_multiplier_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_body_recharge_rate, player_traits, shield_vitality, get_body_recharge_rate_percentage_setting, set_body_recharge_rate_percentage_setting, e_shield_recharge_rate_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_shld_multiplier, player_traits, shield_vitality, get_shield_multiplier_setting, set_shield_multiplier_setting, e_shield_multiplier_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_shld_recharge_rate, player_traits, shield_vitality, get_shield_recharge_rate_percentage_setting, set_shield_recharge_rate_percentage_setting, e_shield_recharge_rate_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_overshld_recharge_rate, player_traits, shield_vitality, get_overshield_recharge_rate_percentage_setting, set_overshield_recharge_rate_percentage_setting, e_shield_recharge_rate_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_headshot_immunity, player_traits, shield_vitality, get_headshot_immunity_setting, set_headshot_immunity_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_assassination_immunity, player_traits, shield_vitality, get_assassination_immunity_setting, set_assassination_immunity_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_deathless, player_traits, shield_vitality, get_deathless_setting, set_deathless_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_vampirism, player_traits, shield_vitality, get_vampirism_percentage_setting, set_vampirism_percentage_setting, e_vampirism_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_dmg_modifier_percentage, player_traits, weapons, get_damage_modifier_percentage_setting, set_damage_modifier_percentage_setting, e_damage_modifier_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_melee_dmg_modifier_percentage, player_traits, weapons, get_melee_damage_modifier_percentage_setting, set_melee_damage_modifier_percentage_setting, e_damage_modifier_percentage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER((type), _game_variant_parameter_##name##_initial_primary_weapon, player_traits, weapons, get_initial_primary_weapon, set_initial_primary_weapon) \
    GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER((type), _game_variant_parameter_##name##_initial_secondary_weapon, player_traits, weapons, get_initial_secondary_weapon, set_initial_secondary_weapon) \
    GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER((type), _game_variant_parameter_##name##_initial_equipment, player_traits, weapons, get_initial_equipment, set_initial_equipment) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_initial_grenade_count, player_traits, weapons, get_initial_grenade_count_setting, set_initial_grenade_count_setting, e_grenade_count_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_recharging_grenades, player_traits, weapons, get_recharging_grenades_setting, set_recharging_grenades_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_infinite_ammo, player_traits, weapons, get_infinite_ammo_setting, set_infinite_ammo_setting, e_infinite_ammo_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_infinite_equipment, player_traits, weapons, get_infinite_equipment_setting, set_infinite_equipment_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_weapon_pickup, player_traits, weapons, get_weapon_pickup_setting, set_weapon_pickup_allowed_setting, e_boolean_trait) \
    GAME_VARIANT_EQUIPMENT_USAGE_PARAMETER(type, _game_variant_parameter_##name##_equipment_usage, player_traits) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_equipment_drops, player_traits, weapons, get_equipment_drop_setting, set_equipment_drop_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_walking_speed, player_traits, movement, get_speed_setting, set_speed_setting, e_player_speed_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_personal_gravity, player_traits, movement, get_gravity_setting, set_gravity_setting, e_player_gravity_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_vehicle_use, player_traits, movement, get_vehicle_usage_setting, set_vehicle_usage_setting, e_vehicle_usage_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_jump_modifier, player_traits, movement, get_jump_modifier_setting, set_jump_modifier, long) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_double_jump, player_traits, movement, get_double_jump_setting, set_double_jump_setting, e_double_jump_settings) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_motion_tracker, player_traits, sensor, get_motion_tracker_setting, set_motion_tracker_setting, e_motion_tracker_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_motion_tracker_range, player_traits, sensor, get_motion_tracker_range_setting, set_motion_tracker_range_setting, e_motion_tracker_range_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_directional_damage, player_traits, sensor, get_directional_damage_setting, set_directional_damage_setting, e_boolean_trait) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_active_camo, player_traits, appearance, get_active_camo_setting, set_active_camo_setting, e_active_camo_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_waypoint, player_traits, appearance, get_waypoint_setting, set_waypoint_setting, e_waypoint_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_visual, player_traits, appearance, get_aura_setting, set_aura_setting, e_aura_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_forced_change_colors, player_traits, appearance, get_forced_change_color_setting, set_forced_change_color_setting, e_forced_change_color_setting) \
    GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_gamertag_visibility, player_traits, appearance, get_gamertag_setting, set_gamertag_setting, e_waypoint_setting)

#define GAME_VARIANT_RESPAWN_OPTIONS_PARAMETERS(type, name, respawn_options, respawn_player_traits) \
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_##name##_inherit_timer, respawn_options, get_inherit_respawn_time_enabled, set_inherit_respawn_time_enabled) \
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_##name##_with_teammate, respawn_options, get_respawn_with_teammate_enabled, set_respawn_with_teammate_enabled) \
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_##name##_at_location, respawn_options, get_respawn_at_location_enabled, set_respawn_at_location_enabled) \
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_##name##_on_kill, respawn_options, get_respawn_on_kills_enabled, set_respawn_on_kills_enabled) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_lives_per_round, respawn_options, get_lives_per_round, set_lives_per_round, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_team_lives_per_round, respawn_options, get_team_lives_per_round, set_team_lives_per_round, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_respawn_time, respawn_options, get_respawn_time_seconds_setting, set_respawn_time_seconds, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_suicide_penalty, respawn_options, get_suicide_penalty_seconds, set_suicide_penalty_seconds, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_betrayal_penalty, respawn_options, get_betrayal_penalty_seconds, set_betrayal_penalty_seconds, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_growth, respawn_options, get_respawn_growth_seconds, set_respawn_growth_seconds, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_initial_loadout_selection_time, respawn_options, get_initial_loadout_selection_time_seconds, set_initial_loadout_selection_time_seconds, unsigned char) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_##name##_traits_duration, respawn_options, get_respawn_player_traits_duration_seconds, set_respawn_player_traits_duration_seconds, unsigned char) \
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, name, respawn_player_traits)

#define GAME_VARIANT_AI_TRAITS_PARAMETERS(type, name, ai_traits) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_vision, ai_traits, get_vision_traits_setting, set_vision_traits_setting, e_ai_trait_vision) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_hearing, ai_traits, get_sound_traits_setting, set_sound_traits_setting, e_ai_trait_sound) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_luck, ai_traits, get_luck_traits_setting, set_luck_traits_setting, e_ai_trait_luck) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_weapon, ai_traits, get_weapon_traits_setting, set_weapon_traits_setting, e_ai_trait_weapon) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_grenades, ai_traits, get_grenade_traits_setting, set_grenade_traits_setting, e_ai_trait_grenade) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_equipment_drop, ai_traits, get_equipment_drop_setting, set_equipment_drop_setting, e_boolean_trait) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_ai_assassination_immunity, ai_traits, get_assassination_immunity_setting, set_assassination_immunity_setting, e_boolean_trait) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_ai_headshot_immunity, ai_traits, get_headshot_immunity_setting, set_headshot_immunity_setting, e_boolean_trait) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_ai_damage_resistance, ai_traits, get_damage_resistance_percentage_setting, set_damage_resistance_percentage_setting, e_damage_resistance_percentage_setting) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_ai_damage_modifier, ai_traits, get_damage_modifier_percentage_setting, set_damage_modifier_percentage_setting, e_damage_modifier_percentage_setting)

#define GAME_VARIANT_ROUND_SKULLS_PARAMETERS(type, name, survival_variant, round_index) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull0, survival_variant, round_index, 0) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull1, survival_variant, round_index, 1) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull2, survival_variant, round_index, 2) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull3, survival_variant, round_index, 3) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull4, survival_variant, round_index, 4) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull5, survival_variant, round_index, 5) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull6, survival_variant, round_index, 6) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull7, survival_variant, round_index, 7) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull8, survival_variant, round_index, 8) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull9, survival_variant, round_index, 9) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull10, survival_variant, round_index, 10) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull11, survival_variant, round_index, 11) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull12, survival_variant, round_index, 12) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull13, survival_variant, round_index, 13) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull14, survival_variant, round_index, 14) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull15, survival_variant, round_index, 15) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull16, survival_variant, round_index, 16) \
    GAME_VARIANT_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull17, survival_variant, round_index, 17)

#define GAME_VARIANT_BONUS_ROUND_SKULLS_PARAMETERS(type, name, survival_variant, round_index) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull0, survival_variant, round_index, 0) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull1, survival_variant, round_index, 1) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull2, survival_variant, round_index, 2) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull3, survival_variant, round_index, 3) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull4, survival_variant, round_index, 4) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull5, survival_variant, round_index, 5) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull6, survival_variant, round_index, 6) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull7, survival_variant, round_index, 7) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull8, survival_variant, round_index, 8) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull9, survival_variant, round_index, 9) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull10, survival_variant, round_index, 10) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull11, survival_variant, round_index, 11) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull12, survival_variant, round_index, 12) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull13, survival_variant, round_index, 13) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull14, survival_variant, round_index, 14) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull15, survival_variant, round_index, 15) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull16, survival_variant, round_index, 16) \
    GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER((type), _game_variant_parameter_##name##_skull17, survival_variant, round_index, 17)

#define GAME_VARIANT_WAVE_SQUAD_TYPES_PARAMETERS(type, name, survival_variant, wave_index) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type0, survival_variant, wave_index, 0) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type1, survival_variant, wave_index, 1) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type2, survival_variant, wave_index, 2) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type3, survival_variant, wave_index, 3) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type4, survival_variant, wave_index, 4) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type5, survival_variant, wave_index, 5) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type6, survival_variant, wave_index, 6) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type7, survival_variant, wave_index, 7) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type8, survival_variant, wave_index, 8) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type9, survival_variant, wave_index, 9) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type10, survival_variant, wave_index, 10) \
    GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER((type), _game_variant_parameter_##name##_squad_type11, survival_variant, wave_index, 11)

#define GAME_VARIANT_WAVE_PARAMETERS(type, name, survival_variant, wave_index) \
    GAME_VARIANT_WAVE_DROPSHIP_PARAMETER((type), _game_variant_parameter_##name##_delivered_via_dropship, survival_variant, wave_index) \
    GAME_VARIANT_WAVE_SQUAD_ADVANCE_TYPE_PARAMETER((type), _game_variant_parameter_##name##_wave_squad_advance_type, survival_variant, wave_index) \
    GAME_VARIANT_WAVE_SQUAD_TYPES_PARAMETERS((type), name, survival_variant, wave_index)

#define GAME_VARIANT_ROUND_PARAMETERS(type, name, survival_variant, round_index) \
    GAME_VARIANT_ROUND_SKULLS_PARAMETERS((type), name, survival_variant, round_index) \
    GAME_VARIANT_WAVE_PARAMETERS((type), name##_initial_wave, survival_variant, (round_index) * k_survival_waves_per_round) \
    GAME_VARIANT_WAVE_PARAMETERS((type), name##_primary_wave, survival_variant, (round_index) * k_survival_waves_per_round + 1) \
    GAME_VARIANT_WAVE_PARAMETERS((type), name##_boss_wave, survival_variant, (round_index) * k_survival_waves_per_round + k_survival_waves_per_round - 1)

#define GAME_VARIANT_BONUS_ROUND_PARAMETERS(type, name, survival_variant, round_index) \
    GAME_VARIANT_INTEGER_PARAMETER((type), _game_variant_parameter_##name##_duration, survival_variant, get_bonus_round_duration, set_bonus_round_duration, short) \
    GAME_VARIANT_BONUS_ROUND_SKULLS_PARAMETERS((type), name, survival_variant, round_index) \
    GAME_VARIANT_WAVE_PARAMETERS((type), name, survival_variant, k_survival_bonus_wave_index)

#define GAME_VARIANT_LOADOUT_PARAMETERS(type, name, loadout) \
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_##name##_enabled, loadout, get_enabled, set_enabled) \
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_##name##_name, loadout, get_name, set_name) \
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_##name##_primary, loadout, get_initial_primary_weapon, set_initial_primary_weapon) \
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_##name##_secondary, loadout, get_initial_secondary_weapon, set_initial_secondary_weapon) \
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_##name##_equipment, loadout, get_initial_equipment, set_initial_equipment) \
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_##name##_grenades, loadout, get_initial_grenade_count_setting, set_initial_grenade_count_setting, e_grenade_count_setting)

#define GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, name, loadout_palette) \
    GAME_VARIANT_LOADOUT_PARAMETERS((type), name##_loadout0, GAME_VARIANT_LOADOUT(loadout_palette, 0)) \
    GAME_VARIANT_LOADOUT_PARAMETERS((type), name##_loadout1, GAME_VARIANT_LOADOUT(loadout_palette, 1)) \
    GAME_VARIANT_LOADOUT_PARAMETERS((type), name##_loadout2, GAME_VARIANT_LOADOUT(loadout_palette, 2)) \
    GAME_VARIANT_LOADOUT_PARAMETERS((type), name##_loadout3, GAME_VARIANT_LOADOUT(loadout_palette, 3)) \
    GAME_VARIANT_LOADOUT_PARAMETERS((type), name##_loadout4, GAME_VARIANT_LOADOUT(loadout_palette, 4))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_VARIANT_MACRO_HELL_H__

