#pragma once
#ifndef __NETWORK_SESSION_INTERFACE_H__
#define __NETWORK_SESSION_INTERFACE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\main\loading.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_game_countdown_delayed_reason;

enum e_network_lost_connection_type
{
    _network_lost_connection_all_players_signed_out = 0,
    _network_lost_connection_live = 1,
    _network_lost_connection_ethernet = 2,
    k_network_lost_connection_type_count
};

enum e_session_network_message
{
    _session_network_message_guide_opened = 0,
    _session_network_message_guide_closed = 1,
    _session_network_message_2 = 2,
    _session_network_message_network_connection_lost = 3,
    _session_network_message_live_connection_gained = 4,
    _session_network_message_live_connection_lost = 5,
    _session_network_message_all_players_signed_out = 6,
    k_session_network_message_count
};

enum e_network_interface_user_state
{
    _network_interface_user_state_none = 0,
    _network_interface_user_state_valid = 1,
    _network_interface_user_state_zombie = 2,
    _network_interface_user_state_3 = 3,
    _network_interface_user_state_4 = 4,
    _network_interface_user_state_5 = 5,
    _network_interface_user_state_6 = 6,
    _network_interface_user_state_7 = 7,
    _network_interface_user_state_8 = 8,
    _network_interface_user_state_9 = 9,
    _network_interface_user_state_10 = 10,
    _network_interface_user_state_11 = 11,
    _network_interface_user_state_13 = 13,
    k_network_interface_user_state_count
};

enum e_session_property_priority_state
{
    _session_property_priority_interactive_pregame = 0,
    _session_property_priority_background_pregame = 1,
    _session_property_priority_interactive_in_game = 2,
    _session_property_priority_background_in_game = 3,
    k_session_property_priority_state_count
};

/* ---------- definitions */

class c_game_variant;
class c_map_variant;
class c_network_session_manager;

struct s_transport_qos_result;

struct s_network_session_interface_user_session_data
{
    bool player_properties_sent; // 0x00
    long player_update_number; // 0x04
    unsigned long player_properties_update_time; // 0x08
    s_player_configuration_from_client player_data_from_client; // 0x10
    s_player_voice_settings player_voice_settings; // 0xC8
    unsigned long user_remove_from_session_time; // 0xD8
}; // 0xE0

struct s_network_session_interface_user
{
    e_network_interface_user_state user_state; // 0x000
    s_player_identifier identifier; // 0x004
    e_controller_index controller_index; // 0x00C
    s_player_configuration player_data; // 0x010
    long player_update_number; // 0x0F8
    char override_hopper_directory[64]; // 0x0FC
    s_player_voice_settings player_voice_settings; // 0x13C
    long desired_multiplayer_team_session_index; // 0x14C
    e_multiplayer_team desired_multiplayer_team; // 0x150
    s_static_array<s_network_session_interface_user_session_data, k_network_maximum_sessions> session_data; // 0x158
}; // 0x4D8

struct s_network_session_interface_user_peer_session_data
{
    s_transport_secure_identifier session_id; // 0x000
    s_transport_secure_address host_address; // 0x008
    long connection_identifier; // 0x02C
    long membership_update_number; // 0x030
    bool variant_has_teams; // 0x034
    long variant_maximum_team_count; // 0x038
    bool peer_properties_sent; // 0x03C
    s_network_session_peer_properties peer_properties; // 0x040
    unsigned long peer_properties_update_time; // 0x168
    s_transport_secure_address secure_address; // 0x16C
}; // 0x190

struct s_network_session_interface_dlc_monitor
{
    void initialize(void);

    e_map_id map_id; // 0x0
    unsigned short hopper_identifier; // 0x4
}; // 0x8

struct s_network_session_interface_globals
{
    bool initialized; // 0x0000
    wchar_t machine_name[32]; // 0x0002
    wchar_t session_name[32]; // 0x0042
    bool has_live_service_qos_result; // 0x0082
    s_transport_qos_result live_service_qos_result; // 0x0084
    long estimated_bandwidth_bps; // 0x00A4
    c_network_session_peer_properties_status_flags peer_status_flags; // 0x00A8
    unsigned short ready_hopper_identifier; // 0x00AC
    e_session_game_start_warning game_start_warning; // 0x00B0
    e_session_game_start_error game_start_error; // 0x00B4
    bool was_guide_opened_during_a_multiplayer_session; // 0x00B8
    unsigned __int64 matchmaking_team_nonce; // 0x00C0
    e_map_id current_map_id; // 0x00C8
    e_network_session_map_status current_map_status; // 0x00CC
    long current_map_progress_percentage; // 0x00D0
    s_static_array<s_network_session_interface_user, k_number_of_output_users> users; // 0x00D8
    unsigned __int64 current_game_instance; // 0x1438
    bool dlc_ready; // 0x1440
    e_scenario_type map_progress_scenario_type; // 0x1444
    char map_progress_scenario_path[128]; // 0x1448
    short map_progress_insertion_point; // 0x14C8
    short map_progress_load_status; // 0x14CA
    float map_progress_initial_progress; // 0x14CC
    s_saved_film_description local_specific_film; // 0x14D0
    unsigned long local_specific_film_time; // 0x16F4
    s_static_array<s_network_session_interface_user_peer_session_data, k_network_maximum_sessions> peer_session_data; // 0x16F8
    c_network_session_manager * session_manager; // 0x1D38
    s_network_session_interface_dlc_monitor dlc_monitor; // 0x1D3C
    char join_friend_name[16]; // 0x1D44
    s_transport_secure_identifier join_session_id; // 0x1D54
    bool join_as_squad; // 0x1D5C
    bool join_search_in_progress; // 0x1D5D
    unsigned long join_friend_loop_time; // 0x1D60
    long join_friend_loop_delay_msec; // 0x1D64
    long join_friend_loop_randomized_delay_msec; // 0x1D68
}; // 0x1D70
enum e_online_nat_type;
enum e_network_session_parameter_session_messaging_type;

/* ---------- prototypes */

extern e_network_session_map_status network_session_get_map_precache_status(c_network_session const * session, e_map_id map_id, long * out_progress, c_flags<long, unsigned long, 16> * out_incomplete_peers, c_flags<long, unsigned long, 16> * out_failed_peers);
extern void network_session_interface_join_friend(char const * friend_name);
extern void network_session_interface_join_squad_to_friend(char const * friend_name);
extern void network_session_interface_join_sessionid(char const * session_id_string);
extern void network_session_interface_join_squad_to_sessionid(char const * session_id_string);
extern void network_session_interface_enable_join_friend_loop(long loop_delay_seconds);
extern void network_session_interface_update_join_a_friend(void);
extern bool network_session_interface_is_in_test_loop(void);
extern float network_session_interface_calculate_map_progress(e_scenario_type scenario_type, short insertion_point, char const * scenario_path);
extern void network_session_interface_invalidate_map_progress(void);

extern void network_session_interface_set_peer_status_flag(e_network_session_peer_properties_status_flags flag, bool enable);
extern bool network_session_interface_test_peer_status_flag(e_network_session_peer_properties_status_flags flag);
extern void network_session_interface_clear_peer_status_flags(void);
extern void network_session_interface_set_session_messaging(c_network_session * session, e_network_session_parameter_session_messaging_type messaging_type);
extern bool network_session_interface_is_selecting_new_host(void);
extern bool network_session_interface_is_connecting_to_new_host(void);
extern void network_session_interface_clear_matchmaking_team_nonce(void);
extern bool network_session_interface_get_live_connection_info(s_transport_qos_result * live_service_qos_out, e_online_nat_type * nat_type_out, long * a3);
extern bool network_session_interface_wants_main_menu_to_load(void);
extern wchar_t const * network_squad_session_get_session_name(void);
extern e_network_session_class network_squad_session_get_session_class(void);
extern void network_session_interface_update_local_state(void);
extern void cache_files_reset_failed_dlc_maps(void);
extern void network_session_interface_update_peer_status_flags(void);
extern void network_session_interface_update_local_users(void);
extern void network_session_interface_update_dlc_monitor(void);
extern void network_session_set_player_failure_reason(e_output_user_index output_user_index, e_network_join_refuse_reason refuse_reason);
extern bool network_session_interface_get_local_user_properties(
    e_output_user_index output_user_index,
    e_controller_index * controller_index_out,
    s_player_configuration * player_configuration_out,
    s_player_voice_settings * player_voice_settings_out);
extern void network_session_interface_set_local_user_properties(e_output_user_index output_user_index, e_controller_index controller_index, s_player_configuration const * player_data, s_player_voice_settings const * player_voice_settings);
extern void network_session_interface_set_local_user_override_hopper_directory(e_output_user_index output_user_index, char const * override_directory);
extern void network_session_interface_set_live_service_qos(s_transport_qos_result const * qos_result);
extern bool network_squad_session_set_game_variant(c_game_variant const * game_variant);
extern bool network_squad_session_set_map_variant(c_map_variant const * map_variant);
extern e_gui_game_mode network_squad_session_get_ui_game_mode(void);
extern bool network_squad_session_set_closed_status(e_network_session_closed_status status);
extern bool network_squad_session_get_map(e_campaign_id * out_campaign_id, e_map_id * out_map_id);
extern e_network_session_map_status network_squad_session_get_map_precache_status(e_map_id map_id, long * out_progress, c_flags<long, unsigned long, 16> * out_mask);
extern void network_session_interface_clear_speculative_migration_history(void);
extern bool network_session_interface_get_squad_session(c_network_session ** out_session);
extern bool network_session_interface_get_group_session(c_network_session ** out_session);
extern bool network_session_interface_get_posse_session(c_network_session ** out_session);
extern bool network_session_interface_get_interactive_session(c_network_session ** out_session);
extern bool network_session_interface_interactive_session_is_squad(void);
extern bool network_session_interface_interactive_session_is_posse(void);
extern bool network_session_interface_interactive_session_is_group(void);
extern e_life_cycle_session_type network_session_interface_interactive_session_get_type(void);
extern c_flags<long, unsigned long, 16> network_session_interface_get_session_player_party_mask(c_network_session * session, long player_index, e_life_cycle_session_type session_type);
extern c_flags<long, unsigned long, 16> network_session_interface_get_interactive_session_player_party_mask(long player_index, e_life_cycle_session_type session_type);
extern void network_session_force_update_all_session_local_peer_properties(void);
extern void network_session_update_local_peer_properties(c_network_session * session);
extern void network_session_calculate_peer_connectivity(c_network_session const * session, s_network_session_peer_connectivity * connectivity);
extern e_session_property_priority_state network_session_interface_get_session_property_priority_state(c_network_session * session);
extern c_flags<long, unsigned long, 16> network_session_build_host_party_masks(c_network_session const * session, c_network_session const * target_session);
extern void network_session_update_session_parameter_transmission_periods(c_network_session * session);
extern void network_session_update_network_quality_session_parameter(c_network_session * session);
extern void network_session_update_local_specific_parameters(c_network_session * session);
extern void network_session_update_user_removal(c_network_session * session, e_output_user_index output_user_index);
extern void network_session_update_user_properties(c_network_session * session, e_output_user_index output_user_index);
extern void network_session_check_properties(c_network_session * session, bool force_update);
extern void network_session_update_team_indices(c_network_session * session, bool variant_has_teams, long maximum_team_count, bool assign_new_players_to_first_team);
extern void network_session_interface_update_session(c_network_session * session);
extern void network_session_interface_reset_session_state_if_necessary(c_network_session const * session);
extern void network_session_interface_set_game_start_warning(e_session_game_start_warning game_start_warning);
extern void network_session_interface_notify_game_variant_changed(c_network_session * session);
extern bool network_session_interface_initialize(c_network_session_manager * session_manager);
extern void network_session_interface_dispose(void);
extern void network_session_interface_update(void);
extern void network_session_interface_reset(long session_index);
extern bool network_squad_session_set_countdown_timer(bool start_countdown, long countdown_timer, e_network_game_countdown_delayed_reason delayed_reason, e_output_user_index output_user_index);
extern long network_squad_session_get_player_count(void);
extern long network_squad_session_get_maximum_player_count(void);
extern bool network_squad_session_set_maximum_player_count(long maximum_player_count);
extern bool network_squad_session_local_peer_is_leader(void);
extern bool network_squad_session_local_peer_is_host(void);
extern bool network_squad_session_whack_to_offline_session_class(void);
extern long network_squad_session_get_best_host_estimated_maximum_player_count(void);
extern bool network_squad_session_delegate_leadership(long player_index);
extern bool network_squad_session_delegate_host(long player_index);
extern bool network_squad_session_boot_player(long player_index, e_network_session_boot_reason boot_reason);
extern void network_session_interface_handle_message(e_session_network_message message);
extern bool network_session_interface_local_machine_in_sessions_with_peers(void);
extern bool network_session_interface_local_machine_in_session_with_peers(c_network_session const * session);
extern void network_session_interface_handle_lost_connection(e_network_lost_connection_type lost_connection_type);
extern bool network_session_interface_was_guide_opened_during_a_multiplayer_session(void);
extern void network_session_interface_set_local_name(wchar_t const * machine_name, wchar_t const * session_name);
extern void network_session_interface_add_local_user(e_output_user_index output_user_index, s_player_identifier const * player_identifier);
extern void network_session_interface_remove_local_user(e_output_user_index output_user_index);
extern bool network_session_interface_get_is_zombie_local_user(e_output_user_index output_user_index);
extern void network_session_interface_set_is_zombie_local_user(e_output_user_index output_user_index, bool is_zombie);
extern bool network_session_interface_local_user_exists(e_output_user_index output_user_index);
extern e_network_interface_user_state network_session_interface_get_local_user_state(e_output_user_index output_user_index);
extern void network_session_interface_set_local_user_state(e_output_user_index output_user_index, e_network_interface_user_state user_state);
extern bool network_session_interface_get_is_user_signed_in(e_output_user_index output_user_index);
extern bool network_session_interface_get_local_user_identifier(e_output_user_index output_user_index, s_player_identifier * player_identifier, bool include_signed_out_users);
extern unsigned __int64 network_session_interface_get_local_user_xuid(e_output_user_index output_user_index);
extern bool network_session_interface_is_local_user_silver_or_gold_live(e_output_user_index output_user_index);
extern bool network_session_interface_is_local_user_online_enabled(e_output_user_index output_user_index);
extern bool network_session_interface_is_user_created_content_allowed(e_output_user_index output_user_index);
extern bool network_session_interface_is_friend_created_content_allowed(e_output_user_index output_user_index);
extern void network_session_interface_set_local_user_xuid(e_output_user_index output_user_index, unsigned __int64 player_xuid, bool is_silver_or_gold_live, bool is_online_enabled, bool is_free_live_gold_account, bool is_user_created_content_allowed, bool is_friend_created_content_allowed);
extern e_multiplayer_team network_session_interface_get_team_index(e_output_user_index output_user_index);
extern void network_session_interface_set_desired_multiplayer_team(e_output_user_index output_user_index, e_multiplayer_team desired_multiplayer_team);
extern c_game_variant const * network_squad_session_get_game_variant(void);
extern void network_session_interface_set_matchmaking_team_nonce(unsigned __int64 team_nonce);
extern void network_session_interface_set_ready_hopper_identifier(unsigned short hopper_identifier);
extern void network_session_interface_notify_set_local_specific_film(s_saved_film_description const * saved_film_description);
extern void network_session_interface_set_game_start_error(e_session_game_start_error error);
extern bool network_session_interface_get_social_preferences(s_network_social_preferences * out_preferences, bool ignore_party_voice);
extern bool voice_device_is_connected(e_controller_index controller_index);
extern void network_session_interface_set_social_preferences(s_network_social_preferences const * preferences);

#endif // __NETWORK_SESSION_INTERFACE_H__
