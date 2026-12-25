#pragma once
#ifndef __GAME_GRIEF_H__
#define __GAME_GRIEF_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_identifier;
struct s_player_configuration;

/* ---------- prototypes */

extern void game_grief_initialize(void);
extern void game_grief_initialize_for_new_map(void);
extern void game_grief_dispose(void);
extern void game_grief_reset(void);
extern bool game_grief_should_log_player(long player_index);
extern bool game_grief_should_penalize_player(long player_index);
extern bool game_grief_is_matchmade_game(void);
extern bool game_grief_is_ranked_matchmaking(void);
extern void game_grief_force_social_matchmaking(void);
extern void game_grief_force_ranked_matchmaking(void);
extern void game_grief_set_ranked_matchmaking_multiplier(float multiplier);
extern void game_grief_set_social_matchmaking_multiplier(float multiplier);
extern void game_grief_set_custom_game_multiplier(float multiplier);
extern void game_grief_set_objects_in_sphere_radius(float radius);
extern void game_grief_set_ai_multiplier(float multiplier);
extern void game_grief_set_enemy_ai_nearby_multiplier(float multiplier);
extern void game_grief_set_enemy_player_nearby_multiplier(float multiplier);
extern void game_grief_set_same_squad_multiplier(float multiplier);
extern void game_grief_set_shield_damage_base_penalty(float penalty);
extern void game_grief_set_body_damage_base_penalty(float penalty);
extern void game_grief_set_betrayal_base_penalty(float penalty);
extern void game_grief_set_betrayal_boot_cutoff(float cutoff);
extern void game_grief_set_ejection_cutoff(float cutoff);
extern void game_grief_set_betrayal_decay_seconds(float seconds);
extern void game_grief_set_eject_decay_seconds(float seconds);
extern float game_grief_get_betrayal_penalty(void);
extern void game_grief_set_betrayal_penalty(float penalty);
extern bool game_grief_betrayal_penalty_past_griefer_threshold(float penalty);
extern void game_grief_update_global_preferences_betrayal_penalty(float penalty);
extern void game_grief_update_global_prefernces_eviction_penalty(float penalty);
extern void game_grief_dispose_from_old_map(void);
extern void game_grief_update(void);
extern void game_grief_render_debug(void);
extern float game_grief_calculate_penalty_modifier(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type);
extern void game_grief_handle_incident(long incident_type, long betraying_player_index, long betrayed_player_index, s_damage_reporting_info const & damage_reporting_info);
extern void game_grief_record_betrayal(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type);
extern void game_grief_player_damaged_unit(long betraying_player_index, long betrayed_unit_index, s_damage_reporting_info const & damage_reporting_info, bool is_betrayal_damage, float shield_damage, float body_damage);
extern void game_grief_record_custom_penalty(long betraying_player_index, float base_penalty);
extern void game_grief_record_ejection(long ejected_player_index);
extern void game_grief_record_reprieve(void);
extern bool game_grief_can_eject(long player_index);
extern void game_grief_create_ui_for_local_user(e_controller_index betrayed_controller_index, s_player_identifier const * betrayer_player_identifier, s_player_configuration const * betrayer_player_configuration);
extern void game_grief_dismiss_ui_for_local_user(e_controller_index betrayed_controller_index);
extern bool game_grief_get_ui_active_for_local_user(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_GRIEF_H__
