#pragma once
#ifndef __NETWORK_SESSION_INTERFACE_H__
#define __NETWORK_SESSION_INTERFACE_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;
class c_map_variant;

struct s_transport_qos_result;
enum e_online_nat_type;
enum e_network_session_parameter_session_messaging_type;

/* ---------- prototypes */

extern void network_session_interface_set_peer_status_flag(e_network_session_peer_properties_status_flags flag, bool enable);
extern bool network_session_interface_test_peer_status_flag(e_network_session_peer_properties_status_flags flag);
extern void network_session_interface_clear_peer_status_flags(void);
extern void network_session_interface_set_session_messaging(c_network_session * session, e_network_session_parameter_session_messaging_type messaging_type);
extern void network_session_interface_clear_matchmaking_team_nonce(void);
extern bool network_session_interface_get_live_connection_info(s_transport_qos_result * live_service_qos_out, e_online_nat_type * nat_type_out, long * a3);
extern bool network_session_interface_get_local_user_properties(
    e_output_user_index output_user_index,
    e_controller_index * controller_index_out,
    s_player_configuration * player_configuration_out,
    s_player_voice_settings * player_voice_settings_out);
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
extern void network_session_interface_notify_game_variant_changed(c_network_session * session);
extern c_game_variant const * network_squad_session_get_game_variant(void);
extern void network_session_interface_set_matchmaking_team_nonce(unsigned __int64 team_nonce);
extern void network_session_interface_set_ready_hopper_identifier(unsigned short hopper_identifier);
extern void network_session_interface_set_game_start_error(e_session_game_start_error error);
extern void network_session_interface_set_peer_status_flag(e_network_session_peer_properties_status_flags flag, bool enable);

extern bool network_session_interface_initialize(c_network_session_manager * session_manager);
extern void network_session_interface_dispose(void);
extern void network_session_interface_update(void);
extern bool network_squad_session_delegate_leadership(long player_index);
extern bool network_squad_session_delegate_host(long player_index);
extern void network_session_interface_set_local_user_properties(e_output_user_index user_index, e_controller_index controller_index, s_player_configuration const * configuration, s_player_voice_settings const * voice_settings);
extern void network_session_interface_set_local_name(wchar_t const * machine_name, wchar_t const * session_name);

#endif // __NETWORK_SESSION_INTERFACE_H__
