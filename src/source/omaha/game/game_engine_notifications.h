#pragma once
#ifndef __GAME_ENGINE_NOTIFICATIONS_H__
#define __GAME_ENGINE_NOTIFICATIONS_H__

/* ---------- headers */

#include "omaha\game\game_allegiance.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum e_output_user_index;

/* ---------- definitions */

class c_game_team;
struct s_damage_reporting_info;

/* ---------- prototypes */

extern void game_engine_reset_respawn_stagger_variables(void);
extern void game_engine_handle_deleted_object(long object_index);
extern void game_engine_unit_entered_vehicle(long unit_index, long vehicle_index);
extern void game_engine_unit_exited_vehicle(long unit_index, long vehicle_index);
extern void game_engine_player_nearby_item(long player_index, long item_index);
extern void game_engine_player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire);
extern void game_engine_handle_incident_begin(void);
extern void game_engine_handle_incident_end(void);
extern void game_engine_handle_incident(long incident_name, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info);
extern void game_engine_setup_player_for_respawn(long player_index);
extern void game_engine_object_killed(long object_index, long killing_player_index, long killing_object_index, c_game_team const & team, s_damage_reporting_info const & damage_reporting_info);
extern void game_engine_player_fired_weapon(long firing_player_index);
extern short game_engine_notify_shot_fired(long player_index, s_damage_reporting_info const & damage_reporting_info);
extern void game_engine_notify_shot_hit_player(long shooting_player_index, long shot_player_index, short shot_id);
extern void game_engine_player_added(long player_index);
extern void game_engine_player_activated(long player_index);
extern void game_engine_player_left(long player_index);
extern void game_engine_player_rejoined(long player_index);
extern void game_engine_player_deleted(long player_index);
extern void game_engine_player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b);
extern void game_engine_player_changed_indices(long player_old_index, long player_new_index);
extern void game_engine_player_connecting_to_game(long player_index, bool connecting);
extern void game_engine_player_prepare_to_change_team(long player_index, e_multiplayer_team team_index);
extern void game_engine_player_changed_names(long player_index, wchar_t const * old_name, wchar_t const * new_name);
extern void game_engine_player_changed_teams(long player_index, e_multiplayer_team old_team_index, e_multiplayer_team new_team_index);
extern void game_engine_player_changed_handicap_levels(long player_index, short old_handicap_level, short new_handicap_level);
extern void game_engine_user_has_new_unit_index(e_output_user_index user_index, long unit_index, bool keep_faded);
extern void game_engine_prepare_for_tag_reload(void);
extern void game_engine_test_general_event(long event_index);
extern void game_engine_test_flavor_event(long event_index);
extern void game_engine_handle_tag_changes(void);


/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_NOTIFICATIONS_H__

