/* ---------- headers */

#include "blamlib\game_variant_macro_hell.h"
#include "omaha\game\game_variant.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_text_value_pair_parameter_type c_game_variant::get_expected_game_engine_setting_parameter_type(e_game_variant_parameter parameter)
{
    e_text_value_pair_parameter_type result;

    switch (parameter)
    {
#define GAME_VARIANT_BOOLEAN_PARAMETER(type, param, object, getter, setter) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_INTEGER_PARAMETER(type, param, object, getter, setter, setting_type) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_STRING_ID_PARAMETER(type, param, object, getter, setter) \
    case param: result = _string_id_value; break;

#define GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER(type, param, player_traits, trait_group, getter, setter, setting_type) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER(type, param, player_traits, trait_group, getter, setter) \
    case param: result = _string_id_value; break;

#define GAME_VARIANT_EQUIPMENT_USAGE_PARAMETER(type, param, player_traits) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_ROUND_SKULL_PARAMETER(type, param, survival_variant, round_index, skull) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER(type, param, survival_variant, round_index, skull) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_WAVE_DROPSHIP_PARAMETER(type, param, survival_variant, wave_index) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_WAVE_SQUAD_ADVANCE_TYPE_PARAMETER(type, param, survival_variant, wave_index) \
    case param: result = _integer_value; break;

#define GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER(type, param, survival_variant, wave_index, squad_index) \
    case param: result = _string_id_value; break;

#define GAME_VARIANT_LOADOUT(loadout_palette, loadout_index)

    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_misc_score_to_win_round, 0, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_misc_teams, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_misc_round_reset_map, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_misc_round_time_limit, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_misc_sudden_death_time_limit, 0, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_misc_perfection_enabled, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_misc_round_limit, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_misc_early_win_count, 0, 0, 0, 0)
    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETERS(0, respawn, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_social_observers, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_social_team_changing, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_social_friendly_fire, 0, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_social_betrayal_booting, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_social_enemy_voice, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_social_open_channel_voice, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_social_dead_player_voice, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_grenades, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_equipment, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_turrets, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_shortcuts, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_powerups, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_game_map_indestructible_vehicles, 0, 0, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, player, 0)
    GAME_VARIANT_STRING_ID_PARAMETER(0, _game_variant_parameter_game_map_weapon_set, 0, 0, 0)
    GAME_VARIANT_STRING_ID_PARAMETER(0, _game_variant_parameter_game_map_vehicle_set, 0, 0, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, red_powerup, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, blue_powerup, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, yellow_powerup, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_map_red_powerup_duration, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_map_blue_powerup_duration, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_game_map_yellow_powerup_duration, 0, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_sandbox_open_voice_channel, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_sandbox_enter_editor_mode, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_sandbox_respawn_time, 0, 0, 0, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, sandbox_editor, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, megalo_custom_1, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, megalo_custom_2, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, megalo_custom_3, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, megalo_custom_4, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, template, 0)
    GAME_VARIANT_AI_TRAITS_PARAMETERS(0, template, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_survival_enable_scenario_hazards, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_survival_enable_weapon_drops, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_survival_enable_ammo_crates, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_survival_generator_defend_all, 0, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_survival_generator_random_spawn, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_game_difficulty, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_set_count, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_bonus_lives_awarded, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_bonus_target, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_spartan_lives_on_elite_death, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_extra_life_score_target, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_shared_team_life_count, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_elite_life_count, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_maximum_lives, 0, 0, 0, 0)
    GAME_VARIANT_INTEGER_PARAMETER(0, _game_variant_parameter_survival_generator_count, 0, 0, 0, 0)
    GAME_VARIANT_RESPAWN_OPTIONS_PARAMETERS(0, elite_respawn, 0, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, spartan_player_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, elite_player_traits, 0)
    GAME_VARIANT_AI_TRAITS_PARAMETERS(0, survival_ai_traits, 0)
    GAME_VARIANT_ROUND_PARAMETERS(0, survival_round_0, 0, 0)
    GAME_VARIANT_ROUND_PARAMETERS(0, survival_round_1, 0, 1)
    GAME_VARIANT_ROUND_PARAMETERS(0, survival_round_2, 0, 2)
    GAME_VARIANT_BONUS_ROUND_PARAMETERS(0, survival_bonus_wave, 0, 3)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, red_skull_spartan_player_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, red_skull_elite_player_traits, 0)
    GAME_VARIANT_AI_TRAITS_PARAMETERS(0, red_skull_ai_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, yellow_skull_spartan_player_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, yellow_skull_elite_player_traits, 0)
    GAME_VARIANT_AI_TRAITS_PARAMETERS(0, yellow_skull_ai_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, blue_skull_spartan_player_traits, 0)
    GAME_VARIANT_PLAYER_TRAITS_PARAMETERS(0, blue_skull_elite_player_traits, 0)
    GAME_VARIANT_AI_TRAITS_PARAMETERS(0, blue_skull_ai_traits, 0)
    GAME_VARIANT_ROUND_PARAMETERS(0, survival_round_template, 0, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_spartan_loadouts_enabled, 0, 0, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, spartan_loadouts_tier1, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, spartan_loadouts_tier2, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, spartan_loadouts_tier3, 0)
    GAME_VARIANT_BOOLEAN_PARAMETER(0, _game_variant_parameter_elite_loadouts_enabled, 0, 0, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, elite_loadouts_tier1, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, elite_loadouts_tier2, 0)
    GAME_VARIANT_LOADOUT_PALETTE_PARAMETERS(0, elite_loadouts_tier3, 0)

#undef GAME_VARIANT_LOADOUT
#undef GAME_VARIANT_WAVE_SQUAD_TYPE_PARAMETER
#undef GAME_VARIANT_WAVE_SQUAD_ADVANCE_TYPE_PARAMETER
#undef GAME_VARIANT_WAVE_DROPSHIP_PARAMETER
#undef GAME_VARIANT_BONUS_ROUND_SKULL_PARAMETER
#undef GAME_VARIANT_ROUND_SKULL_PARAMETER
#undef GAME_VARIANT_EQUIPMENT_USAGE_PARAMETER
#undef GAME_VARIANT_PLAYER_TRAIT_STRING_ID_PARAMETER
#undef GAME_VARIANT_PLAYER_TRAIT_INTEGER_PARAMETER
#undef GAME_VARIANT_STRING_ID_PARAMETER
#undef GAME_VARIANT_INTEGER_PARAMETER
#undef GAME_VARIANT_BOOLEAN_PARAMETER

    default:
        result = static_cast<e_text_value_pair_parameter_type>(NONE);
        break;
    }

    return result;
}
