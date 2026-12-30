#pragma once
#ifndef __USER_INTERFACE_SESSION_H__
#define __USER_INTERFACE_SESSION_H__

/* ---------- headers */

/* ---------- constants */

enum e_user_interface_session_leave_type
{
    _user_interface_session_leave_to_pre_game_lobby = 0,
    _user_interface_session_leave_to_main_menu = 1,
    k_user_interface_session_leave_type_count
};

enum e_user_interface_session_leave_reason
{
    _user_interface_session_leaving_all_controllers_signed_out = 0,
    _user_interface_session_leaving_booted,
    _user_interface_session_leaving_failed_to_start,
    _user_interface_session_leaving_game,
    _user_interface_session_leaving_backing_out_of_searching,
    _user_interface_session_leaving_backing_out_of_post_game,
    _user_interface_session_leaving_backing_out_of_pre_game,
    _user_interface_session_leaving_whitelist_violation = 7,
    k_user_interface_session_leave_reason_count
};

enum e_session_game_mode
{
    _session_game_mode_none = 0,
    _session_game_mode_matchmaking = 1,
    _session_game_mode_pregame = 2,
    _session_game_mode_in_game = 3,
    _session_game_mode_postgame = 4
};

enum e_map_memory_configuration;

enum e_network_game_start_mode;

enum e_controller_index;

enum e_session_game_start_status;
enum e_session_game_start_warning;
enum e_session_game_start_error;
enum e_gui_game_mode;

enum e_life_cycle_session_type;
enum e_network_join_refuse_reason;
enum e_network_session_class;
enum e_network_game_simulation_protocol;

enum e_squad_join_permission
{
    _squad_join_permission_open = 0,
    _squad_join_permission_friends = 1,
    _squad_join_permission_invite = 2,
    _squad_join_permission_closed = 3,
    k_squad_join_permission_count = 4,
};

/* ---------- definitions */

struct s_user_interface_session_player_index
{
    s_user_interface_session_player_index(void);
    void clear(void);

    e_life_cycle_session_type session_type;
    long absolute_player_index;
};

inline s_user_interface_session_player_index::s_user_interface_session_player_index(void)
{
    clear();
}

inline void s_user_interface_session_player_index::clear(void)
{
    session_type = static_cast<e_life_cycle_session_type>(-1);
    absolute_player_index = -1;
}


enum e_gui_network_session_advertisement_mode;

extern bool user_interface_squad_set_session_advertisement(e_gui_network_session_advertisement_mode mode);
extern e_gui_network_session_advertisement_mode user_interface_squad_get_session_advertisement(void);

class c_game_variant;
struct s_player_identifier;

/* ---------- prototypes */

extern long user_interface_interactive_session_get_machine_count(void);

extern bool user_interface_squad_in_matchmaking(void);
extern c_game_variant const * user_interface_squad_get_game_variant(void);


extern void user_interface_session_initialize(void);
extern void user_interface_session_dispose(void);
extern void user_interface_session_memory_initialize(e_map_memory_configuration map_memory_configuration);
extern void user_interface_session_memory_dispose(void);
extern void user_interface_session_update(void);

extern bool user_interface_session_set_name(wchar_t const * name, wchar_t const * description);
extern void user_interface_squad_set_start_mode(e_network_game_start_mode start_mode);

extern bool user_interface_session_is_verifying_strings(void);

extern bool user_interface_in_matchmaking_pre_game_lobby(void);
extern void user_interface_leave_sessions(e_user_interface_session_leave_type leave_type, e_user_interface_session_leave_reason leave_reason);
extern void user_interface_leave_game(void);
extern e_gui_game_mode user_interface_squad_get_ui_game_mode(void);
extern bool user_interface_squad_end_game(void);
extern bool user_interface_squad_local_peer_is_leader(void);
extern bool user_interface_squad_set_simulation_protocol(e_network_game_simulation_protocol protocol);

extern e_session_game_mode user_interface_get_session_game_mode(void);
extern bool user_interface_squad_exists_or_is_leaving(void);
extern bool user_interface_target_squad_exists(void);
extern bool user_interface_create_new_squad(e_network_session_class session_class);
extern bool user_interface_all_local_players_are_online_enabled(void);
extern bool user_interface_squad_exists(void);
extern e_network_join_refuse_reason user_interface_squad_is_joinable(void);
extern bool user_interface_squad_fully_established(void);
extern e_session_game_start_status user_interface_squad_get_game_start_status(
    e_session_game_start_warning * warning,
    unsigned long * warning_player_mask,
    e_session_game_start_error * error,
    unsigned long * error_player_mask);
extern bool user_interface_squad_start_countdown_timer(e_controller_index controller_index, long countdown_seconds, long delay_seconds);
extern long user_interface_squad_get_countdown_timer(void);
extern e_controller_index user_interface_networking_get_saved_game_controller(void);
extern long user_interface_squad_get_player_count(void);
extern s_user_interface_session_player_index * user_interface_squad_get_first_valid_player(s_user_interface_session_player_index * player_index);
extern s_user_interface_session_player_index * user_interface_squad_get_next_valid_player(s_user_interface_session_player_index * player_index);
extern bool user_interface_squad_get_player_index(s_player_identifier const * player_identifier, s_user_interface_session_player_index * out_player_index);
extern bool user_interface_squad_is_local_player(s_user_interface_session_player_index const * player_index);
extern bool user_interface_squad_boot_player(s_user_interface_session_player_index const * player_index);
extern bool user_interface_squad_get_player_index(s_player_identifier const * player_identifier, s_user_interface_session_player_index * out_player_index);
extern bool user_interface_squad_is_local_player(s_user_interface_session_player_index const * player_index);
extern bool user_interface_squad_delegate_leadership(s_user_interface_session_player_index const * player_index);
extern e_controller_index user_interface_squad_get_controller_index(s_user_interface_session_player_index const * player_index);
extern long user_interface_squad_get_local_player_count(void);
extern bool user_interface_squad_in_or_after_countdown(void);
extern bool user_interface_squad_stop_countdown_timer(e_controller_index controller_index, long delay_seconds);
extern long user_interface_squad_get_maximum_player_count(void);
extern e_network_session_class user_interface_squad_get_session_class(void);
extern bool user_interface_squad_get_closed(void);
extern e_squad_join_permission user_interface_squad_get_join_permission(void);

extern s_player_identifier const * user_interface_interactive_session_get_player_identifier(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_get_player_index(s_player_identifier const * player_identifier, s_user_interface_session_player_index * out_player_index);
extern float user_interface_interactive_session_get_player_netdebug_rating(s_user_interface_session_player_index const * player_index);
extern long user_interface_interactive_session_get_machine_index(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_is_local_player(s_user_interface_session_player_index const * player_index);
extern e_controller_index user_interface_interactive_session_get_controller_index(s_user_interface_session_player_index const * player_index);

struct s_network_session_status_data;
extern bool user_interface_available_squad_is_local_box(long available_squad_index);
extern bool user_interface_remote_squad_contains_local_peer(s_network_session_status_data const * status_data);

/* ---------- globals */

/* ---------- public code */

extern bool user_interface_squad_set_game_variant(c_game_variant const * game_variant, struct s_owned_content_item const & owned_content_item, bool, bool);
extern bool user_interface_squad_get_map(enum e_campaign_id * out_campaign_id, enum e_map_id * out_map_id);
extern bool user_interface_squad_set_multiplayer_map(class c_map_variant const * map_variant, struct s_owned_content_item const & owned_content_item, bool, bool);
extern bool user_interface_squad_set_complete_film(struct s_saved_film_description const * description, struct s_game_options const * options);
extern bool user_interface_squad_set_campaign_difficulty(enum e_campaign_difficulty_level difficulty, bool);
extern bool user_interface_squad_set_campaign_level(enum e_campaign_id campaign_id, enum e_map_id map_id, bool);
extern bool user_interface_squad_set_campaign_insertion_point(short insertion_point);
extern bool user_interface_squad_set_campaign_metagame_scoring(enum e_campaign_metagame_scoring scoring, bool);
extern bool user_interface_squad_set_active_skulls(c_flags<enum e_game_skulls, unsigned long, 17> skulls, bool);
extern bool user_interface_squad_set_closed_by_user(bool closed);
extern void user_interface_squad_set_maximum_party_size(long max_party_size);
extern bool user_interface_squad_set_firefight_map(enum e_map_id map_id, bool);

extern s_user_interface_session_player_index * user_interface_interactive_get_first_valid_player(s_user_interface_session_player_index * player_index);
extern s_user_interface_session_player_index * user_interface_interactive_get_next_valid_player(s_user_interface_session_player_index * player_index);
extern struct s_player_configuration const * user_interface_interactive_session_get_player_data(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_is_player_valid(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_get_party_player_indices(s_user_interface_session_player_index const * player_index, e_life_cycle_session_type session_type, s_user_interface_session_player_index out_player_indices[16], long * out_player_count);
extern c_game_variant const * user_interface_interactive_session_get_game_variant(void);

extern bool user_interface_interactive_session_get_player_at_local_controller(e_controller_index controller_index, s_user_interface_session_player_index * out_player_index);

extern bool user_interface_interactive_session_is_squad(void);
extern bool user_interface_interactive_session_is_posse(void);
extern bool user_interface_interactive_session_is_group(void);
extern long user_interface_interactive_session_get_player_join_sequence_number(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_get_leader_player_index(s_user_interface_session_player_index * out_player_index);
extern unsigned __int64 user_interface_interactive_session_get_player_party_nonce(s_user_interface_session_player_index const * player_index);
extern long user_interface_posse_get_player_count(void);
extern long user_interface_group_get_player_count(void);
extern bool user_interface_squad_can_new_user_join(enum e_output_user_index user_index);

extern bool user_interface_squad_is_booting_allowed(void);

#endif // __USER_INTERFACE_SESSION_H__
