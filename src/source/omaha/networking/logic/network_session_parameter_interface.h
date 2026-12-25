#pragma once
#ifndef __NETWORK_SESSION_PARAMETER_INTERFACE_H__
#define __NETWORK_SESSION_PARAMETER_INTERFACE_H__

/* ---------- headers */

#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_game.h"

/* ---------- constants */

enum e_network_game_start_mode;

/* ---------- definitions */

struct s_saved_film_description;

/* ---------- prototypes */

extern bool network_squad_session_can_set_game_settings(void);
extern bool network_squad_session_set_start_mode(e_network_game_start_mode start_mode);
extern void network_squad_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id, char * scenario_path);
extern bool network_squad_session_set_map(e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path);
extern bool network_squad_session_set_hopper(unsigned short hopper_identifier);
extern bool network_squad_session_set_matchmaking_preferences(t_matchmaking_preference_flags preferences);
extern unsigned short network_squad_session_get_hopper(void);
extern long network_squad_session_get_hopper_xlast_index(void);
extern t_matchmaking_preference_flags network_squad_session_get_matchmaking_search_preference(void);
extern bool network_squad_session_set_simulation_protocol(e_network_game_simulation_protocol simulation_protocol);
extern bool network_squad_session_set_ui_game_mode(e_gui_game_mode game_mode);
extern bool network_squad_session_set_map_variant(c_map_variant const * map_variant);
extern bool network_squad_session_set_game_variant(c_game_variant const * game_variant);

extern e_network_game_start_mode network_squad_session_get_start_mode(void);
extern bool network_squad_session_set_session_privacy_mode(e_network_session_privacy privacy_mode);
extern e_network_game_privacy network_squad_session_get_game_privacy_mode(void);
extern e_network_session_privacy network_squad_session_get_session_privacy_mode(void);
extern bool network_squad_session_get_closed(void);
extern bool network_squad_session_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool network_squad_session_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics);
extern long network_squad_session_get_matchmaking_tip(void);
extern bool network_squad_session_set_matchmaking_tip(long matchmaking_tip_index);
extern bool network_squad_session_end_game(void);
extern long network_squad_session_get_countdown_timer(void);
extern e_network_game_countdown_delayed_reason network_squad_session_get_countdown_delayed_reason(void);
extern long network_squad_session_get_countdown_delayed_culprit(void);
extern long network_squad_session_get_percent_loaded(void);
extern bool network_squad_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id);
extern bool network_squad_session_set_film(s_saved_film_description const * film);
extern e_campaign_difficulty_level network_squad_session_get_campaign_difficulty(void);
extern bool network_squad_session_set_campaign_difficulty(e_campaign_difficulty_level campaign_difficulty);
extern bool network_squad_session_controls_coop_game_options(bool * out_is_host);
extern bool network_squad_session_set_coop_game_options(e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path, short insertion_point, s_campaign_armaments * campaign_armaments, unsigned __int64 game_instance);
extern bool network_squad_session_set_active_skulls(c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls);
extern e_campaign_metagame_scoring network_squad_session_get_campaign_metagame_scoring(void);
extern bool network_squad_session_set_campaign_metagame_scoring(e_campaign_metagame_scoring metagame_scoring);
extern bool network_squad_session_set_campaign_insertion_point(short insertion_point);
extern s_saved_film_description const * network_squad_session_get_film(void);
extern c_game_variant const * network_squad_session_get_game_variant(void);
extern bool network_squad_session_game_variant_change_request_in_flight(void);
extern bool network_squad_session_game_variant_incoming(void);
extern c_map_variant const * network_squad_session_get_map_variant(void);
extern c_flags<e_game_skulls, unsigned long, k_game_skulls_count> network_squad_session_get_active_skulls(void);
extern short network_squad_session_get_campaign_insertion_point(void);
extern e_gui_game_mode network_squad_session_get_ui_game_mode(void);
extern bool network_interactive_session_request_campaign_quit(e_network_session_request_campaign_quit_reason quit_reason, long channel_index);
extern bool network_interactive_session_get_campaign_quit(void);
extern c_game_variant const * network_interactive_session_get_game_variant(void);
extern void network_interactive_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id, char * scenario_path);

extern bool network_squad_session_set_map(enum e_campaign_id campaign_id, enum e_map_id map_id, char const * scenario_path);
extern bool network_squad_session_set_campaign_difficulty(enum e_campaign_difficulty_level campaign_difficulty);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETER_INTERFACE_H__
