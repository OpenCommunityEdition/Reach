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

enum e_gui_game_mode;

enum e_life_cycle_session_type;

/* ---------- definitions */

struct s_user_interface_session_player_index
{
    s_user_interface_session_player_index(void);

    e_life_cycle_session_type session_type;
    long absolute_player_index;
};

/* ---------- prototypes */

extern bool user_interface_in_matchmaking_pre_game_lobby(void);
extern void user_interface_leave_sessions(e_user_interface_session_leave_type leave_type, e_user_interface_session_leave_reason leave_reason);
extern e_gui_game_mode user_interface_squad_get_ui_game_mode(void);
extern bool user_interface_squad_local_peer_is_leader(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_SESSION_H__
