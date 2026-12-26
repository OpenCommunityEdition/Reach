#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_variant_macro_hell_set.cpp"

/* ---------- headers */

#include "omaha\game\game_variant_macro_hell_set.h"
#include "blamlib\game_engine_survival_traits.h"
#include "blamlib\game_variant_macro_hell.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_variant.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"

/* ---------- constants */

/* ---------- definitions */

#define GAME_VARIANT_BOOLEAN_PARAMETER(type, parameter, object, getter, setter) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (object)->setter(value != 0); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_INTEGER_PARAMETER(type, parameter, object, getter, setter, setting_type) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (object)->setter(static_cast<setting_type>(value)); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_STRING_ID_PARAMETER(type, parameter, object, getter, setter) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_string_id_value); \
        (object)->setter(value); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER(type, parameter, player_traits, trait_group, getter, setter, setting_type) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (player_traits)->get_##trait_group##_traits_writeable()->setter(static_cast<setting_type>(value), true); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER(type, parameter, player_traits, trait_group, getter, setter) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_string_id_value); \
        (player_traits)->get_##trait_group##_traits_writeable()->setter(value, true); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_EQUIPMENT_USAGE_PARAMETER(type, parameter, player_traits) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        set_equipment_usage_setting(player_traits, value); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_ROUND_SKULL_PARAMETER(type, parameter, survival_variant, round_index, skull) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (survival_variant)->set_round_skull(round_index, static_cast<e_game_skulls>(skull), value != 0); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER(type, parameter, survival_variant, round_index, skull) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (survival_variant)->set_bonus_round_skull(round_index, static_cast<e_game_skulls>(skull), value != 0); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_WAVE_DROPSHIP_PARAMETER(type, parameter, survival_variant, wave_index) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (survival_variant)->set_wave_uses_dropship(wave_index, value != 0); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_WAVE_SQUAD_ADVANCE_TYPE_PARAMETER(type, parameter, survival_variant, wave_index) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_integer_value); \
        (survival_variant)->set_wave_squad_advance_type(wave_index, static_cast<e_wave_squad_advance_type>(value)); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER(type, parameter, survival_variant, wave_index, squad_index) \
    case parameter: \
    { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, (type)==_string_id_value); \
        (survival_variant)->set_wave_squad_type_name(wave_index, squad_index, value); \
        success = true; \
        break; \
    }

#define GAME_VARIANT_LOADOUT(loadout_palette, loadout_index) (loadout_palette)->get_loadout_writeable(loadout_index)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void set_equipment_usage_setting(c_player_traits * player_traits, long value)
{
    if (value == k_equipment_usage_parameter_infinite)
    {
        player_traits->get_weapons_traits_writeable()->set_equipment_usage_setting(_equipment_usage_on, true);
        player_traits->get_weapons_traits_writeable()->set_infinite_equipment(true, true);
    }
    else
    {
        player_traits->get_weapons_traits_writeable()->set_equipment_usage_setting(static_cast<e_equipment_usage_setting>(value), true);
        player_traits->get_weapons_traits_writeable()->set_infinite_equipment(false, true);
    }
}

bool c_game_variant::set_game_engine_setting(e_game_variant_parameter parameter, e_text_value_pair_parameter_type type, long value)
{
    bool success = false;
    switch (parameter)
    {
#line 311
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_score_to_win_round, get_active_variant_writeable(), get_score_to_win_round, set_score_to_win_round, long)

    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_misc_teams, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_teams_enabled, set_teams_enabled)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_round_reset_map, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_round_reset_setting, set_round_reset_setting, c_game_engine_miscellaneous_options::e_round_reset)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_round_time_limit, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_round_time_limit_minutes, set_round_time_limit_minutes, unsigned char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_sudden_death_time_limit, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_sudden_death_time_limit, set_sudden_death_time_limit, long)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_misc_perfection_enabled, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_perfection_enabled, set_perfection_enabled)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_round_limit, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_round_limit, set_round_limit, unsigned char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_misc_early_win_count, get_active_variant_writeable()->get_miscellaneous_options_writeable(), get_early_victory_win_count, set_early_victory_win_count, unsigned char)

    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETERS(type, respawn, get_active_variant_writeable()->get_respawn_options_writeable(), get_active_variant_writeable()->get_respawn_options_writeable()->get_respawn_player_traits_writeable())

    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_observers, get_active_variant_writeable()->get_social_options_writeable(), get_observers_enabled, set_observers_enabled)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_social_team_changing, get_active_variant_writeable()->get_social_options_writeable(), get_team_changing_setting, set_team_changing_setting, e_team_changing_type)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_friendly_fire, get_active_variant_writeable()->get_social_options_writeable(), get_friendly_fire_enabled, set_friendly_fire_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_betrayal_booting, get_active_variant_writeable()->get_social_options_writeable(), get_betrayal_booting_enabled, set_betrayal_booting_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_enemy_voice, get_active_variant_writeable()->get_social_options_writeable(), get_enemy_voice_enabled, set_enemy_voice_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_open_channel_voice, get_active_variant_writeable()->get_social_options_writeable(), get_open_channel_voice_enabled, set_open_channel_voice_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_social_dead_player_voice, get_active_variant_writeable()->get_social_options_writeable(), get_dead_player_voice_enabled, set_dead_player_voice_enabled)

    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_grenades, get_active_variant_writeable()->get_map_override_options_writeable(), get_grenades_on_map_enabled, set_grenades_on_map_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_equipment, get_active_variant_writeable()->get_map_override_options_writeable(), get_equipment_on_map_enabled, set_equipment_on_map_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_turrets, get_active_variant_writeable()->get_map_override_options_writeable(), get_turrets_on_map_enabled, set_turrets_on_map_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_shortcuts, get_active_variant_writeable()->get_map_override_options_writeable(), get_shortcuts_on_map_enabled, set_shortcuts_on_map_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_powerups, get_active_variant_writeable()->get_map_override_options_writeable(), get_powerups_on_map_enabled, set_powerups_on_map_enabled)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_game_map_indestructible_vehicles, get_active_variant_writeable()->get_map_override_options_writeable(), get_indestructible_vehicles_enabled, set_indestructible_vehicles_enabled)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, player, get_active_variant_writeable()->get_map_override_options_writeable()->get_base_player_traits_writeable())
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_game_map_weapon_set, get_active_variant_writeable()->get_map_override_options_writeable(), get_weapon_set, set_weapon_set)
    GAME_VARIANT_STRING_ID_PARAMETER(type, _game_variant_parameter_game_map_vehicle_set, get_active_variant_writeable()->get_map_override_options_writeable(), get_vehicle_set, set_vehicle_set)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, red_powerup, get_active_variant_writeable()->get_map_override_options_writeable()->get_red_powerup_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, blue_powerup, get_active_variant_writeable()->get_map_override_options_writeable()->get_blue_powerup_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, yellow_powerup, get_active_variant_writeable()->get_map_override_options_writeable()->get_yellow_powerup_traits_writeable())
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_map_red_powerup_duration, get_active_variant_writeable()->get_map_override_options_writeable(), get_red_powerup_duration_seconds, set_red_powerup_duration_seconds, unsigned char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_map_blue_powerup_duration, get_active_variant_writeable()->get_map_override_options_writeable(), get_blue_powerup_duration_seconds, set_blue_powerup_duration_seconds, unsigned char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_game_map_yellow_powerup_duration, get_active_variant_writeable()->get_map_override_options_writeable(), get_yellow_powerup_duration_seconds, set_yellow_powerup_duration_seconds, unsigned char)

    // sandbox
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_sandbox_open_voice_channel, get_sandbox_variant_writeable(), get_open_channel_voice, set_open_channel_voice)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_sandbox_enter_editor_mode, get_sandbox_variant_writeable(), get_edit_mode, set_edit_mode, c_game_engine_sandbox_variant::e_sandbox_edit_mode_settings)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_sandbox_respawn_time, get_sandbox_variant_writeable(), get_respawn_time, set_respawn_time, short)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, sandbox_editor, get_sandbox_variant_writeable()->get_player_traits_writeable())

    // megalo
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, megalo_custom_1, get_custom_variant_writeable()->get_player_traits(0))
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, megalo_custom_2, get_custom_variant_writeable()->get_player_traits(1))
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, megalo_custom_3, get_custom_variant_writeable()->get_player_traits(2))
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, megalo_custom_4, get_custom_variant_writeable()->get_player_traits(3))

    // survival
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_survival_enable_scenario_hazards, get_survival_variant_writeable(), get_enable_scenario_hazards, set_enable_scenario_hazards)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_survival_enable_weapon_drops, get_survival_variant_writeable(), get_enable_weapon_drops, set_enable_weapon_drops)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_survival_enable_ammo_crates, get_survival_variant_writeable(), get_enable_ammo_crates, set_enable_ammo_crates)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_survival_generator_defend_all, get_survival_variant_writeable(), get_generator_defend_all, set_generator_defend_all)
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_survival_generator_random_spawn, get_survival_variant_writeable(), get_generator_random_spawn, set_generator_random_spawn)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_game_difficulty, get_survival_variant_writeable(), get_campaign_difficulty_level, set_campaign_difficulty_level, e_campaign_difficulty_level)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_set_count, get_survival_variant_writeable(), get_set_count, set_set_count, unsigned char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_bonus_lives_awarded, get_survival_variant_writeable(), get_bonus_lives_awarded, set_bonus_lives_awarded, char)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_bonus_target, get_survival_variant_writeable(), get_bonus_target, set_bonus_target, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_spartan_lives_on_elite_death, get_survival_variant_writeable(), get_bonus_lives_on_elite_player_death, set_bonus_lives_on_elite_player_death, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_extra_life_score_target, get_survival_variant_writeable(), get_extra_life_score_target, set_extra_life_score_target, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_shared_team_life_count, get_survival_variant_writeable(), get_shared_team_life_count, set_shared_team_life_count, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_elite_life_count, get_survival_variant_writeable(), get_elite_life_count, set_elite_life_count, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_maximum_lives, get_survival_variant_writeable(), get_maximum_lives, set_maximum_lives, short)
    GAME_VARIANT_INTEGER_PARAMETER(type, _game_variant_parameter_survival_generator_count, get_survival_variant_writeable(), get_generator_count, set_generator_count, short)
    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETERS(type, elite_respawn, get_survival_variant_writeable()->get_elite_respawn_options_writeable(), get_survival_variant_writeable()->get_elite_respawn_options_writeable()->get_respawn_player_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, spartan_player_traits, get_survival_variant_writeable()->get_spartan_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, elite_player_traits, get_survival_variant_writeable()->get_elite_traits_writeable())
    GAME_VARIANT_AI_TRAITS_PARAMETERS(type, survival_ai_traits, get_survival_variant_writeable()->get_ai_traits_writeable())
    GAME_VARIANT_ROUND_PARAMETERS(type, survival_round_0, get_survival_variant_writeable(), 0)
    GAME_VARIANT_ROUND_PARAMETERS(type, survival_round_1, get_survival_variant_writeable(), 1)
    GAME_VARIANT_ROUND_PARAMETERS(type, survival_round_2, get_survival_variant_writeable(), 2)
    GAME_VARIANT_BONUS_ROUND_PARAMETERS(type, survival_bonus_wave, get_survival_variant_writeable(), 0)
    // survival custom skulls
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, red_skull_spartan_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(0)->get_spartan_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, red_skull_elite_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(0)->get_elite_traits_writeable())
    GAME_VARIANT_AI_TRAITS_PARAMETERS(type, red_skull_ai_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(0)->get_ai_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, yellow_skull_spartan_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(1)->get_spartan_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, yellow_skull_elite_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(1)->get_elite_traits_writeable())
    GAME_VARIANT_AI_TRAITS_PARAMETERS(type, yellow_skull_ai_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(1)->get_ai_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, blue_skull_spartan_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(2)->get_spartan_traits_writeable())
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(type, blue_skull_elite_player_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(2)->get_elite_traits_writeable())
    GAME_VARIANT_AI_TRAITS_PARAMETERS(type, blue_skull_ai_traits, get_survival_variant_writeable()->get_custom_skull_traits_writeable(2)->get_ai_traits_writeable())
    // loadouts
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_spartan_loadouts_enabled, get_active_variant_writeable()->get_loadout_traits_writeable(), get_spartan_loadouts_enabled, set_spartan_loadouts_enabled)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, spartan_loadouts_tier1, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_spartan_tier_1))
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, spartan_loadouts_tier2, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_spartan_tier_2))
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, spartan_loadouts_tier3, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_spartan_tier_3))
    GAME_VARIANT_BOOLEAN_PARAMETER(type, _game_variant_parameter_elite_loadouts_enabled, get_active_variant_writeable()->get_loadout_traits_writeable(), get_elite_loadouts_enabled, set_elite_loadouts_enabled)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, elite_loadouts_tier1, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_elite_tier_1))
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, elite_loadouts_tier2, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_elite_tier_2))
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(type, elite_loadouts_tier3, get_active_variant_writeable()->get_loadout_traits_writeable()->get_loadout_palette_writeable(_loadout_palette_type_elite_tier_3))
    default:
        generate_event(_event_warning, "game_engine: no code support for game variant parameter '%d'", parameter);
        break;
    }
    return success;
}

/* ---------- private code */
